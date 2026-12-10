#pragma once

#include <iosfwd>
#include <string>

#include "armazem.h"
#include "Colecao.h"
#include "produto.h"

class Empresa {
private:
    std::string nome;
    Colecao<Produto> produtos;
    Colecao<Armazem> armazens;

    Armazem* procura_armazem(const std::string& sigla) const;
    const Produto* procura_produto(int codigo) const;

    // As existências referem os produtos desta empresa.
    Empresa(const Empresa&) = delete;
    Empresa& operator=(const Empresa&) = delete;

public:
    explicit Empresa(const std::string& nome);
    const std::string& get_nome() const;
    bool adiciona_armazem(const std::string& sigla, const std::string& localizacao);
    bool altera_armazem(const std::string& sigla, const std::string& localizacao);
    bool remove_armazem(const std::string& sigla);
    void lista_armazens(std::ostream& saida) const;
    bool adiciona_produto(int codigo, const std::string& designacao);
    void lista_produtos(std::ostream& saida) const;
    bool adiciona_unidades(const std::string& sigla, int codigo, int unidades);
    bool transfere_unidades(const std::string& origem, const std::string& destino,
                            int codigo, int unidades);
    bool mostra_existencias(const std::string& sigla, std::ostream& saida) const;
    bool quantidade_total(int codigo, long long& total) const;
    bool tem_mais_armazens_que_produtos() const;
};
