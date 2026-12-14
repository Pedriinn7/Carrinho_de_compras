#ifndef CARRINHO_H
#define CARRINHO_H

#include <string>  // Biblioteca para trabalhar com textos (string).
#include <vector>  // Biblioteca para trabalhar com vetores dinâmicos.

#include "IOperacoesCarrinho.h"

// ============================================================
// CLASSE ABSTRATA CARRINHO
// ============================================================
// Realiza a interface IOperacoesCarrinho. É abstrata porque
// adicionarItem() é virtual puro. Todos os atributos são private.
class Carrinho : public IOperacoesCarrinho {
private:
    // Preço unitário e quantidade de um produto.
    struct DadosItem {
        double preco;
        int quantidade;
    };

    std::string codigo;              // Identificador do carrinho.
    std::string cliente;             // Nome do cliente.
    double total;                    // Total já com desconto.
    std::vector<std::string> itens;  // Nome dos produtos (conforme o UML).
    std::vector<DadosItem> dados;    // dados[i] se refere a itens[i].

    // mutable: consultas (métodos const) também são registradas.
    mutable std::vector<std::string> historico;
    mutable std::string ultimaMensagem;

    std::vector<std::string>* historicoGeral;    // Pode ser nullptr.

    int buscarItem(const std::string& nome) const;
    double calcularSubtotal() const;
    bool validarItem(const std::string& nome, double preco, int qtd) const;
    void inserirItem(const std::string& nome, double preco, int qtd);

protected:
    void iniciarOperacao() const;                  // Limpa a mensagem.
    void registrar(const std::string& texto) const; // Grava no histórico.
    void registrarCriacao() const;                 // Fim do construtor.
    void atualizarTotal();                         // Subtotal - desconto.
    bool estaVazio() const;
    int contarUnidades() const;

    // Regra própria de cada carrinho para aceitar uma quantidade.
    virtual bool aceitaQuantidade(const std::string& nome, int qtd) const;

    // Desconto sobre o subtotal. Sem desconto, retorna zero.
    virtual double calcularDesconto(double subtotal) const;

    // Ajustes da subclasse depois de uma remoção.
    virtual void aposRemover() {}

public:
    // Limites que impedem estouro no cálculo dos valores.
    static const int QTD_MAXIMA = 10000;    // Por produto.
    static const int MAX_PRODUTOS = 1000;   // Produtos diferentes.
    static const double PRECO_MAXIMO;       // Por unidade.

    // Lança std::invalid_argument se os dados forem inválidos.
    Carrinho(const std::string& codigo, const std::string& cliente,
             std::vector<std::string>* historicoGeral);
    virtual ~Carrinho() {}

    // Impede cópias: dois carrinhos não podem ter o mesmo código.
    Carrinho(const Carrinho&) = delete;
    Carrinho& operator=(const Carrinho&) = delete;

    // Getters (não registram nada no histórico).
    const std::string& getCodigo() const;
    const std::string& getCliente() const;
    const std::string& getUltimaMensagem() const;
    double getTotal() const;
    bool buscarPreco(const std::string& nome, double& preco) const;
    virtual std::string getTipo() const = 0;

    // Dados para salvar e restaurar o carrinho (usados pela persistência).
    std::size_t quantidadeDeProdutos() const;
    const std::string& nomeProduto(std::size_t i) const;
    double precoProduto(std::size_t i) const;
    int quantidadeDoProduto(std::size_t i) const;
    const std::vector<std::string>& getHistorico() const;
    virtual std::string getParametro() const = 0; // Limite (comum) ou taxa (premium).
    virtual bool getDescontoAplicado() const;

    // Usados só na carga de dados: repõem o estado sem registrar nada novo.
    // O histórico registrado durante a carga é substituído depois.
    bool restaurarItem(const std::string& nome, double preco, int qtd);
    virtual void restaurarDesconto();
    void restaurarHistorico(const std::vector<std::string>& registros);

    // Verificam, antes de pedir dados, se a operação é possível.
    virtual bool podeAdicionar() const;
    bool podeRemover() const;

    // Eventos que só o menu conhece, com texto padronizado.
    void registrarCancelamento(const std::string& operacao) const;
    void registrarRecusa(const std::string& assunto,
                         const std::string& motivo) const;

    // Tem corpo (parte comum), mas cada subclasse é obrigada
    // a sobrescrever.
    bool adicionarItem(const std::string& nome, double preco, int qtd) override = 0;

    bool removerItem(const std::string& nome) override;
    double consultarTotal() const override;
    void exibirCarrinho() const override;
    void exibirHistorico() const;
};

#endif
