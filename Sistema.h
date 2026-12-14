#ifndef SISTEMA_H
#define SISTEMA_H

#include <memory>
#include <string>
#include <vector>

#include "Carrinho.h"
#include "Entrada.h"


class Sistema {
private:
  
    enum Opcao {
        SAIR = 0, CADASTRAR, ADICIONAR, REMOVER, CONSULTAR, DESCONTO,
        EXIBIR, HISTORICO, LISTAR, HISTORICO_GERAL
    };

  
    std::vector<std::string> historicoGeral; 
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

   
    void carregarDados();
    void salvarDados() const;

public:
    Sistema();

    Sistema(const Sistema&) = delete;
    Sistema& operator=(const Sistema&) = delete;


    void executar();
};

#endif
