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

// Arquivo na pasta de execução, onde os carrinhos ficam entre uma execução e outra.
const char* const ARQUIVO_DADOS = "carrinhos.txt";

// Produto lido do arquivo. Os números ficam como texto até a restauração.
struct ItemSalvo {
    std::string nome;
    std::string preco;
    std::string quantidade;
};

// Carrinho lido do arquivo, antes de ser recriado.
struct CarrinhoSalvo {
    std::string tipo;
    std::string codigo;
    std::string cliente;
    std::string parametro;
    bool descontoAplicado;
    std::vector<ItemSalvo> itens;
    std::vector<std::string> historico;
};

// Separa uma linha pelos caracteres de tabulação. A entrada do usuário nunca
// contém tabulação, porque Entrada junta os espaços em branco.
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

// A entrada anota as recusas no histórico geral. Antes do menu, recupera os dados salvos.
Sistema::Sistema() : entrada(historicoGeral) {
    carregarDados();
}

// Retorna o carrinho com o código informado ou nullptr.
Carrinho* Sistema::buscarCarrinho(const std::string& codigo) {
    for (std::size_t i = 0; i < carrinhos.size(); ++i)
        if (Util::mesmoTexto(carrinhos[i]->getCodigo(), codigo))
            return carrinhos[i].get();
    return nullptr;
}

// Ajuda o usuário a escolher um código existente.
void Sistema::listarCodigos() const {
    std::cout << "Carrinhos disponiveis:\n";
    for (std::size_t i = 0; i < carrinhos.size(); ++i)
        std::cout << "  " << carrinhos[i]->getCodigo() << " - "
                  << carrinhos[i]->getCliente() << "\n";
}

// Mensagens do sistema, sem carrinho específico.
void Sistema::informar(const std::string& mensagem) {
    std::cout << mensagem << "\n";
    Util::adicionarRegistro(historicoGeral, mensagem);
}

// O carrinho não imprime resultados: quem imprime é o menu.
void Sistema::informarCarrinho(const Carrinho& carrinho) {
    // O registro nos históricos já foi feito pelo próprio carrinho.
    std::cout << carrinho.getUltimaMensagem() << "\n";
}

// Cancelamento antes de existir um carrinho escolhido.
void Sistema::cancelar(const std::string& operacao) {
    informar(operacao + " cancelada pelo usuario");
}

// Cancelamento de uma operação em um carrinho.
void Sistema::cancelar(const std::string& operacao, const Carrinho& carrinho) {
    carrinho.registrarCancelamento(operacao);
    informarCarrinho(carrinho);
}

// Pede o código ao usuário e localiza o carrinho.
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

// Apresenta as opções disponíveis.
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

