#include <stdio.h>

#define TAMANHO_TABULEIRO 10
#define TAMANHO_NAVIO 3
#define VALOR_AGUA 0
#define VALOR_NAVIO 3

int main() {
    // Declaração e inicialização do tabuleiro com valor 0 (água)
    int tabuleiro[TAMANHO_TABULEIRO][TAMANHO_TABULEIRO] = {0};

    // Coordenadas iniciais do navio horizontal
    int linha_horizontal = 2;
    int coluna_horizontal = 4;

    // Coordenadas iniciais do navio vertical
    int linha_vertical = 5;
    int coluna_vertical = 7;

    // Validação: verificar se o navio horizontal cabe no tabuleiro
    if (coluna_horizontal + TAMANHO_NAVIO > TAMANHO_TABULEIRO) {
        printf("Erro: o navio horizontal ultrapassa os limites do tabuleiro.\n");
        return 1;
    }

    // Validação: verificar se o navio vertical cabe no tabuleiro
    if (linha_vertical + TAMANHO_NAVIO > TAMANHO_TABULEIRO) {
        printf("Erro: o navio vertical ultrapassa os limites do tabuleiro.\n");
        return 1;
    }

    // Validação: garantir que as posições do navio horizontal não se sobrepõem ao navio vertical
    int sobreposicao = 0;
    for (int i = 0; i < TAMANHO_NAVIO; i++) {
        // Posição do navio horizontal
        int l_h = linha_horizontal;
        int c_h = coluna_horizontal + i;

        // Verificar se esta posição coincide com alguma do navio vertical
        for (int j = 0; j < TAMANHO_NAVIO; j++) {
            int l_v = linha_vertical + j;
            int c_v = coluna_vertical;

            if (l_h == l_v && c_h == c_v) {
                sobreposicao = 1;
                break;
            }
        }
        if (sobreposicao) break;
    }

    if (sobreposicao) {
        printf("Erro: os navios se sobrepõem!\n");
        return 1;
    }

    // Posiciona o navio horizontal no tabuleiro
    for (int i = 0; i < TAMANHO_NAVIO; i++) {
        tabuleiro[linha_horizontal][coluna_horizontal + i] = VALOR_NAVIO;
    }

    // Posiciona o navio vertical no tabuleiro
    for (int i = 0; i < TAMANHO_NAVIO; i++) {
        tabuleiro[linha_vertical + i][coluna_vertical] = VALOR_NAVIO;
    }

    // Exibe o tabuleiro
    printf("Tabuleiro Batalha Naval:\n\n");
    for (int i = 0; i < TAMANHO_TABULEIRO; i++) {
        for (int j = 0; j < TAMANHO_TABULEIRO; j++) {
            printf("%d ", tabuleiro[i][j]);
        }
        printf("\n");
    }

    return 0;
}
