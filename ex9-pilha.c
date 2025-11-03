#include <stdio.h>
#include <stdlib.h>

typedef struct no {
    int placa;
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

Pilha estacionarCarro(Pilha p, int placa) {
    no* novo = (no*)malloc(sizeof(no));
    novo->placa = placa;
    novo->prox = p.topo;
    p.topo = novo;
    return p;
}

int carroEstacionado(Pilha p, int placa) {
    no* atual = p.topo;
    while (atual != NULL) {
        if (atual->placa == placa)
            return 1;
        atual = atual->prox;
    }
    return 0;
}

void ordemRemocao(Pilha p, int placa) {
    no* c_atual = p.topo;
    Pilha aux = inicializarPilha();
    int encontrado = 0;

    while (c_atual != NULL) {
        aux = estacionarCarro(aux, c_atual->placa);
        if (c_atual->placa == placa) {
            encontrado = 1;
            break;
        }
        c_atual = c_atual->prox;
    }

    if (!encontrado) {
        printf("Carro com a placa %d não está estacionado.\n", placa);
        return;
    }

    printf("Para o carro %d sair, remova os seguintes carros:\n", placa);
    no* n = aux.topo;
    while (n != NULL) {
        printf("%d ", n->placa);
        n = n->prox;
    }
    printf("\n");
}

int main() {
    Pilha rua = inicializarPilha();

    rua = estacionarCarro(rua, 1020);
    rua = estacionarCarro(rua, 1030);
    rua = estacionarCarro(rua, 1040);
    rua = estacionarCarro(rua, 1050);

    int placa = 1020;

    if (carroEstacionado(rua, placa)) {
        ordemRemocao(rua, placa);
        
    } else {
        printf("Carro %d não está na rua.\n", placa);
    }

    return 0;
}