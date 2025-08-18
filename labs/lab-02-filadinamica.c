#include <stdio.h>
#include <stdlib.h>

typedef struct Celula{
    struct Celula *proximo;
    struct Celula *anterior;
    int valor;
} Celula;

typedef struct{
    Celula *head;
    Celula *tail;
    int quantidade;
} Queue;

Celula *cria_celula(int valor){
    Celula *celula = malloc(sizeof(Celula));
    celula->valor = valor;
    celula->proximo = NULL;
    celula->anterior = NULL;
    return celula;
}

Queue *cria_queue(){
    Queue *fila = malloc(sizeof(Queue));
    fila->quantidade = 0;
    fila->head = NULL;
    fila->tail = NULL;
    return fila;
}

void enqueue(Queue *fila, int valor){
    Celula *nova = cria_celula(valor);
    
    if(fila->quantidade == 0){
        fila->tail = nova;
        fila->head = nova;
    } else{
        nova->proximo = fila->tail;
        fila->tail->anterior = nova;
        fila->tail = nova; 
    }
    fila->quantidade++;
}

int dequeue(Queue *fila){
   if(fila->quantidade == 0) return -1;

   Celula *temp = fila->head;
   int valor = fila->head->valor;
   fila->head = fila->head->anterior;
   free(temp);
   fila->quantidade--;
   return valor;
}

void show(Queue *queue){
    Celula *atual = queue->head;
	while(atual!= NULL){
        printf("%d ", atual->valor);
        atual = atual->anterior;
    }
}

int main(void) {
	Queue *fila = cria_queue();
    int valores[] = {10,2,0,4,5,5,6,2,8,1,9};
    int val_size = sizeof(valores) / sizeof(int);

    printf("=== INSERINDO ELEMENTOS ===\n");
    for(int i = 0; i < val_size; i++){
        enqueue(fila, valores[i]);
        printf("Inserido %d: ", valores[i]);
        show(fila);
        printf("\n");
    }
    printf("\n=== REMOVENDO ELEMENTOS ===\n");
    for(int i = 0; i < val_size; i++){
        printf("Valor removido: %d, Fila restante: ", dequeue(fila));
        show(fila);
        printf("\n");
    }
	
	return 0;
}