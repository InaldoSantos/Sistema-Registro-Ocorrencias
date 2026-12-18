/*
 * ============================================================
 * SISTEMA DE REGISTRO DE OCORRÊNCIAS
 * Projeto Final da INF029 (Laboratório de Programação)
 * ============================================================
 * Etapa 0: requisitos e desenho dos dados.
 */

/* Bibliotecas do sistema */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

/* Status possíveis de uma ocorrência, conforme os requisitos.
 * ABERTA como 0,
 * EM_ANDAMENTO como 1,
 * CONCLUIDA como 2,
 * CANCELADA como 3,
 * ARQUIVADA como 4.
 */
typedef enum {
    ABERTA,
    EM_ANDAMENTO,
    CONCLUIDA,
    CANCELADA,
    ARQUIVADA
} Status;

/* Estrutura de uma ocorrência. */
typedef struct {
    int codigo;                    /* identificador único, gerado pelo sistema */
    char usuario_responsavel[50];  /* quem registrou a ocorrência */
    char titulo[100];              /* resumo curto da ocorrência */
    char descricao[300];           /* relato detalhado */
    char local[100];               /* onde a ocorrência aconteceu */
    Status status;                 /* um dos cinco valores do enum */
    char observacao[200];          /* observação livre, grafia corrigida na reconstrução */
    char data_criacao[20];         /* quando foi registrada, DD/MM/AAAA HH:MM */
    char data_atualizacao[20];     /* última alteração, DD/MM/AAAA HH:MM */
    char data_conclusao[20];       /* quando concluiu, vazia enquanto não conclui */
} Ocorrencia;

/* Protótipos das funções */
void limparBuffer(void);
int exibirMenu(void);
void lerTexto(char *destino, int tamanho);
void obterDataAtual(char *destino, int tamanho);
const char *statusParaTexto(Status status);
int buscarPorCodigo(Ocorrencia *ocorrencias, int quantidade, int codigo);
void exibirOcorrencia(Ocorrencia *ocorrencia);
void registrarOcorrencia(Ocorrencia **ocorrencias, int *quantidade, int *capacidade);
void listarOcorrencias(Ocorrencia *ocorrencias, int quantidade);
void consultarOcorrencia(Ocorrencia *ocorrencias, int quantidade);
void alterarOcorrencia(Ocorrencia *ocorrencias, int quantidade);
void excluirOcorrencia(Ocorrencia *ocorrencias, int quantidade);
void alterarStatus(Ocorrencia *ocorrencias, int quantidade);

/*
 * ============================================================
 * ETAPA 1: menu e validação de entrada
 * ============================================================
 */

/* Descarta o que sobrou na entrada até o fim da linha.
 * Sem isso, o Enter que sobra do scanf entra na próxima
 * leitura e o programa parece pular uma pergunta. */
void limparBuffer(void) {
    int c;
    while ((c = getchar()) != '\n' && c != EOF) {
        /* Só descarta, um caractere por vez. */
    }
}

/* Mostra as opções, lê a escolha e só devolve quando ela
 * for um número inteiro entre 0 e 6. */
int exibirMenu(void) {
    int opcao;
    int leitura;

    while (1) {
        printf("\n=== Sistema de Registro de Ocorrências ===\n");
        printf("1 - Registrar ocorrência\n");
        printf("2 - Listar ocorrências\n");
        printf("3 - Consultar ocorrência\n");
        printf("4 - Alterar ocorrência\n");
        printf("5 - Excluir ocorrência\n");
        printf("6 - Alterar status\n");
        printf("0 - Sair\n");
        printf("Escolha uma opção: ");

        /* scanf devolve quantos valores conseguiu ler.
         * Se a pessoa digitar letra, devolve 0 e a gente
         * limpa a entrada e pede de novo. */
        leitura = scanf("%d", &opcao);
        limparBuffer();

        if (leitura != 1) {
            printf("Entrada inválida. Digite um número.\n");
            continue;
        }
        if (opcao < 0 || opcao > 6) {
            printf("Opção inválida. Escolha entre 0 e 6.\n");
            continue;
        }
        return opcao;
    }
}

/* Ponto de entrada do programa. 
 * Nesta etapa, as opções ainda são avisos: cada função
 * entra nas próximas etapas, uma por vez. */
int main(void) {     
    Ocorrencia *ocorrencias = NULL; /* Vetor dinâmico de ocorrências, ainda vazio. */    
    int quantidade = 0; /* Quantidade diz quantos registros existem. */     
    int capacidade = 0; /* Capacidade diz quantos cabem sem crescer. */
    int opcao;

    do {
        opcao = exibirMenu();

        switch (opcao) {
            case 1:
                printf("Registrar: entra na Etapa 2.\n");
                break;
            case 2:
                printf("Listar: entra na Etapa 3.\n");
                break;
            case 3:
                printf("Consultar: entra na Etapa 3.\n");
                break;
            case 4:
                printf("Alterar: entra na Etapa 4.\n");
                break;
            case 5:
                printf("Excluir: entra na Etapa 5.\n");
                break;
            case 6:
                printf("Alterar status: entra na Etapa 5.\n");
                break;
            case 0:
                printf("Encerrando o sistema.\n");
                break;
        }
    } while (opcao != 0);

    /* Libera a memória do vetor antes de sair. */
    free(ocorrencias);
    (void)quantidade;
    (void)capacidade;
    return 0;
}
