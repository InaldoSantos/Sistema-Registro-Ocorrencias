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

