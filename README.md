# Gestão de Existências em Armazéns

Projeto desenvolvido em **C++** no âmbito da unidade curricular de **Programação Orientada por Objetos (POO)**, do curso de Engenharia Informática.

## Sobre o projeto

O objetivo deste trabalho é desenvolver uma aplicação de consola para gerir as existências de produtos em diferentes armazéns de uma empresa.

O sistema permite registar armazéns e produtos, controlar as respetivas quantidades em stock e realizar transferências de produtos entre armazéns, garantindo a consistência das existências.

## Funcionalidades

- **Registo de armazéns:** criação de armazéns identificados por uma sigla e caracterizados pela sua localização.
- **Gestão de armazéns:** listagem, alteração da localização e remoção de armazéns vazios. A sigla identifica o armazém durante toda a sua existência.
- **Registo de produtos:** criação de produtos identificados por um código inteiro e uma designação.
- **Gestão de existências:** adição de unidades de produtos aos armazéns, criando automaticamente um registo de existência quando necessário.
- **Transferência de produtos:** transferência de unidades entre armazéns, verificando a existência de stock suficiente na origem e criando um registo no destino quando necessário.
- **Baixa por venda:** retirada de unidades de um produto num armazém quando existe stock suficiente.
- **Consulta de existências:** apresentação dos produtos e respetivas quantidades disponíveis num determinado armazém.
- **Consulta de stock total:** determinação da quantidade total de um produto considerando todos os armazéns da empresa.
- **Comparação de entidades:** verificação da existência de mais armazéns do que produtos.

## Modelo de classes

O sistema é estruturado em quatro classes:

- **Empresa:** contém os armazéns e o catálogo de produtos. Verifica os registos, coordena as operações entre armazéns e calcula o stock total de um produto.
- **Armazem:** representa um armazém e gere as existências dos produtos nele armazenados.
- **Produto:** representa um produto através do seu código e designação.
- **Existencia:** representa a quantidade atual de um determinado produto num determinado armazém.

Cada par armazém-produto possui, no máximo, um registo de existência. O armazém guarda esse registo, que referencia o produto do catálogo e mantém a quantidade. Quando uma transferência ou uma venda deixa a quantidade a zero, o registo é removido. O produto continua registado no catálogo.

## Tecnologias e conceitos

- C++
- Programação Orientada a Objetos
- Modelação UML
- Encapsulamento e composição
- Sobrecarga de operadores
- Templates e coleções genéricas
- Gestão de relações entre objetos

## Estrutura do projeto

Cada classe possui dois ficheiros:

- `.h` — declaração da classe.
- `.cpp` — implementação dos métodos.

O projeto inclui também um programa principal (`main`) para demonstrar as funcionalidades desenvolvidas e o diagrama UML das classes.

## Execução

No **Visual Studio 2026** com o desenvolvimento para desktop em C++ instalado, abrir `trabPOO.slnx` e executar com **Ctrl+F5**. A aplicação começa com os registos vazios e mantém os dados em memória durante a execução.

## Demonstração no menu

1. Na opção **1**, registar os armazéns `NORTE` em Bragança e `SUL` em Faro.
2. Na opção **5**, registar o produto de código `1` com a designação `Detergente`.
3. Na opção **7**, acrescentar 10 unidades do produto `1` em `NORTE`.
4. Na opção **8**, transferir 4 unidades de `NORTE` para `SUL`. A opção **9** mostra 6 na origem e 4 no destino. A opção **10** mostra o total de 10.
5. Tentar transferir 7 unidades de `NORTE` para `SUL` e confirmar que os dois valores continuam iguais. A opção **11** confirma que existem mais armazéns do que produtos.
6. Usar as opções **2** e **6** para listar os registos, **3** para mudar a localização de `SUL` e **4** para tentar remover esse armazém com stock. Transferir as 4 unidades de volta para `NORTE` e repetir a remoção.
7. Na opção **12**, registar a venda de 3 unidades do produto `1` em `NORTE`. A opção **10** mostra o novo total de 7. Uma tentativa de vender 8 unidades é recusada.

Na apresentação, é possível seguir a opção **8** desde `main.cpp` até `Empresa::transfere_unidades` e `Armazem::transfereProd`. A empresa verifica os registos, e o armazém só retira unidades da origem depois de validar o stock e acrescentar as unidades no destino.

---

- **Unidade Curricular:** Programação Orientada por Objetos
- **Ano letivo:** 2026/2027
- **Curso:** Engenharia Informática
