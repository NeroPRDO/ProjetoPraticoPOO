#include "empresa.h"

#include <ostream>

Empresa::Empresa(const std::string& nome) : nome(nome) {
}

const std::string& Empresa::get_nome() const {
    return nome;
}

Armazem* Empresa::procura_armazem(const std::string& sigla) const {
    return armazens.find(Armazem(sigla, ""));
}

const Produto* Empresa::procura_produto(int codigo) const {
    return produtos.find(Produto(codigo, ""));
}

bool Empresa::adiciona_armazem(const std::string& sigla, const std::string& localizacao) {
    if (sigla.empty() || localizacao.empty()) {
        return false;
    }
    return armazens.insert(Armazem(sigla, localizacao));
}

bool Empresa::altera_armazem(const std::string& sigla, const std::string& localizacao) {
    Armazem* armazem = procura_armazem(sigla);
    if (armazem == nullptr || localizacao.empty()) {
        return false;
    }

    armazem->altera_localizacao(localizacao);
    return true;
}

bool Empresa::remove_armazem(const std::string& sigla) {
    const Armazem* armazem = procura_armazem(sigla);
    if (armazem == nullptr || armazem->tem_stock()) {
        return false;
    }

    armazens.erase(Armazem(sigla, ""));
    return true;
}

void Empresa::lista_armazens(std::ostream& saida) const {
    if (armazens.empty()) {
        saida << "Ainda nao ha armazens registados.\n";
        return;
    }

    for (Colecao<Armazem>::const_iterator i = armazens.begin(); i != armazens.end(); ++i) {
        saida << i->get_sigla() << " - " << i->get_localizacao() << '\n';
    }
}

bool Empresa::adiciona_produto(int codigo, const std::string& designacao) {
    if (designacao.empty()) {
        return false;
    }
    return produtos.insert(Produto(codigo, designacao));
}

void Empresa::lista_produtos(std::ostream& saida) const {
    if (produtos.empty()) {
        saida << "Ainda nao ha produtos registados.\n";
        return;
    }

    for (Colecao<Produto>::const_iterator i = produtos.begin(); i != produtos.end(); ++i) {
        saida << i->get_codigo() << " - " << i->get_designacao() << '\n';
    }
}

bool Empresa::adiciona_unidades(const std::string& sigla, int codigo, int unidades) {
    Armazem* armazem = procura_armazem(sigla);
    const Produto* produto = procura_produto(codigo);
    return armazem != nullptr && produto != nullptr && armazem->addUniProd(unidades, *produto);
}

bool Empresa::transfere_unidades(const std::string& origem, const std::string& destino,
                                 int codigo, int unidades) {
    Armazem* armazem_origem = procura_armazem(origem);
    Armazem* armazem_destino = procura_armazem(destino);
    const Produto* produto = procura_produto(codigo);

    if (armazem_origem == nullptr || armazem_destino == nullptr || produto == nullptr) {
        return false;
    }
    return armazem_origem->transfereProd(unidades, *produto, *armazem_destino);
}

bool Empresa::mostra_existencias(const std::string& sigla, std::ostream& saida) const {
    const Armazem* armazem = procura_armazem(sigla);
    if (armazem == nullptr) {
        return false;
    }

    saida << armazem->get_sigla() << " - " << armazem->get_localizacao() << '\n';
    armazem->mostraExist(saida);
    return true;
}

bool Empresa::quantidade_total(int codigo, long long& total) const {
    // <Tot produtos...>
    total = 0;
    const Produto* produto = procura_produto(codigo);
    if (produto == nullptr) {
        return false;
    }

    for (Colecao<Armazem>::const_iterator i = armazens.begin(); i != armazens.end(); ++i) {
        total += i->quantidade_produto(*produto);
    }
    return true;
}

bool Empresa::tem_mais_armazens_que_produtos() const {
    return armazens.size() > produtos.size();
}
