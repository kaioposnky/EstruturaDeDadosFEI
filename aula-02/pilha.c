#include <stdio.h>

#define CAP 10

typedef struct{
    int dados[CAP];
    int topo;
} Pilha;

void push(Pilha* pilha, int valor){
    if(pilha->topo < CAP){
        pilha->dados[pilha->topo++] = valor;
    }
}

int pop(Pilha* pilha){
    if (pilha->topo > 0){
        return pilha->dados[pilha->topo--];
    }
    return -1;
}

void imprimir(Pilha* pilha){
    printf("\nBASE -> ");
    for(int i = 0; i < pilha->topo; i++){
        printf("%d ", pilha->dados[i]);
    }
    printf("<- TOPO");
}

int main(){
    Pilha pilha;
    Pilha* pnt_pilha = &pilha;
    pnt_pilha->topo = 0;
    int val[] = {5,3,2,6,8,4,3,2,1,7};
    int len_val = sizeof(val) / sizeof(int);

    for(int i = 0; i < len_val; i++){
        push(pnt_pilha, val[i]);
        imprimir(pnt_pilha);
    }

    for(int i = 0; i < len_val; i++){
        int val_removido = pop(pnt_pilha);
        printf("\nValor removido: %d", val_removido);
        imprimir(pnt_pilha);
    }
    printf("\n");
    return 0;
}