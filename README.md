# C-Fit

Sistema de academia feito em C para o trabalho de Algoritmos e Estrutura de Dados 1.
Roda no terminal e controla alunos, aparelhos, histórico de treinos, aulas coletivas e ranking.

Equipe 'Amigos da ES':
- Fábio Morais Vieira (202600687)
- Maria Eduarda de Oliveira Gualberto (202604078)
- Maria Clara de Andrade e Silva (202600694)
- Lucas Hipólito Batista de Carvalho (202604076)
- Tiago Henrique Silva Fabrini (202604085)

## Como compilar

Com make:

    make
    ./cfit

Ou direto com o gcc:

    gcc src/*.c -o cfit
    ./cfit

No Windows, se o `src/*.c` não funcionar, é só colocar todos os arquivos `.c` no comando.

Para testar mais rápido, use a opção 6 do menu, que já coloca 5 alunos de exemplo.

Os dados ficam salvos nos arquivos `alunos.dat` e `frequencia.dat`, criados na pasta
de onde o programa é executado. Para começar do zero, é só apagar esses dois arquivos.

## Funcionalidades

**Alunos**
- Cadastrar aluno (nome, CPF, idade e plano), sem deixar repetir CPF
- Listar todos os alunos
- Buscar por ID ou por parte do nome
- Editar nome, idade ou plano
- Remover aluno
- Registrar entrada e saída da academia
- Ver o histórico de frequência de um aluno (data e horário de cada entrada e saída)
- Ver todos os registros de frequência

**Aparelhos**
- Ver quais aparelhos estão livres ou ocupados
- Usar um aparelho ou entrar na fila se ele estiver ocupado
- Liberar o aparelho, que passa para o próximo da fila
- Ver a fila de espera de cada aparelho
- Só quem registrou entrada pode usar aparelho, e um de cada vez

**Histórico de exercícios**
- Registrar exercício (nome, séries, repetições e carga)
- Ver o último exercício feito
- Desfazer o último registro
- Ver o histórico completo
- Só quem registrou entrada pode registrar exercício

**Aulas coletivas** (Spinning, Funcional e Pilates)
- Ver as aulas, vagas e quantos estão esperando
- Inscrever aluno (se lotar, vai para a lista de espera)
- Ver a turma e a lista de espera
- Realizar a aula, que conta um treino para cada aluno que está na academia (os outros ficam com falta)

**Arquivos**
- Os alunos ficam salvos e são carregados de novo quando o programa abre
- Cada entrada e saída fica gravada com data e horário
- Ao fechar o programa, quem ainda estava na academia recebe saída automática

**Ranking**
- Ranking por frequência (entradas na academia)
- Ranking por quantidade de treinos

## Estruturas usadas

**Lista encadeada (alunos.c)**
Guarda os alunos cadastrados. Dá para cadastrar, listar, buscar, editar e remover.
Também registra entrada e saída da academia, e cada entrada conta na frequência.

**Fila (fila.c, usada em aparelhos.c e aulas.c)**
- Aparelhos: se o aparelho está ocupado, o aluno entra na fila. Quando o aparelho é liberado,
  o primeiro da fila assume. Se o aluno sai da academia, ele sai da fila e libera o
  aparelho que estava usando.
- Aulas: os primeiros inscritos até completar as vagas fazem a aula, o resto fica
  esperando a próxima turma.

**Pilha (pilha.c, usada em historico.c)**
Cada aluno tem uma pilha com os exercícios que fez. O último registrado fica no topo,
e dá para desfazer o último caso tenha sido lançado errado.

**Lista ordenada (ranking.c)**
Monta o ranking por frequência ou por treinos, colocando cada aluno já na posição certa.
Se empatar, fica em ordem alfabética.

**Arquivos (frequencia.c e alunos.c)**
- `frequencia.dat`: cada entrada ou saída é gravada no fim do arquivo com o ID do aluno,
  a data, o horário e o tipo. Para consultar, o arquivo é lido do começo ao fim.
- `alunos.dat`: guarda os alunos e o próximo ID, para os IDs não se repetirem quando o
  programa abrir de novo. Como a struct Aluno tem ponteiros, é gravada uma struct só com os dados.
- O histórico de exercícios, as filas e as aulas continuam só na memória.
