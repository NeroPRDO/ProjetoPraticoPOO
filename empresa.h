#pragma once

#include <iostream>
#include <string>

#include "armazem.h"
#include "Colecao.h"
#include "produto.h"

using namespace std;

class Empresa {
private:
    string nome;
    Colecao<Produto> produtos;
    Colecao<Armazem> armazens;

    Armazem* procura_armazem(const string& sigla) const;
    const Produto* procura_produto(int codigo) const;

    // Impede a copia da empresa porque as existencias apontam para o seu catalogo.
    Empresa(const Empresa& outra);
    Empresa& operator=(const Empresa& outra);

public:
    Empresa(const string& nome);
    const string& get_nome() const;
    bool adiciona_armazem(const string& sigla, const string& localizacao);
    bool altera_armazem(const string& sigla, const string& localizacao);
    bool remove_armazem(const string& sigla);
    void lista_armazens(ostream& saida) const;
    bool adiciona_produto(int codigo, const string& designacao);
    void lista_produtos(ostream& saida) const;
    bool adiciona_unidades(const string& sigla, int codigo, int unidades);
    bool retira_unidades(const string& sigla, int codigo, int unidades);
    bool transfere_unidades(const string& origem, const string& destino,
                            int codigo, int unidades);
    bool mostra_existencias(const string& sigla, ostream& saida) const;
    bool quantidade_total(int codigo, double& total) const;
    bool tem_mais_armazens_que_produtos() const;
};
