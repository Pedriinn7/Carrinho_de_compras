#ifndef UTIL_H
#define UTIL_H

#include <cstddef>
#include <string>
#include <vector>



namespace Util {


const std::size_t MAX_REGISTROS = 1000;


template <typename T>
void adicionarRegistro(std::vector<T>& historico, const T& registro) {
    if (historico.size() >= MAX_REGISTROS)
        historico.erase(historico.begin());
    historico.push_back(registro);
}


std::string moeda(double valor);


long long centavos(double valor);


double arredondar(double valor);


bool mesmoTexto(const std::string& a, const std::string& b);


bool temLetra(const std::string& texto);

}

#endif
