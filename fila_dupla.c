#include<stdio.h> // Entrada e Saída
#include<stdlib.h> // Alocação de memória

typedef struct no{
    int valor;
    struct no* prox;
} No;

void imprime_no(No* no_parametro){
    printf("Endereço %p\n", no_parametro);
    printf("Valor %d\n", no_parametro->valor);
    printf("Prox: %p\n", no_parametro->prox);
    printf("\n\n");
}

typedef struct {
    No* inicio;
    No* fim;
    int tam;
}Fila;

void imprime_fila(Fila* fila_parametro){
    printf("Inicio da Fila %p\n", fila_parametro->inicio);
    printf("Fim da Fila %p\n", fila_parametro->fim);
    printf("Tamanho da Fila %d\n\n", fila_parametro->tam);
}

void inicializar_fila(Fila* fila_parametro){
    fila_parametro->inicio = NULL;
    fila_parametro->fim = NULL;
    fila_parametro->tam = 0;
}

// Insere no início
int enqueue_front(Fila* fila_parametro, int x){
    // Criar novo No
    No* novoNo = malloc(sizeof(No));
    if(novoNo == NULL){ printf("Não foi possível criar um novo Nó\n");
        return 0;
    }
    // Preencher os valores
    novoNo->valor = x;
    novoNo->prox = fila_parametro->inicio; // aponta para o antigo primeiro

    // Atualizar os ponteiros da fila
    fila_parametro->inicio = novoNo;

    if(fila_parametro->tam == 0){
        fila_parametro->fim = novoNo; // único elemento: é início e fim
    }

    fila_parametro->tam = fila_parametro->tam+1;
    return 1;
}

// Insere no fim (é o antigo enqueue)
int enqueue_back(Fila* fila_parametro, int x){
    // Criar novo No
    No* novoNo = malloc(sizeof(No));
    if(novoNo == NULL){ printf("Não foi possível criar um novo Nó\n");
        return 0;
    }
    // Preencher os valores
    novoNo->valor = x;
    novoNo->prox = NULL;

    // Atualizar os ponteiros da fila
    if(fila_parametro->tam == 0){
        fila_parametro->inicio = novoNo;
    }else{
        fila_parametro->fim->prox = novoNo;
    }

    fila_parametro->fim = novoNo;

    fila_parametro->tam = fila_parametro->tam+1;
    return 1;
}

// Remove do início (é o antigo dequeue)
int dequeue_front(Fila* fila_parametro){
    if(fila_parametro->tam == 0){
        printf("Fila Vazia!\n");
        return 0;
    }

    No* vou_apagar = fila_parametro->inicio;
    fila_parametro->inicio = fila_parametro->inicio->prox;
    free(vou_apagar);

    if(fila_parametro->tam == 1){
        fila_parametro->fim = NULL;
    }

    fila_parametro->tam = fila_parametro->tam-1;
    return 1;
}

// Remove do fim
int dequeue_back(Fila* fila_parametro){
    if(fila_parametro->tam == 0){
        printf("Fila Vazia!\n");
        return 0;
    }

    No* vou_apagar = fila_parametro->fim;

    if(fila_parametro->tam == 1){
        fila_parametro->inicio = NULL;
        fila_parametro->fim = NULL;
    }else{
        // Procurar o penúltimo nó
        No* atual = fila_parametro->inicio;
        while(atual->prox != fila_parametro->fim){
            atual = atual->prox;
        }
        atual->prox = NULL;
        fila_parametro->fim = atual;
    }

    free(vou_apagar);
    fila_parametro->tam = fila_parametro->tam-1;
    return 1;
}

// Consulta o primeiro elemento
int front(Fila* fila_parametro){
    if(fila_parametro->tam == 0){
        return -1;
    }

    return fila_parametro->inicio->valor;
}

// Consulta o último elemento
int back(Fila* fila_parametro){
    if(fila_parametro->tam == 0){
        return -1;
    }

    return fila_parametro->fim->valor;
}

int main(){
    Fila fila_elevador;
    inicializar_fila(&fila_elevador);

    enqueue_back(&fila_elevador, 20);
    enqueue_back(&fila_elevador, 30);
    enqueue_front(&fila_elevador, 10);
    printf("Inicio %d, fim %d\n", front(&fila_elevador), back(&fila_elevador));

    dequeue_front(&fila_elevador);
    printf("Inicio %d, fim %d\n", front(&fila_elevador), back(&fila_elevador));

    dequeue_back(&fila_elevador);
    printf("Inicio %d, fim %d\n", front(&fila_elevador), back(&fila_elevador));

    dequeue_back(&fila_elevador);
    printf("Inicio %d, fim %d\n", front(&fila_elevador), back(&fila_elevador));

    return 0;
}
