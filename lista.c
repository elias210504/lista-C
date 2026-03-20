#include <stdio.h>
#include <stdlib.h>

// Estrutura do nó
typedef struct No {
    int valor;
    struct No* prox;
} No;

// Inserir no início
No* inserirInicio(No* lista, int valor) {
    No* novo = (No*) malloc(sizeof(No));

    if (novo == NULL) {
        printf("Erro de memoria!\n");
        return lista;
    }

    novo->valor = valor;
    novo->prox = lista;

    return novo;
}

// Inserir no final
No* inserirFinal(No* lista, int valor) {
    No* novo = (No*) malloc(sizeof(No));

    if (novo == NULL) {
        printf("Erro de memoria!\n");
        return lista;
    }

    novo->valor = valor;
    novo->prox = NULL;

    if (lista == NULL)
        return novo;

    No* aux = lista;
    while (aux->prox != NULL)
        aux = aux->prox;

    aux->prox = novo;

    return lista;
}

// Inserir no meio (posição informada)
No* inserirMeio(No* lista, int valor, int pos) {
    if (pos <= 0)
        return inserirInicio(lista, valor);

    No* novo = (No*) malloc(sizeof(No));

    if (novo == NULL) {
        printf("Erro de memoria!\n");
        return lista;
    }

    novo->valor = valor;

    No* aux = lista;
    int i = 0;

    while (aux != NULL && i < pos - 1) {
        aux = aux->prox;
        i++;
    }

    if (aux == NULL) {
        printf("Posicao invalida! Inserindo no final.\n");
        return inserirFinal(lista, valor);
    }

    novo->prox = aux->prox;
    aux->prox = novo;

    return lista;
}

// Imprimir lista
void imprimir(No* lista) {
    No* aux = lista;

    while (aux != NULL) {
        printf("%d -> ", aux->valor);
        aux = aux->prox;
    }

    printf("NULL\n");
}

// Apagar elementos com valor específico
No* apagarElemento(No* lista, int valor) {
    No* aux = lista;
    No* anterior = NULL;

    while (aux != NULL) {
        if (aux->valor == valor) {
            if (anterior == NULL) {
                lista = aux->prox;
                free(aux);
                aux = lista;
            } else {
                anterior->prox = aux->prox;
                free(aux);
                aux = anterior->prox;
            }
        } else {
            anterior = aux;
            aux = aux->prox;
        }
    }

    return lista;
}

// Apagar lista inteira
No* apagarLista(No* lista) {
    No* aux;

    while (lista != NULL) {
        aux = lista;
        lista = lista->prox;
        free(aux);
    }

    return NULL;
}

// Programa principal
int main() {
    No* lista = NULL;
    int opcao, valor, pos;

    do {
        printf("\n--- MENU ---\n");
        printf("0 - Sair\n");
        printf("1 - Inserir no inicio\n");
        printf("2 - Inserir no final\n");
        printf("3 - Inserir no meio\n");
        printf("4 - Imprimir\n");
        printf("5 - Apagar elemento\n");
        printf("6 - Apagar lista\n");
        printf("Opcao: ");
        scanf("%d", &opcao);

        switch (opcao) {
            case 1:
                printf("Valor: ");
                scanf("%d", &valor);
                lista = inserirInicio(lista, valor);
                break;

            case 2:
                printf("Valor: ");
                scanf("%d", &valor);
                lista = inserirFinal(lista, valor);
                break;

            case 3:
                printf("Valor: ");
                scanf("%d", &valor);
                printf("Posicao: ");
                scanf("%d", &pos);
                lista = inserirMeio(lista, valor, pos);
                break;

            case 4:
                imprimir(lista);
                break;

            case 5:
                printf("Valor a remover: ");
                scanf("%d", &valor);
                lista = apagarElemento(lista, valor);
                break;

            case 6:
                lista = apagarLista(lista);
                printf("Lista apagada!\n");
                break;

            case 0:
                lista = apagarLista(lista);
                break;

            default:
                printf("Opcao invalida!\n");
        }

    } while (opcao != 0);

    return 0;
}