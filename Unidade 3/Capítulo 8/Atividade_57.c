/*
 Capítulo 8 - Gerenciador de atendimento com pilha e fila
 Atividade 57 — Persistência da fila e integração final

 Contexto: Uma interrupção do sistema não pode fazer os jogadores perderem sua posição. Ao reiniciar, a fila deve voltar exatamente na ordem anterior, enquanto o histórico de ações também permanece disponível.
 Descrição detalhada: Finalize o gerenciador salvando a fila do início ao fim e reconstruindo-a com inserções no fim. Integre em um único menu as operações de pilha, fila, atendimento e persistência. Antes de sair, salve o estado escolhido e libere todos os nós ainda existentes.
 Requisitos:
 - salvar somente os dados de cada jogador;
 - percorrer a fila do início ao fim durante a gravação;
 - carregar cada registro por meio de enqueue para preservar a ordem;
 - continuar normalmente quando o arquivo ainda não existir;
 - impedir que um carregamento repetido duplique a fila atual;
 - oferecer ações para cadastrar, consultar, atender, auditar, salvar e carregar;
 - liberar completamente pilha e fila antes do encerramento.
*/

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <errno.h>

// --- Pilha ---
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

void inicializar_pilha(Pilha *p);
int push(Pilha *p, int id, const char *descricao);
int pop(Pilha *p);
void exibir_pilha(const Pilha *p);
void liberar_pilha(Pilha *p);
int pilha_vazia(const Pilha *p);
int peek(const Pilha *p, Acao *acao);
void inverter(Pilha *p);
int carregar_pilha(Pilha *p, const char *caminho);
int salvar_pilha(const Pilha *p, const char *caminho);

// --- Fila ---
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

void inicializar_fila(Fila *f);
int enfileirar(Fila *f, int id, const char *nome);
int desenfileirar(Fila *f);
void exibir_fila(const Fila *f);
void liberar_fila(Fila *f);
int fila_vazia(const Fila *f);
int front(const Fila *f, Jogador *jogador);
int carregar_fila(Fila *f, const char *caminho);
int salvar_fila(const Fila *f, const char *caminho);

// --- Atendimento ---

// Resultados possíveis de atendimento
typedef enum { ATENDIMENTO_FILA_VAZIA, ATENDIMENTO_OK, ATENDIMENTO_CANCELADO, ATENDIMENTO_FALHA_PILHA } ResultadoAtendimento;

void limpar_buffer(void);
int atendimento(Fila *f, Pilha *p);
void demonstrar_atendimento(Fila *f, Pilha *p);

// --- Menu Integrado ---

#define ARQUIVO_PILHA "pilha.dat"
#define ARQUIVO_FILA "fila.dat"

int ler_linha(char *destino, size_t tamanho);
int calcular_proximo_id(const Fila *f, const Pilha *p);
void cadastrar_jogador(Fila *f, int *proximo_id);
void consultar_proximo(const Fila *f);
void auditar_historico(const Pilha *p);
void historico_cronologico(const Pilha *p);
void desfazer_ultima(Pilha *p);
int salvar_tudo(const Fila *f, const Pilha *p);
int carregar_tudo(Fila *f, Pilha *p);
void exibir_menu(void);
void menu(Fila *f, Pilha *p);

// --- Função principal ---

int main(){
    Pilha p;
    Fila f;
    inicializar_pilha(&p);
    inicializar_fila(&f);

    menu(&f, &p);

    liberar_pilha(&p);
    liberar_fila(&f);
    return 0;
}

// === Implementações das funções ===

// --- Funções de pilha ---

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
    if (pilha_vazia(p)) return 0;

    NoPilha *pi = p->topo;
    p->topo = pi->prox;
    free(pi);

    return 1;
}

void exibir_pilha(const Pilha *p){
    if (pilha_vazia(p)) {
        printf("EXIBIR - Pilha vazia, nada a exibir.\n");
        return;
    }

    for(NoPilha *pi = p->topo; pi != NULL; pi = pi->prox)
        printf("ID: %d | Descricao: %s |\n", pi->dado.id, pi->dado.descricao);
}

void liberar_pilha(Pilha *p){
    while(pop(p));
}

int pilha_vazia(const Pilha *p){
    if (p->topo == NULL) return 1; 
    else return 0;
}

