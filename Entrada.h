#ifndef ENTRADA_H
#define ENTRADA_H

#include <string>
#include <vector>

#include "Carrinho.h"


class Entrada {
private:
    std::vector<std::string>& historicoGeral;
    const Carrinho* carrinhoAtual; 
    bool fim;                    

    void recusar(const std::string& motivo);

public:
    explicit Entrada(std::vector<std::string>& historicoGeral);

    bool encerrada() const;

    
    void acompanhar(const Carrinho* carrinho);

    bool lerTexto(const std::string& mensagem, std::string& valor);
    bool lerNome(const std::string& mensagem, std::string& valor);
    bool lerDecimal(const std::string& mensagem, double maximo, double& valor);
    bool lerInteiro(const std::string& mensagem, int minimo, int maximo, int& valor);
};

#endif
