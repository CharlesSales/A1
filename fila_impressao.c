#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#define MAX_TRABALHOS 100
#define ARQUIVO_CSV "fila_impressao.csv"

typedef struct {
    int id;
    char arquivo[50];
    int paginas;
    char tipo;
} Trabalho;

typedef struct {
    Trabalho itens[MAX_TRABALHOS];
    int quantidade;
} FilaNormal;

typedef struct {
    Trabalho itens[MAX_TRABALHOS];
    int frente;
    int tras;
    int quantidade;
} FilaPrioritariaCircular;

void inicializarFilaNormal(FilaNormal *fila) {
    fila->quantidade = 0;
}

void inicializarFilaPrioritaria(FilaPrioritariaCircular *fila) {
    fila->frente = 0;
    fila->tras = -1;
    fila->quantidade = 0;
}

int filaNormalCheia(const FilaNormal *fila) {
    return fila->quantidade == MAX_TRABALHOS;
}

int filaNormalVazia(const FilaNormal *fila) {
    return fila->quantidade == 0;
}

int filaPrioritariaCheia(const FilaPrioritariaCircular *fila) {
    return fila->quantidade == MAX_TRABALHOS;
}

int filaPrioritariaVazia(const FilaPrioritariaCircular *fila) {
    return fila->quantidade == 0;
}

void lerTexto(const char *mensagem, char *destino, int tamanho) {
    printf("%s", mensagem);
    if (fgets(destino, tamanho, stdin) != NULL) {
        destino[strcspn(destino, "\n")] = '\0';
    }
}

int lerInteiro(const char *mensagem, int *valor) {
    char linha[64];
    int lido;
    char sobra;

    printf("%s", mensagem);
    if (fgets(linha, sizeof(linha), stdin) == NULL) {
        return 0;
    }

    lido = sscanf(linha, "%d %c", valor, &sobra);
    return lido == 1;
}

int lerTipoTrabalho(const char *mensagem, char *tipo) {
    char linha[16];

    printf("%s", mensagem);
    if (fgets(linha, sizeof(linha), stdin) == NULL) {
        return 0;
    }

    if (sscanf(linha, " %c", tipo) != 1) {
        return 0;
    }

    if (*tipo >= 'a' && *tipo <= 'z') {
        *tipo = (char)(*tipo - ('a' - 'A'));
    }

    return *tipo == 'N' || *tipo == 'P';
}

int indiceFisicoPrioritario(const FilaPrioritariaCircular *fila, int deslocamento) {
    return (fila->frente + deslocamento) % MAX_TRABALHOS;
}

int buscarNaFilaNormal(const FilaNormal *fila, int id) {
    int i;
    for (i = 0; i < fila->quantidade; i++) {
        if (fila->itens[i].id == id) {
            return i;
        }
    }
    return -1;
}

int buscarNaFilaPrioritaria(const FilaPrioritariaCircular *fila, int id) {
    int i;
    for (i = 0; i < fila->quantidade; i++) {
        int idx = indiceFisicoPrioritario(fila, i);
        if (fila->itens[idx].id == id) {
            return i;
        }
    }
    return -1;
}

int idJaExiste(const FilaNormal *normal, const FilaPrioritariaCircular *prioritaria, int id) {
    return buscarNaFilaNormal(normal, id) != -1 || buscarNaFilaPrioritaria(prioritaria, id) != -1;
}

