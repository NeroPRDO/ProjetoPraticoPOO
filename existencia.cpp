#include "existencia.h"
#include "produto.h"

using namespace std;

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
    const int limite_stock = 2147483647;
    if (unidades <= 0 || unidades > limite_stock - quantidade) {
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

void Existencia::mostra(ostream& saida) const {
    const Produto& item = get_prod();
    saida << item.get_codigo() << " - " << item.get_designacao()
          << " | " << quantidade << " unidade(s)\n";
}

bool Existencia::operator<(const Existencia& outra) const {
    return *produto < *outra.produto;
}
