#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_OCORRENCIAS 100

/* 
 * Estrutura de Dados Expandida (Passo 2)
 * Reúne atributos descritivos, de autoria, de estado e de auditoria.
 */
typedef struct Ocorrencia
{
    int codigo; 
    char usuario_responsavel[50];
    char titulo[100];
    char descricao[300];
    char local[100];
    char status[20];
    char obsercacao[200];
    char data_criacao[20];
    char data_atualizacao[20];
    char data_conclusao[20];
} Ocorrencia;

/* Protótipos das funções do sistema */
void registrarOcorrencia(Ocorrencia **ocorrencias, int *quantidade);
void listarOcorrencias(Ocorrencia *ocorrencias, int quantidade);
void consultarOcorrencia(Ocorrencia *ocorrencias, int quantidade);
//void alterarOcorrencia();
//void excluirOcorrencia();
//void alterarStatus();

int main()
{
    Ocorrencia *ocorrencias = NULL;
    int quantidade = 0;
    int opcao;

    do
    {
        printf("\n===== SISTEMA DE REGISTRO DE OCORRENCIAS =====\n");
        printf("1. Registrar ocorrencia\n");
        printf("2. Listar ocorrencias\n");
        printf("3. Consultar ocorrencia\n");
        printf("4. Alterar ocorrencia\n");
        printf("5. Excluir ocorrencia\n");
        printf("6. Alterar status da ocorrencia\n");
        printf("0. Sair\n");
        printf("===============================================\n");
        printf("\nDigite uma opcao: ");
        
        if (scanf("%d", &opcao) != 1) {
            limparBuffer();
            printf("\n[Erro] Entrada invalida! Digite um numero inteiro.\n");
            opcao = -1;
            continue;
        }
        limparBuffer();

        switch (opcao)
        {

        case 1:
            registrarOcorrencia(&ocorrencias, &quantidade);
            break;

        case 2:
            listarOcorrencias(ocorrencias, quantidade);
            break;

        case 3:
            printf("\nConsultar ocorrencia\n");
            break;

        case 4:
            printf("\nAlterar ocorrencia\n");
            break;

        case 5:
            printf("\nExcluir ocorrencia\n");
            break;

        case 6:
            printf("\nAlterar status da ocorrencia\n");
            break;

        case 0:
            printf("\nEncerrando o sistema...\n");
            break;

        default:
            printf("\nOpcao invalida! Tente novamente.\n");
        }

    } while (opcao != 0);

    /* Liberação da memória alocada no Heap para evitar Memory Leak */
    if (ocorrencias != NULL) {
        free(ocorrencias);
        ocorrencias = NULL;
    }
    return 0;
}

/* Função utilitária para descartar caracteres residuais no buffer de entrada (stdin) */
void limparBuffer(void) {
    int c;
    while ((c = getchar()) != '\n' && c != EOF);
}

/* 
 * Função: registrarOcorrencia
 * Aloca dinamicamente o espaço no Heap via realloc e cadastra a ocorrência completa.
 */
void registrarOcorrencia(Ocorrencia **ocorrencias, int *quantidade)
{
    if (*quantidade >= MAX_OCORRENCIAS)
    {
        printf("\n[Erro] Limite maximo de %d ocorrencias atingido!\n", MAX_OCORRENCIAS);
        return;
    }
    Ocorrencia *temporario;

    temporario = realloc(*ocorrencias, (*quantidade + 1) * sizeof(Ocorrencia));

    if (temporario == NULL)
    {
        printf("\nErro ao alocar memoria!\n");
        return;
    }

    *ocorrencias = temporario;

    printf("\nMemoria alocada com sucesso!\n");

    Ocorrencia *nova = &(*ocorrencias)[*quantidade];
    nova->codigo = *quantidade + 1;

    printf("Título: ");
    fgets(nova->titulo, sizeof(nova->titulo), stdin);
    nova->titulo[strcspn(nova->titulo, "\n")] = '\0';

    printf("Descricao: ");
    fgets(nova->descricao, sizeof(nova->descricao), stdin);
    nova->descricao[strcspn(nova->descricao, "\n")] = '\0';

    printf("Local: ");
    fgets(nova->local, sizeof(nova->local), stdin);
    nova->local[strcspn(nova->local, "\n")] = '\0';

    strcpy(nova->status, "Aberta");

    (*quantidade)++;

    printf("\nOcorrencia registrada! Codigo: %d\n", nova->codigo);
}

void listarOcorrencias(Ocorrencia *ocorrencias, int quantidade) {
    for (int i = 0; i < quantidade; i++) {
        printf("Codigo: %d\n", ocorrencias[i].codigo);
        printf("Titulo: %s\n", ocorrencias[i].titulo);
        printf("Descricao: %s\n", ocorrencias[i].descricao);
        printf("Local: %s\n", ocorrencias[i].local);
        printf("Status: %s\n", ocorrencias[i].status);
        printf("----------------------------------------\n");
    }
}

void consultarOcorrencia(Ocorrencia *ocorrencias, int quantidade){
    int codigo;
    while (1){
         printf("\nCodigo da ocorrencia (0 para voltar ao menu): ");

         if (scanf("%d", &codigo) != 1) {
            limparBuffer();
            printf("\n[Erro] Codigo invalido! Digite um numero inteiro.\n");
            continue;
         }

         if (codigo == 0) {
            return;
        }

        int indice = buscarPorCodigo(ocorrencias, quantidade, codigo);
        if (indice == -1) {
            printf("\n[Erro] Nenhuma ocorrencia encontrada com o codigo %d. Tente novamente.\n", codigo);
            continue;
        }

        printf("\n");
        exibirOcorrencia(&ocorrencias[indice]);
        return;
    }
}