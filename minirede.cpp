#include "minirede.h"
#include <cstring>

static unsigned int hashUsername(const char* u) {
    unsigned int h = 0;
    for (int i = 0; u[i]; i++) h = h * 31 + (unsigned char)u[i];
    return h % HASH_SIZE;
}

static void hashInserir(HashTable& ht, Usuario* u) {
    unsigned int idx = hashUsername(u->username.c_str());
    EntradaHash* e   = new EntradaHash;
    e->username      = u->username;
    e->usuario       = u;
    e->prox          = ht.buckets[idx];
    ht.buckets[idx]  = e;
}

static Usuario* hashBuscar(HashTable& ht, const char* username) {
    unsigned int idx = hashUsername(username);
    for (EntradaHash* e = ht.buckets[idx]; e; e = e->prox)
        if (e->username == username) return e->usuario;
    return nullptr;
}

static void hashRemoverEntrada(HashTable& ht, const char* username) {
    unsigned int idx = hashUsername(username);
    EntradaHash* e   = ht.buckets[idx];
    EntradaHash* ant = nullptr;
    while (e) {
        if (e->username == username) {
            if (ant) ant->prox = e->prox;
            else     ht.buckets[idx] = e->prox;
            delete e;
            return;
        }
        ant = e; e = e->prox;
    }
}

static void hashLiberar(HashTable& ht) {
    for (int i = 0; i < HASH_SIZE; i++) {
        EntradaHash* e = ht.buckets[i];
        while (e) { EntradaHash* t = e->prox; delete e; e = t; }
        ht.buckets[i] = nullptr;
    }
}


static NoBST* bstInserir(NoBST* no, Usuario* u) {
    if (!no) {
        NoBST* n = new NoBST; n->usuario = u; n->esq = n->dir = nullptr;
        return n;
    }
    if (u->id < no->usuario->id) no->esq = bstInserir(no->esq, u);
    else if (u->id > no->usuario->id) no->dir = bstInserir(no->dir, u);
    return no;
}

static Usuario* bstBuscar(NoBST* no, int id) {
    if (!no) return nullptr;
    if (id == no->usuario->id) return no->usuario;
    if (id <  no->usuario->id) return bstBuscar(no->esq, id);
    return bstBuscar(no->dir, id);
}

static void bstEmOrdem(NoBST* no, std::ostream& saida) {
    if (!no) return;
    bstEmOrdem(no->esq, saida);
    saida << "USER " << no->usuario->id << " "
          << no->usuario->username << " "
          << no->usuario->nomecompleto << "\n";
    bstEmOrdem(no->dir, saida);
}

static NoBST* bstMinimo(NoBST* no) {
    while (no->esq) no = no->esq;
    return no;
}

static NoBST* bstRemover(NoBST* no, int id) {
    if (!no) return nullptr;
    if (id < no->usuario->id) {
        no->esq = bstRemover(no->esq, id);
    } else if (id > no->usuario->id) {
        no->dir = bstRemover(no->dir, id);
    } else {
        if (!no->esq) { NoBST* t = no->dir; delete no; return t; }
        if (!no->dir) { NoBST* t = no->esq; delete no; return t; }
        NoBST* suc = bstMinimo(no->dir);
        no->usuario = suc->usuario;
        no->dir = bstRemover(no->dir, suc->usuario->id);
    }
    return no;
}

static void bstLiberar(NoBST* no) {
    if (!no) return;
    bstLiberar(no->esq);
    bstLiberar(no->dir);
    NoLista* f = no->usuario->following;
    while (f) { NoLista* t = f->prox; delete f; f = t; }
    NoPost* p = no->usuario->pilhaRecentes.topo;
    while (p) { NoPost* t = p->prox; delete p; p = t; }
    p = no->usuario->posts;
    while (p) { NoPost* t = p->prox; delete p; p = t; }
    Notificacao* n = no->usuario->notificacoes.head;
    while (n) { Notificacao* t = n->prox; delete n; n = t; }
    delete no->usuario;
    delete no;
}


static bool noListaContem(NoLista* l, int id) {
    for (; l; l = l->prox) if (l->id == id) return true;
    return false;
}

static void noListaInserir(NoLista*& l, int id) {
    NoLista* n = new NoLista; n->id = id; n->prox = l; l = n;
}

