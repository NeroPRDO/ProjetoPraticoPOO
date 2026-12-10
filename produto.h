#pragma once

#include <string>

using namespace std;

class Produto {
private:
    int codigo;
    string designacao;

public:
    Produto(int codigo, const string& designacao);
    int get_codigo() const;
    const string& get_designacao() const;
    bool operator<(const Produto& outro) const;
};
