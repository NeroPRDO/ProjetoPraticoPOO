# Gestão de Existências em Armazéns

Projeto desenvolvido em **C++** no âmbito da unidade curricular de **Programação Orientada por Objetos (POO)**, do curso de Engenharia Informática.

## Sobre o projeto

O objetivo deste trabalho é desenvolver uma aplicação de consola para gerir as existências de produtos em diferentes armazéns de uma empresa.

O sistema permite registar armazéns e produtos, controlar as respetivas quantidades em stock e realizar transferências de produtos entre armazéns, garantindo a consistência das existências.

## Funcionalidades

- **Registo de armazéns:** criação de armazéns identificados por uma sigla e caracterizados pela sua localização.
- **Registo de produtos:** criação de produtos identificados por um código inteiro e uma designação.
- **Gestão de existências:** adição de unidades de produtos aos armazéns, criando automaticamente um registo de existência quando necessário.
- **Transferência de produtos:** transferência de unidades entre armazéns, verificando a existência de stock suficiente na origem e criando um registo no destino quando necessário.
- **Consulta de existências:** apresentação dos produtos e respetivas quantidades disponíveis num determinado armazém.
- **Consulta de stock total:** determinação da quantidade total de um produto considerando todos os armazéns da empresa.
- **Comparação de entidades:** verificação da existência de mais armazéns do que produtos.

## Modelagem

O sistema é estruturado em três classes principais:

- **Armazem:** representa um armazém e gere as existências dos produtos nele armazenados.
- **Produto:** representa um produto através do seu código e designação.
- **Existencia:** representa a quantidade atual de um determinado produto num determinado armazém.

Cada par armazém-produto possui, no máximo, um registo de existência.

## Tecnologias e conceitos

- C++
- Programação Orientada a Objetos
- Modelagem UML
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

O projeto foi desenvolvido para ser compilado e executado no **Microsoft Visual Studio**, como uma aplicação de consola em C++.

---

**Unidade Curricular:** Programação Orientada por Objetos  
**Ano letivo:** 2026/2027  
**Curso:** Engenharia Informática