static void noListaRemover(NoLista*& l, int id) {
    NoLista* cur = l, *ant = nullptr;
    while (cur) {
        if (cur->id == id) {
            if (ant) ant->prox = cur->prox; else l = cur->prox;
            delete cur; return;
        }
        ant = cur; cur = cur->prox;
    }
}

static Post* buscarPost(NoPost* l, int id) {
    for (; l; l = l->prox) if (l->post->id == id) return l->post;
    return nullptr;
}

static void inserirNoPost(NoPost*& l, Post* p) {
    NoPost* n = new NoPost; n->post = p; n->prox = l; l = n;
}

static void removerNoPost(NoPost*& l, int id) {
    NoPost* cur = l, *ant = nullptr;
    while (cur) {
        if (cur->post->id == id) {
            if (ant) ant->prox = cur->prox; else l = cur->prox;
            delete cur; return;
        }
        ant = cur; cur = cur->prox;
    }
}

static int contarPosts(NoPost* l) {
    int c = 0; for (; l; l = l->prox) c++; return c;
}


static void pilhaPush(PilhaPost& p, Post* post) {
    NoPost* n = new NoPost; n->post = post; n->prox = p.topo; p.topo = n;
}

static void pilhaRemover(PilhaPost& p, int idPost) {
    removerNoPost(p.topo, idPost);
}


static void dequeInserirFrente(Deque& d, Post* post) {
    NoDeque* n = new NoDeque;
    n->post = post; n->ant = nullptr; n->prox = d.frente;
    if (d.frente) d.frente->ant = n; else d.tras = n;
    d.frente = n;
    d.tamanho++;
}

static void dequeRemover(Deque& d, int idPost) {
    for (NoDeque* n = d.frente; n; n = n->prox) {
        if (n->post->id == idPost) {
            if (n->ant)  n->ant->prox = n->prox; else d.frente = n->prox;
            if (n->prox) n->prox->ant = n->ant;  else d.tras   = n->ant;
            delete n;
            d.tamanho--;
            return;
        }
    }
}

static void dequeLiberar(Deque& d) {
    NoDeque* n = d.frente;
    while (n) { NoDeque* t = n->prox; delete n; n = t; }
    d.frente = d.tras = nullptr; d.tamanho = 0;
}


static void enfileirar(Fila& f, int tipo, int fromId, int postId, int comentarioId) {
    Notificacao* n = new Notificacao;
    n->tipo = tipo; n->fromuserId = fromId;
    n->postId = postId; n->comentarioId = comentarioId; n->prox = nullptr;
    if (!f.tail) f.head = f.tail = n;
    else { f.tail->prox = n; f.tail = n; }
}

static Notificacao* desenfileirar(Fila& f) {
    if (!f.head) return nullptr;
    Notificacao* n = f.head;
    f.head = f.head->prox;
    if (!f.head) f.tail = nullptr;
    n->prox = nullptr;
    return n;
}


static Comentario* buscarComentario(Post* p, int idComentario) {
    for (Comentario* c = p->comentarios; c; c = c->prox)
        if (c->id == idComentario) return c;
    return nullptr;
}

static void liberarComentarios(Comentario* c) {
    while (c) { Comentario* t = c->prox; delete c; c = t; }
}

static void liberarTodosPosts(NoPost* l) {
    while (l) {
        NoLista* c = l->post->curtidas;
        while (c) { NoLista* t = c->prox; delete c; c = t; }
        liberarComentarios(l->post->comentarios);
        delete l->post;
        NoPost* t = l->prox; delete l; l = t;
    }
}

static void ordenarFeed(Post** a, int n) {
    for (int i = 1; i < n; i++) {
        Post* k = a[i]; int j = i-1;
        while (j >= 0 && (a[j]->timestamp < k->timestamp ||
               (a[j]->timestamp == k->timestamp && a[j]->id < k->id)))
            { a[j+1] = a[j]; j--; }
        a[j+1] = k;
    }
}

static void ordenarTopPosts(Post** a, int n) {
    for (int i = 1; i < n; i++) {
        Post* k = a[i]; int j = i-1;
        while (j >= 0 && (a[j]->likes < k->likes ||
               (a[j]->likes == k->likes && a[j]->id < k->id)))
            { a[j+1] = a[j]; j--; }
        a[j+1] = k;
    }
}

void inicializarMiniRede(MiniRede& rede) {
    rede.bst.raiz     = nullptr;
    rede.todosOsPosts = nullptr;
    for (int i = 0; i < HASH_SIZE; i++) rede.hashUsuarios.buckets[i] = nullptr;
    rede.timeline.frente = rede.timeline.tras = nullptr;
    rede.timeline.tamanho = 0;
}

