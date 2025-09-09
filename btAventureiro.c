#include <stdio.h>

#define TAMANHO_TABULEIRO 10
#define TAMANHO_NAVIO 3
#define VALOR_AGUA 0
#define VALOR_NAVIO 3

// Função para verificar se uma posição já está ocupada
int posicao_ocupada(int tabuleiro[TAMANHO_TABULEIRO][TAMANHO_TABULEIRO], int linha, int coluna) {
    return tabuleiro[linha][coluna] == VALOR_NAVIO;
}

// Função para posicionar navio horizontal
int posicionar_navio_horizontal(int tabuleiro[TAMANHO_TABULEIRO][TAMANHO_TABULEIRO], int linha, int coluna) {
    if (coluna + TAMANHO_NAVIO > TAMANHO_TABULEIRO) return 0;

    for (int i = 0; i < TAMANHO_NAVIO; i++) {
        if (posicao_ocupada(tabuleiro, linha, coluna + i)) return 0;
    }

    for (int i = 0; i < TAMANHO_NAVIO; i++) {
        tabuleiro[linha][coluna + i] = VALOR_NAVIO;
    }

    return 1;
}

// Função para posicionar navio vertical
int posicionar_navio_vertical(int tabuleiro[TAMANHO_TABULEIRO][TAMANHO_TABULEIRO], int linha, int coluna) {
    if (linha + TAMANHO_NAVIO > TAMANHO_TABULEIRO) return 0;

    for (int i = 0; i < TAMANHO_NAVIO; i++) {
        if (posicao_ocupada(tabuleiro, linha + i, coluna)) return 0;
    }

    for (int i = 0; i < TAMANHO_NAVIO; i++) {
        tabuleiro[linha + i][coluna] = VALOR_NAVIO;
    }

    return 1;
}

// Função para posicionar navio diagonal crescente (↘)
int posicionar_navio_diagonal_crescente(int tabuleiro[TAMANHO_TABULEIRO][TAMANHO_TABULEIRO], int linha, int coluna) {
    if (linha + TAMANHO_NAVIO > TAMANHO_TABULEIRO || coluna + TAMANHO_NAVIO > TAMANHO_TABULEIRO) return 0;

    for (int i = 0; i < TAMANHO_NAVIO; i++) {
        if (posicao_ocupada(tabuleiro, linha + i, coluna + i)) return 0;
    }

    for (int i = 0; i < TAMANHO_NAVIO; i++) {
        tabuleiro[linha + i][coluna + i] = VALOR_NAVIO;
    }

    return 1;
}

// Função para posicionar navio diagonal decrescente (↙)
int posicionar_navio_diagonal_decrescente(int tabuleiro[TAMANHO_TABULEIRO][TAMANHO_TABULEIRO], int linha, int coluna) {
    if (linha + TAMANHO_NAVIO > TAMANHO_TABULEIRO || coluna - (TAMANHO_NAVIO - 1) < 0) return 0;

    for (int i = 0; i < TAMANHO_NAVIO; i++) {
        if (posicao_ocupada(tabuleiro, linha + i, coluna - i)) return 0;
    }

    for (int i = 0; i < TAMANHO_NAVIO; i++) {
        tabuleiro[linha + i][coluna - i] = VALOR_NAVIO;
    }

    return 1;
}

// Função para imprimir o tabuleiro
void exibir_tabuleiro(int tabuleiro[TAMANHO_TABULEIRO][TAMANHO_TABULEIRO]) {
    printf("\nTabuleiro Batalha Naval:\n\n");
    for (int i = 0; i < TAMANHO_TABULEIRO; i++) {
        for (int j = 0; j < TAMANHO_TABULEIRO; j++) {
            printf("%d ", tabuleiro[i][j]);
        }
        printf("\n");
    }
}

int main() {
    int tabuleiro[TAMANHO_TABULEIRO][TAMANHO_TABULEIRO] = {0};

    // Posicionando os navios
    if (!posicionar_navio_horizontal(tabuleiro, 1, 1)) {
        printf("Erro ao posicionar navio horizontal.\n");
    }

    if (!posicionar_navio_vertical(tabuleiro, 4, 5)) {
        printf("Erro ao posicionar navio vertical.\n");
    }

    if (!posicionar_navio_diagonal_crescente(tabuleiro, 0, 7)) {
        printf("Erro ao posicionar navio diagonal ↘.\n");
    }

    if (!posicionar_navio_diagonal_decrescente(tabuleiro, 6, 8)) {
        printf("Erro ao posicionar navio diagonal ↙.\n");
    }

    // Exibe o tabuleiro com os navios
    exibir_tabuleiro(tabuleiro);

    return 0;
}
