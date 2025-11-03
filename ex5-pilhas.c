#include <stdio.h>
#include <stdlib.h>
#define MAX 10

typedef struct pilha {
    int topo;
    int vetor[MAX];
} Pilha;

Pilha inicializarPilha(Pilha p) {
    p.topo = -1;
    return p;
}

int isEmpty(Pilha p){
    if (p.topo == -1)
        return 1;
    else
        return 0;
}

int isFull(Pilha p){
    if (p.topo == MAX)
        return 1;
    else
        return 0;
}

Pilha push(Pilha p, int v, int* deuCerto){
    if (isFull(p))
        *deuCerto = 0;
    else {
        p.vetor[p.topo] = v;
        p.topo++;
        *deuCerto = 1;
    }

    return p;
}

Pilha pop(Pilha p, int* v, int* deuCerto){
    if (isEmpty(p))
        *deuCerto = 0;
    else {
        p.topo--;
        *v = p.vetor[p.topo];
        *deuCerto = 1;
    }

    return p;
}

int pegarTopo(Pilha p, int* topo){
    if (isEmpty(p))
        return 0;
    else {
        *topo = p.vetor[p.topo-1];
        return 1;
    }
}


int main()
{
    Pilha a;
    int i, escolha, num;
    int empilhar;
    a = inicializarPilha(a);


    for (i = 0; i < 11; i++){
        printf ("\n ----- Digite o que deseja fazer: ----- \n");
        printf ("\n 1 - Empilhar\n");
        printf ("\n 2 - Desempilhar\n");
        printf ("\n 3 - Verificar se está vazia\n");
        printf ("\n 4 - Verificar se está cheia\n");
        printf ("\n 0 - Sair\n");
        scanf ("\n %d", &escolha);
        switch (escolha) {
            case 1:
                printf("\nDigite o número para empilhar: \n");
                scanf ("%d", &num);
                a = push(a, num, &empilhar);
                if (empilhar){
                    printf("Valor %d empilhado \n", num);
                } else {
                    printf("Erro! Pilha cheia \n");
                }
                break;
            case 2:
                printf("\nDigite o número para desempilhar: \n");
                scanf ("%d", &num);
                a = pop(a, &num, &empilhar);
                if (empilhar){
                    printf("Valor %d desempilhado \n", num);
                } else {
                    printf("Erro! Pilha vazia \n");
                }
                break;
            case 3:
                printf ("Verfificando se a pilha está vazia...\n");
                if (isEmpty(a))
                    printf("A pilha está vazia.\n");
                else
                    printf("A pilha NÃO está vazia.\n");
                break;
            case 4:
                printf ("Verfificando se a pilha está cheia...\n");
                if (isFull(a))
                    printf("A pilha está cheia.\n");
                else
                    printf("A pilha NÃO está cheia.\n");
                break;
            case 0:
                printf ("\nEncerrando...\n");
                exit (0);
                break;
            default:
                printf ("Opção inválida");
        }
    }

    return 0;
}