#include "produto.h"

using namespace std;

Produto::Produto(int codigo, const string& designacao)
    : codigo(codigo), designacao(designacao) {
}

int Produto::get_codigo() const {
    return codigo;
}

const string& Produto::get_designacao() const {
    return designacao;
}

bool Produto::operator<(const Produto& outro) const {
    return codigo < outro.codigo;
}