// Lê os dados e cria o tipo de carrinho escolhido.
void Sistema::cadastrarCarrinho() {
    const std::string operacao = "Operacao de cadastro";
    int tipo = 0;
    std::string codigo, cliente;

    if (!entrada.lerInteiro("Tipo (1 = Comum, 2 = Premium): ", 1, 2, tipo) ||
        !entrada.lerTexto("Codigo do carrinho: ", codigo))
        return cancelar(operacao);

    // Evita dois carrinhos com o mesmo código.
    if (buscarCarrinho(codigo))
        return informar("Cadastro recusado: ja existe o carrinho " + codigo + ".");

    if (!entrada.lerNome("Cliente: ", cliente))
        return cancelar(operacao);

    // unique_ptr libera a memória automaticamente.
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

// Pede os dados do produto e adiciona.
void Sistema::adicionarProduto(Carrinho& carrinho) {
    if (!carrinho.podeAdicionar())
        return informarCarrinho(carrinho);

    const std::string operacao = "Adicao";
    std::string nome;
    double preco = 0.0;
    int qtd = 0;

    if (!entrada.lerNome("Produto: ", nome))
        return cancelar(operacao, carrinho);

    // Produto que já está no carrinho mantém o mesmo preço.
    if (carrinho.buscarPreco(nome, preco))
        std::cout << "Produto ja no carrinho a " << Util::moeda(preco) << ".\n";
    else if (!entrada.lerDecimal("Preco unitario: ", Carrinho::PRECO_MAXIMO, preco))
        return cancelar(operacao, carrinho);

    if (!entrada.lerInteiro("Quantidade: ", 1, Carrinho::QTD_MAXIMA, qtd))
        return cancelar(operacao, carrinho);

    // Programando para a interface; a regra depende do tipo real.
    IOperacoesCarrinho& operacoes = carrinho;
    operacoes.adicionarItem(nome, preco, qtd);
    informarCarrinho(carrinho);
}

// Remove um produto pelo nome.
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

// A classe registra a consulta; o menu só mostra.
void Sistema::consultarTotal(const Carrinho& carrinho) {
    const IOperacoesCarrinho& operacoes = carrinho;
    operacoes.consultarTotal();
    informarCarrinho(carrinho);
}

// Só funciona em carrinhos que implementam IDesconto.
void Sistema::aplicarDesconto(Carrinho& carrinho) {
    IDesconto* desconto = dynamic_cast<IDesconto*>(&carrinho);

    if (!desconto) {
        // A tentativa recusada também é registrada.
        carrinho.registrarRecusa("Aplicacao de desconto",
                                 "somente carrinho premium");
        return informarCarrinho(carrinho);
    }

    desconto->aplicarDesconto();
    informarCarrinho(carrinho);
}

void Sistema::exibirCarrinho(const Carrinho& carrinho) {
    const IOperacoesCarrinho& operacoes = carrinho;
    operacoes.exibirCarrinho(); // Polimorfismo.
}

void Sistema::exibirHistorico(const Carrinho& carrinho) {
    carrinho.exibirHistorico();
}

// Resumo de todos os carrinhos; registrado no histórico geral.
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

// Todas as operações do sistema, em ordem.
void Sistema::exibirHistoricoGeral() {
    Util::adicionarRegistro(historicoGeral, std::string("Historico geral consultado"));
    std::cout << "--- Historico geral ---\n";
    for (std::size_t i = 0; i < historicoGeral.size(); ++i)
        std::cout << i + 1 << ". " << historicoGeral[i] << "\n";
}

// Opções que precisam de um carrinho existente.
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

// Encaminha cada opção para a sua função.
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

// Repete o menu até o usuário sair ou a entrada terminar.
void Sistema::executar() {
    while (!entrada.encerrada()) {
        exibirMenu();

        int opcao = SAIR; // Sempre inicializada.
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

// Grava carrinhos e históricos, um registro por linha, separados por tabulação.
void Sistema::salvarDados() const {
    std::ofstream arq(ARQUIVO_DADOS);
    if (!arq) {
        std::cout << "Nao foi possivel salvar os dados em " << ARQUIVO_DADOS << ".\n";
        return;
    }
    arq << std::fixed << std::setprecision(2); // Preços com duas casas.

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

// Recria os carrinhos salvos. Registros inválidos são ignorados e contados.
void Sistema::carregarDados() {
    std::ifstream arq(ARQUIVO_DADOS);
    if (!arq)
        return; // Primeira execução: ainda não há dados salvos.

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
        if (buscarCarrinho(s.codigo)) { // Código repetido no arquivo.
            ++invalidos;
            continue;
        }

        try {
            // Os construtores validam taxa e limite; se falharem, lançam exceção.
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
                c->restaurarDesconto(); // Depois dos itens, para calcular o total certo.
            c->restaurarHistorico(s.historico);

            carrinhos.push_back(std::move(c));
        } catch (const std::exception&) {
            ++invalidos; // Carrinho descartado.
        }
    }

    // A recriação registra criações e itens; o histórico salvo substitui esses registros.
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
