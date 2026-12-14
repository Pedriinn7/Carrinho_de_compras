#ifndef CARRINHOCOMUM_H
#define CARRINHOCOMUM_H

#include <string>

#include "Carrinho.h"

// ============================================================
// CLASSE CARRINHO COMUM
// ============================================================
// Herda de Carrinho e respeita um limite de itens (unidades).
class CarrinhoComum : public Carrinho {
private:
    int limiteItens; // Máximo de unidades no carrinho.

    int espacoDisponivel() const;

protected:
    bool aceitaQuantidade(const std::string& nome, int qtd) const override;

public:
    // Lança std::invalid_argument se o limite for inválido.
    CarrinhoComum(const std::string& codigo, const std::string& cliente, int limite,
                    std::vector<std::string>* historicoGeral);

    std::string getTipo() const override;
    std::string getParametro() const override;
    bool podeAdicionar() const override;
    bool adicionarItem(const std::string& nome, double preco, int qtd) override;
    void exibirCarrinho() const override;
};

#endif
