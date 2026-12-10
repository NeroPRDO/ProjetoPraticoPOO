#pragma once

#include <string>

class Produto {
private:
    int codigo;
    std::string designacao;

public:
    Produto(int codigo, const std::string& designacao);
    int get_codigo() const;
    const std::string& get_designacao() const;
    bool operator<(const Produto& outro) const;
};
