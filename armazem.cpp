#include "armazem.h"
#include "produto.h"

#include <ostream>

Armazem::Armazem(const std::string& sigla, const std::string& localizacao)
    : sigla(sigla), localizacao(localizacao) {
}

const std::string& Armazem::get_sigla() const {
    return sigla;
}

const std::string& Armazem::get_localizacao() const {
    return localizacao;
}

void Armazem::altera_localizacao(const std::string& nova_localizacao) {
    localizacao = nova_localizacao;
}

bool Armazem::tem_stock() const {
    return !produtos.empty();
}

bool Armazem::addUniProd(int unidades, const Produto& produto) {
    if (unidades <= 0) {
        return false;
    }

    Existencia nova(produto, unidades);
    Existencia* existente = produtos.find(nova);
    if (existente != nullptr) {
        return existente->aumenta_qtde(unidades);
    }

    return produtos.insert(nova);
}

bool Armazem::transfereProd(int unidades, const Produto& produto, Armazem& destino) {
    if (unidades <= 0 || this == &destino) {
        return false;
    }

    Existencia chave(produto);
    Existencia* origem = produtos.find(chave);
    if (origem == nullptr || origem->get_qtde() < unidades) {
        return false;
    }

    // O destino pode recusar o aumento. Só depois de o aceitar se retira da origem.
    if (!destino.addUniProd(unidades, produto)) {
        return false;
    }

    origem->diminui_qtde(unidades);
    if (origem->get_qtde() == 0) {
        produtos.erase(chave);
    }
    return true;
}

int Armazem::quantidade_produto(const Produto& produto) const {
    const Existencia* existente = produtos.find(Existencia(produto));
    if (existente == nullptr) {
        return 0;
    }
    return existente->get_qtde();
}

void Armazem::mostraExist(std::ostream& saida) const {
    if (produtos.empty()) {
        saida << "O armazem esta sem stock.\n";
        return;
    }

    for (Colecao<Existencia>::const_iterator i = produtos.begin(); i != produtos.end(); ++i) {
        const Produto& produto = i->get_prod();
        saida << produto.get_codigo() << " - " << produto.get_designacao()
              << " | " << i->get_qtde() << " unidade(s)\n";
    }
}

bool Armazem::operator<(const Armazem& outro) const {
    return sigla < outro.sigla;
}
