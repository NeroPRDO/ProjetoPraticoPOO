#include<string>
#include<Colecao.h>
#include<existencia.h>

using namespace std;

class armazem{
    private:
        string sigla;
        string localizacao;
        Colecao<existencia> produtos;
    public:
        armazem(string s,string loc);
        
        bool addUniProd(int qtde, int cod,string des);
        
        bool transfereProd(int qtde, produto prod, armazem arm);
        
        void mostraExist();
        
        string get_sigla();

        bool find_produto(int cod,string prod) const;
};