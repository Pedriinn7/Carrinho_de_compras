#include "Entrada.h"

#include <cctype>    
#include <iostream>
#include <sstream>   

#include "Util.h"

namespace {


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


bool Entrada::encerrada() const {
    return fim;
}

void Entrada::acompanhar(const Carrinho* carrinho) {
    carrinhoAtual = carrinho;
}


void Entrada::recusar(const std::string& motivo) {
    std::cout << motivo << "\n";

   
    if (carrinhoAtual)
        carrinhoAtual->registrarRecusa("Entrada", motivo);
    else
        Util::adicionarRegistro(historicoGeral, "Entrada recusada: " + motivo);
}


bool Entrada::lerTexto(const std::string& mensagem, std::string& valor) {
    std::cout << mensagem;

    std::string linha;
    if (!std::getline(std::cin, linha)) {
        fim = true;
        return false;
    }

    
    std::istringstream palavras(linha);
    std::string palavra;
    valor.clear();
    while (palavras >> palavra)
        valor += (valor.empty() ? "" : " ") + palavra;

    return !valor.empty();
}


bool Entrada::lerNome(const std::string& mensagem, std::string& valor) {
    while (lerTexto(mensagem, valor)) {
        if (Util::temLetra(valor))
            return true;
        recusar("O nome precisa ter pelo menos uma letra.");
    }
    return false;
}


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


bool Entrada::lerInteiro(const std::string& mensagem, int minimo, int maximo,
                         int& valor) {
    std::string texto;
    while (lerTexto(mensagem, texto)) {
       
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
