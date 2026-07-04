#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#define MAX_MUSICAS 100
#define ARQUIVO_CSV "playlist.csv"

typedef struct {
    int id;
    char titulo[50];
    char artista[50];
    int duracao;
    char genero[30];
} Musica;

void limparBufferEntrada(void) {
    int c;
    while ((c = getchar()) != '\n' && c != EOF) {
    }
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

int buscarIndicePorId(const Musica playlist[], int total, int id) {
    int i;
    for (i = 0; i < total; i++) {
        if (playlist[i].id == id) {
            return i;
        }
    }
    return -1;
}

void carregarPlaylistCSV(Musica playlist[], int *total) {
    FILE *arquivo;
    char linha[256], linha_copia[256], *campo;
    int id, duracao;
    char titulo[50], artista[50], genero[30];

    arquivo = fopen(ARQUIVO_CSV, "r");
    if (arquivo == NULL) {
        printf("Arquivo CSV nao encontrado. Iniciando com playlist vazia.\n\n");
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
        strncpy(titulo, campo, sizeof(titulo) - 1);
        titulo[sizeof(titulo) - 1] = '\0';

        campo = strtok(NULL, ";");
        if (campo == NULL) continue;
        strncpy(artista, campo, sizeof(artista) - 1);
        artista[sizeof(artista) - 1] = '\0';

        campo = strtok(NULL, ";");
        if (campo == NULL) continue;
        duracao = atoi(campo);

        campo = strtok(NULL, ";");
        if (campo == NULL) continue;
        strncpy(genero, campo, sizeof(genero) - 1);
        genero[sizeof(genero) - 1] = '\0';

        if (*total < MAX_MUSICAS) {
            playlist[*total].id = id;
            strcpy(playlist[*total].titulo, titulo);
            strcpy(playlist[*total].artista, artista);
            playlist[*total].duracao = duracao;
            strcpy(playlist[*total].genero, genero);
            (*total)++;
        }
    }

    fclose(arquivo);
    printf("Playlist carregada com sucesso. Total: %d musicas.\n\n", *total);
}

void salvarPlaylistCSV(const Musica playlist[], int total) {
    FILE *arquivo;
    int i;

    arquivo = fopen(ARQUIVO_CSV, "w");
    if (arquivo == NULL) {
        printf("Erro ao abrir arquivo para escrita.\n");
        return;
    }

    fprintf(arquivo, "id;titulo;artista;duracao;genero\n");

    for (i = 0; i < total; i++) {
        fprintf(arquivo, "%d;%s;%s;%d;%s\n",
                playlist[i].id, playlist[i].titulo, playlist[i].artista,
                playlist[i].duracao, playlist[i].genero);
    }

    fclose(arquivo);
}

void inserirMusica(Musica playlist[], int *total) {
    Musica nova;

    if (*total >= MAX_MUSICAS) {
        printf("\nPlaylist cheia! Nao ha espaco para novas musicas.\n");
        return;
    }

    printf("\n--- Inserir Musica ---\n");
    if (!lerInteiro("ID: ", &nova.id)) {
        printf("Entrada invalida para ID.\n");
        return;
    }

    if (buscarIndicePorId(playlist, *total, nova.id) != -1) {
        printf("Ja existe uma musica com esse ID.\n");
        return;
    }

    lerTexto("Titulo: ", nova.titulo, sizeof(nova.titulo));
    lerTexto("Artista: ", nova.artista, sizeof(nova.artista));

    if (!lerInteiro("Duracao (em segundos): ", &nova.duracao) || nova.duracao < 0) {
        printf("Duracao invalida.\n");
        return;
    }

    lerTexto("Genero: ", nova.genero, sizeof(nova.genero));

    playlist[*total] = nova;
    (*total)++;

    printf("Musica cadastrada com sucesso!\n");
    salvarPlaylistCSV(playlist, *total);
}

void buscarMusica(const Musica playlist[], int total) {
    int id;
    int indice;

    printf("\n--- Buscar Musica por ID ---\n");
    if (!lerInteiro("Informe o ID: ", &id)) {
        printf("Entrada invalida para ID.\n");
        return;
    }

    indice = buscarIndicePorId(playlist, total, id);
    if (indice == -1) {
        printf("Musica nao encontrada.\n");
        return;
    }

    printf("\nMusica encontrada:\n");
    printf("ID: %d\n", playlist[indice].id);
    printf("Titulo: %s\n", playlist[indice].titulo);
    printf("Artista: %s\n", playlist[indice].artista);
    printf("Duracao: %d segundos\n", playlist[indice].duracao);
    printf("Genero: %s\n", playlist[indice].genero);
}

void editarMusica(Musica playlist[], int total) {
    int id;
    int indice;

    printf("\n--- Editar Musica ---\n");
    if (!lerInteiro("Informe o ID da musica a editar: ", &id)) {
        printf("Entrada invalida para ID.\n");
        return;
    }

    indice = buscarIndicePorId(playlist, total, id);
    if (indice == -1) {
        printf("Musica nao encontrada.\n");
        return;
    }

    printf("\nEditando musica ID %d\n", playlist[indice].id);
    lerTexto("Novo titulo: ", playlist[indice].titulo, sizeof(playlist[indice].titulo));
    lerTexto("Novo artista: ", playlist[indice].artista, sizeof(playlist[indice].artista));

    if (!lerInteiro("Nova duracao (em segundos): ", &playlist[indice].duracao) || playlist[indice].duracao < 0) {
        printf("Duracao invalida. Alteracao cancelada.\n");
        return;
    }
    lerTexto("Novo genero: ", playlist[indice].genero, sizeof(playlist[indice].genero));

    printf("Musica atualizada com sucesso!\n");
    salvarPlaylistCSV(playlist, total);
}

void excluirMusica(Musica playlist[], int *total) {
    int id;
    int indice;
    int i;

    printf("\n--- Excluir Musica ---\n");
    if (!lerInteiro("Informe o ID da musica a excluir: ", &id)) {
        printf("Entrada invalida para ID.\n");
        return;
    }

    indice = buscarIndicePorId(playlist, *total, id);
    if (indice == -1) {
        printf("Musica nao encontrada.\n");
        return;
    }

    for (i = indice; i < *total - 1; i++) {
        playlist[i] = playlist[i + 1];
    }

    (*total)--;
    printf("Musica removida com sucesso!\n");
    salvarPlaylistCSV(playlist, *total);
}

void listarPlaylist(const Musica playlist[], int total) {
    int i;

    printf("\n--- Playlist ---\n");

    if (total == 0) {
        printf("Nenhuma musica cadastrada.\n");
        return;
    }

    for (i = 0; i < total; i++) {
        printf("\nMusica %d\n", i + 1);
        printf("ID: %d\n", playlist[i].id);
        printf("Titulo: %s\n", playlist[i].titulo);
        printf("Artista: %s\n", playlist[i].artista);
        printf("Duracao: %d segundos\n", playlist[i].duracao);
        printf("Genero: %s\n", playlist[i].genero);
    }
}

void mostrarMenu(void) {
    printf("\n===== MENU PLAYLIST =====\n");
    printf("1. Inserir musica\n");
    printf("2. Buscar musica por ID\n");
    printf("3. Editar musica\n");
    printf("4. Excluir musica\n");
    printf("5. Listar playlist\n");
    printf("0. Sair\n");
    printf("Escolha uma opcao: ");
}

int main(void) {
    Musica playlist[MAX_MUSICAS];
    int total = 0;
    int opcao;

    carregarPlaylistCSV(playlist, &total);

    do {
        mostrarMenu();

        if (!lerInteiro("", &opcao)) {
            printf("Opcao invalida.\n");
            continue;
        }

        switch (opcao) {
            case 1:
                inserirMusica(playlist, &total);
                break;
            case 2:
                buscarMusica(playlist, total);
                break;
            case 3:
                editarMusica(playlist, total);
                break;
            case 4:
                excluirMusica(playlist, &total);
                break;
            case 5:
                listarPlaylist(playlist, total);
                break;
            case 0:
                printf("Encerrando o programa...\n");
                break;
            default:
                printf("Opcao invalida. Tente novamente.\n");
                break;
        }
    } while (opcao != 0);

    salvarPlaylistCSV(playlist, total);
    printf("Playlist salva em %s\n", ARQUIVO_CSV);

    return 0;
}
