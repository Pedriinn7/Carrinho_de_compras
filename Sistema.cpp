#include "Sistema.h"

#include <exception>
#include <fstream>
#include <iomanip>
#include <iostream>
#include <utility>

#include "CarrinhoComum.h"
#include "CarrinhoPremium.h"
#include "IDesconto.h"
#include "Util.h"

namespace {


const char* const ARQUIVO_DADOS = "carrinhos.txt";


struct ItemSalvo {
    std::string nome;
    std::string preco;
    std::string quantidade;
};


struct CarrinhoSalvo {
    std::string tipo;
    std::string codigo;
    std::string cliente;
    std::string parametro;
    bool descontoAplicado;
    std::vector<ItemSalvo> itens;
    std::vector<std::string> historico;
};


std::vector<std::string> separarCampos(const std::string& linha) {
    std::vector<std::string> campos;
    std::string::size_type inicio = 0;
    std::string::size_type pos;
    while ((pos = linha.find('\t', inicio)) != std::string::npos) {
        campos.push_back(linha.substr(inicio, pos - inicio));
        inicio = pos + 1;
    }
    campos.push_back(linha.substr(inicio));
    return campos;
}

}


Sistema::Sistema() : entrada(historicoGeral) {
    carregarDados();
}


Carrinho* Sistema::buscarCarrinho(const std::string& codigo) {
    for (std::size_t i = 0; i < carrinhos.size(); ++i)
        if (Util::mesmoTexto(carrinhos[i]->getCodigo(), codigo))
            return carrinhos[i].get();
    return nullptr;
}


void Sistema::listarCodigos() const {
    std::cout << "Carrinhos disponiveis:\n";
    for (std::size_t i = 0; i < carrinhos.size(); ++i)
        std::cout << "  " << carrinhos[i]->getCodigo() << " - "
                  << carrinhos[i]->getCliente() << "\n";
}


void Sistema::informar(const std::string& mensagem) {
    std::cout << mensagem << "\n";
    Util::adicionarRegistro(historicoGeral, mensagem);
}


void Sistema::informarCarrinho(const Carrinho& carrinho) {
   
    std::cout << carrinho.getUltimaMensagem() << "\n";
}


void Sistema::cancelar(const std::string& operacao) {
    informar(operacao + " cancelada pelo usuario");
}


void Sistema::cancelar(const std::string& operacao, const Carrinho& carrinho) {
    carrinho.registrarCancelamento(operacao);
    informarCarrinho(carrinho);
}


Carrinho* Sistema::pedirCarrinho() {
    if (carrinhos.empty()) {
        informar("Nenhum carrinho cadastrado. Use a opcao 1.");
        return nullptr;
    }

    listarCodigos();
    std::string codigo;
    if (!entrada.lerTexto("Codigo do carrinho: ", codigo)) {
        cancelar("Selecao de carrinho");
        return nullptr;
    }

    Carrinho* c = buscarCarrinho(codigo);
    if (!c)
        informar("Carrinho " + codigo + " nao encontrado.");
    return c;
}


void Sistema::exibirMenu() const {
    std::cout << "\n===== CARRINHO DE COMPRAS =====\n"
              << "1 - Cadastrar carrinho\n"
              << "2 - Adicionar produto\n"
              << "3 - Remover produto\n"
              << "4 - Consultar total\n"
              << "5 - Aplicar desconto (premium)\n"
              << "6 - Exibir carrinho\n"
              << "7 - Exibir historico do carrinho\n"
              << "8 - Listar carrinhos\n"
              << "9 - Exibir historico geral\n"
              << "0 - Sair\n"
              << "(Enter vazio cancela uma operacao)\n";
}


void Sistema::cadastrarCarrinho() {
    const std::string operacao = "Operacao de cadastro";
    int tipo = 0;
    std::string codigo, cliente;

    if (!entrada.lerInteiro("Tipo (1 = Comum, 2 = Premium): ", 1, 2, tipo) ||
        !entrada.lerTexto("Codigo do carrinho: ", codigo))
        return cancelar(operacao);

  
    if (buscarCarrinho(codigo))
        return informar("Cadastro recusado: ja existe o carrinho " + codigo + ".");

    if (!entrada.lerNome("Cliente: ", cliente))
        return cancelar(operacao);

   
    if (tipo == 1) {
        int limite = 0;
        if (!entrada.lerInteiro("Limite de itens: ", 1, Carrinho::QTD_MAXIMA, limite))
            return cancelar(operacao);
        carrinhos.push_back(std::unique_ptr<Carrinho>(
            new CarrinhoComum(codigo, cliente, limite,
                              &historicoGeral)));
    } else {
        double taxa = 0.0;
        if (!entrada.lerDecimal("Taxa de desconto (%): ",
                                CarrinhoPremium::TAXA_MAXIMA, taxa))
            return cancelar(operacao);
        carrinhos.push_back(std::unique_ptr<Carrinho>(
            new CarrinhoPremium(codigo, cliente, taxa,
                                &historicoGeral)));
    }

    informarCarrinho(*carrinhos.back());
}


