#include "Carrinho.h"

#include <cmath>      
#include <iostream>   
#include <stdexcept>  
#include "Util.h"

const int Carrinho::QTD_MAXIMA;
const int Carrinho::MAX_PRODUTOS;
const double Carrinho::PRECO_MAXIMO = 1e6;

Carrinho::Carrinho(const std::string& codigo, const std::string& cliente,
                   std::vector<std::string>* historicoGeral)
    : codigo(codigo), cliente(cliente), total(0.0),
      historicoGeral(historicoGeral) {
    if (codigo.empty() || !Util::temLetra(cliente))
        throw std::invalid_argument("Codigo ou cliente invalido");
}


void Carrinho::registrarCriacao() const {
    registrar("Carrinho " + codigo + " criado para o cliente " + cliente);
}


const std::string& Carrinho::getCodigo() const { return codigo; }
const std::string& Carrinho::getCliente() const { return cliente; }
const std::string& Carrinho::getUltimaMensagem() const { return ultimaMensagem; }
double Carrinho::getTotal() const { return total; }

void Carrinho::iniciarOperacao() const {
    ultimaMensagem.clear();
}


void Carrinho::registrar(const std::string& texto) const {
    Util::adicionarRegistro(historico, texto);
    if (historicoGeral)
        Util::adicionarRegistro(*historicoGeral, "[" + codigo + "] " + texto);
    if (!ultimaMensagem.empty())
        ultimaMensagem += "\n";
    ultimaMensagem += texto;
}

void Carrinho::registrarCancelamento(const std::string& operacao) const {
    iniciarOperacao();
    registrar(operacao + " cancelada pelo usuario");
}

void Carrinho::registrarRecusa(const std::string& assunto,
                               const std::string& motivo) const {
    iniciarOperacao();
    registrar(assunto + " recusada: " + motivo);
}


int Carrinho::buscarItem(const std::string& nome) const {
    for (std::size_t i = 0; i < itens.size(); ++i)
        if (Util::mesmoTexto(itens[i], nome))
            return static_cast<int>(i);
    return -1;
}

bool Carrinho::buscarPreco(const std::string& nome, double& preco) const {
    int posicao = buscarItem(nome);
    if (posicao < 0)
        return false;
    preco = dados[posicao].preco;
    return true;
}


double Carrinho::calcularSubtotal() const {
    double subtotal = 0.0;
    for (std::size_t i = 0; i < dados.size(); ++i)
        subtotal += dados[i].preco * dados[i].quantidade;
    return Util::arredondar(subtotal);
}

bool Carrinho::estaVazio() const {
    return itens.empty();
}


int Carrinho::contarUnidades() const {
    int unidades = 0;
    for (std::size_t i = 0; i < dados.size(); ++i)
        unidades += dados[i].quantidade;
    return unidades;
}


bool Carrinho::aceitaQuantidade(const std::string&, int) const {
    return true;
}

double Carrinho::calcularDesconto(double) const {
    return 0.0;
}

bool Carrinho::podeAdicionar() const {
    return true;
}


bool Carrinho::podeRemover() const {
    if (!estaVazio())
        return true;
    iniciarOperacao();
    registrar("Remocao recusada (carrinho vazio)");
    return false;
}

void Carrinho::atualizarTotal() {
    double subtotal = calcularSubtotal();
    total = Util::arredondar(subtotal - calcularDesconto(subtotal));
}


bool Carrinho::validarItem(const std::string& nome, double preco, int qtd) const {
    if (!Util::temLetra(nome) || !std::isfinite(preco) || preco > PRECO_MAXIMO ||
        Util::centavos(preco) <= 0 || qtd <= 0 || qtd > QTD_MAXIMA) {
        registrar("Adicao recusada (dados invalidos)");
        return false;
    }

    int posicao = buscarItem(nome);
    if (posicao < 0 && itens.size() >= static_cast<std::size_t>(MAX_PRODUTOS)) {
        registrar("Adicao recusada (maximo de produtos diferentes)");
        return false;
    }
    if (posicao >= 0) {
        
        if (Util::centavos(dados[posicao].preco) != Util::centavos(preco)) {
            registrar("Adicao de " + itens[posicao] +
                      " recusada: ja esta no carrinho a " +
                      Util::moeda(dados[posicao].preco));
            return false;
        }
        if (qtd > QTD_MAXIMA - dados[posicao].quantidade) {
            registrar("Adicao de " + itens[posicao] +
                      " recusada (quantidade maxima)");
            return false;
        }
    }
    return true;
}


