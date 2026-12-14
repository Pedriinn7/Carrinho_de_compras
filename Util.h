#ifndef UTIL_H
#define UTIL_H

#include <cstddef>
#include <string>
#include <vector>

// ============================================================
// FUNÇÕES UTILITÁRIAS (não pertencem a nenhum carrinho)
// ============================================================
namespace Util {

// Máximo de registros em cada histórico. Os mais antigos saem primeiro.
const std::size_t MAX_REGISTROS = 1000;

// Acrescenta um registro; se o histórico estiver cheio, descarta o mais antigo.
template <typename T>
void adicionarRegistro(std::vector<T>& historico, const T& registro) {
    if (historico.size() >= MAX_REGISTROS)
        historico.erase(historico.begin());
    historico.push_back(registro);
}

// Formata um valor. Exemplo: 150.5 vira "R$ 150.50".
std::string moeda(double valor);

// Converte reais em centavos inteiros, para comparar sem erro.
long long centavos(double valor);

// Arredonda para duas casas decimais.
double arredondar(double valor);

// Compara ignorando maiúsculas e acentos: "FEIJÃO" == "feijao".
bool mesmoTexto(const std::string& a, const std::string& b);

// Verdadeiro se houver ao menos uma letra (recusa "!!!" e "123").
bool temLetra(const std::string& texto);

}

#endif
