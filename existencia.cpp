#include "existencia.h"
#include "produto.h"

#include <climits>

Existencia::Existencia(const Produto& produto, int quantidade)
    : produto(&produto), quantidade(quantidade > 0 ? quantidade : 0) {
}

const Produto& Existencia::get_prod() const {
    return *produto;
}

int Existencia::get_qtde() const {
    return quantidade;
}

bool Existencia::aumenta_qtde(int unidades) {
    if (unidades <= 0 || unidades > INT_MAX - quantidade) {
        return false;
    }

    quantidade += unidades;
    return true;
}

bool Existencia::diminui_qtde(int unidades) {
    if (unidades <= 0 || unidades > quantidade) {
        return false;
    }

    quantidade -= unidades;
    return true;
}

bool Existencia::operator<(const Existencia& outra) const {
    return *produto < *outra.produto;
}
