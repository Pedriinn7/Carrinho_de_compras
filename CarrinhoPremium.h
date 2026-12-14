#ifndef CARRINHOPREMIUM_H
#define CARRINHOPREMIUM_H

#include <string>

#include "Carrinho.h"
#include "IDesconto.h"

// ============================================================
// CLASSE CARRINHO PREMIUM
// ============================================================
// HERANÇA MÚLTIPLA: Carrinho (comportamentos comuns) e
// IDesconto (capacidade de aplicar desconto).
class CarrinhoPremium : public Carrinho, public IDesconto {
private:
    double taxaDesconto;    // Em percentual: 10 representa 10%.
    bool descontoAplicado;  // Impede o desconto de acumular.

protected:
    double calcularDesconto(double subtotal) const override;
    void aposRemover() override;

public:
    static const int TAXA_MAXIMA = 50; // Maior desconto aceito (%).

    // Lança std::invalid_argument se a taxa for inválida.
    CarrinhoPremium(const std::string& codigo, const std::string& cliente, double taxa,
                    std::vector<std::string>* historicoGeral);

    std::string getTipo() const override;
    std::string getParametro() const override;
    bool getDescontoAplicado() const override;
    void restaurarDesconto() override;
    bool adicionarItem(const std::string& nome, double preco, int qtd) override;
    void aplicarDesconto() override;
    void exibirCarrinho() const override;
};

#endif
