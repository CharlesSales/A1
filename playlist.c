#include <stdio.h>
#include <string.h>

#define MAX_MUSICAS 100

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

    return 0;
}
