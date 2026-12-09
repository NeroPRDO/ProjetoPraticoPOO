#include<string>

using namespace std;

class produto;
class armazem;

class existencia{
    private:
        int qtde_prod;
        armazem *Armazem;
        produto *Produto;
    public:
        existencia( const armazem *Armazem,const produto *Produto);
        int get_qtde();
        produto *get_prod();
        armazem *get_armazem();
        bool operator<(existencia e) const;
};