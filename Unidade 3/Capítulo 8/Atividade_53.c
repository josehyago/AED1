/*
 Capítulo 8 - Gerenciador de atendimento com pilha e fila
 Atividade 53 — Estado da pilha e consulta ao topo

 Contexto: A interface precisa informar se existe alguma ação para desfazer e mostrar qual seria essa ação sem retirá-la do histórico.
 Descrição detalhada: Acrescente uma função que informe se a pilha está vazia e outra que devolva uma cópia do dado armazenado no topo. Use essas operações para centralizar as validações do menu e reduzir testes repetidos espalhados pelo programa.
 Requisitos:
 - retornar resultado inequívoco para pilha vazia;
 - consultar o topo sem modificar ponteiros;
 - distinguir dado válido de falha na consulta;
 - comparar o tamanho ou a exibição antes e depois do peek;
 - reutilizar esta_vazia em outras operações;
 - manter as operações da atividade anterior.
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

int esta_vazia(const Pilha *p);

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
    if (esta_vazia(p)) return 0;

    No *pi = p->topo;
    p->topo = pi->prox;
    free(pi);

    return 1;
}

void exibir(const Pilha *p){
    if (esta_vazia(p)) {
        printf("EXIBIR - Pilha vazia, nada a exibir.\n");
        return;
    }

    for(No *pi = p->topo; pi != NULL; pi = pi->prox)
        printf("ID: %d | Descricao: %s |\n", pi->dado.id, pi->dado.descricao);
}

int esta_vazia(const Pilha *p){
    if (p->topo == NULL) return 1; 
    else return 0;
}

int peek(const Pilha *p, Acao *acao){
    if (esta_vazia(p)) return 0;

    *acao = p->topo->dado; 
    return 1;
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

    printf("\n--- Teste de peek ---\n");

    printf("PUSH - Inserindo varios elementos no topo da pilha...\n");
    if(!push(&p, 1, "Acao 1")) printf("PUSH - Falha ao inserir elemento na pilha.\n");
    if(!push(&p, 2, "Acao 2")) printf("PUSH - Falha ao inserir elemento na pilha.\n");
    Acao acao;
    printf("EXIBIR - Exibindo elementos da pilha antes do peek...\n");
    exibir(&p);
    printf("PEEK - Obter elemento do topo da pilha...\n");
    if(!peek(&p, &acao)) printf("PEEK - Pilha vazia, nada a copiar.\n");
    else printf("PEEK - Elemento do topo da pilha: ID: %d | Descricao: %s |\n", acao.id, acao.descricao);
    printf("EXIBIR - Exibindo elementos da pilha apos o peek...\n");
    exibir(&p);
    printf("Os elementos da pilha permanecem inalterados apos o peek.\n");
    while(pop(&p));

    printf("\n--- Teste de peek em pilha vazia ---\n");
    if(!peek(&p, &acao)) printf("PEEK - Pilha vazia, nada a copiar.\n");
    else printf("PEEK - Elemento do topo da pilha: ID: %d | Descricao: %s |\n", acao.id, acao.descricao);

    return 0;
}