#include "Util.h"

#include <cctype>  // tolower() e isalpha().
#include <cmath>   // floor().
#include <cstdio>  // snprintf().

namespace {

// Deixa o texto em minúsculas e sem acentos (entrada em UTF-8).
std::string normalizar(const std::string& texto) {
    std::string saida;
    for (std::size_t i = 0; i < texto.size(); ++i) {
        unsigned char c = static_cast<unsigned char>(texto[i]);

        // Letras acentuadas do português começam com o byte 0xC3.
        if (c == 0xC3 && i + 1 < texto.size()) {
            unsigned char d = static_cast<unsigned char>(texto[++i]);
            if (d >= 0xA0)
                d -= 0x20; // Trata minúsculas como maiúsculas.

            if (d >= 0x80 && d <= 0x84)      saida += 'a';
            else if (d == 0x87)              saida += 'c';
            else if (d >= 0x88 && d <= 0x8B) saida += 'e';
            else if (d >= 0x8C && d <= 0x8F) saida += 'i';
            else if (d >= 0x92 && d <= 0x96) saida += 'o';
            else if (d >= 0x99 && d <= 0x9C) saida += 'u';
            else {
                saida += static_cast<char>(c);
                saida += static_cast<char>(d);
            }
        } else {
            saida += static_cast<char>(std::tolower(c));
        }
    }
    return saida;
}

}

namespace Util {

// %.2f determina que o número terá duas casas decimais.
std::string moeda(double valor) {
    char buf[64];
    std::snprintf(buf, sizeof(buf), "R$ %.2f", valor);
    return std::string(buf);
}

// Somar 0.5 antes do floor() arredonda para o mais próximo.
long long centavos(double valor) {
    return static_cast<long long>(std::floor(valor * 100.0 + 0.5));
}

double arredondar(double valor) {
    return centavos(valor) / 100.0;
}

bool mesmoTexto(const std::string& a, const std::string& b) {
    return normalizar(a) == normalizar(b);
}

bool temLetra(const std::string& texto) {
    std::string limpo = normalizar(texto);
    for (std::size_t i = 0; i < limpo.size(); ++i)
        if (std::isalpha(static_cast<unsigned char>(limpo[i])))
            return true;
    return false;
}

}
