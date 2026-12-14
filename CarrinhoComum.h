#ifndef CARRINHOCOMUM_H
#define CARRINHOCOMUM_H

#include <string>

#include "Carrinho.h"


class CarrinhoComum : public Carrinho {
private:
    int limiteItens;

    int espacoDisponivel() const;

protected:
    bool aceitaQuantidade(const std::string& nome, int qtd) const override;

public:
   
    CarrinhoComum(const std::string& codigo, const std::string& cliente, int limite,
                    std::vector<std::string>* historicoGeral);

    std::string getTipo() const override;
    std::string getParametro() const override;
    bool podeAdicionar() const override;
    bool adicionarItem(const std::string& nome, double preco, int qtd) override;
    void exibirCarrinho() const override;
};

#endif