void carregarFilasCSV(FilaNormal *normal, FilaPrioritariaCircular *prioritaria) {
    FILE *arquivo;
    char linha[256], linha_copia[256], *campo;
    int id, paginas;
    char arquivo_nome[50], tipo;

    arquivo = fopen(ARQUIVO_CSV, "r");
    if (arquivo == NULL) {
        printf("Arquivo CSV nao encontrado. Iniciando com filas vazias.\n\n");
        return;
    }

    fgets(linha, sizeof(linha), arquivo);

    while (fgets(linha, sizeof(linha), arquivo) != NULL) {
        strcpy(linha_copia, linha);
        linha_copia[strcspn(linha_copia, "\n")] = '\0';

        campo = strtok(linha_copia, ";");
        if (campo == NULL) continue;
        id = atoi(campo);

        campo = strtok(NULL, ";");
        if (campo == NULL) continue;
        strncpy(arquivo_nome, campo, sizeof(arquivo_nome) - 1);
        arquivo_nome[sizeof(arquivo_nome) - 1] = '\0';

        campo = strtok(NULL, ";");
        if (campo == NULL) continue;
        paginas = atoi(campo);

        campo = strtok(NULL, ";");
        if (campo == NULL) continue;
        tipo = campo[0];

        if (tipo == 'P' && !filaPrioritariaCheia(prioritaria)) {
            prioritaria->tras = (prioritaria->tras + 1) % MAX_TRABALHOS;
            prioritaria->itens[prioritaria->tras].id = id;
            strcpy(prioritaria->itens[prioritaria->tras].arquivo, arquivo_nome);
            prioritaria->itens[prioritaria->tras].paginas = paginas;
            prioritaria->itens[prioritaria->tras].tipo = tipo;
            prioritaria->quantidade++;
        } else if (tipo == 'N' && !filaNormalCheia(normal)) {
            normal->itens[normal->quantidade].id = id;
            strcpy(normal->itens[normal->quantidade].arquivo, arquivo_nome);
            normal->itens[normal->quantidade].paginas = paginas;
            normal->itens[normal->quantidade].tipo = tipo;
            normal->quantidade++;
        }
    }

    fclose(arquivo);
    printf("Filas carregadas com sucesso. Normal: %d | Prioritaria: %d\n\n", normal->quantidade, prioritaria->quantidade);
}

void salvarFilasCSV(const FilaNormal *normal, const FilaPrioritariaCircular *prioritaria) {
    FILE *arquivo;
    int i, idx;

    arquivo = fopen(ARQUIVO_CSV, "w");
    if (arquivo == NULL) {
        printf("Erro ao abrir arquivo para escrita.\n");
        return;
    }

    fprintf(arquivo, "id;arquivo;paginas;tipo\n");

    for (i = 0; i < normal->quantidade; i++) {
        fprintf(arquivo, "%d;%s;%d;%c\n",
                normal->itens[i].id, normal->itens[i].arquivo,
                normal->itens[i].paginas, normal->itens[i].tipo);
    }

    for (i = 0; i < prioritaria->quantidade; i++) {
        idx = indiceFisicoPrioritario(prioritaria, i);
        fprintf(arquivo, "%d;%s;%d;%c\n",
                prioritaria->itens[idx].id, prioritaria->itens[idx].arquivo,
                prioritaria->itens[idx].paginas, prioritaria->itens[idx].tipo);
    }

    fclose(arquivo);
}

void enfileirarNormal(FilaNormal *fila, Trabalho trabalho) {
    fila->itens[fila->quantidade] = trabalho;
    fila->quantidade++;
}

void enfileirarPrioritaria(FilaPrioritariaCircular *fila, Trabalho trabalho) {
    fila->tras = (fila->tras + 1) % MAX_TRABALHOS;
    fila->itens[fila->tras] = trabalho;
    fila->quantidade++;
}

int desenfileirarNormal(FilaNormal *fila, Trabalho *removido) {
    int i;

    if (filaNormalVazia(fila)) {
        return 0;
    }

    *removido = fila->itens[0];
    for (i = 0; i < fila->quantidade - 1; i++) {
        fila->itens[i] = fila->itens[i + 1];
    }
    fila->quantidade--;
    return 1;
}

int desenfileirarPrioritaria(FilaPrioritariaCircular *fila, Trabalho *removido) {
    if (filaPrioritariaVazia(fila)) {
        return 0;
    }

    *removido = fila->itens[fila->frente];
    fila->frente = (fila->frente + 1) % MAX_TRABALHOS;
    fila->quantidade--;

    if (fila->quantidade == 0) {
        fila->frente = 0;
        fila->tras = -1;
    }

    return 1;
}

int cancelarNaFilaNormal(FilaNormal *fila, int id, Trabalho *cancelado) {
    int i;
    int indice = buscarNaFilaNormal(fila, id);

    if (indice == -1) {
        return 0;
    }

    *cancelado = fila->itens[indice];
    for (i = indice; i < fila->quantidade - 1; i++) {
        fila->itens[i] = fila->itens[i + 1];
    }
    fila->quantidade--;
    return 1;
}

