#include "Entrada.h"

#include <cctype>    // isdigit().
#include <iostream>
#include <sstream>   // Conversão de texto em número.

#include "Util.h"

namespace {

// Aceita somente dígitos, com até 2 casas após , ou .
// Assim "1.000" é recusado em vez de virar 1.
bool formatoValido(const std::string& texto) {
    std::size_t i = 0;
    while (i < texto.size() && std::isdigit(static_cast<unsigned char>(texto[i])))
        ++i;
    if (i == 0)
        return false;
    if (i == texto.size())
        return true;
    if (texto[i] != ',' && texto[i] != '.')
        return false;

    std::size_t casas = 0;
    for (++i; i < texto.size(); ++i, ++casas)
        if (!std::isdigit(static_cast<unsigned char>(texto[i])))
            return false;
    return casas == 1 || casas == 2;
}

}

Entrada::Entrada(std::vector<std::string>& historicoGeral)
    : historicoGeral(historicoGeral), carrinhoAtual(nullptr), fim(false) {}

// Informa ao menu se ainda é possível ler.
bool Entrada::encerrada() const {
    return fim;
}

void Entrada::acompanhar(const Carrinho* carrinho) {
    carrinhoAtual = carrinho;
}

// Mostra o motivo e registra no histórico geral e no do carrinho.
void Entrada::recusar(const std::string& motivo) {
    std::cout << motivo << "\n";

    // Com carrinho escolhido, ele registra nos dois históricos.
    if (carrinhoAtual)
        carrinhoAtual->registrarRecusa("Entrada", motivo);
    else
        Util::adicionarRegistro(historicoGeral, "Entrada recusada: " + motivo);
}

// getline() lê a linha inteira, inclusive os espaços.
bool Entrada::lerTexto(const std::string& mensagem, std::string& valor) {
    std::cout << mensagem;

    std::string linha;
    if (!std::getline(std::cin, linha)) {
        fim = true;
        return false;
    }

    // Junta as palavras com um único espaço entre elas.
    std::istringstream palavras(linha);
    std::string palavra;
    valor.clear();
    while (palavras >> palavra)
        valor += (valor.empty() ? "" : " ") + palavra;

    return !valor.empty();
}

// Nome de cliente ou produto precisa ter pelo menos uma letra.
bool Entrada::lerNome(const std::string& mensagem, std::string& valor) {
    while (lerTexto(mensagem, valor)) {
        if (Util::temLetra(valor))
            return true;
        recusar("O nome precisa ter pelo menos uma letra.");
    }
    return false;
}

// Número de 0,01 até o máximo informado.
bool Entrada::lerDecimal(const std::string& mensagem, double maximo, double& valor) {
    std::string texto;
    while (lerTexto(mensagem, texto)) {
        if (formatoValido(texto)) {
            std::size_t virgula = texto.find(',');
            if (virgula != std::string::npos)
                texto[virgula] = '.';

            std::istringstream conversor(texto);
            double lido = 0.0;
            if (conversor >> lido && lido >= 0.01 && lido <= maximo) {
                valor = lido;
                return true;
            }
        }

        std::ostringstream motivo;
        motivo.precision(12);
        motivo << "Valor invalido. Use de 0,01 a " << maximo
               << ", sem separador de milhar e com ate 2 casas.";
        recusar(motivo.str());
    }
    return false;
}

// Número inteiro entre minimo e maximo.
bool Entrada::lerInteiro(const std::string& mensagem, int minimo, int maximo,
                         int& valor) {
    std::string texto;
    while (lerTexto(mensagem, texto)) {
        // "sobra" detecta entradas como 3abc ou 2.5.
        std::istringstream conversor(texto);
        int lido = 0;
        char sobra = '\0';

        if (conversor >> lido && !(conversor >> sobra) &&
            lido >= minimo && lido <= maximo) {
            valor = lido;
            return true;
        }

        std::ostringstream motivo;
        motivo << "Digite um numero inteiro de " << minimo << " a " << maximo << ".";
        recusar(motivo.str());
    }
    return false;
}
