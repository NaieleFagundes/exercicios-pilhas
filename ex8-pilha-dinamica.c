#include <stdio.h>
#include <stdlib.h>

typedef struct no {
    int valor;
    struct no* prox;
} no;

typedef struct pilha {
    no* topo;
} Pilha;

Pilha inicializarPilha() {
    Pilha p;
    p.topo = NULL;
    return p;
}

int isEmpty(Pilha p){
    return p.topo == NULL;
}

Pilha push(Pilha p, int v){
    no* novo = (no*)malloc(sizeof(no));
    novo->valor = v;
    novo->prox = p.topo;
    p.topo = novo;
    return p;
}

Pilha pop(Pilha p, int* v, int* deuCerto){
    if (isEmpty(p)){
        *deuCerto = 0;
        return p;
    }
    no* temp = p.topo;
    *v = temp->valor;
    p.topo = temp->prox;
    free(temp);
    *deuCerto = 1;
    return p;    
}

void mostraPilha(Pilha p) {
    no* n = p.topo;
    printf("Elementos da pilha: ");
    while (n != NULL) {
        printf("%d ", n->valor);
        n = n->prox;
    }
    printf("\n");
}

Pilha invertePilha(Pilha p) {
    Pilha invertida = inicializarPilha();
    int valor, ok;
    Pilha copia = inicializarPilha();
    no* atual = p.topo;
    while (atual != NULL) {
        copia = push(copia, atual->valor);
        atual = atual->prox;
    }

    while (!isEmpty(copia)) {
        copia = pop(copia, &valor, &ok);
        if (ok) {
            invertida = push(invertida, valor);
        }
    }

    return invertida;
}

int maiorValor(Pilha p) {
    if (isEmpty(p)) return -1; 
    int maior = p.topo->valor;
    no* n = p.topo->prox;
    while (n != NULL) {
        if (n->valor > maior)
            maior = n->valor;
        n = n->prox;
    }
    return maior;
}

int saoIguais(Pilha p1, Pilha p2) {
    no* a = p1.topo;
    no* b = p2.topo;
    while (a != NULL && b != NULL) {
        if (a->valor != b->valor)
            return 0;
        a = a->prox;
        b = b->prox;
    }
    return a == NULL && b == NULL;
}

int main() {
    Pilha pilha1 = inicializarPilha();
    Pilha pilha2 = inicializarPilha();

    pilha1 = push(pilha1, 10);
    pilha1 = push(pilha1, 20);
    pilha1 = push(pilha1, 30);

    pilha2 = push(pilha2, 10);
    pilha2 = push(pilha2, 20);
    pilha2 = push(pilha2, 30);

    mostraPilha(pilha1);

    Pilha invertida = invertePilha(pilha1);
    printf("A pilha invertida:\n");
    mostraPilha(invertida);

    printf("Maior valor da pilha: %d \n", maiorValor(pilha1));

    if (saoIguais(pilha1, pilha2)){
        printf("As pilhas são iguais\n");
    }else {
        printf("As pilhas são diferentes\n");

    }
       
    return 0;
}