int cancelarNaFilaPrioritaria(FilaPrioritariaCircular *fila, int id, Trabalho *cancelado) {
    int i;
    int deslocamento = buscarNaFilaPrioritaria(fila, id);

    if (deslocamento == -1) {
        return 0;
    }

    *cancelado = fila->itens[indiceFisicoPrioritario(fila, deslocamento)];

    for (i = deslocamento; i < fila->quantidade - 1; i++) {
        int atual = indiceFisicoPrioritario(fila, i);
        int proximo = indiceFisicoPrioritario(fila, i + 1);
        fila->itens[atual] = fila->itens[proximo];
    }

    fila->quantidade--;

    if (fila->quantidade == 0) {
        fila->frente = 0;
        fila->tras = -1;
    } else {
        fila->tras = (fila->frente + fila->quantidade - 1) % MAX_TRABALHOS;
    }

    return 1;
}

void exibirTrabalho(const Trabalho *t) {
    printf("ID: %d\n", t->id);
    printf("Arquivo: %s\n", t->arquivo);
    printf("Paginas: %d\n", t->paginas);
    printf("Tipo: %c\n", t->tipo);
}

void enfileirarTrabalho(FilaNormal *normal, FilaPrioritariaCircular *prioritaria) {
    Trabalho novo;

    printf("\n--- Enfileirar Trabalho ---\n");

    if (!lerInteiro("ID: ", &novo.id)) {
        printf("ID invalido.\n");
        return;
    }

    if (novo.id < 0) {
        printf("ID invalido.\n");
        return;
    }

    if (idJaExiste(normal, prioritaria, novo.id)) {
        printf("Ja existe trabalho com esse ID.\n");
        return;
    }

    lerTexto("Nome do arquivo: ", novo.arquivo, sizeof(novo.arquivo));

    if (!lerInteiro("Quantidade de paginas: ", &novo.paginas) || novo.paginas <= 0) {
        printf("Quantidade de paginas invalida.\n");
        return;
    }

    if (!lerTipoTrabalho("Tipo (N normal / P prioritario): ", &novo.tipo)) {
        printf("Tipo invalido. Use N ou P.\n");
        return;
    }

    if (novo.tipo == 'P') {
        if (filaPrioritariaCheia(prioritaria)) {
            printf("Fila prioritaria cheia.\n");
            return;
        }
        enfileirarPrioritaria(prioritaria, novo);
        printf("Trabalho prioritario enfileirado com sucesso!\n");
    } else {
        if (filaNormalCheia(normal)) {
            printf("Fila normal cheia.\n");
            return;
        }
        enfileirarNormal(normal, novo);
        printf("Trabalho normal enfileirado com sucesso!\n");
    }
    salvarFilasCSV(normal, prioritaria);
}

void processarProximo(FilaNormal *normal, FilaPrioritariaCircular *prioritaria) {
    Trabalho processado;

    printf("\n--- Processar Proximo ---\n");

    if (!filaPrioritariaVazia(prioritaria)) {
        desenfileirarPrioritaria(prioritaria, &processado);
        printf("Processando trabalho prioritario:\n");
        exibirTrabalho(&processado);
        salvarFilasCSV(normal, prioritaria);
        return;
    }

    if (!filaNormalVazia(normal)) {
        desenfileirarNormal(normal, &processado);
        printf("Processando trabalho normal:\n");
        exibirTrabalho(&processado);
        salvarFilasCSV(normal, prioritaria);
        return;
    }

    printf("Nao ha trabalhos nas filas.\n");
}

void listarFilaPrioritaria(const FilaPrioritariaCircular *prioritaria) {
    int i;

    printf("\nFila prioritaria:\n");

    if (filaPrioritariaVazia(prioritaria)) {
        printf("(vazia)\n");
        return;
    }

    for (i = 0; i < prioritaria->quantidade; i++) {
        int idx = indiceFisicoPrioritario(prioritaria, i);
        printf("\nPosicao logica %d\n", i + 1);
        exibirTrabalho(&prioritaria->itens[idx]);
    }
}

