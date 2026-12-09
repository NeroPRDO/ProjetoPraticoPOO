#include<string>
#include<Colecao.h>

using namespace std;

class existencia;

class produto{
    private:
        int codigo;
        string designacao;
        Colecao<existencia*> Existencia_armazem;
    public:
        produto(int cod, string d);
        int mostraQtdeTotal();
        int get_codigo();
        string get_designacao();
};