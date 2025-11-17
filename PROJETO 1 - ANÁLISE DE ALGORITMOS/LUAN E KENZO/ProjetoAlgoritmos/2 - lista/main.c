#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

struct ListaEncadeada 
{
    int dado;
    struct ListaEncadeada *proximo;
};

typedef struct NoPilha {
    int val;
    struct NoPilha* prox;
} NoPilha;

typedef struct {
    NoPilha* topo;
} Pilha;

// Complexidade: Θ(n)
void imprime_reverso_rec(struct ListaEncadeada *no) 
{
    if (!no) return;
    imprime_reverso_rec(no->proximo);
    printf("%d ", no->dado);
}

struct ListaEncadeada* push_front(struct ListaEncadeada* head, int x) {
    struct ListaEncadeada* no = (struct ListaEncadeada*)malloc(sizeof(*no));
    no->dado = x;
    no->proximo = head;
    return no;
}

void imprime_normal(struct ListaEncadeada* head) {
    for (struct ListaEncadeada* p = head; p; p = p->proximo) {
        printf("%d ", p->dado);
    }
    printf("\n");
}


void pilha_init(Pilha* p) { p->topo = NULL; }

bool pilha_vazia(Pilha* p) { return p->topo == NULL; }

void empilhar(Pilha* p, int x) {
    NoPilha* n = (NoPilha*)malloc(sizeof(*n));
    n->val = x;
    n->prox = p->topo;
    p->topo = n;
}

int desempilhar(Pilha* p) {
    if (pilha_vazia(p)) { fprintf(stderr, "Pilha vazia!\n"); exit(1); }
    NoPilha* n = p->topo;
    int v = n->val;
    p->topo = n->prox;
    free(n);
    return v;
}

void pilha_clear(Pilha* p) {
    while (!pilha_vazia(p)) (void)desempilhar(p);
}

void imprime_reverso_pilha(struct ListaEncadeada* head) {
    Pilha p; pilha_init(&p);
    for (struct ListaEncadeada* cur = head; cur; cur = cur->proximo) {
        empilhar(&p, cur->dado);
    }
    while (!pilha_vazia(&p)) {
        printf("%d ", desempilhar(&p));
    }
    printf("\n");
    pilha_clear(&p);
}

int main(void) {
    /* Lista: 10 -> 20 -> 30 -> 40 */
    struct ListaEncadeada* lista = NULL;
    lista = push_front(lista, 40);
    lista = push_front(lista, 30);
    lista = push_front(lista, 20);
    lista = push_front(lista, 10);

    printf("Ordem normal:          ");
    imprime_normal(lista);

    printf("Reverso (recursivo):   ");
    imprime_reverso_rec(lista);
    printf("\n");

    printf("Reverso (com pilha):   ");
    imprime_reverso_pilha(lista);

    /* Liberar a lista */
    while (lista) {
        struct ListaEncadeada* tmp = lista->proximo;
        free(lista);
        lista = tmp;
    }
    return 0;
}