/*
 Capítulo 8 - Gerenciador de atendimento com pilha e fila
 Atividade 55 — Operações fundamentais da fila

 Contexto: Jogadores aguardando suporte devem ser atendidos na ordem de chegada. Diferentemente da pilha, a fila insere no fim e remove no início, seguindo a regra FIFO.
 Descrição detalhada: Acrescente ao mesmo programa uma fila encadeada com ponteiros de início e fim. Implemente inserção, exibição e remoção, tratando cuidadosamente a transição entre fila vazia, fila com um elemento e fila com vários elementos.
 Requisitos:
 - definir jogador, nó e fila;
 - inicializar inicio e fim com NULL;
 - inserir sempre no fim;
 - percorrer do início ao fim sem alterar a fila;
 - remover e liberar o nó inicial;
 - atribuir NULL também ao fim quando o último elemento for removido.
*/

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <errno.h>

// Pilha
typedef struct{
    int id;
    char descricao[50];
} Acao;

typedef struct noPilha{
    Acao dado;
    struct noPilha *prox;
} NoPilha;

typedef struct{
    NoPilha *topo;
} Pilha;

int esta_vazia(const Pilha *p);

void inicializar_pilha(Pilha *p){
    p->topo = NULL;
}

int push(Pilha *p, int id, const char *descricao){
    NoPilha *novo = (NoPilha *) malloc(sizeof(NoPilha));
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

    NoPilha *pi = p->topo;
    p->topo = pi->prox;
    free(pi);

    return 1;
}

void exibir_pilha(const Pilha *p){
    if (esta_vazia(p)) {
        printf("EXIBIR - Pilha vazia, nada a exibir.\n");
        return;
    }

    for(NoPilha *pi = p->topo; pi != NULL; pi = pi->prox)
        printf("ID: %d | Descricao: %s |\n", pi->dado.id, pi->dado.descricao);
}