void liberarMiniRede(MiniRede& rede) {
    dequeLiberar(rede.timeline);
    liberarTodosPosts(rede.todosOsPosts);
    rede.todosOsPosts = nullptr;
    bstLiberar(rede.bst.raiz);
    rede.bst.raiz = nullptr;
    hashLiberar(rede.hashUsuarios);
}

void processarComandos(MiniRede& rede, std::istream& entrada, std::ostream& saida) {
    char cmd[TAM_COMANDO];
    while (entrada >> cmd) {
        if (strcmp(cmd, "END") == 0) break;

        if (strcmp(cmd, "ADD_USER") == 0) {
            int id; char u[TAM_USERNAME], n[TAM_NOME];
            entrada >> id >> u >> n;
            cadastrarUsuario(rede, id, u, n, saida);

        } else if (strcmp(cmd, "FIND_USER") == 0) {
            int id; entrada >> id;
            buscarUsuarioPorId(rede, id, saida);

        } else if (strcmp(cmd, "FIND_USERNAME") == 0) {
            char u[TAM_USERNAME]; entrada >> u;
            buscarUsuarioPorUsername(rede, u, saida);

        } else if (strcmp(cmd, "LIST_USERS") == 0) {
            listarUsuarios(rede, saida);

        } else if (strcmp(cmd, "FOLLOW") == 0) {
            int a, b; entrada >> a >> b;
            seguirUsuario(rede, a, b, saida);

        } else if (strcmp(cmd, "UNFOLLOW") == 0) {
            int a, b; entrada >> a >> b;
            deixarDeSeguir(rede, a, b, saida);

        } else if (strcmp(cmd, "LIST_FOLLOWING") == 0) {
            int id; entrada >> id;
            listarSeguindo(rede, id, saida);

        } else if (strcmp(cmd, "ADD_POST") == 0) {
            int pid, aid, ts; char txt[TAM_TEXTO];
            entrada >> pid >> aid >> ts >> txt;
            cadastrarPublicacao(rede, pid, aid, ts, txt, saida);

        } else if (strcmp(cmd, "REMOVE_POST") == 0) {
            int uid, pid; entrada >> uid >> pid;
            removerPublicacao(rede, uid, pid, saida);

        } else if (strcmp(cmd, "LIKE") == 0) {
            int uid, pid; entrada >> uid >> pid;
            curtirPublicacao(rede, uid, pid, saida);

        } else if (strcmp(cmd, "COMMENT") == 0) {
            int cid, uid, pid; char txt[TAM_TEXTO];
            entrada >> cid >> uid >> pid >> txt;
            comentarPublicacao(rede, cid, uid, pid, txt, saida);

        } else if (strcmp(cmd, "LIST_COMMENTS") == 0) {
            int pid; entrada >> pid;
            listarComentarios(rede, pid, saida);

        } else if (strcmp(cmd, "GET_NOTIFICATIONS") == 0) {
            int uid, k; entrada >> uid >> k;
            consultarNotificacoes(rede, uid, k, saida);

        } else if (strcmp(cmd, "FEED") == 0) {
            int uid, k; entrada >> uid >> k;
            gerarFeed(rede, uid, k, saida);

        } else if (strcmp(cmd, "TOP_POSTS") == 0) {
            int k; entrada >> k;
            listarTopPosts(rede, k, saida);

        } else if (strcmp(cmd, "RECENT_POSTS") == 0) {
            int uid, k; entrada >> uid >> k;
            postsRecentes(rede, uid, k, saida);

        } else if (strcmp(cmd, "TIMELINE") == 0) {
            int k; entrada >> k;
            timelineGlobal(rede, k, saida);

        } else if (strcmp(cmd, "SEARCH_POSTS") == 0) {
            char palavra[TAM_TEXTO]; entrada >> palavra;
            buscarPorPalavra(rede, palavra, saida);

        } else {
            saida << "ERROR INVALID_COMMAND\n";
        }
    }
}