int peek(const Pilha *p, Acao *acao){
    if (pilha_vazia(p)) return 0;

    *acao = p->topo->dado; 
    return 1;
}

// Inversão por pilha auxiliar movendo os proprios nós: não aloca e nem libera, então não perde nem duplica nós.
void inverter(Pilha *p){
    Pilha aux;
    inicializar_pilha(&aux);

    while(!pilha_vazia(p)){
        NoPilha *no = p->topo;
        p->topo = no->prox;
        no->prox = aux.topo;
        aux.topo = no;
    }
    p->topo = aux.topo;
}

// Salvar grava do topo a base. Na carga, cada push coloca o registro lido acima do anterior, então a pilha volta invertida; por isso inverte a temporária antes de usar.
// A pilha atual é substituída. Só libera a antiga depois que a leitura terminou bem; se falhar, a pilha atual continua intacta.
int carregar_pilha(Pilha *p, const char *caminho){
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

int salvar_pilha(const Pilha *p, const char *caminho){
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

// --- Funções de fila ---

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

    if (fila_vazia(f)){
        f->inicio = novo;
        f->fim = novo;
    } else {
        f->fim->prox = novo;
        f->fim = novo;
    }

    return 1;
}

int desenfileirar(Fila *f){
    if (fila_vazia(f)) return 0;

    NoFila *no = f->inicio;
    f->inicio = no->prox;
    if (f->inicio == NULL) f->fim = NULL; 
    free(no);

    return 1;
}

void exibir_fila(const Fila *f){
    if (fila_vazia(f)) {
        printf("EXIBIR - Fila vazia, nada a exibir.\n");
        return;
    }

    for(NoFila *pi = f->inicio; pi != NULL; pi = pi->prox)
        printf("ID: %d | Nome: %s |\n", pi->dado.id, pi->dado.nome);
}

void liberar_fila(Fila *f){
    while(desenfileirar(f));
}

int fila_vazia(const Fila *f){
    if (f->inicio == NULL) return 1; 
    else return 0;
}

int front(const Fila *f, Jogador *jogador){
    if (fila_vazia(f)) return 0;

    *jogador = f->inicio->dado; 
    return 1;
}

int carregar_fila(Fila *f, const char *caminho){
    FILE *arquivo = fopen(caminho, "rb");
    if (arquivo == NULL){
        if (errno == ENOENT) {
            printf("CARREGAR - Arquivo nao encontrado, fila segue vazia.\n");
            return 1; 
        } else {
            printf("CARREGAR - Erro ao abrir o arquivo: %s\n", strerror(errno));
            return 0;
        }
    }

    Fila temp;
    inicializar_fila(&temp);

    Jogador jogador;
    while(fread(&jogador, sizeof(Jogador), 1, arquivo) == 1){
        if (!enfileirar(&temp, jogador.id, jogador.nome)){
            liberar_fila(&temp);
            fclose(arquivo);
            return 0;
        }
    }
    fclose(arquivo);

    // Grava do inicio ao fim e carrega com enfileirar, então a ordem se preserva sozinha (não precisa inverter, ao contrario da pilha).
    // A fila atual é substituída. Lê tudo numa fila temporária primeiro; só se a leitura deu certo libera a antiga.
    // Se falhar, a fila atual continua intacta.

    liberar_fila(f);
    f->inicio = temp.inicio;
    f->fim = temp.fim;
    return 1;
}

int salvar_fila(const Fila *f, const char *caminho){
    FILE *arquivo = fopen(caminho, "wb");
    if (arquivo == NULL) return 0;

    for(NoFila *pi = f->inicio; pi != NULL; pi = pi->prox){
        if(fwrite(&pi->dado, sizeof(Jogador), 1, arquivo) != 1){
            fclose(arquivo);
            return 0;
        }
    }

    return fclose(arquivo) == 0;
}

// --- Funções de atendimento ---

void limpar_buffer(void){
    int c;
    while ((c = getchar()) != '\n' && c != EOF);
}

// Fluxo: front -> mostrar -> confirmar -> registrar -> desenfileirar.
// Empilha o registro antes de desenfileirar. Se o push falhar, nada mudou (o jogador continua na fila). 
// O desenfileirar não pode falhar aqui, pois o front já provou que a fila tem elemento. 
// O dado do jogador vem da cópia feita pelo front, então não depende do nó liberado.
int atendimento(Fila *f, Pilha *p){
    Jogador jogador;
    if (!front(f, &jogador)) return ATENDIMENTO_FILA_VAZIA;

    printf("Proximo jogador: ID: %d | Nome: %s |\n", jogador.id, jogador.nome);
    printf("Deseja confirmar o atendimento? (s/n): ");

    char resposta;
    if (scanf(" %c", &resposta) != 1){
        limpar_buffer();
        return ATENDIMENTO_CANCELADO;
    }
    limpar_buffer();

    if (resposta != 's' && resposta != 'S') return ATENDIMENTO_CANCELADO;

    char descricao[50];
    snprintf(descricao, sizeof(descricao), "Atendimento do jogador %.20s", jogador.nome);
    if (!push(p, jogador.id, descricao)) return ATENDIMENTO_FALHA_PILHA;

    desenfileirar(f);
    return ATENDIMENTO_OK;
}

// Chama o atendimento e demonstra a nova fila e o novo topo da pilha.
void demonstrar_atendimento(Fila *f, Pilha *p){
    int resultado = atendimento(f, p);
    switch (resultado){
        case ATENDIMENTO_FILA_VAZIA:
            printf("ATENDIMENTO - Fila vazia, nenhum jogador para atender.\n");
            break;
        case ATENDIMENTO_CANCELADO:
            printf("ATENDIMENTO - Cancelado, nada foi alterado.\n");
            break;
        case ATENDIMENTO_FALHA_PILHA:
            printf("ATENDIMENTO - Falha ao registrar na pilha, jogador continua na fila.\n");
            break;
        case ATENDIMENTO_OK:
            printf("ATENDIMENTO - Realizado com sucesso.\n");
            break;
    }

    printf("\n--- Estado atual da fila ---\n");
    exibir_fila(f);
    
    Acao topo;
    if (peek(p, &topo)) printf("Topo da pilha: ID: %d | Descricao: %s |\n", topo.id, topo.descricao);
    else printf("Topo da pilha: Pilha vazia, nada a exibir.\n");

    printf("inicio/fim nulos? %s\n", (f->inicio == NULL && f->fim == NULL) ? "Sim" : "Nao");
}

// --- Funções do menu ---

int ler_linha(char *destino, size_t tamanho){
    if (fgets(destino, tamanho, stdin) == NULL) return 0;
    size_t len = strcspn(destino, "\n");
    if (destino[len] == '\n') destino[len] = '\0';
    else limpar_buffer();
    return 1;
}

int calcular_proximo_id(const Fila *f, const Pilha *p){
    int maior = 0;
    for (NoFila *pi = f->inicio; pi != NULL; pi = pi->prox)
        if (pi->dado.id > maior) maior = pi->dado.id;
    for (NoPilha *pi = p->topo; pi != NULL; pi = pi->prox)
        if (pi->dado.id > maior) maior = pi->dado.id;
    return maior + 1;
}

void cadastrar_jogador(Fila *f, int *proximo_id){
    char nome[50];
    printf("Digite o nome do jogador: ");
    if (!ler_linha(nome, sizeof(nome)) || strlen(nome) == 0){
        printf("CADASTRAR - Nome invalido, nada foi cadastrado.\n");
        return;
    }
    if (enfileirar(f, *proximo_id, nome)){
        printf("CADASTRAR - Jogador '%s' com ID %d cadastrado na fila.\n", nome, *proximo_id);
        (*proximo_id)++;
    } else {
        printf("CADASTRAR - Falha ao cadastrar jogador na fila.\n");
    }
}

void consultar_proximo(const Fila *f){
    Jogador jogador;
    if (front(f, &jogador)) 
        printf("CONSULTAR - Proximo jogador na fila: ID: %d | Nome: %s |\n", jogador.id, jogador.nome);
    else
        printf("CONSULTAR - Fila vazia, nenhum jogador a consultar.\n");

    printf("--- Fila completa ---\n");
    exibir_fila(f);
}

void auditar_historico(const Pilha *p){
    Acao topo;
    if (peek(p, &topo)) 
        printf("AUDITAR - Ultima acao registrada: ID: %d | Descricao: %s |\n", topo.id, topo.descricao);
    else
        printf("AUDITAR - Historico vazio, nenhuma acao a auditar.\n");

    printf("--- Historico de atendimentos (do mais recente ao mais antigo) ---\n");
    exibir_pilha(p);
}

void historico_cronologico(const Pilha *p){
    if (pilha_vazia(p)) {
        printf("HISTORICO - Historico vazio, nada a exibir.\n");
        return;
    }

    Pilha temp;
    inicializar_pilha(&temp);
    NoPilha *pi = p->topo;
    while (pi != NULL){
        push(&temp, pi->dado.id, pi->dado.descricao);
        pi = pi->prox;
    }
    printf("--- Historico de atendimentos (do mais antigo ao mais recente) ---\n");
    exibir_pilha(&temp);
    liberar_pilha(&temp);
}

void desfazer_ultima(Pilha *p){
    Acao topo;
    if (!peek(p, &topo)){
        printf("DESFAZER - Historico vazio, nenhuma acao a desfazer.\n");
        return;
    }
    if (pop(p)){
        printf("DESFAZER - Ultima acao removida do historico: ID: %d | Descricao: %s |\n", topo.id, topo.descricao);
    } else {
        printf("DESFAZER - Falha ao remover ultima acao do historico.\n");
    }
}

int salvar_tudo(const Fila *f, const Pilha *p){
    int ok_fila = salvar_fila(f, ARQUIVO_FILA);
    int ok_pilha = salvar_pilha(p, ARQUIVO_PILHA);

    if (!ok_fila) printf("SALVAR - Falha ao salvar a fila em arquivo.\n");
    if (!ok_pilha) printf("SALVAR - Falha ao salvar a pilha em arquivo.\n");
    return ok_fila && ok_pilha;
}

int carregar_tudo(Fila *f, Pilha *p){
    int ok_fila = carregar_fila(f, ARQUIVO_FILA);
    int ok_pilha = carregar_pilha(p, ARQUIVO_PILHA);

    if (!ok_fila) printf("CARREGAR - Falha ao carregar a fila do arquivo.\n");
    if (!ok_pilha) printf("CARREGAR - Falha ao carregar a pilha do arquivo.\n");
    return ok_fila && ok_pilha;
}

void exibir_menu(void){
    printf("\n=== MENU ===\n");
    printf("\n1. Cadastrar jogador na fila\n");
    printf("2. Consultar proximo jogador na fila\n");
    printf("3. Atender proximo jogador\n");
    printf("4. Auditar historico de atendimentos\n");
    printf("5. Ver historico em ordem cronologica\n");
    printf("6. Desfazer ultima acao do historico\n");
    printf("7. Salvar estado em arquivo\n");
    printf("8. Carregar estado de arquivo\n");
    printf("0. Sair (salva automaticamente)\n");
    printf("Escolha uma opcao: ");
    printf("\n============\n");
}

void menu(Fila *f, Pilha *p){
    carregar_tudo(f, p);
    int proximo_id = calcular_proximo_id(f, p);
    int opcao;

    do {
        exibir_menu();
        int lido = scanf("%d", &opcao);
        if (lido == EOF){
            printf("Entrada encerrada. Saindo do programa.\n");
            break;
        } else if (lido != 1){
            printf("Entrada invalida. Por favor, digite um numero.\n");
            limpar_buffer();
            opcao = -1; // Força a repetição do loop
        } else {
            limpar_buffer(); // Limpa o buffer após ler a opção
        }

        printf("\n");
        
        switch (opcao){
            case 1: cadastrar_jogador(f, &proximo_id); break;
            case 2: consultar_proximo(f); break;
            case 3: demonstrar_atendimento(f, p); break;
            case 4: auditar_historico(p); break;
            case 5: historico_cronologico(p); break;
            case 6: desfazer_ultima(p); break;
            case 7: 
            if (!salvar_tudo(f, p)) printf("Erro ao salvar o estado do programa.\n");
            else printf("Estado do programa salvo com sucesso.\n");
            break;
            case 8:
                if (carregar_tudo(f, p)){
                proximo_id = calcular_proximo_id(f, p);
                printf("Estado do programa carregado com sucesso.\n");
                } else {
                    printf("Erro ao carregar o estado do programa.\n");
                }
                break;
            case 0:
                if (salvar_tudo(f, p)) printf("Estado do programa salvo com sucesso.\n");
                else printf("Erro ao salvar o estado do programa.\n");
                printf("Saindo do programa...\n");
                break;
            default:
                printf("Opcao invalida. Tente novamente.\n");
        }
    } while (opcao != 0);
}