void liberar_pilha(Pilha *p){
    while(pop(p));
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

// Inversão por pilha auxiliar movendo os proprios nós: não aloca e nem libera, então não perde nem duplica nós.
void inverter(Pilha *p){
    Pilha aux;
    inicializar_pilha(&aux);

    while(!esta_vazia(p)){
        NoPilha *no = p->topo;
        p->topo = no->prox;
        no->prox = aux.topo;
        aux.topo = no;
    }
    p->topo = aux.topo;
}

// Salvar grava do topo a base. Na carga, cada push coloca o registro lido acima do anterior, então a pilha volta invertida; por isso inverte a temporária antes de usar.
// A pilha atual é substituída. Só libera a antiga depois que a leitura terminou bem; se falhar, a pilha atual continua intacta.
int carregar(Pilha *p, const char *caminho){
    FILE *arquivo = fopen(caminho, "rb");
    if (arquivo == NULL){
        if (errno == ENOENT) {
            printf("CARREGAR - Arquivo nao encontrado, pilha segue vazia.\n");
            return 1; 
        } else {
            printf("CARREGAR - Erro ao abrir o arquivo: %s\n", strerror(errno));
            return 0;
        }
    }

    Pilha temp;
    inicializar_pilha(&temp);

    Acao acao;
    while (fread(&acao, sizeof(Acao), 1, arquivo) == 1){
        if(!push(&temp, acao.id, acao.descricao)){
            liberar_pilha(&temp);
            fclose(arquivo);
            return 0;
        }
    }
    fclose(arquivo);

    inverter(&temp);
    liberar_pilha(p);
    p->topo = temp.topo;
    temp.topo = NULL;
    return 1;
}

int salvar(const Pilha *p, const char *caminho){
    FILE *arquivo = fopen(caminho, "wb");
    if (arquivo == NULL) return 0;

    for(NoPilha *pi = p->topo; pi != NULL; pi = pi->prox){
        if(fwrite(&pi->dado, sizeof(Acao), 1, arquivo) != 1){
            fclose(arquivo);
            return 0;
        }
    }

    return fclose(arquivo) == 0;
}

// Fila
typedef struct{
    int id;
    char nome[50];
} Jogador;

typedef struct noFila{
    Jogador dado;
    struct noFila *prox;
} NoFila;

typedef struct{
    NoFila *inicio;
    NoFila *fim;
} Fila;

void inicializar_fila(Fila *f){
    f->inicio = NULL;
    f->fim = NULL;
}

int enfileirar(Fila *f, int id, const char *nome){
    NoFila *novo = (NoFila *) malloc(sizeof(NoFila));
    if (novo == NULL) return 0;

    novo->dado.id = id;
    strncpy(novo->dado.nome, nome, sizeof(novo->dado.nome) - 1);
    novo->dado.nome[sizeof(novo->dado.nome) - 1] = '\0';
    novo->prox = NULL;

    if (f->inicio == NULL){
        f->inicio = novo;
        f->fim = novo;
    } else {
        f->fim->prox = novo;
        f->fim = novo;
    }

    return 1;
}

int desenfileirar(Fila *f){
    if (f->inicio == NULL) return 0;

    NoFila *no = f->inicio;
    f->inicio = no->prox;
    if (f->inicio == NULL) f->fim = NULL; 
    free(no);

    return 1;
}

void exibir_fila(const Fila *f){
    if (f->inicio == NULL) {
        printf("EXIBIR - Fila vazia, nada a exibir.\n");
        return;
    }

    for(NoFila *pi = f->inicio; pi != NULL; pi = pi->prox)
        printf("ID: %d | Nome: %s |\n", pi->dado.id, pi->dado.nome);
}

void liberar_fila(Fila *f){
    while(desenfileirar(f));
}

int main(){

    printf("--- Teste de pilha ---\n");

    Pilha p;
    inicializar_pilha(&p);

    printf("--- Teste de pilha vazia ---\n");

    exibir_pilha(&p);
    if(!pop(&p)) printf("POP - Pilha vazia, nada a remover.\n");

    printf("\n--- Teste de pilha com um elemento ---\n");

    printf("PUSH - Inserindo um elemento no topo da pilha...\n");
    if(!push(&p, 1, "Acao 1")) printf("PUSH - Falha ao inserir elemento na pilha.\n");
    printf("EXIBIR - Exibindo um elemento da pilha...\n");
    exibir_pilha(&p);
    printf("POP - Removendo elemento do topo da pilha...\n");
    if(!pop(&p)) printf("POP - Pilha vazia, nada a remover.\n");
    exibir_pilha(&p);

    printf("\n--- Teste de pilha com varios elementos ---\n");

    printf("PUSH - Inserindo varios elementos no topo da pilha...\n");
    if(!push(&p, 1, "Acao 1")) printf("PUSH - Falha ao inserir elemento na pilha.\n");
    if(!push(&p, 2, "Acao 2")) printf("PUSH - Falha ao inserir elemento na pilha.\n");
    if(!push(&p, 3, "Acao 3")) printf("PUSH - Falha ao inserir elemento na pilha.\n");
    printf("EXIBIR - Exibindo varios elementos da pilha...\n");
    exibir_pilha(&p);
    printf("POP - Removendo elementos do topo da pilha...\n");
    if(!pop(&p)) printf("POP - Falha ao remover elemento da pilha.\n");
    exibir_pilha(&p);
    liberar_pilha(&p);
    printf("EXIBIR - Exibindo elementos da pilha apos remocoes...\n");
    exibir_pilha(&p);

    printf("\n--- Teste de peek ---\n");

    printf("PUSH - Inserindo varios elementos no topo da pilha...\n");
    if(!push(&p, 1, "Acao 1")) printf("PUSH - Falha ao inserir elemento na pilha.\n");
    if(!push(&p, 2, "Acao 2")) printf("PUSH - Falha ao inserir elemento na pilha.\n");
    Acao acao;
    printf("EXIBIR - Exibindo elementos da pilha antes do peek...\n");
    exibir_pilha(&p);
    printf("PEEK - Obter elemento do topo da pilha...\n");
    if(!peek(&p, &acao)) printf("PEEK - Pilha vazia, nada a copiar.\n");
    else printf("PEEK - Elemento do topo da pilha: ID: %d | Descricao: %s |\n", acao.id, acao.descricao);
    printf("EXIBIR - Exibindo elementos da pilha apos o peek...\n");
    exibir_pilha(&p);
    printf("Os elementos da pilha permanecem inalterados apos o peek.\n");
    liberar_pilha(&p);

    printf("\n--- Teste de peek em pilha vazia ---\n");
    
    if(!peek(&p, &acao)) printf("PEEK - Pilha vazia, nada a copiar.\n");
    else printf("PEEK - Elemento do topo da pilha: ID: %d | Descricao: %s |\n", acao.id, acao.descricao);

    printf("\n--- Teste de inverter pilha ---\n");
    
    printf("PUSH - Inserindo varios elementos no topo da pilha...\n");
    if(!push(&p, 1, "Acao 1")) printf("PUSH - Falha ao inserir elemento na pilha.\n");
    if(!push(&p, 2, "Acao 2")) printf("PUSH - Falha ao inserir elemento na pilha.\n");
    if(!push(&p, 3, "Acao 3")) printf("PUSH - Falha ao inserir elemento na pilha.\n");
    printf("EXIBIR - Exibindo elementos da pilha antes da inversao...\n");
    exibir_pilha(&p);
    printf("INVERTER - Invertendo a pilha...\n");
    inverter(&p);
    printf("EXIBIR - Exibindo elementos da pilha apos a inversao...\n");
    exibir_pilha(&p);
    liberar_pilha(&p);

    printf("\n--- Teste de inverter em casos de borda ---\n");

    inicializar_pilha(&p);
    printf("INVERTER - Invertendo pilha vazia...\n");
    inverter(&p);
    printf("EXIBIR - Exibindo elementos da pilha apos a inversao...\n");
    exibir_pilha(&p);
    printf("PUSH - Inserindo um elemento no topo da pilha...\n");
    if(!push(&p, 1, "Acao 1")) printf("PUSH - Falha ao inserir elemento na pilha.\n");
    printf("INVERTER - Invertendo pilha com um elemento...\n");
    inverter(&p);
    printf("EXIBIR - Exibindo elementos da pilha apos a inversao...\n");
    exibir_pilha(&p);
    liberar_pilha(&p);

    printf("\n--- Teste de salvar e carregar pilha ---\n");
    
    printf("PUSH - Inserindo varios elementos no topo da pilha...\n");
    if(!push(&p, 1, "Acao 1")) printf("PUSH - Falha ao inserir elemento na pilha.\n");
    if(!push(&p, 2, "Acao 2")) printf("PUSH - Falha ao inserir elemento na pilha.\n");
    if(!push(&p, 3, "Acao 3")) printf("PUSH - Falha ao inserir elemento na pilha.\n");
    printf("EXIBIR - Exibindo elementos da pilha antes de salvar...\n");
    exibir_pilha(&p);
    printf("SALVAR - Salvando a pilha em arquivo...\n");
    if(!salvar(&p, "pilha.dat")) printf("SALVAR - Falha ao salvar a pilha em arquivo.\n");
    liberar_pilha(&p);
    printf("CARREGAR - Carregando a pilha do arquivo...\n");
    if(!carregar(&p, "pilha.dat")) printf("CARREGAR - Falha ao carregar a pilha do arquivo.\n");
    printf("EXIBIR - Exibindo elementos da pilha apos carregar do arquivo...\n");
    exibir_pilha(&p);
    liberar_pilha(&p);

    printf("\n--- Teste de carregar pilha de arquivo inexistente ---\n");

    if(!carregar(&p, "arquivo_inexistente.dat")) printf("CARREGAR - Falha ao carregar a pilha do arquivo.\n");
    printf("EXIBIR - Exibindo elementos da pilha apos tentar carregar de arquivo inexistente...\n");
    exibir_pilha(&p);

    printf("\n--- Teste de carregar sobre pilha existente ---\n");

    printf("PUSH - Inserindo um elemento no topo da pilha...\n");
    if(!push(&p, 9, "Lixo")) printf("PUSH - Falha ao inserir elemento na pilha.\n");
    printf("CARREGAR - Carregando a pilha do arquivo...\n");
    if(!carregar(&p, "pilha.dat")) printf("CARREGAR - Falha ao carregar a pilha do arquivo.\n");
    printf("EXIBIR - Exibindo elementos da pilha apos carregar do arquivo (Esperado nao existir o elemento inserido anteriormente)...\n");
    exibir_pilha(&p);

    printf("--- Teste de fila ---\n");

    Fila f;
    inicializar_fila(&f);

    printf("--- Teste de fila vazia ---\n");

    exibir_fila(&f);
    if(!desenfileirar(&f)) printf("DESENFILEIRAR - Fila vazia, nada a remover.\n");

    printf("\n--- Teste de fila com um elemento ---\n");

    printf("ENFILEIRAR - Inserindo um elemento no fim da fila...\n");
    if(!enfileirar(&f, 1, "Jogador 1")) printf("ENFILEIRAR - Falha ao inserir elemento na fila.\n");
    printf("EXIBIR - Exibindo um elemento da fila...\n");
    exibir_fila(&f);
    printf("DESENFILEIRAR - Removendo elemento do inicio da fila...\n");
    if(!desenfileirar(&f)) printf("DESENFILEIRAR - Fila vazia, nada a remover.\n");
    exibir_fila(&f);

    printf("\n--- Teste de fila com varios elementos ---\n");

    printf("ENFILEIRAR - Inserindo varios elementos no fim da fila...\n");
    if(!enfileirar(&f, 1, "Jogador 1")) printf("ENFILEIRAR - Falha ao inserir elemento na fila.\n");
    if(!enfileirar(&f, 2, "Jogador 2")) printf("ENFILEIRAR - Falha ao inserir elemento na fila.\n");
    if(!enfileirar(&f, 3, "Jogador 3")) printf("ENFILEIRAR - Falha ao inserir elemento na fila.\n");
    printf("EXIBIR - Exibindo varios elementos da fila...\n");
    exibir_fila(&f);
    printf("DESENFILEIRAR - Removendo elementos do inicio da fila...\n");
    if(!desenfileirar(&f)) printf("DESENFILEIRAR - Falha ao remover elemento da fila.\n");
    exibir_fila(&f);
    liberar_fila(&f);
    printf("EXIBIR - Exibindo elementos da fila apos remocoes...\n");
    exibir_fila(&f);

    printf("\n--- Teste de transicao de fila vazia ---\n");

    printf("ENFILEIRAR - Inserindo um elemento no fim da fila...\n");
    if(!enfileirar(&f, 1, "Jogador 1")) printf("ENFILEIRAR - Falha ao inserir elemento na fila.\n");
    printf("DESENFILEIRAR - Removendo elemento do inicio da fila...\n");
    if(!desenfileirar(&f)) printf("DESENFILEIRAR - Fila vazia, nada a remover.\n");
    printf("EXIBIR - Exibindo elementos da fila apos remocao do unico elemento...\n");
    exibir_fila(&f);
    liberar_fila(&f);

    liberar_pilha(&p);
    liberar_fila(&f);
    return 0;
}