#include "produto.h"

Produto::Produto(int codigo, const std::string& designacao)
    : codigo(codigo), designacao(designacao) {
}

int Produto::get_codigo() const {
    return codigo;
}

const std::string& Produto::get_designacao() const {
    return designacao;
}

bool Produto::operator<(const Produto& outro) const {
    return codigo < outro.codigo;
}
