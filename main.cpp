#include "empresa.h"

#include <iostream>
#include <sstream>
#include <string>

namespace {
bool leTexto(const char* mensagem, std::string& texto) {
    std::cout << mensagem;
    while (std::getline(std::cin, texto)) {
        std::string::size_type inicio = texto.find_first_not_of(" \t");
        if (inicio != std::string::npos) {
            std::string::size_type fim = texto.find_last_not_of(" \t");
            texto = texto.substr(inicio, fim - inicio + 1);
            return true;
        }
        std::cout << "Introduza um valor.\n" << mensagem;
    }
    return false;
}

bool leInteiro(const char* mensagem, int& valor) {
    std::string texto;
    while (leTexto(mensagem, texto)) {
        std::istringstream entrada(texto);
        char extra;
        if (entrada >> valor && !(entrada >> extra)) {
            return true;
        }
        std::cout << "Introduza um numero inteiro valido.\n";
    }
    return false;
}

void mostraMenu(const Empresa& empresa) {
    std::cout << "\n=== Gestao de Existencias | " << empresa.get_nome() << " ===\n"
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
              << " 0. Sair\n";
}

void mostraResultado(bool sucesso, const char* confirmacao, const char* erro) {
    std::cout << (sucesso ? confirmacao : erro) << '\n';
}
}

int main() {
    Empresa empresa("Empresa");

    while (std::cin) {
        mostraMenu(empresa);
        int opcao;
        if (!leInteiro("Opcao: ", opcao) || opcao == 0) {
            break;
        }

        std::string sigla, localizacao, destino, designacao;
        int codigo, unidades;
        long long total;

        switch (opcao) {
        case 1:
            if (leTexto("Sigla: ", sigla) && leTexto("Localizacao: ", localizacao)) {
                mostraResultado(empresa.adiciona_armazem(sigla, localizacao),
                                "Armazem registado.", "Ja existe um armazem com essa sigla.");
            }
            break;
        case 2:
            empresa.lista_armazens(std::cout);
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
            empresa.lista_produtos(std::cout);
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
            if (leTexto("Sigla: ", sigla) && !empresa.mostra_existencias(sigla, std::cout)) {
                std::cout << "Armazem inexistente.\n";
            }
            break;
        case 10:
            if (leInteiro("Codigo: ", codigo)) {
                if (empresa.quantidade_total(codigo, total)) {
                    std::cout << "Quantidade total: " << total << " unidade(s)\n";
                } else {
                    std::cout << "Produto inexistente.\n";
                }
            }
            break;
        case 11:
            mostraResultado(empresa.tem_mais_armazens_que_produtos(),
                            "Ha mais armazens do que produtos.",
                            "Ha tantos ou menos armazens do que produtos.");
            break;
        default:
            std::cout << "Opcao invalida.\n";
        }
    }
}
