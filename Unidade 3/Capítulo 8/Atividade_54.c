/*
 Capítulo 8 - Gerenciador de atendimento com pilha e fila
 Atividade 54 — Inversão e persistência da pilha

 Contexto: O histórico pode precisar ser visualizado na ordem cronológica inversa e deve sobreviver ao encerramento do sistema. Como o arquivo não armazena encadeamentos válidos, a ordem precisa ser reconstruída conscientemente.
 Descrição detalhada: Implemente a inversão por pilha auxiliar ou reencadeamento seguro. Depois, salve apenas os dados de cada ação em arquivo binário e carregue-os novamente. Analise a inversão causada por chamadas sucessivas de push durante a leitura e corrija-a.
 Requisitos:
 - inverter sem perder nem duplicar nós;
 - gravar dados, nunca os ponteiros dos nós;
 - verificar retornos das operações de arquivo;
 - carregar até a última leitura completa;
 - restaurar a ordem existente no momento do salvamento;
 - iniciar com pilha vazia quando o arquivo não existir.
*/

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <errno.h>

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

void liberar(Pilha *p){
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
    inicializar(&aux);

    while(!esta_vazia(p)){
        No *no = p->topo;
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
    inicializar(&temp);

    Acao acao;
    while (fread(&acao, sizeof(Acao), 1, arquivo) == 1){
        if(!push(&temp, acao.id, acao.descricao)){
            liberar(&temp);
            fclose(arquivo);
            return 0;
        }
    }
    fclose(arquivo);

    inverter(&temp);
    liberar(p);
    p->topo = temp.topo;
    return 1;
}

int salvar(const Pilha *p, const char *caminho){
    FILE *arquivo = fopen(caminho, "wb");
    if (arquivo == NULL) return 0;

    for(No *pi = p->topo; pi != NULL; pi = pi->prox){
        if(fwrite(&pi->dado, sizeof(Acao), 1, arquivo) != 1){
            fclose(arquivo);
            return 0;
        }
    }

    return fclose(arquivo) == 0;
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
    liberar(&p);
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
    liberar(&p);

    printf("\n--- Teste de peek em pilha vazia ---\n");
    
    if(!peek(&p, &acao)) printf("PEEK - Pilha vazia, nada a copiar.\n");
    else printf("PEEK - Elemento do topo da pilha: ID: %d | Descricao: %s |\n", acao.id, acao.descricao);

    printf("\n--- Teste de inverter pilha ---\n");
    
    printf("PUSH - Inserindo varios elementos no topo da pilha...\n");
    if(!push(&p, 1, "Acao 1")) printf("PUSH - Falha ao inserir elemento na pilha.\n");
    if(!push(&p, 2, "Acao 2")) printf("PUSH - Falha ao inserir elemento na pilha.\n");
    if(!push(&p, 3, "Acao 3")) printf("PUSH - Falha ao inserir elemento na pilha.\n");
    printf("EXIBIR - Exibindo elementos da pilha antes da inversao...\n");
    exibir(&p);
    printf("INVERTER - Invertendo a pilha...\n");
    inverter(&p);
    printf("EXIBIR - Exibindo elementos da pilha apos a inversao...\n");
    exibir(&p);
    liberar(&p);

    printf("\n--- Teste de inverter em casos de borda ---\n");
    inicializar(&p);
    printf("INVERTER - Invertendo pilha vazia...\n");
    inverter(&p);
    printf("EXIBIR - Exibindo elementos da pilha apos a inversao...\n");
    exibir(&p);
    printf("PUSH - Inserindo um elemento no topo da pilha...\n");
    if(!push(&p, 1, "Acao 1")) printf("PUSH - Falha ao inserir elemento na pilha.\n");
    printf("INVERTER - Invertendo pilha com um elemento...\n");
    inverter(&p);
    printf("EXIBIR - Exibindo elementos da pilha apos a inversao...\n");
    exibir(&p);
    liberar(&p);

    printf("\n--- Teste de salvar e carregar pilha ---\n");
    
    printf("PUSH - Inserindo varios elementos no topo da pilha...\n");
    if(!push(&p, 1, "Acao 1")) printf("PUSH - Falha ao inserir elemento na pilha.\n");
    if(!push(&p, 2, "Acao 2")) printf("PUSH - Falha ao inserir elemento na pilha.\n");
    if(!push(&p, 3, "Acao 3")) printf("PUSH - Falha ao inserir elemento na pilha.\n");
    printf("EXIBIR - Exibindo elementos da pilha antes de salvar...\n");
    exibir(&p);
    printf("SALVAR - Salvando a pilha em arquivo...\n");
    if(!salvar(&p, "pilha.dat")) printf("SALVAR - Falha ao salvar a pilha em arquivo.\n");
    liberar(&p);
    printf("CARREGAR - Carregando a pilha do arquivo...\n");
    if(!carregar(&p, "pilha.dat")) printf("CARREGAR - Falha ao carregar a pilha do arquivo.\n");
    printf("EXIBIR - Exibindo elementos da pilha apos carregar do arquivo...\n");
    exibir(&p);
    liberar(&p);

    printf("\n--- Teste de carregar pilha de arquivo inexistente ---\n");
    if(!carregar(&p, "arquivo_inexistente.dat")) printf("CARREGAR - Falha ao carregar a pilha do arquivo.\n");
    printf("EXIBIR - Exibindo elementos da pilha apos tentar carregar de arquivo inexistente...\n");
    exibir(&p);

    printf("\n--- Teste de carregar sobre pilha existente ---\n");
    printf("PUSH - Inserindo um elemento no topo da pilha...\n");
    if(!push(&p, 9, "Lixo")) printf("PUSH - Falha ao inserir elemento na pilha.\n");
    printf("CARREGAR - Carregando a pilha do arquivo...\n");
    if(!carregar(&p, "pilha.dat")) printf("CARREGAR - Falha ao carregar a pilha do arquivo.\n");
    printf("EXIBIR - Exibindo elementos da pilha apos carregar do arquivo (Esperado nao existir o elemento inserido anteriormente)...\n");
    exibir(&p);

    liberar(&p);
    return 0;
}