#include "CarrinhoPremium.h"

#include <cmath>      // isfinite().
#include <iomanip>    // setprecision().
#include <iostream>
#include <sstream>
#include <stdexcept>

#include "Util.h"

const int CarrinhoPremium::TAXA_MAXIMA;

CarrinhoPremium::CarrinhoPremium(const std::string& codigo, const std::string& cliente,
        double taxa, std::vector<std::string>* historicoGeral)
    : Carrinho(codigo, cliente, historicoGeral), taxaDesconto(taxa), descontoAplicado(false) {
    if (!std::isfinite(taxa) || taxa < 0.01 || taxa > TAXA_MAXIMA)
        throw std::invalid_argument("Taxa de desconto invalida");
    registrarCriacao();
}

std::string CarrinhoPremium::getTipo() const {
    return "Carrinho Premium";
}

// Usado pela persistência: a taxa, com duas casas (ex.: "10.00").
std::string CarrinhoPremium::getParametro() const {
    std::ostringstream texto;
    texto << std::fixed << std::setprecision(2) << taxaDesconto;
    return texto.str();
}

bool CarrinhoPremium::getDescontoAplicado() const {
    return descontoAplicado;
}

// Usado pela carga: marca o desconto e recalcula o total com os itens já carregados.
void CarrinhoPremium::restaurarDesconto() {
    descontoAplicado = true;
    atualizarTotal();
}

// O Premium não possui o limite de itens do carrinho comum.
bool CarrinhoPremium::adicionarItem(const std::string& nome, double preco, int qtd) {
    return Carrinho::adicionarItem(nome, preco, qtd);
}

// Depois de aplicado, o desconto vale também para itens novos.
double CarrinhoPremium::calcularDesconto(double subtotal) const {
    if (!descontoAplicado)
        return 0.0;
    return Util::arredondar(subtotal * taxaDesconto / 100.0);
}

// Carrinho esvaziado perde o desconto.
void CarrinhoPremium::aposRemover() {
    if (estaVazio() && descontoAplicado) {
        descontoAplicado = false;
        registrar("Desconto cancelado (carrinho vazio)");
    }
}

void CarrinhoPremium::aplicarDesconto() {
    iniciarOperacao();

    if (estaVazio()) {
        registrar("Desconto recusado (carrinho vazio)");
        return;
    }
    if (descontoAplicado) {
        registrar("Desconto recusado (ja aplicado)");
        return;
    }

    double antes = getTotal();
    descontoAplicado = true;
    atualizarTotal();

    // Desconto que arredonda para zero não tem efeito.
    if (Util::centavos(antes) == Util::centavos(getTotal())) {
        descontoAplicado = false;
        registrar("Desconto recusado (valor menor que R$ 0.01)");
        return;
    }

    registrar("Desconto aplicado: -" + Util::moeda(antes - getTotal()) +
              " (total: " + Util::moeda(getTotal()) + ")");
}

void CarrinhoPremium::exibirCarrinho() const {
    Carrinho::exibirCarrinho();
    std::cout << "Taxa    : " << taxaDesconto << "% ("
              << (descontoAplicado ? "aplicada" : "nao aplicada") << ")\n";
}