void cadastrarUsuario(MiniRede& rede, int id, const char username[], const char nomeCompleto[], std::ostream& saida) {
    if (bstBuscar(rede.bst.raiz, id) || hashBuscar(rede.hashUsuarios, username)) {
        saida << "ERROR USER_EXISTS\n"; return;
    }
    Usuario* u = new Usuario;
    u->id = id; u->username = username; u->nomecompleto = nomeCompleto;
    u->following = nullptr; u->posts = nullptr;
    u->pilhaRecentes.topo = nullptr;
    u->notificacoes.head  = u->notificacoes.tail = nullptr;
    rede.bst.raiz = bstInserir(rede.bst.raiz, u);
    hashInserir(rede.hashUsuarios, u);
    saida << "USER_ADDED\n";
}

void buscarUsuarioPorId(MiniRede& rede, int id, std::ostream& saida) {
    Usuario* u = bstBuscar(rede.bst.raiz, id);
    if (!u) { saida << "ERROR USER_NOT_FOUND\n"; return; }
    saida << "USER " << u->id << " " << u->username << " " << u->nomecompleto << "\n";
}

void buscarUsuarioPorUsername(MiniRede& rede, const char username[], std::ostream& saida) {
    Usuario* u = hashBuscar(rede.hashUsuarios, username);
    if (!u) { saida << "ERROR USER_NOT_FOUND\n"; return; }
    saida << "USER " << u->id << " " << u->username << " " << u->nomecompleto << "\n";
}

void listarUsuarios(MiniRede& rede, std::ostream& saida) {
    saida << "USERS_BEGIN\n";
    bstEmOrdem(rede.bst.raiz, saida);
    saida << "USERS_END\n";
}

static void listarFollowingOrdenado(NoLista* l, MiniRede& rede, std::ostream& saida) {
    int n = 0;
    for (NoLista* p = l; p; p = p->prox) n++;
    if (n == 0) return;
    int* ids = new int[n]; int i = 0;
    for (NoLista* p = l; p; p = p->prox) ids[i++] = p->id;
    for (int a = 1; a < n; a++) { int k = ids[a], b = a-1;
        while (b >= 0 && ids[b] > k) { ids[b+1] = ids[b]; b--; } ids[b+1] = k; }
    for (int a = 0; a < n; a++) {
        Usuario* u = bstBuscar(rede.bst.raiz, ids[a]);
        if (u) saida << "USER " << u->id << " " << u->username << " " << u->nomecompleto << "\n";
    }
    delete[] ids;
}

void seguirUsuario(MiniRede& rede, int idSeguidor, int idSeguido, std::ostream& saida) {
    Usuario* seguidor = bstBuscar(rede.bst.raiz, idSeguidor);
    Usuario* seguido  = bstBuscar(rede.bst.raiz, idSeguido);
    if (!seguidor || !seguido) { saida << "ERROR USER_NOT_FOUND\n"; return; }
    if (idSeguidor == idSeguido) { saida << "ERROR CANNOT_FOLLOW_SELF\n"; return; }
    if (noListaContem(seguidor->following, idSeguido)) { saida << "ERROR ALREADY_FOLLOWING\n"; return; }
    noListaInserir(seguidor->following, idSeguido);
    enfileirar(seguido->notificacoes, 0, idSeguidor, -1, -1);
    saida << "FOLLOWED\n";
}

void deixarDeSeguir(MiniRede& rede, int idSeguidor, int idSeguido, std::ostream& saida) {
    Usuario* seguidor = bstBuscar(rede.bst.raiz, idSeguidor);
    Usuario* seguido  = bstBuscar(rede.bst.raiz, idSeguido);
    if (!seguidor || !seguido) { saida << "ERROR USER_NOT_FOUND\n"; return; }
    if (idSeguidor == idSeguido) { saida << "ERROR CANNOT_UNFOLLOW_SELF\n"; return; }
    if (!noListaContem(seguidor->following, idSeguido)) { saida << "ERROR NOT_FOLLOWING\n"; return; }
    noListaRemover(seguidor->following, idSeguido);
    saida << "UNFOLLOWED\n";
}

void listarSeguindo(MiniRede& rede, int idUsuario, std::ostream& saida) {
    Usuario* u = bstBuscar(rede.bst.raiz, idUsuario);
    if (!u) { saida << "ERROR USER_NOT_FOUND\n"; return; }
    saida << "FOLLOWING_BEGIN\n";
    listarFollowingOrdenado(u->following, rede, saida);
    saida << "FOLLOWING_END\n";
}


