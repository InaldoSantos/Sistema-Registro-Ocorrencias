# Sistema de Registro de Ocorrências

Projeto final da disciplina INF029, Laboratório de Programação,
do curso de Análise e Desenvolvimento de Sistemas do IFBA,
semestre 2026.2. Sistema em linguagem C, no terminal, para
registrar e acompanhar ocorrências, com dois perfis de usuário e
persistência em arquivo.

## Como funciona

Ao abrir, o programa pergunta o perfil e o nome de quem está
usando. Cada perfil só vê as opções do que pode fazer:

Usuário comum:

- Registrar ocorrência, com o responsável preenchido
  automaticamente pelo nome da sessão.
- Listar e consultar somente as próprias ocorrências.
- Alterar título, descrição, local e observação, deixando em
  branco para manter o valor atual.
- Solicitar o cancelamento de uma ocorrência sua. O pedido fica
  registrado na observação e o inspetor decide.

Inspetor:

- Listar todas as ocorrências e consultar por código.
- Alterar o status entre Aberta, Em andamento, Concluída e
  Arquivada, com a data de conclusão acompanhando a mudança.
- Registrar observações, acrescentando ao histórico sem apagar
  o que já estava lá.
- Excluir com confirmação. A exclusão é lógica: o status vira
  Cancelada e o registro continua no histórico para auditoria.

A opção trocar de usuário volta para a identificação sem fechar o
programa.

## Persistência

As ocorrências ficam salvas em `ocorrencias.txt`, na pasta de
onde o programa é executado, em formato de texto com um campo por
linha. O arquivo é salvo automaticamente depois de cada mudança e
carregado ao abrir, então fechar o programa não perde os
registros.

## Como compilar e executar

Com o GCC instalado, na pasta do projeto:

```bash
gcc -Wall -Wextra -std=c11 -o sistema main.c
./sistema
```

No Windows, o executável gerado é `sistema.exe` e roda com
`.\sistema.exe` no PowerShell, na mesma pasta.

## Estrutura do código

Tudo fica em `main.c`, comentado por partes, construído em etapas:

- Struct `Ocorrencia` e enum `Status`, com vetor dinâmico que
  cresce com `realloc` dobrando a capacidade, sem limite fixo de
  registros.
- Menu com validação de entrada, que só aceita opção válida.
- Registrar, listar em resumo e consultar completo por código.
- Alterar mantendo o valor quando o campo fica em branco.
- Exclusão lógica e alteração de status com data de conclusão.
- Persistência em arquivo de texto, um campo por linha.
- Perfis de usuário comum e inspetor, com filtro das próprias
  ocorrências pelo nome do responsável.

## Autor

Rosinaldo Ribeiro dos Santos, estudante de ADS no IFBA.
