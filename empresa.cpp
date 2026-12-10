#include "empresa.h"

using namespace std;

Empresa::Empresa(const string& nome) : nome(nome) {
}

const string& Empresa::get_nome() const {
    return nome;
}

Armazem* Empresa::procura_armazem(const string& sigla) const {
    return armazens.find(Armazem(sigla, ""));
}

const Produto* Empresa::procura_produto(int codigo) const {
    return produtos.find(Produto(codigo, ""));
}

bool Empresa::adiciona_armazem(const string& sigla, const string& localizacao) {
    if (sigla == "" || localizacao == "") {
        return false;
    }
    return armazens.insert(Armazem(sigla, localizacao));
}

bool Empresa::altera_armazem(const string& sigla, const string& localizacao) {
    Armazem* armazem = procura_armazem(sigla);
    if (armazem == NULL || localizacao == "") {
        return false;
    }

    armazem->altera_localizacao(localizacao);
    return true;
}

bool Empresa::remove_armazem(const string& sigla) {
    const Armazem* armazem = procura_armazem(sigla);
    if (armazem == NULL || armazem->tem_stock()) {
        return false;
    }

    armazens.erase(Armazem(sigla, ""));
    return true;
}

void Empresa::lista_armazens(ostream& saida) const {
    if (armazens.empty()) {
        saida << "Ainda nao ha armazens registados.\n";
        return;
    }

    for (Colecao<Armazem>::iterator i = armazens.begin(); i != armazens.end(); ++i) {
        saida << i->get_sigla() << " - " << i->get_localizacao() << '\n';
    }
}

bool Empresa::adiciona_produto(int codigo, const string& designacao) {
    if (designacao == "") {
        return false;
    }
    return produtos.insert(Produto(codigo, designacao));
}

void Empresa::lista_produtos(ostream& saida) const {
    if (produtos.empty()) {
        saida << "Ainda nao ha produtos registados.\n";
        return;
    }

    for (Colecao<Produto>::iterator i = produtos.begin(); i != produtos.end(); ++i) {
        saida << i->get_codigo() << " - " << i->get_designacao() << '\n';
    }
}

bool Empresa::adiciona_unidades(const string& sigla, int codigo, int unidades) {
    Armazem* armazem = procura_armazem(sigla);
    const Produto* produto = procura_produto(codigo);
    return armazem != NULL && produto != NULL && armazem->addUniProd(unidades, *produto);
}

bool Empresa::retira_unidades(const string& sigla, int codigo, int unidades) {
    Armazem* armazem = procura_armazem(sigla);
    const Produto* produto = procura_produto(codigo);
    return armazem != NULL && produto != NULL && armazem->retiraUniProd(unidades, *produto);
}

bool Empresa::transfere_unidades(const string& origem, const string& destino,
                                 int codigo, int unidades) {
    Armazem* armazem_origem = procura_armazem(origem);
    Armazem* armazem_destino = procura_armazem(destino);
    const Produto* produto = procura_produto(codigo);

    if (armazem_origem == NULL || armazem_destino == NULL || produto == NULL) {
        return false;
    }
    return armazem_origem->transfereProd(unidades, *produto, *armazem_destino);
}

bool Empresa::mostra_existencias(const string& sigla, ostream& saida) const {
    const Armazem* armazem = procura_armazem(sigla);
    if (armazem == NULL) {
        return false;
    }

    saida << armazem->get_sigla() << " - " << armazem->get_localizacao() << '\n';
    armazem->mostraExist(saida);
    return true;
}

bool Empresa::quantidade_total(int codigo, double& total) const {
    total = 0;
    const Produto* produto = procura_produto(codigo);
    if (produto == NULL) {
        return false;
    }

    for (Colecao<Armazem>::iterator i = armazens.begin(); i != armazens.end(); ++i) {
        total += i->quantidade_produto(*produto);
    }
    return true;
}

bool Empresa::tem_mais_armazens_que_produtos() const {
    return armazens.size() > produtos.size();
}
