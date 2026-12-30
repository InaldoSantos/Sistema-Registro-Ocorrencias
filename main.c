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

/* Arquivo onde as ocorrências ficam salvas entre uma abertura
 * e outra do programa, na pasta de onde ele é executado. */
#define ARQUIVO_OCORRENCIAS "ocorrencias.txt"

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

/* Perfis de quem usa o sistema, conforme os requisitos.
 * O usuário comum registra, consulta só as próprias, edita e
 * solicita cancelamento. O inspetor lista todas, pesquisa por
 * código, altera status, registra observações e exclui. */
typedef enum {
    USUARIO_COMUM,
    INSPETOR
} Perfil;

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
int exibirMenu(Perfil perfil, const char *nomeUsuario);
void lerTexto(char *destino, int tamanho);
void obterDataAtual(char *destino, int tamanho);
const char *statusParaTexto(Status status);
int buscarPorCodigo(Ocorrencia *ocorrencias, int quantidade, int codigo);
void exibirOcorrencia(Ocorrencia *ocorrencia);
void registrarOcorrencia(Ocorrencia **ocorrencias, int *quantidade, int *capacidade,
                         const char *nomeUsuario);
void listarOcorrencias(Ocorrencia *ocorrencias, int quantidade,
                       const char *nomeFiltro);
void consultarOcorrencia(Ocorrencia *ocorrencias, int quantidade,
                         const char *nomeFiltro);
int lerCampoAlteracao(char *campo, int tamanho, const char *rotulo);
void alterarOcorrencia(Ocorrencia *ocorrencias, int quantidade,
                       const char *nomeUsuario);
void excluirOcorrencia(Ocorrencia *ocorrencias, int quantidade);
void alterarStatus(Ocorrencia *ocorrencias, int quantidade);
void salvarOcorrencias(Ocorrencia *ocorrencias, int quantidade);
void carregarOcorrencias(Ocorrencia **ocorrencias, int *quantidade, int *capacidade);
void identificarUsuario(Perfil *perfil, char *nomeUsuario, int tamanho);
void solicitarCancelamento(Ocorrencia *ocorrencias, int quantidade,
                           const char *nomeUsuario);
void registrarObservacao(Ocorrencia *ocorrencias, int quantidade);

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

/* Mostra as opções do perfil de quem está usando, lê a
 * escolha e só devolve quando ela for um número inteiro
 * entre 0 e 6. Cada perfil só vê o que pode fazer. */
