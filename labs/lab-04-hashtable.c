#include <stdio.h>
#include <stdlib.h>

#define tam_hash 11

typedef struct Celula{
  int valor;
  struct Celula* proximo;
}Celula;

typedef struct {
  Celula* inicio;
}Lista;

typedef struct {
  Lista* table[tam_hash];
}Hash;

Hash* start_hash(){
  Hash* hash = malloc(sizeof(Hash));
  for(int i = 0; i < tam_hash; i++){
    hash->table[i] = malloc(sizeof(Lista));
  }
  return hash;
}

Celula* start_celula(int valor){
    Celula* celula = malloc(sizeof(Celula));
    celula->proximo = NULL;
    celula->valor = valor;
    return celula;
}

void inserir_hash(Hash* hash, int valor){
    int hash_index = valor % tam_hash;
    Celula* nova = start_celula(valor);

    // obtem o inicio da lista do index do hash
    Lista* lista = hash->table[hash_index];
    if(lista->inicio == NULL){
        lista->inicio = nova;
    }
    //evitar colisao
    else{
        Celula* inicio = lista->inicio;
        lista->inicio = nova;
        nova->proximo = inicio;
    }
}

void remover_hash(Hash* hash, int valor){
    int hash_index = valor % tam_hash;
    
    Lista* lista = hash->table[hash_index];
    Celula* atual = lista->inicio;
    Celula* anterior = NULL;
    // obtem a celula procurada
    while(atual != NULL && atual->valor != valor){
        anterior = atual;
        atual = atual->proximo;
    }

    if(atual == NULL){
        return;
    }

    // caso seja o primeiro da fila
    if (anterior == NULL){
        lista->inicio = atual->proximo;
    } else{
        // proximo do anterior ao que quer remover é o próximo do que queremos remover
        anterior->proximo = atual->proximo;
    }
}

void imprimir(Hash* hash){
    printf("---------------------\n");
    for(int i = 0; i < tam_hash; i++){
        printf("%d -> ", i);
        Celula* atual = hash->table[i]->inicio;
        while (atual != NULL)
        {
            printf("%d ", atual->valor);
            atual = atual->proximo;
        }
        printf("\n");
    }
    printf("---------------------\n");
}

int main(void) {
  Hash* hash = start_hash();
  int valor;
  while(1){
    scanf("%d", &valor);
    if(valor == 0)
      break;
    inserir_hash(hash, valor);
  }
  imprimir(hash);
  while(1){
    scanf("%d", &valor);
    if(valor == 0)
      break;
    remover_hash(hash, valor);
  }
  imprimir(hash);
  return 0;
}