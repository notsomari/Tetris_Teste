#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_PEÇAS 5  


typedef struct {
    char nome; 
    int id;    
} Peca;


typedef struct {
    Peca fila[MAX_PEÇAS];
    int frente;
    int tras;
    int tamanho;
} FilaPecas;


Peca gerarPeca(int id);
void inicializarFila(FilaPecas *fila);
void mostrarFila(FilaPecas *fila);
int enfileirar(FilaPecas *fila, Peca p);
int desenfileirar(FilaPecas *fila, Peca *p);

int main() {
    FilaPecas fila;
    inicializarFila(&fila);

    int proximoID = 0;

    
    for(int i = 0; i < MAX_PEÇAS; i++) {
        Peca p = gerarPeca(proximoID++);
        enfileirar(&fila, p);
    }

    int opcao;
    do {
        printf("\n--- Fila de Pecas ---\n");
        mostrarFila(&fila);

        printf("\nOpcoes:\n");
        printf("1 - Jogar peca (dequeue)\n");
        printf("2 - Inserir nova peca (enqueue)\n");
        printf("0 - Sair\n");
        printf("Escolha uma opcao: ");
        scanf("%d", &opcao);

        if(opcao == 1) {
            Peca p;
            if(desenfileirar(&fila, &p)) {
                printf("Peca jogada: [%c %d]\n", p.nome, p.id);
            } else {
                printf("Fila vazia! Nenhuma peca para jogar.\n");
            }
        } else if(opcao == 2) {
            if(fila.tamanho == MAX_PEÇAS) {
                printf("Fila cheia! Nao e possivel inserir nova peca.\n");
            } else {
                Peca p = gerarPeca(proximoID++);
                enfileirar(&fila, p);
                printf("Nova peca inserida: [%c %d]\n", p.nome, p.id);
            }
        } else if(opcao != 0) {
            printf("Opcao invalida!\n");
        }

    } while(opcao != 0);

    printf("Saindo do programa...\n");
    return 0;
}


Peca gerarPeca(int id) {
    char tipos[] = {'I', 'O', 'T', 'L'};
    Peca p;
    p.nome = tipos[rand() % 4];
    p.id = id;
    return p;
}


void inicializarFila(FilaPecas *fila) {
    fila->frente = 0;
    fila->tras = -1;
    fila->tamanho = 0;
    srand(time(NULL)); 
}


void mostrarFila(FilaPecas *fila) {
    if(fila->tamanho == 0) {
        printf("Fila vazia!\n");
        return;
    }

    printf("Fila de peças:\n");
    int i = fila->frente;
    for(int count = 0; count < fila->tamanho; count++) {
        printf("[%c %d] ", fila->fila[i].nome, fila->fila[i].id);
        i = (i + 1) % MAX_PEÇAS;
    }
    printf("\n");
}


int enfileirar(FilaPecas *fila, Peca p) {
    if(fila->tamanho == MAX_PEÇAS) return 0; 
    fila->tras = (fila->tras + 1) % MAX_PEÇAS;
    fila->fila[fila->tras] = p;
    fila->tamanho++;
    return 1;
}


int desenfileirar(FilaPecas *fila, Peca *p) {
    if(fila->tamanho == 0) return 0; 

    *p = fila->fila[fila->frente];
    fila->frente = (fila->frente + 1) % MAX_PEÇAS;
    fila->tamanho--;
    return 1;
}