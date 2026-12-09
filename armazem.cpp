#include<armazem.h>
#include<produto.h>
#include<existencia.h>

using namespace std;

armazem::armazem(string s, string loc){
    sigla = s;
    localizacao = loc;
}

string armazem::get_sigla(){
    return sigla;
}

bool armazem::find_produto(int cod,string des) const{
    produto p(cod,des);
    existencia e(this,&p);
    
    existencia *verificador = produtos.find(e);
    if (verificador)
        return verificador->get_prod()->get_designacao() == des;
    else
        return false;

}




bool armazem::addUniProd(int qtde, int cod, string des){
    if (find_produto(cod,des)){
        
    }
    else{
        
    }
}