void cadastrarPublicacao(MiniRede& rede, int idPost, int idAutor, int timestamp, const char texto[], std::ostream& saida) {
    Usuario* autor = bstBuscar(rede.bst.raiz, idAutor);
    if (!autor) { saida << "ERROR USER_NOT_FOUND\n"; return; }
    if (buscarPost(rede.todosOsPosts, idPost)) { saida << "ERROR POST_EXISTS\n"; return; }

    Post* p = new Post;
    p->id = idPost; p->autorId = idAutor; p->timestamp = timestamp;
    p->texto = texto; p->likes = 0; p->curtidas = nullptr; p->comentarios = nullptr;

    inserirNoPost(rede.todosOsPosts, p);
    inserirNoPost(autor->posts, p);
    pilhaPush(autor->pilhaRecentes, p);
    dequeInserirFrente(rede.timeline, p);
    saida << "POST_ADDED\n";
}

void removerPublicacao(MiniRede& rede, int idUsuario, int idPost, std::ostream& saida) {
    Usuario* u = bstBuscar(rede.bst.raiz, idUsuario);
    if (!u) { saida << "ERROR USER_NOT_FOUND\n"; return; }
    Post* p = buscarPost(rede.todosOsPosts, idPost);
    if (!p) { saida << "ERROR POST_NOT_FOUND\n"; return; }
    if (p->autorId != idUsuario) { saida << "ERROR NOT_OWNER\n"; return; }

    removerNoPost(rede.todosOsPosts, idPost);
    removerNoPost(u->posts, idPost);
    pilhaRemover(u->pilhaRecentes, idPost);
    dequeRemover(rede.timeline, idPost);

    NoLista* c = p->curtidas;
    while (c) { NoLista* t = c->prox; delete c; c = t; }
    liberarComentarios(p->comentarios);
    delete p;
    saida << "POST_REMOVED\n";
}

void curtirPublicacao(MiniRede& rede, int idUsuario, int idPost, std::ostream& saida) {
    Usuario* u = bstBuscar(rede.bst.raiz, idUsuario);
    if (!u) { saida << "ERROR USER_NOT_FOUND\n"; return; }
    Post* p = buscarPost(rede.todosOsPosts, idPost);
    if (!p) { saida << "ERROR POST_NOT_FOUND\n"; return; }
    if (noListaContem(p->curtidas, idUsuario)) { saida << "ERROR ALREADY_LIKED\n"; return; }
    noListaInserir(p->curtidas, idUsuario);
    p->likes++;
    Usuario* autor = bstBuscar(rede.bst.raiz, p->autorId);
    if (autor) enfileirar(autor->notificacoes, 1, idUsuario, idPost, -1);
    saida << "LIKED\n";
}


void comentarPublicacao(MiniRede& rede, int idComentario, int idUsuario, int idPost, const char texto[], std::ostream& saida) {
    Usuario* u = bstBuscar(rede.bst.raiz, idUsuario);
    if (!u) { saida << "ERROR USER_NOT_FOUND\n"; return; }
    Post* p = buscarPost(rede.todosOsPosts, idPost);
    if (!p) { saida << "ERROR POST_NOT_FOUND\n"; return; }
    if (buscarComentario(p, idComentario)) { saida << "ERROR COMMENT_EXISTS\n"; return; }

    Comentario* c = new Comentario;
    c->id = idComentario; c->autorId = idUsuario;
    c->postId = idPost; c->texto = texto; c->prox = nullptr;

    if (!p->comentarios) {
        p->comentarios = c;
    } else {
        Comentario* cur = p->comentarios;
        while (cur->prox) cur = cur->prox;
        cur->prox = c;
    }

    Usuario* autor = bstBuscar(rede.bst.raiz, p->autorId);
    if (autor && autor->id != idUsuario)
        enfileirar(autor->notificacoes, 2, idUsuario, idPost, idComentario);
    saida << "COMMENT_ADDED\n";
}

void listarComentarios(MiniRede& rede, int idPost, std::ostream& saida) {
    Post* p = buscarPost(rede.todosOsPosts, idPost);
    if (!p) { saida << "ERROR POST_NOT_FOUND\n"; return; }
    saida << "COMMENTS_BEGIN\n";
    for (Comentario* c = p->comentarios; c; c = c->prox)
        saida << "COMMENT " << c->id << " " << c->autorId << " " << c->texto << "\n";
    saida << "COMMENTS_END\n";
}


