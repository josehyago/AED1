/*
 Capítulo 8 - Gerenciador de atendimento com pilha e fila
 Atividade 52 - Operações fundamentais da pilha
 
 Contexto: Um atendente precisa manter um histórico das ações recentes. A ação executada por último deve ser a primeira disponível para consulta ou remoção, seguindo a regra LIFO.
 Descrição detalhada: Crie do zero uma pilha encadeada de ações. Implemente inicialização, inserção no topo, exibição do topo até a base e remoção do topo. Defina um retorno que permita ao chamador saber quando não havia elemento para remover.
 Requisitos:
 - definir dados da ação, nó e pilha;
 - iniciar o topo com NULL;
 - alocar e encadear no push;
 - percorrer sem alterar a pilha na exibição;
 - atualizar o topo e liberar o nó no pop;
 - testar pilha vazia, um elemento e vários elementos.
*/

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct{
    int id;
    char descricao[50];
} Acao;

typedef struct no{
    Acao dado;
    struct no *prox;
} No;

typedef struct{
    No *topo;
} Pilha;

void inicializar(Pilha *p){
    p->topo = NULL;
}

int push(Pilha *p, int id, const char *descricao){
    No *novo = (No *) malloc(sizeof(No));
    if (novo == NULL) return 0;

    novo->dado.id = id;
    strncpy(novo->dado.descricao, descricao, sizeof(novo->dado.descricao) - 1);
    novo->dado.descricao[sizeof(novo->dado.descricao) - 1] = '\0';

    novo->prox = p->topo;
    p->topo = novo;

    return 1;
}

int pop(Pilha *p){
    if (p->topo == NULL) return 0;

    No *pi = p->topo;
    p->topo = pi->prox;
    free(pi);

    return 1;
}

void exibir(const Pilha *p){
    if (p->topo == NULL) {
        printf("EXIBIR - Pilha vazia, nada a exibir.\n");
        return;
    }

    for(No *pi = p->topo; pi != NULL; pi = pi->prox)
        printf("ID: %d | Descricao: %s |\n", pi->dado.id, pi->dado.descricao);
}

int main(){
    Pilha p;
    inicializar(&p);

    printf("--- Teste de pilha vazia ---\n");

    exibir(&p);
    if(!pop(&p)) printf("POP - Pilha vazia, nada a remover.\n");

    printf("\n--- Teste de pilha com um elemento ---\n");

    printf("PUSH - Inserindo um elemento no topo da pilha...\n");
    if(!push(&p, 1, "Acao 1")) printf("PUSH - Falha ao inserir elemento na pilha.\n");
    printf("EXIBIR - Exibindo um elemento da pilha...\n");
    exibir(&p);
    printf("POP - Removendo elemento do topo da pilha...\n");
    if(!pop(&p)) printf("POP - Pilha vazia, nada a remover.\n");
    exibir(&p);

    printf("\n--- Teste de pilha com varios elementos ---\n");

    printf("PUSH - Inserindo varios elementos no topo da pilha...\n");
    if(!push(&p, 1, "Acao 1")) printf("PUSH - Falha ao inserir elemento na pilha.\n");
    if(!push(&p, 2, "Acao 2")) printf("PUSH - Falha ao inserir elemento na pilha.\n");
    if(!push(&p, 3, "Acao 3")) printf("PUSH - Falha ao inserir elemento na pilha.\n");
    printf("EXIBIR - Exibindo varios elementos da pilha...\n");
    exibir(&p);
    printf("POP - Removendo elementos do topo da pilha...\n");
    if(!pop(&p)) printf("POP - Falha ao remover elemento da pilha.\n");
    while(pop(&p));
    printf("EXIBIR - Exibindo elementos da pilha apos remocoes...\n");
    exibir(&p);

    return 0;
}