int exibirMenu(Perfil perfil, const char *nomeUsuario) {
    int opcao;
    int leitura;

    while (1) {
        printf("\n=== Sistema de Registro de Ocorrências ===\n");
        printf("Usuário: %s (%s)\n", nomeUsuario,
               perfil == INSPETOR ? "inspetor" : "usuário comum");
        if (perfil == USUARIO_COMUM) {
            printf("1 - Registrar ocorrência\n");
            printf("2 - Listar minhas ocorrências\n");
            printf("3 - Consultar ocorrência\n");
            printf("4 - Alterar ocorrência\n");
            printf("5 - Solicitar cancelamento\n");
        } else {
            printf("1 - Listar todas as ocorrências\n");
            printf("2 - Consultar ocorrência\n");
            printf("3 - Alterar status\n");
            printf("4 - Registrar observação\n");
            printf("5 - Excluir ocorrência\n");
        }
        printf("6 - Trocar de usuário\n");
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
 * Sistema completo: os dois perfis, as operações de cada um
 * e a persistência em arquivo. */
int main(void) {     
    Ocorrencia *ocorrencias = NULL; /* Vetor dinâmico de ocorrências, ainda vazio. */    
    int quantidade = 0; /* Quantidade diz quantos registros existem. */     
    int capacidade = 0; /* Capacidade diz quantos cabem sem crescer. */
    int opcao;
    Perfil perfil;
    char nomeUsuario[50];

    /* Carrega o que foi salvo na última vez antes de mostrar
     * o menu. Na primeira abertura o arquivo não existe e o
     * sistema começa vazio, sem erro. */
    carregarOcorrencias(&ocorrencias, &quantidade, &capacidade);

    /* Quem está usando, perfil e nome, vale para a sessão e
     * decide o menu e o que cada função enxerga. */
    identificarUsuario(&perfil, nomeUsuario, sizeof(nomeUsuario));

    do {
        opcao = exibirMenu(perfil, nomeUsuario);

        if (opcao == 6) {
            identificarUsuario(&perfil, nomeUsuario, sizeof(nomeUsuario));
            continue;
        }
        if (opcao == 0) {
            printf("Encerrando o sistema.\n");
            break;
        }

        /* O mesmo número chama funções diferentes conforme o
         * perfil, igual ao menu que foi mostrado. */
        if (perfil == USUARIO_COMUM) {
            switch (opcao) {
                case 1:
                    registrarOcorrencia(&ocorrencias, &quantidade,
                                        &capacidade, nomeUsuario);
                    break;
                case 2:
                    listarOcorrencias(ocorrencias, quantidade, nomeUsuario);
                    break;
                case 3:
                    consultarOcorrencia(ocorrencias, quantidade, nomeUsuario);
                    break;
                case 4:
                    alterarOcorrencia(ocorrencias, quantidade, nomeUsuario);
                    break;
                case 5:
                    solicitarCancelamento(ocorrencias, quantidade,
                                          nomeUsuario);
                    break;
            }
        } else {
            switch (opcao) {
                case 1:
                    /* Nome de filtro NULL: o inspetor lista todas. */
                    listarOcorrencias(ocorrencias, quantidade, NULL);
                    break;
                case 2:
                    consultarOcorrencia(ocorrencias, quantidade, NULL);
                    break;
                case 3:
                    alterarStatus(ocorrencias, quantidade);
                    break;
                case 4:
                    registrarObservacao(ocorrencias, quantidade);
                    break;
                case 5:
                    excluirOcorrencia(ocorrencias, quantidade);
                    break;
            }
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
 * do destino e não estoura o campo. Remove o Enter do fim.
 * Se o texto for maior que o campo, o resto da linha é
 * descartado para não entrar como resposta da próxima
 * pergunta. */
void lerTexto(char *destino, int tamanho) {
    if (fgets(destino, tamanho, stdin) != NULL) {
        if (strchr(destino, '\n') != NULL) {
            /* strcspn acha a posição do Enter; trocar por '\0'
             * fecha a string sem o quebra de linha. */
            destino[strcspn(destino, "\n")] = '\0';
        } else {
            /* Não veio Enter: o texto encheu o campo e ainda
             * sobrou linha para descartar. */
            limparBuffer();
        }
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
void registrarOcorrencia(Ocorrencia **ocorrencias, int *quantidade, int *capacidade,
                         const char *nomeUsuario) {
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

    /* O responsável é quem está usando o sistema, sem
     * perguntar de novo a cada registro. */
    strcpy(nova->usuario_responsavel, nomeUsuario);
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
    salvarOcorrencias(*ocorrencias, *quantidade);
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

/* Lista as ocorrências em resumo. Com nome de filtro, só as
 * daquele usuário, que é a listagem do usuário comum. Com
 * filtro NULL, todas, que é a listagem do inspetor. */
void listarOcorrencias(Ocorrencia *ocorrencias, int quantidade,
                       const char *nomeFiltro) {
    int mostradas = 0;

    for (int i = 0; i < quantidade; i++) {
        if (nomeFiltro == NULL ||
            strcmp(ocorrencias[i].usuario_responsavel, nomeFiltro) == 0) {
            mostradas++;
        }
    }

    if (mostradas == 0) {
        printf("%s\n", nomeFiltro == NULL
               ? "Nenhuma ocorrência registrada."
               : "Você ainda não tem ocorrências registradas.");
        return;
    }

    printf("\n--- %s (%d) ---\n",
           nomeFiltro == NULL ? "Ocorrências registradas"
                              : "Minhas ocorrências",
           mostradas);
    for (int i = 0; i < quantidade; i++) {
        if (nomeFiltro != NULL &&
            strcmp(ocorrencias[i].usuario_responsavel, nomeFiltro) != 0) {
            continue;
        }
        printf("%d - %s | Status: %s | Criada em: %s\n",
               ocorrencias[i].codigo,
               ocorrencias[i].titulo,
               statusParaTexto(ocorrencias[i].status),
               ocorrencias[i].data_criacao);
    }
}

/* Consulta uma ocorrência pelo código, mostrando o registro
 * completo. Com nome de filtro, o usuário comum só consulta
 * as próprias. Com filtro NULL, o inspetor consulta qualquer
 * uma. */
void consultarOcorrencia(Ocorrencia *ocorrencias, int quantidade,
                         const char *nomeFiltro) {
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
        if (nomeFiltro != NULL &&
            strcmp(ocorrencias[posicao].usuario_responsavel,
                   nomeFiltro) != 0) {
            printf("A ocorrência %d não é sua.\n", codigo);
            continue;
        }

        exibirOcorrencia(&ocorrencias[posicao]);
        return;
    }
}

/*
 * ============================================================
 * ETAPA 4: alterar ocorrência
 * ============================================================
 */

/* Pergunta um campo da alteração, mostrando o valor atual.
 * Enter em branco mantém o valor, texto digitado substitui.
 * Devolve 1 quando o campo mudou e 0 quando ficou igual. */
int lerCampoAlteracao(char *campo, int tamanho, const char *rotulo) {
    /* Buffer temporário do tamanho do maior campo, a descrição.
     * A leitura usa o tamanho do próprio campo, para nunca
     * estourar o destino ao copiar de volta. */
    char novo[300];

    printf("%s atual: %s\n", rotulo, campo[0] != '\0' ? campo : "-");
    printf("Novo valor (Enter mantém): ");
    lerTexto(novo, tamanho);

    /* Em branco mantém. Texto igual ao atual também não é
     * mudança, então a data de atualização não se mexe. */
    if (novo[0] == '\0' || strcmp(novo, campo) == 0) {
        return 0;
    }

    strcpy(campo, novo);
    return 1;
}

/* Altera título, descrição, local e observação de uma
 * ocorrência. Código, usuário responsável, status e datas
 * ficam fora: código é a identidade, responsável é a autoria,
 * status é papel do inspetor e as datas são do sistema. Só o
 * dono altera a própria ocorrência. */
void alterarOcorrencia(Ocorrencia *ocorrencias, int quantidade,
                       const char *nomeUsuario) {
    int codigo;
    int leitura;
    int posicao;
    int alterou = 0;
    Ocorrencia *ocorrencia;

    /* Sem nenhum registro, avisa e volta ao menu, igual ao
     * consultar. */
    if (quantidade == 0) {
        printf("Nenhuma ocorrência registrada.\n");
        return;
    }

    /* Mesmo laço do consultar: letra ou código inexistente
     * avisa e pede de novo, 0 volta ao menu. */
    while (1) {
        printf("\nDigite o código da ocorrência (0 para voltar ao menu): ");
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
        break;
    }

    /* Ponteiro direto para o registro dentro do vetor: mexer
     * nele altera o registro guardado, sem cópia. */
    ocorrencia = &ocorrencias[posicao];

    if (strcmp(ocorrencia->usuario_responsavel, nomeUsuario) != 0) {
        printf("A ocorrência %d não é sua.\n", ocorrencia->codigo);
        return;
    }

    /* Cancelada e arquivada são histórico para auditoria e
     * não se alteram. */
    if (ocorrencia->status == CANCELADA || ocorrencia->status == ARQUIVADA) {
        printf("Ocorrência %d está %s e não pode ser alterada.\n",
               ocorrencia->codigo, statusParaTexto(ocorrencia->status));
        return;
    }

    /* Mostra o registro completo antes de perguntar, para a
     * pessoa ver o que está alterando. */
    exibirOcorrencia(ocorrencia);
    printf("\n--- Alterar ocorrência %d ---\n", ocorrencia->codigo);
    printf("Deixe em branco para manter o valor atual.\n");

    /* Cada campo devolve se mudou. Somando os resultados,
     * alterou fica maior que zero se algo mudou. */
    alterou += lerCampoAlteracao(ocorrencia->titulo,
                                 sizeof(ocorrencia->titulo), "Título");
    alterou += lerCampoAlteracao(ocorrencia->descricao,
                                 sizeof(ocorrencia->descricao), "Descrição");
    alterou += lerCampoAlteracao(ocorrencia->local,
                                 sizeof(ocorrencia->local), "Local");
    alterou += lerCampoAlteracao(ocorrencia->observacao,
                                 sizeof(ocorrencia->observacao), "Observação");

    if (alterou == 0) {
        printf("Nenhum campo foi alterado.\n");
        return;
    }

    /* Só renova a data de atualização quando algo mudou de
     * verdade. */
    obterDataAtual(ocorrencia->data_atualizacao,
                   sizeof(ocorrencia->data_atualizacao));
    salvarOcorrencias(ocorrencias, quantidade);
    printf("Ocorrência %d alterada.\n", ocorrencia->codigo);
    exibirOcorrencia(ocorrencia);
}

/*
 * ============================================================
 * ETAPA 5: exclusão lógica e alterar status
 * ============================================================
 */

/* Exclui uma ocorrência mudando o status para CANCELADA.
 * O registro continua no vetor, para preservar o histórico,
 * e segue aparecendo na listagem e no consultar. */
void excluirOcorrencia(Ocorrencia *ocorrencias, int quantidade) {
    int codigo;
    int leitura;
    int posicao;
    char resposta[10];
    Ocorrencia *ocorrencia;

    if (quantidade == 0) {
        printf("Nenhuma ocorrência registrada.\n");
        return;
    }

    /* Mesmo laço do consultar e do alterar: letra ou código
     * inexistente avisa e pede de novo, 0 volta ao menu. */
    while (1) {
        printf("\nDigite o código da ocorrência (0 para voltar ao menu): ");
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
        break;
    }

    ocorrencia = &ocorrencias[posicao];

    /* Cancelada e arquivada são estados finais de histórico:
     * não se excluem de novo. */
    if (ocorrencia->status == CANCELADA || ocorrencia->status == ARQUIVADA) {
        printf("Ocorrência %d está %s e não pode ser excluída.\n",
               ocorrencia->codigo, statusParaTexto(ocorrencia->status));
        return;
    }

    /* Mostra o registro completo e pede confirmação antes de
     * cancelar, porque é a ação mais destrutiva do sistema. */
    exibirOcorrencia(ocorrencia);
    while (1) {
        printf("\nConfirma o cancelamento? (s/n): ");
        lerTexto(resposta, sizeof(resposta));

        if (resposta[0] == 's' || resposta[0] == 'S') {
            break;
        }
        if (resposta[0] == 'n' || resposta[0] == 'N') {
            printf("Cancelamento não confirmado. Nada mudou.\n");
            return;
        }
        printf("Resposta inválida. Digite s ou n.\n");
    }

    /* Exclusão lógica: só o status muda. A data de conclusão,
     * se existir, fica como histórico de que ela concluiu. */
    ocorrencia->status = CANCELADA;
    obterDataAtual(ocorrencia->data_atualizacao,
                   sizeof(ocorrencia->data_atualizacao));
    salvarOcorrencias(ocorrencias, quantidade);
    printf("Ocorrência %d excluída (status Cancelada). "
           "O registro continua no histórico.\n", ocorrencia->codigo);
}

/* Altera o status de uma ocorrência para Aberta, Em andamento,
 * Concluída ou Arquivada. Cancelada não entra aqui: cancelar é
 * papel da opção 5, excluir, que pede confirmação. */
void alterarStatus(Ocorrencia *ocorrencias, int quantidade) {
    int codigo;
    int leitura;
    int posicao;
    int opcao;
    Ocorrencia *ocorrencia;
    Status novoStatus;

    /* As opções da tela na ordem, sem a CANCELADA. O índice da
     * opção escolhida, menos 1, aponta para o status dela. */
    Status opcoes[4] = {ABERTA, EM_ANDAMENTO, CONCLUIDA, ARQUIVADA};

    if (quantidade == 0) {
        printf("Nenhuma ocorrência registrada.\n");
        return;
    }

    while (1) {
        printf("\nDigite o código da ocorrência (0 para voltar ao menu): ");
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
        break;
    }

    ocorrencia = &ocorrencias[posicao];

    /* Estado final de histórico não muda de status, igual à
     * regra de não alterar da Etapa 4. */
    if (ocorrencia->status == CANCELADA || ocorrencia->status == ARQUIVADA) {
        printf("Ocorrência %d está %s e não pode mudar de status.\n",
               ocorrencia->codigo, statusParaTexto(ocorrencia->status));
        return;
    }

    printf("\nOcorrência %d, status atual: %s\n",
           ocorrencia->codigo, statusParaTexto(ocorrencia->status));

    while (1) {
        printf("1 - Aberta\n");
        printf("2 - Em andamento\n");
        printf("3 - Concluída\n");
        printf("4 - Arquivada\n");
        printf("0 - Voltar sem mudar\n");
        printf("Novo status: ");

        leitura = scanf("%d", &opcao);
        limparBuffer();

        if (leitura != 1) {
            printf("Entrada inválida. Digite um número.\n");
            continue;
        }
        if (opcao == 0) {
            printf("Nada mudou.\n");
            return;
        }
        if (opcao < 1 || opcao > 4) {
            printf("Opção inválida. Escolha entre 0 e 4.\n");
            continue;
        }
        break;
    }

    novoStatus = opcoes[opcao - 1];

    if (novoStatus == ocorrencia->status) {
        printf("A ocorrência já está %s. Nada mudou.\n",
               statusParaTexto(ocorrencia->status));
        return;
    }

    /* A data de conclusão acompanha o status: virar Concluída
     * preenche, sair de Concluída para Aberta ou Em andamento
     * limpa, e arquivar uma concluída mantém, porque ela
     * concluiu de verdade. */
    if (novoStatus == CONCLUIDA) {
        obterDataAtual(ocorrencia->data_conclusao,
                       sizeof(ocorrencia->data_conclusao));
    } else if (ocorrencia->status == CONCLUIDA && novoStatus != ARQUIVADA) {
        ocorrencia->data_conclusao[0] = '\0';
    }

    printf("Status da ocorrência %d alterado de %s para %s.\n",
           ocorrencia->codigo,
           statusParaTexto(ocorrencia->status),
           statusParaTexto(novoStatus));
    ocorrencia->status = novoStatus;
    obterDataAtual(ocorrencia->data_atualizacao,
                   sizeof(ocorrencia->data_atualizacao));
    salvarOcorrencias(ocorrencias, quantidade);
    exibirOcorrencia(ocorrencia);
}

/*
 * ============================================================
 * ETAPA 6: persistência em arquivo
 * ============================================================
 */

/* Salva todas as ocorrências no arquivo, sobrescrevendo o
 * conteúdo anterior. Formato de texto, um campo por linha: a
 * primeira linha é a quantidade de registros e depois vêm dez
 * linhas por ocorrência, na ordem da struct. Campo vazio vira
 * linha vazia. É chamada depois de cada mudança, registrar,
 * alterar, excluir, alterar status, solicitar cancelamento e
 * registrar observação, para não perder nada se o
 * programa fechar sem sair pelo menu. */
void salvarOcorrencias(Ocorrencia *ocorrencias, int quantidade) {
    FILE *arquivo = fopen(ARQUIVO_OCORRENCIAS, "w");

    /* Se não der para abrir, por exemplo pasta sem permissão,
     * avisa e segue: os dados continuam na memória. */
    if (arquivo == NULL) {
        printf("Aviso: não foi possível salvar em %s.\n",
               ARQUIVO_OCORRENCIAS);
        return;
    }

    fprintf(arquivo, "%d\n", quantidade);
    for (int i = 0; i < quantidade; i++) {
        fprintf(arquivo, "%d\n", ocorrencias[i].codigo);
        fprintf(arquivo, "%s\n", ocorrencias[i].usuario_responsavel);
        fprintf(arquivo, "%s\n", ocorrencias[i].titulo);
        fprintf(arquivo, "%s\n", ocorrencias[i].descricao);
        fprintf(arquivo, "%s\n", ocorrencias[i].local);

        /* O status vai como número, o valor do enum. Quem
         * traduz para a tela é o statusParaTexto. */
        fprintf(arquivo, "%d\n", ocorrencias[i].status);
        fprintf(arquivo, "%s\n", ocorrencias[i].observacao);
        fprintf(arquivo, "%s\n", ocorrencias[i].data_criacao);
        fprintf(arquivo, "%s\n", ocorrencias[i].data_atualizacao);
        fprintf(arquivo, "%s\n", ocorrencias[i].data_conclusao);
    }

    fclose(arquivo);
}

/* Lê uma linha do arquivo para dentro de um campo, removendo o
 * Enter do fim. Linha vazia volta como campo vazio, que é o
 * caso da observação e da data de conclusão. */
static void lerCampoArquivo(FILE *arquivo, char *destino, int tamanho) {
    if (fgets(destino, tamanho, arquivo) == NULL) {
        destino[0] = '\0';
        return;
    }
    destino[strcspn(destino, "\r\n")] = '\0';
}

/* Carrega as ocorrências salvas, montando o vetor com realloc
 * no mesmo padrão do registrar. Sem arquivo, é a primeira
 * abertura: começa vazio, sem erro. */
void carregarOcorrencias(Ocorrencia **ocorrencias, int *quantidade,
                         int *capacidade) {
    FILE *arquivo = fopen(ARQUIVO_OCORRENCIAS, "r");
    int quantidadeArquivo;
    char linha[20];

    if (arquivo == NULL) {
        return;
    }

    /* A primeira linha diz quantos registros vêm depois. */
    lerCampoArquivo(arquivo, linha, sizeof(linha));
    quantidadeArquivo = atoi(linha);
    if (quantidadeArquivo <= 0) {
        fclose(arquivo);
        return;
    }

    /* Aloca de uma vez o espaço dos registros salvos. O
     * resultado do realloc vai para variável temporária, igual
     * ao registrar. */
    Ocorrencia *temporario = realloc(*ocorrencias,
                                     quantidadeArquivo * sizeof(Ocorrencia));
    if (temporario == NULL) {
        printf("Aviso: sem memória para carregar as ocorrências salvas.\n");
        fclose(arquivo);
        return;
    }
    *ocorrencias = temporario;
    *capacidade = quantidadeArquivo;

    for (int i = 0; i < quantidadeArquivo; i++) {
        Ocorrencia *ocorrencia = &(*ocorrencias)[i];
        int statusLido;

        lerCampoArquivo(arquivo, linha, sizeof(linha));
        ocorrencia->codigo = atoi(linha);
        lerCampoArquivo(arquivo, ocorrencia->usuario_responsavel,
                        sizeof(ocorrencia->usuario_responsavel));
        lerCampoArquivo(arquivo, ocorrencia->titulo,
                        sizeof(ocorrencia->titulo));
        lerCampoArquivo(arquivo, ocorrencia->descricao,
                        sizeof(ocorrencia->descricao));
        lerCampoArquivo(arquivo, ocorrencia->local,
                        sizeof(ocorrencia->local));

        /* Status fora do intervalo do enum não existe: avisa e
         * trata como Aberta, em vez de carregar valor inválido. */
        lerCampoArquivo(arquivo, linha, sizeof(linha));
        statusLido = atoi(linha);
        if (statusLido < ABERTA || statusLido > ARQUIVADA) {
            printf("Aviso: status inválido da ocorrência %d no arquivo, "
                   "carregada como Aberta.\n", ocorrencia->codigo);
            statusLido = ABERTA;
        }
        ocorrencia->status = (Status) statusLido;

        lerCampoArquivo(arquivo, ocorrencia->observacao,
                        sizeof(ocorrencia->observacao));
        lerCampoArquivo(arquivo, ocorrencia->data_criacao,
                        sizeof(ocorrencia->data_criacao));
        lerCampoArquivo(arquivo, ocorrencia->data_atualizacao,
                        sizeof(ocorrencia->data_atualizacao));
        lerCampoArquivo(arquivo, ocorrencia->data_conclusao,
                        sizeof(ocorrencia->data_conclusao));
    }

    *quantidade = quantidadeArquivo;
    fclose(arquivo);
}

/*
 * ============================================================
 * ETAPA 7: perfis de usuário comum e inspetor
 * ============================================================
 */

/* Pergunta quem está usando o sistema: o perfil e o nome.
 * Sem senha e sem cadastro, porque os requisitos falam em
 * perfis e no que cada um pode fazer, não em autenticação. O
 * nome vale para a sessão: vira o responsável ao registrar e
 * é a chave do filtro das próprias ocorrências. A comparação
 * é exata, então a pessoa digita sempre do mesmo jeito. */
void identificarUsuario(Perfil *perfil, char *nomeUsuario, int tamanho) {
    int opcao;
    int leitura;

    printf("\n=== Sistema de Registro de Ocorrências ===\n");
    while (1) {
        printf("1 - Usuário comum\n");
        printf("2 - Inspetor\n");
        printf("Escolha o perfil: ");

        leitura = scanf("%d", &opcao);
        limparBuffer();

        if (leitura != 1) {
            printf("Entrada inválida. Digite um número.\n");
            continue;
        }
        if (opcao != 1 && opcao != 2) {
            printf("Opção inválida. Escolha 1 ou 2.\n");
            continue;
        }
        break;
    }
    *perfil = (opcao == 2) ? INSPETOR : USUARIO_COMUM;

    /* Nome em branco não identifica ninguém: pede de novo. */
    while (1) {
        printf("Seu nome: ");
        lerTexto(nomeUsuario, tamanho);
        if (nomeUsuario[0] != '\0') {
            break;
        }
        printf("Digite um nome para continuar.\n");
    }
}

/* Acrescenta um texto ao fim da observação, separando do que
 * já estava lá, sem apagar o histórico e sem estourar o
 * tamanho do campo: se não couber inteiro, entra o que couber. */
static void acrescentarObservacao(Ocorrencia *ocorrencia, const char *texto) {
    int espaco;

    if (ocorrencia->observacao[0] == '\0') {
        strncpy(ocorrencia->observacao, texto,
                sizeof(ocorrencia->observacao) - 1);
        ocorrencia->observacao[sizeof(ocorrencia->observacao) - 1] = '\0';
        return;
    }

    espaco = (int) sizeof(ocorrencia->observacao) - 1
             - (int) strlen(ocorrencia->observacao);
    if (espaco > 3) {
        strcat(ocorrencia->observacao, " | ");
        strncat(ocorrencia->observacao, texto, espaco - 3);
    }
}

/* O usuário comum solicita o cancelamento de uma ocorrência
 * dele. O pedido fica registrado na observação e o status não
 * muda ainda: quem efetiva é o inspetor, pela opção excluir
 * do menu dele, ou responde com uma observação. */
void solicitarCancelamento(Ocorrencia *ocorrencias, int quantidade,
                           const char *nomeUsuario) {
    int codigo;
    int leitura;
    int posicao;
    char resposta[10];
    Ocorrencia *ocorrencia;

    if (quantidade == 0) {
        printf("Você ainda não tem ocorrências registradas.\n");
        return;
    }

    /* Mesmo laço do consultar e do alterar: letra ou código
     * inexistente avisa e pede de novo, 0 volta ao menu. */
    while (1) {
        printf("\nDigite o código da ocorrência (0 para voltar ao menu): ");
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
        if (strcmp(ocorrencias[posicao].usuario_responsavel,
                   nomeUsuario) != 0) {
            printf("A ocorrência %d não é sua.\n", codigo);
            continue;
        }
        break;
    }

    ocorrencia = &ocorrencias[posicao];

    /* Estado final de histórico não recebe pedido novo. */
    if (ocorrencia->status == CANCELADA || ocorrencia->status == ARQUIVADA) {
        printf("Ocorrência %d está %s e não pode ser cancelada.\n",
               ocorrencia->codigo, statusParaTexto(ocorrencia->status));
        return;
    }

    /* Pedido já registrado não se duplica. */
    if (strstr(ocorrencia->observacao, "Cancelamento solicitado") != NULL) {
        printf("O cancelamento da ocorrência %d já foi solicitado e "
               "aguarda o inspetor.\n", ocorrencia->codigo);
        return;
    }

    exibirOcorrencia(ocorrencia);
    while (1) {
        printf("\nConfirma a solicitação de cancelamento? (s/n): ");
        lerTexto(resposta, sizeof(resposta));

        if (resposta[0] == 's' || resposta[0] == 'S') {
            break;
        }
        if (resposta[0] == 'n' || resposta[0] == 'N') {
            printf("Solicitação não confirmada. Nada mudou.\n");
            return;
        }
        printf("Resposta inválida. Digite s ou n.\n");
    }

    acrescentarObservacao(ocorrencia,
                          "Cancelamento solicitado pelo usuário.");
    obterDataAtual(ocorrencia->data_atualizacao,
                   sizeof(ocorrencia->data_atualizacao));
    salvarOcorrencias(ocorrencias, quantidade);
    printf("Cancelamento da ocorrência %d solicitado. "
           "O inspetor vai avaliar.\n", ocorrencia->codigo);
}

/* O inspetor registra uma observação numa ocorrência,
 * acrescentando ao que já estava lá para preservar o
 * histórico, incluindo um pedido de cancelamento. */
void registrarObservacao(Ocorrencia *ocorrencias, int quantidade) {
    int codigo;
    int leitura;
    int posicao;
    char nova[200];
    Ocorrencia *ocorrencia;

    if (quantidade == 0) {
        printf("Nenhuma ocorrência registrada.\n");
        return;
    }

    while (1) {
        printf("\nDigite o código da ocorrência (0 para voltar ao menu): ");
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
        break;
    }

    ocorrencia = &ocorrencias[posicao];

    if (ocorrencia->status == CANCELADA || ocorrencia->status == ARQUIVADA) {
        printf("Ocorrência %d está %s e não recebe observação nova.\n",
               ocorrencia->codigo, statusParaTexto(ocorrencia->status));
        return;
    }

    printf("\nOcorrência %d, observação atual: %s\n",
           ocorrencia->codigo,
           ocorrencia->observacao[0] != '\0' ? ocorrencia->observacao : "-");
    printf("Nova observação (Enter cancela): ");
    lerTexto(nova, sizeof(nova));

    if (nova[0] == '\0') {
        printf("Nenhuma observação registrada.\n");
        return;
    }

    acrescentarObservacao(ocorrencia, nova);
    obterDataAtual(ocorrencia->data_atualizacao,
                   sizeof(ocorrencia->data_atualizacao));
    salvarOcorrencias(ocorrencias, quantidade);
    printf("Observação registrada na ocorrência %d.\n", ocorrencia->codigo);
    exibirOcorrencia(ocorrencia);
}