void Carrinho::inserirItem(const std::string& nome, double preco, int qtd) {
    int posicao = buscarItem(nome);

    if (posicao >= 0) {
       
        dados[posicao].quantidade += qtd;
    } else {
        DadosItem novo = {Util::arredondar(preco), qtd};
        
        dados.reserve(dados.size() + 1);
        itens.push_back(nome);
        dados.push_back(novo); // Já há espaço: não falha.
        posicao = static_cast<int>(itens.size()) - 1;
    }

    atualizarTotal();
   
    registrar("Adicionado: " + std::to_string(qtd) + "x " + itens[posicao] +
              " a " + Util::moeda(dados[posicao].preco) +
              " (total: " + Util::moeda(total) + ")");
}


bool Carrinho::adicionarItem(const std::string& nome, double preco, int qtd) {
    iniciarOperacao();

    if (!validarItem(nome, preco, qtd) || !aceitaQuantidade(nome, qtd))
        return false;

    inserirItem(nome, preco, qtd);
    return true;
}


bool Carrinho::removerItem(const std::string& nome) {
    if (!podeRemover())
        return false;
    iniciarOperacao();

    int posicao = buscarItem(nome);
    if (posicao < 0) {
        registrar("Remocao de " + nome + " recusada (produto nao encontrado)");
        return false;
    }

    std::string removido = itens[posicao];
    itens.erase(itens.begin() + posicao);
    dados.erase(dados.begin() + posicao);

    atualizarTotal();
    registrar("Removido: " + removido + " (total: " + Util::moeda(total) + ")");
    aposRemover(); 
    return true;
}


double Carrinho::consultarTotal() const {
    iniciarOperacao();
    registrar("Consulta do total: " + Util::moeda(total));
    return total;
}

void Carrinho::exibirCarrinho() const {
    std::cout << "Tipo    : " << getTipo() << "\n"
              << "Codigo  : " << codigo << "\n"
              << "Cliente : " << cliente << "\n";

    if (estaVazio())
        std::cout << "Carrinho vazio.\n";

    for (std::size_t i = 0; i < itens.size(); ++i)
        std::cout << i + 1 << ". " << itens[i] << " - " << dados[i].quantidade
                  << "x " << Util::moeda(dados[i].preco) << " = "
                  << Util::moeda(dados[i].preco * dados[i].quantidade) << "\n";

   
    double subtotal = calcularSubtotal();
    std::cout << "Subtotal: " << Util::moeda(subtotal) << "\n"
              << "Desconto: " << Util::moeda(subtotal - total) << "\n"
              << "Total   : " << Util::moeda(total) << "\n";

    iniciarOperacao();
    registrar("Carrinho exibido");
}

void Carrinho::exibirHistorico() const {
    iniciarOperacao();
    registrar("Historico consultado");

    std::cout << "--- Historico do carrinho " << codigo << " ---\n";
    for (std::size_t i = 0; i < historico.size(); ++i)
        std::cout << i + 1 << ". " << historico[i] << "\n";
}

std::size_t Carrinho::quantidadeDeProdutos() const {
    return itens.size();
}

const std::string& Carrinho::nomeProduto(std::size_t i) const {
    return itens[i];
}

double Carrinho::precoProduto(std::size_t i) const {
    return dados[i].preco;
}

int Carrinho::quantidadeDoProduto(std::size_t i) const {
    return dados[i].quantidade;
}

const std::vector<std::string>& Carrinho::getHistorico() const {
    return historico;
}

bool Carrinho::getDescontoAplicado() const {
    return false; 
}


bool Carrinho::restaurarItem(const std::string& nome, double preco, int qtd) {
    if (!validarItem(nome, preco, qtd) || !aceitaQuantidade(nome, qtd))
        return false;
    inserirItem(nome, preco, qtd);
    return true;
}

void Carrinho::restaurarDesconto() {
    
}

void Carrinho::restaurarHistorico(const std::vector<std::string>& registros) {
    historico.clear();
    for (std::size_t i = 0; i < registros.size(); ++i)
        Util::adicionarRegistro(historico, registros[i]);
}
