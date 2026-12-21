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
 * Registrar, listar e consultar já funcionam. As opções
 * restantes ainda são avisos e entram nas próximas etapas. */
int main(void) {     
    Ocorrencia *ocorrencias = NULL; /* Vetor dinâmico de ocorrências, ainda vazio. */    
    int quantidade = 0; /* Quantidade diz quantos registros existem. */     
    int capacidade = 0; /* Capacidade diz quantos cabem sem crescer. */
    int opcao;

    do {
        opcao = exibirMenu();

        switch (opcao) {
            case 1:
                registrarOcorrencia(&ocorrencias, &quantidade, &capacidade);
                break;
            case 2:
                listarOcorrencias(ocorrencias, quantidade);
                break;
            case 3:
                consultarOcorrencia(ocorrencias, quantidade);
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
    return 0;
}

/*
 * ============================================================
 * ETAPA 2: registrar com alocação dinâmica e realloc
 * ============================================================
 */

/* Lê uma linha de texto com fgets, que respeita o tamanho
 * do destino e não estoura o campo. Remove o Enter do fim. */
void lerTexto(char *destino, int tamanho) {
    if (fgets(destino, tamanho, stdin) != NULL) {
        /* strcspn acha a posição do Enter; trocar por '\0'
         * fecha a string sem o quebra de linha. */
        destino[strcspn(destino, "\n")] = '\0';
    } else {
        destino[0] = '\0';
    }
}

/* Preenche destino com a data e hora atuais no formato
 * DD/MM/AAAA HH:MM, usando a biblioteca time.h. */
void obterDataAtual(char *destino, int tamanho) {
    time_t agora = time(NULL);
    struct tm *info = localtime(&agora);
    strftime(destino, tamanho, "%d/%m/%Y %H:%M", info);
}

/* Traduz o status do enum para o texto da tela e do arquivo.
 * O enum guarda o valor; quem mostra é esta função. */
const char *statusParaTexto(Status status) {
    switch (status) {
        case ABERTA:       return "Aberta";
        case EM_ANDAMENTO: return "Em andamento";
        case CONCLUIDA:    return "Concluída";
        case CANCELADA:    return "Cancelada";
        case ARQUIVADA:    return "Arquivada";
    }
    return "Desconhecido";
}

/* Registra uma nova ocorrência no vetor dinâmico.
 * Se o vetor estiver cheio, dobra a capacidade com realloc
 * antes de guardar, sem limite fixo de registros. */
void registrarOcorrencia(Ocorrencia **ocorrencias, int *quantidade, int *capacidade) {
    /* Crescimento do vetor: quando quantidade iguala a
     * capacidade, dobra. Começa com 4 posições. */
    if (*quantidade == *capacidade) {
        int novaCapacidade = (*capacidade == 0) ? 4 : *capacidade * 2;

        /* O resultado do realloc vai para uma variável
         * temporária: se ele falhar e devolver NULL, o
         * endereço original continua guardado e nada se perde. */
        Ocorrencia *temporario = realloc(*ocorrencias,
                                         novaCapacidade * sizeof(Ocorrencia));
        if (temporario == NULL) {
            printf("Erro de memória. Ocorrência não registrada.\n");
            return;
        }
        *ocorrencias = temporario;
        *capacidade = novaCapacidade;
    }

    /* nova aponta para a próxima posição livre do vetor.
     * Preencher por ponteiro evita copiar a struct inteira. */
    Ocorrencia *nova = &(*ocorrencias)[*quantidade];

    /* Código sequencial gerado pelo sistema, a partir de 1.
     * Como nada é apagado de verdade, o código nunca se repete. */
    nova->codigo = *quantidade + 1;

    printf("\n--- Registrar ocorrência ---\n");
    printf("Usuário responsável: ");
    lerTexto(nova->usuario_responsavel, sizeof(nova->usuario_responsavel));
    printf("Título: ");
    lerTexto(nova->titulo, sizeof(nova->titulo));
    printf("Descrição: ");
    lerTexto(nova->descricao, sizeof(nova->descricao));
    printf("Local: ");
    lerTexto(nova->local, sizeof(nova->local));
    printf("Observação (pode deixar em branco): ");
    lerTexto(nova->observacao, sizeof(nova->observacao));

    /* Toda ocorrência nasce Aberta, com data de criação e
     * de atualização iguais, e sem data de conclusão. */
    nova->status = ABERTA;
    obterDataAtual(nova->data_criacao, sizeof(nova->data_criacao));
    strcpy(nova->data_atualizacao, nova->data_criacao);
    nova->data_conclusao[0] = '\0';

    (*quantidade)++;
    printf("Ocorrência %d registrada com status %s.\n",
           nova->codigo, statusParaTexto(nova->status));
}

/*
 * ============================================================
 * ETAPA 3: listar e consultar
 * ============================================================
 */

/* Procura uma ocorrência pelo código, percorrendo o vetor
 * do início ao fim. Devolve a posição encontrada, ou -1
 * quando o código não existe. */
int buscarPorCodigo(Ocorrencia *ocorrencias, int quantidade, int codigo) {
    for (int i = 0; i < quantidade; i++) {
        if (ocorrencias[i].codigo == codigo) {
            return i;
        }
    }
    return -1;
}

/* Mostra uma ocorrência completa, campo a campo. */
void exibirOcorrencia(Ocorrencia *ocorrencia) {
    printf("\n--- Ocorrência %d ---\n", ocorrencia->codigo);
    printf("Usuário responsável: %s\n", ocorrencia->usuario_responsavel);
    printf("Título: %s\n", ocorrencia->titulo);
    printf("Descrição: %s\n", ocorrencia->descricao);
    printf("Local: %s\n", ocorrencia->local);
    printf("Status: %s\n", statusParaTexto(ocorrencia->status));

    /* Observação em branco aparece como traço, para a tela
     * não ficar com uma linha vazia sem explicação. */
    printf("Observação: %s\n",
           ocorrencia->observacao[0] != '\0' ? ocorrencia->observacao : "-");
    printf("Data de criação: %s\n", ocorrencia->data_criacao);
    printf("Data de atualização: %s\n", ocorrencia->data_atualizacao);

    /* Enquanto não conclui, a data de conclusão está vazia
     * e aparece como traço. */
    printf("Data de conclusão: %s\n",
           ocorrencia->data_conclusao[0] != '\0' ? ocorrencia->data_conclusao : "-");
}

/* Lista todas as ocorrências em resumo */
void listarOcorrencias(Ocorrencia *ocorrencias, int quantidade) {
    if (quantidade == 0) {
        printf("Nenhuma ocorrência registrada.\n");
        return;
    }

    printf("\n--- Ocorrências registradas (%d) ---\n", quantidade);
    for (int i = 0; i < quantidade; i++) {
        printf("%d - %s | Status: %s | Criada em: %s\n",
               ocorrencias[i].codigo,
               ocorrencias[i].titulo,
               statusParaTexto(ocorrencias[i].status),
               ocorrencias[i].data_criacao);
    }
}

/* Consulta uma ocorrência pelo código, mostrando o registro
 * completo. */
void consultarOcorrencia(Ocorrencia *ocorrencias, int quantidade) {
    int codigo;
    int leitura;
    int posicao;

    /* Sem nenhum registro, não há o que consultar: avisa e
     * volta ao menu em vez de prender a pessoa no laço. */
    if (quantidade == 0) {
        printf("Nenhuma ocorrência registrada.\n");
        return;
    }

    while (1) {
        printf("\nDigite o código da ocorrência (0 para voltar ao menu): ");

        /* scanf devolve quantos valores conseguiu ler. Se a
         * pessoa digitar letra, devolve 0, a entrada é limpa
         * e o código é pedido de novo. */
        leitura = scanf("%d", &codigo);
        limparBuffer();

        if (leitura != 1) {
            printf("Entrada inválida. Digite um número.\n");
            continue;
        }
        if (codigo == 0) {
            return;
        }

        posicao = buscarPorCodigo(ocorrencias, quantidade, codigo);
        if (posicao == -1) {
            printf("Ocorrência %d não encontrada.\n", codigo);
            continue;
        }

        exibirOcorrencia(&ocorrencias[posicao]);
        return;
    }
}
