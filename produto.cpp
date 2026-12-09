#include<produto.h>
#include<iostream>
#include<existencia.h>
#include<armazem.h>

using namespace std;

produto::produto(int cod, string d){
    codigo = cod;
    designacao = d;
}
int produto::mostraQtdeTotal(){
    Colecao<existencia*>::iterator i;
    int soma;
    for (i = Existencia_armazem.begin(); i != Existencia_armazem.end(); i++ ){ 
        soma = soma + (*i)->get_qtde();
        cout << (*i)->get_qtde() << " " << (*i)->get_armazem()->get_sigla() << endl;
    }
    cout << soma;
}

int produto::get_codigo(){
    return codigo;
}
string produto::get_designacao(){
    return designacao;
}