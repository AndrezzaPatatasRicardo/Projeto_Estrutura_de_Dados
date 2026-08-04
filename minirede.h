#ifndef MINI_REDE_H
#define MINI_REDE_H
#include <string>
#include <iostream>

const int TAM_USERNAME = 50;
const int TAM_NOME     = 100;
const int TAM_TEXTO    = 280;
const int TAM_COMANDO  = 30;

struct NoLista {
    int      id;
    NoLista* prox;
};

struct Notificacao {
    int          tipo;
    int          fromuserId;
    int          postId;       // -1 se não se aplica
    int          comentarioId; // -1 se não se aplica
    Notificacao* prox;
};

struct Fila {
    Notificacao* head;
    Notificacao* tail;
};

struct Comentario {
    int          id;
    int          autorId;
    int          postId;
    std::string  texto;
    Comentario*  prox;
};

struct Post {
    int         id;
    int         autorId;
    int         timestamp;
    std::string texto;
    int         likes;
    NoLista*    curtidas;    // ids de quem curtiu
    Comentario* comentarios; // lista de comentários
};

struct NoPost {
    Post*   post;
    NoPost* prox;
};

struct PilhaPost {
    NoPost* topo; // push/pop no início
};

struct NoDeque {
    Post*     post;
    NoDeque*  prox;
    NoDeque*  ant;
};

struct Deque {
    NoDeque* frente;
    NoDeque* tras;
    int      tamanho;
};

struct Usuario {
    int         id;
    std::string username;
    std::string nomecompleto;
    NoLista*    following;
    NoPost*     posts;
    PilhaPost   pilhaRecentes; // pilha dos últimos posts
    Fila        notificacoes;
};

struct NoBST {
    Usuario* usuario;
    NoBST*   esq;
    NoBST*   dir;
};

struct BST {
    NoBST* raiz;
};

const int HASH_SIZE = 101;

struct EntradaHash {
    std::string  username;
    Usuario*     usuario;
    EntradaHash* prox;
};

struct HashTable {
    EntradaHash* buckets[HASH_SIZE];
};

struct MiniRede {
    BST       bst;
    HashTable hashUsuarios;
    NoPost*   todosOsPosts;
    Deque     timeline;       
};

// ── funções obrigatórias ─────────────────────────────────────
void inicializarMiniRede(MiniRede& rede);
void liberarMiniRede(MiniRede& rede);
void processarComandos(MiniRede& rede, std::istream& entrada, std::ostream& saida);

void cadastrarUsuario(MiniRede& rede, int id, const char username[], const char nomeCompleto[], std::ostream& saida);
void buscarUsuarioPorId(MiniRede& rede, int id, std::ostream& saida);
void buscarUsuarioPorUsername(MiniRede& rede, const char username[], std::ostream& saida);
void listarUsuarios(MiniRede& rede, std::ostream& saida);

void seguirUsuario(MiniRede& rede, int idSeguidor, int idSeguido, std::ostream& saida);
void listarSeguindo(MiniRede& rede, int idUsuario, std::ostream& saida);

void cadastrarPublicacao(MiniRede& rede, int idPost, int idAutor, int timestamp, const char texto[], std::ostream& saida);
void curtirPublicacao(MiniRede& rede, int idUsuario, int idPost, std::ostream& saida);
void removerPublicacao(MiniRede& rede, int idUsuario, int idPost, std::ostream& saida);

void consultarNotificacoes(MiniRede& rede, int idUsuario, int k, std::ostream& saida);
void gerarFeed(MiniRede& rede, int idUsuario, int k, std::ostream& saida);
void listarTopPosts(MiniRede& rede, int k, std::ostream& saida);

// ── funções opcionais ────────────────────────────────────────
void deixarDeSeguir(MiniRede& rede, int idSeguidor, int idSeguido, std::ostream& saida);
void comentarPublicacao(MiniRede& rede, int idComentario, int idUsuario, int idPost, const char texto[], std::ostream& saida);
void listarComentarios(MiniRede& rede, int idPost, std::ostream& saida);
void postsRecentes(MiniRede& rede, int idUsuario, int k, std::ostream& saida);
void timelineGlobal(MiniRede& rede, int k, std::ostream& saida);
void buscarPorPalavra(MiniRede& rede, const char palavra[], std::ostream& saida);

#endif