#include "empresa.h"

#include <iostream>
#include <string>

using namespace std;

bool leTexto(const char* mensagem, string& texto) {
    while (cin) {
        cout << mensagem;
        texto = "";
        string espacos;
        char caracter;

        while (cin.get(caracter) && caracter != '\n') {
            if (caracter == ' ' || caracter == '\t') {
                if (texto != "") {
                    espacos += caracter;
                }
            } else {
                texto += espacos;
                texto += caracter;
                espacos = "";
            }
        }

        if (texto != "") {
            return true;
        }
        if (cin) {
            cout << "Introduza um valor.\n";
        }
    }
    return false;
}

bool converteInteiro(const string& texto, int& valor) {
    string linha = texto + '\n';
    bool negativo = linha[0] == '-';
    int inicio = 0;
    if (negativo || linha[0] == '+') {
        inicio = 1;
    }
    if (linha[inicio] == '\n') {
        return false;
    }

    // O valor ainda cabe em double enquanto se verifica se cabe num int.
    const double limite = negativo ? 2147483648.0 : 2147483647.0;
    double numero = 0;
    for (int i = inicio; linha[i] != '\n'; ++i) {
        if (linha[i] < '0' || linha[i] > '9') {
            return false;
        }
        numero = numero * 10 + (linha[i] - '0');
        if (numero > limite) {
            return false;
        }
    }

    valor = (int)(negativo ? -numero : numero);
    return true;
}

bool leInteiro(const char* mensagem, int& valor) {
    string texto;
    while (leTexto(mensagem, texto)) {
        if (converteInteiro(texto, valor)) {
            return true;
        }
        cout << "Introduza um numero inteiro valido.\n";
    }
    return false;
}

void mostraMenu(const Empresa& empresa) {
    cout << "\n=== Gestao de Existencias | " << empresa.get_nome() << " ===\n"
              << " 1. Registar armazem\n"
              << " 2. Listar armazens\n"
              << " 3. Alterar a localizacao de um armazem\n"
              << " 4. Remover armazem\n"
              << " 5. Registar produto\n"
              << " 6. Listar produtos\n"
              << " 7. Acrescentar unidades\n"
              << " 8. Transferir unidades\n"
              << " 9. Consultar existencias de um armazem\n"
              << "10. Consultar quantidade total de um produto\n"
              << "11. Verificar se ha mais armazens do que produtos\n"
              << "12. Retirar unidades por venda\n"
              << " 0. Sair\n";
}

void mostraResultado(bool sucesso, const char* confirmacao, const char* erro) {
    cout << (sucesso ? confirmacao : erro) << '\n';
}

int main() {
    Empresa empresa("Empresa");
    cout.precision(16);

    while (cin) {
        mostraMenu(empresa);
        int opcao;
        if (!leInteiro("Opcao: ", opcao) || opcao == 0) {
            break;
        }

        string sigla, localizacao, destino, designacao;
        int codigo, unidades;
        double total;

        switch (opcao) {
        case 1:
            if (leTexto("Sigla: ", sigla) && leTexto("Localizacao: ", localizacao)) {
                mostraResultado(empresa.adiciona_armazem(sigla, localizacao),
                                "Armazem registado.", "Ja existe um armazem com essa sigla.");
            }
            break;
        case 2:
            empresa.lista_armazens(cout);
            break;
        case 3:
            if (leTexto("Sigla: ", sigla) && leTexto("Nova localizacao: ", localizacao)) {
                mostraResultado(empresa.altera_armazem(sigla, localizacao),
                                "Localizacao alterada.", "Armazem inexistente.");
            }
            break;
        case 4:
            if (leTexto("Sigla: ", sigla)) {
                mostraResultado(empresa.remove_armazem(sigla), "Armazem removido.",
                                "O armazem nao existe ou ainda tem stock.");
            }
            break;
        case 5:
            if (leInteiro("Codigo: ", codigo) && leTexto("Designacao: ", designacao)) {
                mostraResultado(empresa.adiciona_produto(codigo, designacao),
                                "Produto registado.", "Ja existe um produto com esse codigo.");
            }
            break;
        case 6:
            empresa.lista_produtos(cout);
            break;
        case 7:
            if (leTexto("Sigla: ", sigla) && leInteiro("Codigo: ", codigo)
                && leInteiro("Unidades: ", unidades)) {
                mostraResultado(empresa.adiciona_unidades(sigla, codigo, unidades),
                                "Unidades acrescentadas.",
                                "Verifique os registos, a quantidade positiva e o limite de stock.");
            }
            break;
        case 8:
            if (leTexto("Sigla de origem: ", sigla) && leTexto("Sigla de destino: ", destino)
                && leInteiro("Codigo: ", codigo) && leInteiro("Unidades: ", unidades)) {
                mostraResultado(empresa.transfere_unidades(sigla, destino, codigo, unidades),
                                "Transferencia concluida.",
                                "Verifique os registos, se os armazens sao distintos, a quantidade e o stock.");
            }
            break;
        case 9:
            if (leTexto("Sigla: ", sigla) && !empresa.mostra_existencias(sigla, cout)) {
                cout << "Armazem inexistente.\n";
            }
            break;
        case 10:
            if (leInteiro("Codigo: ", codigo)) {
                if (empresa.quantidade_total(codigo, total)) {
                    cout << "Quantidade total: " << total << " unidade(s)\n";
                } else {
                    cout << "Produto inexistente.\n";
                }
            }
            break;
        case 11:
            mostraResultado(empresa.tem_mais_armazens_que_produtos(),
                            "Ha mais armazens do que produtos.",
                            "Ha tantos ou menos armazens do que produtos.");
            break;
        case 12:
            if (leTexto("Sigla: ", sigla) && leInteiro("Codigo: ", codigo)
                && leInteiro("Unidades vendidas: ", unidades)) {
                mostraResultado(empresa.retira_unidades(sigla, codigo, unidades),
                                "Unidades retiradas por venda.",
                                "Verifique os registos, a quantidade positiva e o stock disponivel.");
            }
            break;
        default:
            cout << "Opcao invalida.\n";
        }
    }
}
