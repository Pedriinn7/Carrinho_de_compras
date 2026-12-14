#ifndef ENTRADA_H
#define ENTRADA_H

#include <string>
#include <vector>

#include "Carrinho.h"

// ============================================================
// CLASSE DE LEITURA E VALIDAÇÃO
// ============================================================
// Os métodos de leitura retornam false quando o usuário cancela
// (Enter vazio) ou quando a entrada termina.
class Entrada {
private:
    std::vector<std::string>& historicoGeral;
    const Carrinho* carrinhoAtual; // Carrinho da operação em andamento.
    bool fim;                      // Não há mais o que ler.

    void recusar(const std::string& motivo);

public:
    explicit Entrada(std::vector<std::string>& historicoGeral);

    bool encerrada() const;

    // Informa em qual carrinho anotar as entradas recusadas.
    void acompanhar(const Carrinho* carrinho);

    bool lerTexto(const std::string& mensagem, std::string& valor);
    bool lerNome(const std::string& mensagem, std::string& valor);
    bool lerDecimal(const std::string& mensagem, double maximo, double& valor);
    bool lerInteiro(const std::string& mensagem, int minimo, int maximo, int& valor);
};

#endif
