====================================================
 TRABALHO FINAL DE ESTRUTURAS DE DADOS
 UNIVERSIDADE FEDERAL DO RIO GRANDE DO SUL
 Autora: Andrezza Aguiar Patatas Ricardo
====================================================

DESCRIÇÃO DO TRABALHO:
---------------------
O objetivo do trabalho final foi implementar uma versão simplificada de uma rede social, chamada MiniRede. O sistema permite cadastrar usuários, criar publicações, seguir usuários, curtir publicações,
consultar feeds, gerar um ranking simples e processar notificações. Nesse projeto foram obrigatórias a utilização de estruturas de dados como lista encadeada, árvore binária de pesquisa, tabela hash, fila e algoritmo de ordenação.O programa foi implementado em C++, utilizando o VS code.
 
FUNCIONALIDADES:
---------------
• id inteiro único;
• username único;
• nome completo, sem espaços, usando _;
• lista de usuários que ele segue;
• lista de publicações criadas por ele;
• fila de notificações recebidas.
 Cada publicação possui:
• id inteiro único;
• id do autor;
• timestamp inteiro;
• texto, sem espaços, usando _;
• quantidade de curtidas;
• lista de usuários que curtiram a publicação.

FUNCIONALIDADES OPCIONAIS:
-------------------------
• comentários em publicações;
• comando UNFOLLOW;
• remoção de publicações;
• pilha de posts recentes;
• deque para timeline global recente;
• busca de publicações por palavra;
• notificações também para comentários, caso comentários sejam implementados.
 

COMO COMPILAR:
-------------
Salve o arquivo em uma pasta
Abra o terminal na pasta onde esta o arquivo e execute:

  g++ minirede.cpp -o solucao

COMO EXECUTAR:
-------------
Após compilar, execute com:

  Windows:  .\solucao
  Linux:    ./solução

COMO TESTAR COM ARQUIVO:
------------------------
Para testar com o arquivo de entrada fornecido, execute no terminal powershell:
Get-Content entrada_teste_final.txt | ./minirede > minha_saida.txt 
e depois compare a entrada_teste_final.txt com minha saída.txt para ver se não divergiu.

EXEMPLOS DE USO:
A NOTIFICAÇÃO usa uma fila FIFO, o primeiro que entra é o primeiro que sai, igual uma fila de banco.
Exemplo visual:
FRENTE → [FOLLOW from 1] → [LIKE from 1, post 10] ← FUNDO
GET_NOTIFICATIONS 2 10 → remove e imprime os dois
GET_NOTIFICATIONS 2 10 → fila vazia, imprime nada

O FEED mostra posts de quem você segue, ordenados por timestamp decrescente (mais recente primeiro). Em caso de empate no timestamp, o menor id vem primeiro.
Posts coletados:
  Post 100 - maria  - timestamp 50
  Post 101 - maria  - timestamp 80  ← empate de timestamp com post 90
  Post 90  - pedro  - timestamp 80  ← empate → menor id (90) vem depois? NÃO
  Post 120 - caio   - timestamp 120 ← mais recente, vem primeiro

Após ordenar (timestamp DESC, id ASC no empate):
  POST 120  timestamp=120
  POST 90   timestamp=80   id=90  ← empate: 90 < 101, vem primeiro
  POST 101  timestamp=80   id=101
  POST 100  timestamp=50

REQUISITOS
----------
- Compilador g++ instalado (MinGW no Windows)
- Sistema operacional: Windows, Linux ou macOS
- Extensão do C++ da Microsoft
ARQUIVOS
-------
minirede.cpp e minirede.h
=========================