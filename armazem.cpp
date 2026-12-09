#include<armazem.h>
#include<produto.h>
#include<existencia.h>
#include<iostream>

using namespace std;

armazem::armazem(string s, string loc){
    sigla = s;
    localizacao = loc;
}

string armazem::get_sigla(){
    return sigla;
}

bool armazem::find_produto(existencia* exist) const{
    return exist;
}

bool armazem::addUniProd(int qtde, int cod, string des){
    produto p(cod,des);
    existencia e(this,&p);
    existencia *verificador = produtos.find(e);
    
    if (find_produto(verificador)){
        if (verificador->get_prod()->get_designacao() == des)
            verificador->aumenta_qtde(qtde);
        else
            cout << "Ja existe outro produto com esse código";
    }
    
     else{
        produto p (cod,des);
        existencia e(this,&p,qtde);
        produtos.insert(e);
    }
    
}