#include "CarrinhoComum.h"

#include <iostream>
#include <stdexcept>

// Primeiro inicializa a parte herdada, depois o limite.
CarrinhoComum::CarrinhoComum(const std::string& codigo, const std::string& cliente,
        int limite, std::vector<std::string>* historicoGeral)
    : Carrinho(codigo, cliente, historicoGeral), limiteItens(limite) {
    if (limite <= 0 || limite > QTD_MAXIMA)
        throw std::invalid_argument("Limite de itens invalido");
    registrarCriacao();
}

std::string CarrinhoComum::getTipo() const {
    return "Carrinho Comum";
}

// Usado pela persistência: o limite de itens.
std::string CarrinhoComum::getParametro() const {
    return std::to_string(limiteItens);
}

// Quantas unidades ainda cabem.
int CarrinhoComum::espacoDisponivel() const {
    return limiteItens - contarUnidades();
}

// Recusa antes mesmo de pedir os dados do produto.
bool CarrinhoComum::podeAdicionar() const {
    if (espacoDisponivel() > 0)
        return true;
    iniciarOperacao();
    registrar("Adicao negada: limite de " + std::to_string(limiteItens) +
              " itens atingido");
    return false;
}

// A nova quantidade precisa caber no espaço que resta.
bool CarrinhoComum::aceitaQuantidade(const std::string& nome, int qtd) const {
    if (qtd <= espacoDisponivel())
        return true;
    registrar("Adicao de " + nome + " negada: limite de " +
              std::to_string(limiteItens) + " itens, restam " +
              std::to_string(espacoDisponivel()));
    return false;
}

// Reaproveita a parte comum; a regra do limite vem acima.
bool CarrinhoComum::adicionarItem(const std::string& nome, double preco, int qtd) {
    return Carrinho::adicionarItem(nome, preco, qtd);
}

void CarrinhoComum::exibirCarrinho() const {
    Carrinho::exibirCarrinho(); // Reaproveita o método da classe-pai.
    std::cout << "Itens   : " << contarUnidades() << " de " << limiteItens
              << " (disponivel: " << espacoDisponivel() << ")\n";
}
