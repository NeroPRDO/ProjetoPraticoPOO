#pragma once

class Produto;

class Existencia {
private:
    const Produto* produto;
    int quantidade;

public:
    explicit Existencia(const Produto& produto, int quantidade = 0);
    const Produto& get_prod() const;
    int get_qtde() const;
    bool aumenta_qtde(int unidades);
    bool diminui_qtde(int unidades);
    bool operator<(const Existencia& outra) const;
};