void Sistema::adicionarProduto(Carrinho& carrinho) {
    if (!carrinho.podeAdicionar())
        return informarCarrinho(carrinho);

    const std::string operacao = "Adicao";
    std::string nome;
    double preco = 0.0;
    int qtd = 0;

    if (!entrada.lerNome("Produto: ", nome))
        return cancelar(operacao, carrinho);

  
    if (carrinho.buscarPreco(nome, preco))
        std::cout << "Produto ja no carrinho a " << Util::moeda(preco) << ".\n";
    else if (!entrada.lerDecimal("Preco unitario: ", Carrinho::PRECO_MAXIMO, preco))
        return cancelar(operacao, carrinho);

    if (!entrada.lerInteiro("Quantidade: ", 1, Carrinho::QTD_MAXIMA, qtd))
        return cancelar(operacao, carrinho);

    
    IOperacoesCarrinho& operacoes = carrinho;
    operacoes.adicionarItem(nome, preco, qtd);
    informarCarrinho(carrinho);
}


void Sistema::removerProduto(Carrinho& carrinho) {
    if (!carrinho.podeRemover())
        return informarCarrinho(carrinho);

    std::string nome;
    if (!entrada.lerNome("Produto: ", nome))
        return cancelar("Remocao", carrinho);

    IOperacoesCarrinho& operacoes = carrinho;
    operacoes.removerItem(nome);
    informarCarrinho(carrinho);
}


void Sistema::consultarTotal(const Carrinho& carrinho) {
    const IOperacoesCarrinho& operacoes = carrinho;
    operacoes.consultarTotal();
    informarCarrinho(carrinho);
}


void Sistema::aplicarDesconto(Carrinho& carrinho) {
    IDesconto* desconto = dynamic_cast<IDesconto*>(&carrinho);

    if (!desconto) {
     
        carrinho.registrarRecusa("Aplicacao de desconto",
                                 "somente carrinho premium");
        return informarCarrinho(carrinho);
    }

    desconto->aplicarDesconto();
    informarCarrinho(carrinho);
}

void Sistema::exibirCarrinho(const Carrinho& carrinho) {
    const IOperacoesCarrinho& operacoes = carrinho;
    operacoes.exibirCarrinho();
}

void Sistema::exibirHistorico(const Carrinho& carrinho) {
    carrinho.exibirHistorico();
}


void Sistema::listarCarrinhos() {
    if (carrinhos.empty())
        return informar("Nenhum carrinho cadastrado.");

    for (std::size_t i = 0; i < carrinhos.size(); ++i) {
        const Carrinho& c = *carrinhos[i];
        std::cout << c.getCodigo() << " - " << c.getCliente() << " - "
                  << c.getTipo() << " - " << Util::moeda(c.getTotal()) << "\n";
    }
    Util::adicionarRegistro(historicoGeral, std::string("Carrinhos listados"));
}


void Sistema::exibirHistoricoGeral() {
    Util::adicionarRegistro(historicoGeral, std::string("Historico geral consultado"));
    std::cout << "--- Historico geral ---\n";
    for (std::size_t i = 0; i < historicoGeral.size(); ++i)
        std::cout << i + 1 << ". " << historicoGeral[i] << "\n";
}


void Sistema::executarNoCarrinho(Opcao opcao, Carrinho& carrinho) {
    switch (opcao) {
        case ADICIONAR: adicionarProduto(carrinho); break;
        case REMOVER:   removerProduto(carrinho);   break;
        case CONSULTAR: consultarTotal(carrinho);   break;
        case DESCONTO:  aplicarDesconto(carrinho);  break;
        case EXIBIR:    exibirCarrinho(carrinho);   break;
        case HISTORICO: exibirHistorico(carrinho);  break;
        default:        informar("Opcao invalida."); break;
    }
}


void Sistema::executarOpcao(Opcao opcao) {
    switch (opcao) {
        case CADASTRAR:       cadastrarCarrinho();    break;
        case LISTAR:          listarCarrinhos();      break;
        case HISTORICO_GERAL: exibirHistoricoGeral(); break;
        default: {
            Carrinho* c = pedirCarrinho();
            if (c) {
                entrada.acompanhar(c);
                executarNoCarrinho(opcao, *c);
                entrada.acompanhar(nullptr);
            }
            break;
        }
    }
}


