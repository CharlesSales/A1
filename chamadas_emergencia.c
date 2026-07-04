#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#define MAX_CHAMADAS 100
#define ARQUIVO_CSV "chamadas.csv"

typedef struct {
    int protocolo;
    char local[50];
    char tipo[30];
    char horario[20];
} Chamada;

typedef struct {
    Chamada itens[MAX_CHAMADAS];
    int topo;
} PilhaChamadas;

void inicializarPilha(PilhaChamadas *pilha) {
    pilha->topo = -1;
}

int pilhaVazia(const PilhaChamadas *pilha) {
    return pilha->topo == -1;
}

int pilhaCheia(const PilhaChamadas *pilha) {
    return pilha->topo == MAX_CHAMADAS - 1;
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

int buscarProtocolo(const PilhaChamadas *pilha, int protocolo) {
    int i;
    for (i = 0; i <= pilha->topo; i++) {
        if (pilha->itens[i].protocolo == protocolo) {
            return i;
        }
    }
    return -1;
}

void carregarChamadasCSV(PilhaChamadas *pilha) {
    FILE *arquivo;
    char linha[256], linha_copia[256], *campo;
    int protocolo;
    char local[50], tipo[30], horario[20];

    arquivo = fopen(ARQUIVO_CSV, "r");
    if (arquivo == NULL) {
        printf("Arquivo CSV nao encontrado. Iniciando com pilha vazia.\n\n");
        return;
    }

    fgets(linha, sizeof(linha), arquivo);

    while (fgets(linha, sizeof(linha), arquivo) != NULL && pilha->topo < MAX_CHAMADAS - 1) {
        strcpy(linha_copia, linha);
        linha_copia[strcspn(linha_copia, "\n")] = '\0';

        campo = strtok(linha_copia, ";");
        if (campo == NULL) continue;
        protocolo = atoi(campo);

        campo = strtok(NULL, ";");
        if (campo == NULL) continue;
        strncpy(local, campo, sizeof(local) - 1);
        local[sizeof(local) - 1] = '\0';

        campo = strtok(NULL, ";");
        if (campo == NULL) continue;
        strncpy(tipo, campo, sizeof(tipo) - 1);
        tipo[sizeof(tipo) - 1] = '\0';

        campo = strtok(NULL, ";");
        if (campo == NULL) continue;
        strncpy(horario, campo, sizeof(horario) - 1);
        horario[sizeof(horario) - 1] = '\0';

        pilha->topo++;
        pilha->itens[pilha->topo].protocolo = protocolo;
        strcpy(pilha->itens[pilha->topo].local, local);
        strcpy(pilha->itens[pilha->topo].tipo, tipo);
        strcpy(pilha->itens[pilha->topo].horario, horario);
    }

    fclose(arquivo);
    printf("Pilha carregada com sucesso. Total: %d chamadas.\n\n", pilha->topo + 1);
}

void salvarChamadasCSV(const PilhaChamadas *pilha) {
    FILE *arquivo;
    int i;

    arquivo = fopen(ARQUIVO_CSV, "w");
    if (arquivo == NULL) {
        printf("Erro ao abrir arquivo para escrita.\n");
        return;
    }

    fprintf(arquivo, "protocolo;local;tipo;horario\n");
    for (i = 0; i <= pilha->topo; i++) {
        fprintf(arquivo, "%d;%s;%s;%s\n",
                pilha->itens[i].protocolo, pilha->itens[i].local,
                pilha->itens[i].tipo, pilha->itens[i].horario);
    }
    fclose(arquivo);
}

void registrarChamada(PilhaChamadas *pilha) {
    Chamada nova;

    printf("\n--- Registrar Chamada (PUSH) ---\n");

    if (pilhaCheia(pilha)) {
        printf("Pilha cheia. Nao e possivel registrar novas chamadas.\n");
        return;
    }

    if (!lerInteiro("Protocolo: ", &nova.protocolo)) {
        printf("Entrada invalida para protocolo.\n");
        return;
    }

    if (buscarProtocolo(pilha, nova.protocolo) != -1) {
        printf("Ja existe uma chamada com esse protocolo.\n");
        return;
    }

    lerTexto("Local da emergencia: ", nova.local, sizeof(nova.local));
    lerTexto("Tipo da ocorrencia: ", nova.tipo, sizeof(nova.tipo));
    lerTexto("Horario da chamada: ", nova.horario, sizeof(nova.horario));

    pilha->topo++;
    pilha->itens[pilha->topo] = nova;

    printf("Chamada registrada com sucesso no topo da pilha!\n");
    salvarChamadasCSV(pilha);
}

void consultarUltimaChamada(const PilhaChamadas *pilha) {
    const Chamada *topo;

    printf("\n--- Consultar Ultima Chamada (PEEK) ---\n");

    if (pilhaVazia(pilha)) {
        printf("Pilha vazia. Nenhuma chamada registrada.\n");
        return;
    }

    topo = &pilha->itens[pilha->topo];
    printf("Protocolo: %d\n", topo->protocolo);
    printf("Local: %s\n", topo->local);
    printf("Tipo: %s\n", topo->tipo);
    printf("Horario: %s\n", topo->horario);
}

void atenderChamada(PilhaChamadas *pilha) {
    Chamada atendida;

    printf("\n--- Atender Chamada (POP) ---\n");

    if (pilhaVazia(pilha)) {
        printf("Pilha vazia. Nao ha chamadas para atender.\n");
        return;
    }

    atendida = pilha->itens[pilha->topo];
    pilha->topo--;

    printf("Chamada atendida e removida do topo:\n");
    printf("Protocolo: %d\n", atendida.protocolo);
    printf("Local: %s\n", atendida.local);
    printf("Tipo: %s\n", atendida.tipo);
    printf("Horario: %s\n", atendida.horario);
    salvarChamadasCSV(pilha);
}

void listarPilha(const PilhaChamadas *pilha) {
    int i;

    printf("\n--- Pilha de Chamadas (topo para base) ---\n");

    if (pilhaVazia(pilha)) {
        printf("Pilha vazia.\n");
        return;
    }

    for (i = pilha->topo; i >= 0; i--) {
        printf("\nPosicao %d\n", i);
        printf("Protocolo: %d\n", pilha->itens[i].protocolo);
        printf("Local: %s\n", pilha->itens[i].local);
        printf("Tipo: %s\n", pilha->itens[i].tipo);
        printf("Horario: %s\n", pilha->itens[i].horario);
    }
}

void mostrarMenu(void) {
    printf("\n===== MENU CHAMADAS DE EMERGENCIA =====\n");
    printf("1. Registrar chamada\n");
    printf("2. Atender chamada\n");
    printf("3. Consultar ultima chamada\n");
    printf("4. Listar pilha\n");
    printf("0. Sair\n");
    printf("Escolha uma opcao: ");
}

int main(void) {
    PilhaChamadas pilha;
    int opcao;

    inicializarPilha(&pilha);
    carregarChamadasCSV(&pilha);

    do {
        mostrarMenu();

        if (!lerInteiro("", &opcao)) {
            printf("Opcao invalida.\n");
            continue;
        }

        switch (opcao) {
            case 1:
                registrarChamada(&pilha);
                break;
            case 2:
                atenderChamada(&pilha);
                break;
            case 3:
                consultarUltimaChamada(&pilha);
                break;
            case 4:
                listarPilha(&pilha);
                break;
            case 0:
                printf("Encerrando o programa...\n");
                break;
            default:
                printf("Opcao invalida. Tente novamente.\n");
                break;
        }
    } while (opcao != 0);

    salvarChamadasCSV(&pilha);
    printf("Pilha salva em %s\n", ARQUIVO_CSV);
    return 0;
}