void listarFilaNormal(const FilaNormal *normal) {
    int i;

    printf("\nFila normal:\n");

    if (filaNormalVazia(normal)) {
        printf("(vazia)\n");
        return;
    }

    for (i = 0; i < normal->quantidade; i++) {
        printf("\nPosicao %d\n", i + 1);
        exibirTrabalho(&normal->itens[i]);
    }
}

void listarFilas(const FilaNormal *normal, const FilaPrioritariaCircular *prioritaria) {
    printf("\n--- Listar Filas ---\n");
    listarFilaPrioritaria(prioritaria);
    listarFilaNormal(normal);
}

void buscarTrabalhoPorId(const FilaNormal *normal, const FilaPrioritariaCircular *prioritaria) {
    int id;
    int indice;

    printf("\n--- Buscar Trabalho por ID ---\n");

    if (!lerInteiro("Informe o ID: ", &id)) {
        printf("ID invalido.\n");
        return;
    }

    indice = buscarNaFilaPrioritaria(prioritaria, id);
    if (indice != -1) {
        int idx = indiceFisicoPrioritario(prioritaria, indice);
        printf("Encontrado na fila prioritaria:\n");
        exibirTrabalho(&prioritaria->itens[idx]);
        return;
    }

    indice = buscarNaFilaNormal(normal, id);
    if (indice != -1) {
        printf("Encontrado na fila normal:\n");
        exibirTrabalho(&normal->itens[indice]);
        return;
    }

    printf("Trabalho nao encontrado.\n");
}

void cancelarTrabalho(FilaNormal *normal, FilaPrioritariaCircular *prioritaria) {
    int id;
    Trabalho cancelado;

    printf("\n--- Cancelar Trabalho ---\n");

    if (!lerInteiro("Informe o ID a cancelar: ", &id)) {
        printf("ID invalido.\n");
        return;
    }

    if (cancelarNaFilaPrioritaria(prioritaria, id, &cancelado)) {
        printf("Trabalho cancelado da fila prioritaria:\n");
        exibirTrabalho(&cancelado);
        salvarFilasCSV(normal, prioritaria);
        return;
    }

    if (cancelarNaFilaNormal(normal, id, &cancelado)) {
        printf("Trabalho cancelado da fila normal:\n");
        exibirTrabalho(&cancelado);
        salvarFilasCSV(normal, prioritaria);
        return;
    }

    printf("Trabalho nao encontrado para cancelamento.\n");
}

void mostrarMenu(void) {
    printf("\n===== MENU FILA DE IMPRESSAO =====\n");
    printf("1. Enfileirar trabalho\n");
    printf("2. Processar proximo\n");
    printf("3. Listar filas\n");
    printf("4. Buscar trabalho por ID\n");
    printf("5. Cancelar trabalho\n");
    printf("0. Sair\n");
    printf("Escolha uma opcao: ");
}

int main(void) {
    FilaNormal filaNormal;
    FilaPrioritariaCircular filaPrioritaria;
    int opcao;

    inicializarFilaNormal(&filaNormal);
    inicializarFilaPrioritaria(&filaPrioritaria);
    carregarFilasCSV(&filaNormal, &filaPrioritaria);

    do {
        mostrarMenu();

        if (!lerInteiro("", &opcao)) {
            printf("Opcao invalida.\n");
            continue;
        }

        switch (opcao) {
            case 1:
                enfileirarTrabalho(&filaNormal, &filaPrioritaria);
                break;
            case 2:
                processarProximo(&filaNormal, &filaPrioritaria);
                break;
            case 3:
                listarFilas(&filaNormal, &filaPrioritaria);
                break;
            case 4:
                buscarTrabalhoPorId(&filaNormal, &filaPrioritaria);
                break;
            case 5:
                cancelarTrabalho(&filaNormal, &filaPrioritaria);
                break;
            case 0:
                printf("Encerrando o programa...\n");
                break;
            default:
                printf("Opcao invalida. Tente novamente.\n");
                break;
        }
    } while (opcao != 0);

    salvarFilasCSV(&filaNormal, &filaPrioritaria);
    printf("Filas salvas em %s\n", ARQUIVO_CSV);

    return 0;
}
