#ifndef CARRINHO_H
#define CARRINHO_H

#include <string>  
#include <vector>  

#include "IOperacoesCarrinho.h"


class Carrinho : public IOperacoesCarrinho {
private:
   
    struct DadosItem {
        double preco;
        int quantidade;
    };

    std::string codigo;             
    std::string cliente;            
    double total;                  
    std::vector<std::string> itens;  
    std::vector<DadosItem> dados;   

    
    mutable std::vector<std::string> historico;
    mutable std::string ultimaMensagem;

    std::vector<std::string>* historicoGeral;    

    int buscarItem(const std::string& nome) const;
    double calcularSubtotal() const;
    bool validarItem(const std::string& nome, double preco, int qtd) const;
    void inserirItem(const std::string& nome, double preco, int qtd);

protected:
    void iniciarOperacao() const;                  
    void registrar(const std::string& texto) const; 
    void registrarCriacao() const;               
    void atualizarTotal();                       
    bool estaVazio() const;
    int contarUnidades() const;

    
    virtual bool aceitaQuantidade(const std::string& nome, int qtd) const;

    
    virtual double calcularDesconto(double subtotal) const;

 
    virtual void aposRemover() {}

public:
  
    static const int QTD_MAXIMA = 10000;   
    static const int MAX_PRODUTOS = 1000;  
    static const double PRECO_MAXIMO;       

   
    Carrinho(const std::string& codigo, const std::string& cliente,
             std::vector<std::string>* historicoGeral);
    virtual ~Carrinho() {}

   
    Carrinho(const Carrinho&) = delete;
    Carrinho& operator=(const Carrinho&) = delete;

    
    const std::string& getCodigo() const;
    const std::string& getCliente() const;
    const std::string& getUltimaMensagem() const;
    double getTotal() const;
    bool buscarPreco(const std::string& nome, double& preco) const;
    virtual std::string getTipo() const = 0;

  
    std::size_t quantidadeDeProdutos() const;
    const std::string& nomeProduto(std::size_t i) const;
    double precoProduto(std::size_t i) const;
    int quantidadeDoProduto(std::size_t i) const;
    const std::vector<std::string>& getHistorico() const;
    virtual std::string getParametro() const = 0; // Limite (comum) ou taxa (premium).
    virtual bool getDescontoAplicado() const;

    
    bool restaurarItem(const std::string& nome, double preco, int qtd);
    virtual void restaurarDesconto();
    void restaurarHistorico(const std::vector<std::string>& registros);

   
    virtual bool podeAdicionar() const;
    bool podeRemover() const;

  
    void registrarCancelamento(const std::string& operacao) const;
    void registrarRecusa(const std::string& assunto,
                         const std::string& motivo) const;

  
    bool adicionarItem(const std::string& nome, double preco, int qtd) override = 0;

    bool removerItem(const std::string& nome) override;
    double consultarTotal() const override;
    void exibirCarrinho() const override;
    void exibirHistorico() const;
};

#endif
