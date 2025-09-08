#include <stdio.h>
#include <stdlib.h>

#define LEN 10 

typedef struct {
	int valores[LEN];
	int qtde;
} heap;


int filho_esq(int pai){
	return pai*2 + 1;
}

int filho_dir(int pai){
	return pai * 2 + 2;
}

int pai(int filho){
	return (filho -1 ) / 2;
}

int ultimo_pai(heap *h){
	return (h->qtde / 2) - 1;
}   


void peneirar(heap *h, int pai){
	int maior = pai;
    int esq = filho_esq(pai);
    int dir = filho_dir(pai);

    // se o índice do filho da esquerda é maior que a quantidade
    // se o esquerdo é maior que o pai 
    if (esq < h->qtde && h->valores[esq] > h->valores[maior]){
        maior = esq; // nesse caso o maior é o esquerdo
    }

    // se o índice do filho da direita é maior que a quantidade
    // se o direito é maior que o pai
    if (dir < h->qtde && h->valores[dir] > h->valores[maior]){
        maior = dir;
    }

    // se o pai não é maior
    if (pai != maior){
        int temp_pai = h->valores[pai];
        h->valores[pai] = h->valores[maior];
        h->valores[maior] = temp_pai;
        peneirar(h, maior);
    }
}

// basicamente checa se o filho é maior que o pai, se for o filho troca
// de valor com o pai recursivamente
void peneirar_para_cima(heap *h, int filho_idx){
    
    if (filho_idx <= 0) return;
    int pai_idx = pai(filho_idx);

    // valor do filho maior do que o valor do pai
    if (h->valores[filho_idx] > h->valores[pai_idx]){
        int temp_pai = h->valores[pai_idx];
        h->valores[pai_idx] = h->valores[filho_idx];
        h->valores[filho_idx] = temp_pai;

        // peneira de novo para checar se tem algum pai maior
        peneirar_para_cima(h, pai_idx);
    }
}

heap* construir(heap* h){
	for(int i = 0; i < ultimo_pai(h); i--){
        peneirar(h, i);
    }
    return h;
}

void inserir(heap *h, int valor){
	if(h->qtde == 0){
        h->valores[0] = valor;
        h->qtde++;
        return;
    }
    
    h->valores[h->qtde] = valor;
    peneirar_para_cima(h, h->qtde);
    h->qtde++;
    
}

void remover(heap *h){
    if (h->qtde > 0){
        // troca o valor do primeiro pelo valor do último
        h->valores[0] = h->valores[h->qtde -1];
        h->qtde--;

        // checar se tem mais algum filho maior 
        // que o pai recursivamente e corrigir 
        if (h->qtde > 0){
            peneirar(h, 0);
        }
    }
}


void mostrar(heap *h){
	for(int i = 0; i < h->qtde; i++){
        printf("%d ", h->valores[i]);
    }
    printf("\n");
}



int main(void) {
	heap *h = malloc(sizeof(heap));
	h->qtde = 0;
	
	
	// TESTE 1: Inserção e visualização
	printf("--- TESTE 1: Inserção de elementos ---\n");
	
	for(int i = 1; i <= 10; i++){
		inserir(h, i);
		printf("Inserido %d: ", i);
		mostrar(h);
	}
	
	
	// TESTE 2: Remoção sucessiva
	printf("\n--- TESTE 2: Remoção de elementos ---\n");
	printf("Removendo em ordem de prioridade:\n");
	
	while(h->qtde > 0) {
		int max = h->valores[0];
		printf("Removendo máximo %d: ", max);
		remover(h);
		mostrar(h);
	}
	

	free(h);	
	return 0;
}