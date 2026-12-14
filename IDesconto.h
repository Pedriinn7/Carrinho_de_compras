#ifndef IDESCONTO_H
#define IDESCONTO_H


class IDesconto {
public:

    virtual ~IDesconto() {}

    virtual void aplicarDesconto() = 0;
};

#endif
