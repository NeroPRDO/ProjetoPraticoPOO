#pragma once

#include <iosfwd>
#include <string>

#include "Colecao.h"
#include "existencia.h"

class Armazem {
private:
    std::string sigla;
    std::string localizacao;
    Colecao<Existencia> produtos;

public:
    Armazem(const std::string& sigla, const std::string& localizacao);
    const std::string& get_sigla() const;
    const std::string& get_localizacao() const;
    void altera_localizacao(const std::string& nova_localizacao);
    bool tem_stock() const;
    bool addUniProd(int unidades, const Produto& produto);
    bool transfereProd(int unidades, const Produto& produto, Armazem& destino);
    int quantidade_produto(const Produto& produto) const;
    void mostraExist(std::ostream& saida) const;
    bool operator<(const Armazem& outro) const;
};
