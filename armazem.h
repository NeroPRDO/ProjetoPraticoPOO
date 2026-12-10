#pragma once

#include <iostream>
#include <string>

#include "Colecao.h"
#include "existencia.h"

using namespace std;

class Armazem {
private:
    string sigla;
    string localizacao;
    Colecao<Existencia> produtos;

public:
    Armazem(const string& sigla, const string& localizacao);
    const string& get_sigla() const;
    const string& get_localizacao() const;
    void altera_localizacao(const string& nova_localizacao);
    bool tem_stock() const;
    bool addUniProd(int unidades, const Produto& produto);
    bool retiraUniProd(int unidades, const Produto& produto);
    bool transfereProd(int unidades, const Produto& produto, Armazem& destino);
    int quantidade_produto(const Produto& produto) const;
    void mostraExist(ostream& saida) const;
    bool operator<(const Armazem& outro) const;
};