void Sistema::executar() {
    while (!entrada.encerrada()) {
        exibirMenu();

        int opcao = SAIR; 
        if (!entrada.lerInteiro("Opcao: ", SAIR, HISTORICO_GERAL, opcao)) {
            if (!entrada.encerrada())
                informar("Nenhuma opcao informada.");
            continue;
        }

        if (opcao == SAIR)
            break;

        executarOpcao(static_cast<Opcao>(opcao));
    }

    salvarDados();
    std::cout << "Encerrando. Ate logo!\n";
}


void Sistema::salvarDados() const {
    std::ofstream arq(ARQUIVO_DADOS);
    if (!arq) {
        std::cout << "Nao foi possivel salvar os dados em " << ARQUIVO_DADOS << ".\n";
        return;
    }
    arq << std::fixed << std::setprecision(2);

    for (std::size_t i = 0; i < carrinhos.size(); ++i) {
        const Carrinho& c = *carrinhos[i];
        arq << "CARRINHO\t" << c.getTipo() << '\t' << c.getCodigo() << '\t'
            << c.getCliente() << '\t' << c.getParametro() << '\t'
            << (c.getDescontoAplicado() ? 1 : 0) << '\n';

        for (std::size_t j = 0; j < c.quantidadeDeProdutos(); ++j)
            arq << "ITEM\t" << c.nomeProduto(j) << '\t' << c.precoProduto(j)
                << '\t' << c.quantidadeDoProduto(j) << '\n';

        const std::vector<std::string>& historico = c.getHistorico();
        for (std::size_t j = 0; j < historico.size(); ++j)
            arq << "HIST\t" << historico[j] << '\n';
    }

    for (std::size_t i = 0; i < historicoGeral.size(); ++i)
        arq << "GERAL\t" << historicoGeral[i] << '\n';
}


void Sistema::carregarDados() {
    std::ifstream arq(ARQUIVO_DADOS);
    if (!arq)
        return; 

    std::vector<CarrinhoSalvo> lidos;
    std::vector<std::string> geral;
    int invalidos = 0;

    std::string linha;
    while (std::getline(arq, linha)) {
        std::vector<std::string> campos = separarCampos(linha);
        const std::string& marca = campos[0];

        if (marca == "CARRINHO" && campos.size() == 6) {
            CarrinhoSalvo s;
            s.tipo = campos[1];
            s.codigo = campos[2];
            s.cliente = campos[3];
            s.parametro = campos[4];
            s.descontoAplicado = (campos[5] == "1");
            lidos.push_back(s);
        } else if (marca == "ITEM" && campos.size() == 4 && !lidos.empty()) {
            ItemSalvo it;
            it.nome = campos[1];
            it.preco = campos[2];
            it.quantidade = campos[3];
            lidos.back().itens.push_back(it);
        } else if (marca == "HIST" && campos.size() == 2 && !lidos.empty()) {
            lidos.back().historico.push_back(campos[1]);
        } else if (marca == "GERAL" && campos.size() == 2) {
            geral.push_back(campos[1]);
        } else {
            ++invalidos;
        }
    }

    for (std::size_t i = 0; i < lidos.size(); ++i) {
        const CarrinhoSalvo& s = lidos[i];
        if (buscarCarrinho(s.codigo)) {
            ++invalidos;
            continue;
        }

        try {
            
            std::unique_ptr<Carrinho> c;
            if (s.tipo == "Carrinho Comum")
                c.reset(new CarrinhoComum(s.codigo, s.cliente,
                                          std::stoi(s.parametro), &historicoGeral));
            else
                c.reset(new CarrinhoPremium(s.codigo, s.cliente,
                                            std::stod(s.parametro), &historicoGeral));

            for (std::size_t j = 0; j < s.itens.size(); ++j) {
                const ItemSalvo& it = s.itens[j];
                if (!c->restaurarItem(it.nome, std::stod(it.preco), std::stoi(it.quantidade)))
                    ++invalidos;
            }
            if (s.descontoAplicado)
                c->restaurarDesconto();
            c->restaurarHistorico(s.historico);

            carrinhos.push_back(std::move(c));
        } catch (const std::exception&) {
            ++invalidos; 
        }
    }

   
    historicoGeral.clear();
    for (std::size_t i = 0; i < geral.size(); ++i)
        Util::adicionarRegistro(historicoGeral, geral[i]);

    if (!carrinhos.empty())
        std::cout << carrinhos.size() << " carrinho(s) carregado(s) de "
                  << ARQUIVO_DADOS << ".\n";
    if (invalidos > 0)
        std::cout << invalidos << " registro(s) invalido(s) ignorado(s) em "
                  << ARQUIVO_DADOS << ".\n";
}
