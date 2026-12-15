# Sistema de Gerenciamento de Notas (Versão Python - POO)

Aplicação desenvolvida em Python utilizando Programação Orientada a Objetos (POO) para o trabalho da AV1 de Paradigmas de Programação. O objetivo do sistema é registrar estudantes, lançar notas, calcular médias e verificar a situação acadêmica, permitindo a comparação direta com a mesma solução implementada de forma procedural em C.

## Como funciona

O sistema funciona por meio de um menu interativo no terminal e armazena os dados em memória durante a execução (ao encerrar o programa, os registros não ficam salvos em arquivo).

1. **Cadastro de estudantes:** O usuário informa a matrícula e o nome completo. O sistema impede matrículas duplicadas ou campos vazios.
2. **Registro de notas:** A partir da matrícula de um estudante já cadastrado, é possível lançar até 3 notas (valores de `0` a `10`, aceitando tanto ponto quanto vírgula). Caso o aluno já tenha as 3 notas registradas, o sistema bloqueia novos lançamentos.
3. **Cálculo de média e situação:** Assim que as 3 notas são preenchidas, o sistema calcula a média aritmética simples e define o resultado automaticamente:
   - **Aprovado:** média maior ou igual a `7.0`
   - **Reprovado:** média menor que `7.0`
   - **Pendente:** enquanto o estudante tiver menos de 3 notas cadastradas
4. **Consulta e busca:** É possível listar todos os estudantes cadastrados em ordem alfabética (exibindo matrícula, nome, notas, média e situação) ou pesquisar um aluno específico pela matrícula ou por parte do nome.

## Organização do código (POO)

O projeto foi dividido em três arquivos para separar as responsabilidades:

```text
python/
├── estudante.py     # Classe Estudante: representa cada aluno e valida suas notas e média
├── gerenciador.py   # Classe GerenciadorNotas: controla a lista de estudantes, cadastros e buscas
├── main.py          # Classe MenuCLI: exibe o menu e trata as entradas do usuário no terminal
└── README.md