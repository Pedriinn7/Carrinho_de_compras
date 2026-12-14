#ifndef IOPERACOESCARRINHO_H
#define IOPERACOESCARRINHO_H

#include <string> // Biblioteca para trabalhar com textos (string).

// ============================================================
// INTERFACE: OPERAÇÕES DO CARRINHO
// ============================================================
// Em C++, uma interface é representada por uma classe que possui
// apenas métodos virtuais puros (= 0).
//
// Ela define O QUE um carrinho deve fazer, mas não diz COMO.
class IOperacoesCarrinho {
public:
    // Destrutor virtual: permite destruir corretamente objetos
    // derivados através de ponteiros da interface.
    virtual ~IOperacoesCarrinho() {}

    // Adiciona um produto. Retorna true se adicionou.
    virtual bool adicionarItem(const std::string& nome, double preco, int qtd) = 0;

    // Remove um produto pelo nome. Retorna true se removeu.
    virtual bool removerItem(const std::string& nome) = 0;

    // Retorna o total atual. const: não altera os valores do carrinho.
    virtual double consultarTotal() const = 0;

    // Exibe os dados e os itens do carrinho.
    virtual void exibirCarrinho() const = 0;
};

#endif
