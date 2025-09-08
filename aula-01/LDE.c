#include <stdio.h>
#include <stdlib.h>

typedef struct Node {
    int valor;
    struct Node* proximo;
} Node;

typedef struct LDE {
    Node* inicio;
    int tamanho;
} LDE;

LDE* criar(){
    LDE* lde = malloc(sizeof(LDE));
    lde->tamanho = 0;
    lde->inicio = NULL;
    return lde;
}

void inserir_ordenado(LDE* lde, int valor){
    Node* novo = malloc(sizeof(novo));
    novo->valor = valor;
    novo->proximo = NULL;

    Node* anterior = NULL; 
    Node* atual = lde->inicio;
    for(; atual != NULL && atual->valor < valor ; anterior = atual, atual = atual->proximo);

    if (anterior == NULL){
        novo->proximo = lde->inicio;
        lde->inicio = novo;
    }
    else{
        anterior->proximo = novo;
        novo->proximo = atual;
    }
    lde->tamanho++;
}

void remover(LDE* lde, int index){
    Node* anterior = NULL;
    Node* atual = lde->inicio;
    int i;


    for(i = 0; i != index ; anterior = atual, atual = atual->proximo, i++);

    // index = 0
    if(anterior == NULL) {
        // NULL, atual.prox, atual.prox.prox
        lde->inicio = atual->proximo;
        free(atual);
    } else {
        anterior->proximo = atual->proximo;
        free(atual);
    }

        // atual = atual->proximo->proximo;
    
    lde->tamanho--;
}

Node* buscar(LDE* lde, int index){
    int i = 0;
    for(Node* atual = lde->inicio; atual != NULL; atual = atual->proximo){
        if(i == index){
            return atual;
        }
        i++;
    }
}

void mostrar_lista(LDE* lde){
    int i = 0;
    printf("Tamanho da lista: %d", lde->tamanho);
    for(Node* atual = lde->inicio; atual != NULL; atual = atual->proximo ){
        printf("\nIndex: %d, Valor: %d ", i, atual->valor);
        i++;
    }
}

Node* proximo(Node* node){
    return node->proximo;
}

int tamanho(LDE* lde){
    return lde->tamanho;
}

Node* primeiro(LDE* lde){
    return lde->inicio;
}

int main(){
    LDE* lde = criar();
    inserir_ordenado(lde, 10);
    inserir_ordenado(lde, 1);
    inserir_ordenado(lde, 17);

    remover(lde, 1);
    
    mostrar_lista(lde);
    return 0;
}