#include "armazem.h"
#include "produto.h"

using namespace std;

Armazem::Armazem(const string& sigla, const string& localizacao)
    : sigla(sigla), localizacao(localizacao) {
}

const string& Armazem::get_sigla() const {
    return sigla;
}

const string& Armazem::get_localizacao() const {
    return localizacao;
}

void Armazem::altera_localizacao(const string& nova_localizacao) {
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
    if (existente != NULL) {
        return existente->aumenta_qtde(unidades);
    }

    return produtos.insert(nova);
}

bool Armazem::retiraUniProd(int unidades, const Produto& produto) {
    Existencia chave(produto);
    Existencia* existente = produtos.find(chave);
    if (existente == NULL || !existente->diminui_qtde(unidades)) {
        return false;
    }

    if (existente->get_qtde() == 0) {
        produtos.erase(chave);
    }
    return true;
}

bool Armazem::transfereProd(int unidades, const Produto& produto, Armazem& destino) {
    if (unidades <= 0 || this == &destino || unidades > quantidade_produto(produto)) {
        return false;
    }

    // O destino pode recusar o aumento. Só depois de o aceitar se retira da origem.
    if (!destino.addUniProd(unidades, produto)) {
        return false;
    }

    return retiraUniProd(unidades, produto);
}

int Armazem::quantidade_produto(const Produto& produto) const {
    const Existencia* existente = produtos.find(Existencia(produto));
    if (existente == NULL) {
        return 0;
    }
    return existente->get_qtde();
}

void Armazem::mostraExist(ostream& saida) const {
    if (produtos.empty()) {
        saida << "O armazem esta sem stock.\n";
        return;
    }

    for (Colecao<Existencia>::iterator i = produtos.begin(); i != produtos.end(); ++i) {
        i->mostra(saida);
    }
}

bool Armazem::operator<(const Armazem& outro) const {
    return sigla < outro.sigla;
}
