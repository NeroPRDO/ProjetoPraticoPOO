#include<existencia.h>
#include<armazem.h>
#include<produto.h>

using namespace std;

int existencia::get_qtde(){
    return qtde_prod;
}
armazem *existencia::get_armazem(){
    return Armazem;
}
produto *existencia::get_prod(){
    return Produto;
}

bool existencia::operator<(existencia e) const{

    if (Armazem->get_sigla() != e.Armazem->get_sigla())
        return Armazem->get_sigla() < e.Armazem->get_sigla();

    return Produto->get_codigo() < e.Produto->get_codigo();
}


existencia::existencia(const armazem *Armazem,const produto *Produto,int qtde){
    qtde_prod = qtde;

}

bool existencia::aumenta_qtde(int n){
    qtde_prod = qtde_prod + n;
}