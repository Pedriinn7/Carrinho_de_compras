#ifndef IDESCONTO_H
#define IDESCONTO_H

// ============================================================
// INTERFACE: DESCONTO
// ============================================================
// Representa a capacidade de receber desconto.
// Nem todo carrinho precisa implementar essa funcionalidade.
class IDesconto {
public:
    // Destrutor virtual da interface.
    virtual ~IDesconto() {}

    // Método virtual puro que deverá ser implementado
    // pelas classes que oferecem desconto.
    virtual void aplicarDesconto() = 0;
};

#endif
