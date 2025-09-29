#include <stdio.h>
#include <stdlib.h>

typedef struct Vertice{
	int valor;
	struct Vertice* esq;
	struct Vertice* dir;
	struct Vertice* pai;
} Vertice;

typedef struct Arvore{
	Vertice* raiz;
	int qtde;
} Arvore;

void em_ordem(Vertice *raiz) {
    if (raiz == NULL){
        return;
    }

    em_ordem(raiz->esq);
    printf("%d ", raiz->valor);
    em_ordem(raiz->dir);
}

void pre_ordem(Vertice *raiz) {
        if (raiz == NULL){
        return;
    }

    printf("%d ", raiz->valor);
    pre_ordem(raiz->esq);
    pre_ordem(raiz->dir);
}

void pos_ordem(Vertice *raiz) {
        if (raiz == NULL){
        return;
    }

    pos_ordem(raiz->esq);
    pos_ordem(raiz->dir);
    printf("%d ", raiz->valor);
}

Vertice *cria_vertice(int valor){
	Vertice* novo = malloc(sizeof(Vertice));
	novo->dir = NULL;
	novo->esq = NULL;
	novo->pai = NULL;
	novo->valor = valor;
	
	return novo;
}

Arvore *cria_arvore(){
	Arvore* arvore = malloc(sizeof(Arvore));
	arvore->raiz = NULL;
	arvore->qtde = 0;

	return arvore;
}

void inserir(Arvore* arvore, int valor){
    Vertice* pai = NULL;
	Vertice* atual = arvore->raiz;

    Vertice* novo = cria_vertice(valor);

    if (atual == NULL){
        arvore->raiz = novo;
        return;
    }

    while(atual != NULL){
        pai = atual;
        if(valor > atual->valor){
            atual = atual->dir;
        } else if(valor < atual->valor){
            atual = atual->esq;
        }
    }

    if (valor > pai->valor){
        pai->dir = novo;
    } else if(valor < pai->valor){
        pai->esq = novo;
    }

    novo->pai = pai;
    arvore->qtde++;
}

int remover_vertice(Arvore* arvore, Vertice* vertice) {
    if(vertice == NULL){
        return 0;
    }

    int num_filhos = 0;
    if(vertice->dir != NULL && vertice->esq != NULL){
        num_filhos = 2;
    } else if(vertice->dir != NULL || vertice->esq != NULL){
        num_filhos = 1;
    }

    Vertice *pai = vertice->pai;
    if(num_filhos == 0){
        if(!pai){
            arvore->raiz = NULL;
        } else if (pai->esq == vertice){
            pai->esq = NULL;
        } else if(pai->dir == vertice){
            pai->dir = NULL;
        }
        free(vertice);
    } else if(num_filhos == 1){
        Vertice* filho = vertice->dir != NULL ? vertice->dir : vertice->esq;
        if(!pai){
            arvore->raiz = filho;
            filho->pai = NULL;
        } else {
            if (pai->dir == vertice){
                pai->dir = filho;
            } else{
                pai->esq = filho;
            }
            filho->pai = pai;
        }
        free(vertice);
    } else if(num_filhos == 2){

        // busca o predecessor
        Vertice* atual = vertice->esq;
        Vertice* procurado = NULL;
        while(atual != NULL){
            procurado = atual;
            atual = atual->dir;
        }

        vertice->valor = procurado->valor;

        remover_vertice(arvore, procurado);
    }
    arvore->qtde--;
    return 1;
}

Vertice *buscar_valor(Arvore* arvore, int valor){
	Vertice* atual = arvore->raiz;
	while(atual != NULL){
		if(valor < atual->valor){
			atual = atual->esq;
		}else if(valor > atual->valor){
			atual = atual->dir;
		}else{
			return atual;
		}
	}
	return NULL;
}


int main(void) {
	int dados[] = {5, 3, 7, 1, 8, 4, 6, 2, 9};
  	Arvore *arvore = cria_arvore();
  	
	for(int i = 0; i < 9; i++){
		inserir(arvore, dados[i]);
		// printf("Inseriu %d mostra em ordem -> ", dados[i]);
		// em_ordem(arvore->raiz);
		// printf("\n");
		printf("Inseriu %d mostra em pré-ordem -> ", dados[i]);
		pre_ordem(arvore->raiz);
		printf("\n");
		// printf("Inseriu %d mostra em pós-ordem -> ", dados[i]);
		// pos_ordem(arvore->raiz);
		// printf("\n");
	}

	for(int i = 0; i < 9; i++){
		Vertice *vertice = buscar_valor(arvore, dados[i]);
		if(vertice != NULL){
			remover_vertice(arvore, vertice);
		}
		// printf("Removeu %d mostra em ordem -> ", dados[i]);
		// em_ordem(arvore->raiz);
		// printf("\n");
		printf("Removeu %d mostra em pré-ordem -> ", dados[i]);
		pre_ordem(arvore->raiz);
		printf("\n");
		// printf("Removeu %d mostra em pós-ordem -> ", dados[i]);
		// pos_ordem(arvore->raiz);
		// printf("\n");
	}

	free(arvore);
		
    return 0;
}