void consultarNotificacoes(MiniRede& rede, int idUsuario, int k, std::ostream& saida) {
    Usuario* u = bstBuscar(rede.bst.raiz, idUsuario);
    if (!u) { saida << "ERROR USER_NOT_FOUND\n"; return; }
    saida << "NOTIFICATIONS_BEGIN\n";
    for (int i = 0; i < k; i++) {
        if (!u->notificacoes.head) break;
        Notificacao* n = desenfileirar(u->notificacoes);
        if (n->tipo == 0)
            saida << "NOTIFICATION FOLLOW " << n->fromuserId << "\n";
        else if (n->tipo == 1)
            saida << "NOTIFICATION LIKE " << n->fromuserId << " " << n->postId << "\n";
        else
            saida << "NOTIFICATION COMMENT " << n->fromuserId << " " << n->postId << " " << n->comentarioId << "\n";
        delete n;
    }
    saida << "NOTIFICATIONS_END\n";
}

void gerarFeed(MiniRede& rede, int idUsuario, int k, std::ostream& saida) {
    Usuario* u = bstBuscar(rede.bst.raiz, idUsuario);
    if (!u) { saida << "ERROR USER_NOT_FOUND\n"; return; }

    int total = 0;
    for (NoLista* f = u->following; f; f = f->prox) {
        Usuario* s = bstBuscar(rede.bst.raiz, f->id);
        if (s) total += contarPosts(s->posts);
    }

    Post** arr = new Post*[total > 0 ? total : 1];
    int idx = 0;
    for (NoLista* f = u->following; f; f = f->prox) {
        Usuario* s = bstBuscar(rede.bst.raiz, f->id);
        if (s) for (NoPost* p = s->posts; p; p = p->prox) arr[idx++] = p->post;
    }

    ordenarFeed(arr, total);
    saida << "FEED_BEGIN\n";
    int exibir = total < k ? total : k;
    for (int i = 0; i < exibir; i++)
        saida << "POST " << arr[i]->id << " " << arr[i]->autorId << " "
              << arr[i]->timestamp << " " << arr[i]->likes << " " << arr[i]->texto << "\n";
    saida << "FEED_END\n";
    delete[] arr;
}

void listarTopPosts(MiniRede& rede, int k, std::ostream& saida) {
    int total = contarPosts(rede.todosOsPosts);
    Post** arr = new Post*[total > 0 ? total : 1];
    int idx = 0;
    for (NoPost* n = rede.todosOsPosts; n; n = n->prox) arr[idx++] = n->post;
    ordenarTopPosts(arr, total);
    saida << "TOP_POSTS_BEGIN\n";
    int exibir = total < k ? total : k;
    for (int i = 0; i < exibir; i++)
        saida << "POST " << arr[i]->id << " " << arr[i]->autorId << " "
              << arr[i]->timestamp << " " << arr[i]->likes << " " << arr[i]->texto << "\n";
    saida << "TOP_POSTS_END\n";
    delete[] arr;
}

void postsRecentes(MiniRede& rede, int idUsuario, int k, std::ostream& saida) {
    Usuario* u = bstBuscar(rede.bst.raiz, idUsuario);
    if (!u) { saida << "ERROR USER_NOT_FOUND\n"; return; }
    saida << "RECENT_POSTS_BEGIN\n";
    int i = 0;
    for (NoPost* n = u->pilhaRecentes.topo; n && i < k; n = n->prox, i++)
        saida << "POST " << n->post->id << " " << n->post->autorId << " "
              << n->post->timestamp << " " << n->post->likes << " " << n->post->texto << "\n";
    saida << "RECENT_POSTS_END\n";
}

void timelineGlobal(MiniRede& rede, int k, std::ostream& saida) {
    saida << "TIMELINE_BEGIN\n";
    int i = 0;
    for (NoDeque* n = rede.timeline.frente; n && i < k; n = n->prox, i++)
        saida << "POST " << n->post->id << " " << n->post->autorId << " "
              << n->post->timestamp << " " << n->post->likes << " " << n->post->texto << "\n";
    saida << "TIMELINE_END\n";
}

void buscarPorPalavra(MiniRede& rede, const char palavra[], std::ostream& saida) {
    saida << "SEARCH_BEGIN\n";
    for (NoPost* n = rede.todosOsPosts; n; n = n->prox)
        if (n->post->texto.find(palavra) != std::string::npos)
            saida << "POST " << n->post->id << " " << n->post->autorId << " "
                  << n->post->timestamp << " " << n->post->likes << " " << n->post->texto << "\n";
    saida << "SEARCH_END\n";
}
