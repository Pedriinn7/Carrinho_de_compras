#ifndef SISTEMA_H
#define SISTEMA_H

#include <memory>  // unique_ptr (ponteiro inteligente).
#include <string>
#include <vector>

#include "Carrinho.h"
#include "Entrada.h"

// ============================================================
// CLASSE SISTEMA: menu e uma função para cada operação
// ============================================================
class Sistema {
private:
    // Opções do menu, com nomes no lugar de números soltos.
    enum Opcao {
        SAIR = 0, CADASTRAR, ADICIONAR, REMOVER, CONSULTAR, DESCONTO,
        EXIBIR, HISTORICO, LISTAR, HISTORICO_GERAL
    };

    // Histórico geral e coleção polimórfica de carrinhos.
    std::vector<std::string> historicoGeral; // Declarado antes dos carrinhos.
    std::vector<std::unique_ptr<Carrinho> > carrinhos;
    Entrada entrada;

    Carrinho* buscarCarrinho(const std::string& codigo);
    Carrinho* pedirCarrinho();
    void listarCodigos() const;

    void informar(const std::string& mensagem);
    void informarCarrinho(const Carrinho& carrinho);
    void cancelar(const std::string& operacao);
    void cancelar(const std::string& operacao, const Carrinho& carrinho);

    void exibirMenu() const;
    void cadastrarCarrinho();
    void adicionarProduto(Carrinho& carrinho);
    void removerProduto(Carrinho& carrinho);
    void consultarTotal(const Carrinho& carrinho);
    void aplicarDesconto(Carrinho& carrinho);
    void exibirCarrinho(const Carrinho& carrinho);
    void exibirHistorico(const Carrinho& carrinho);
    void listarCarrinhos();
    void exibirHistoricoGeral();
    void executarOpcao(Opcao opcao);
    void executarNoCarrinho(Opcao opcao, Carrinho& carrinho);

    // Persistência em arquivo: carrega ao iniciar e salva ao sair.
    void carregarDados();
    void salvarDados() const;

public:
    Sistema();

    // Entrada guarda referência ao histórico, e os carrinhos guardam ponteiro para ele:
    // uma cópia deixaria os dois apontando para o histórico do objeto original.
    Sistema(const Sistema&) = delete;
    Sistema& operator=(const Sistema&) = delete;

    // Laço principal do menu.
    void executar();
};

#endif
