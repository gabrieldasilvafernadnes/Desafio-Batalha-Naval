#include <stdio.h>
#include <stdlib.h>

#define TAMANHO 10
#define NAVIO 3
#define HABILIDADE 5
#define AGUA 0

// Posicionamento de navios
int posicionar_horizontal(int tab[TAMANHO][TAMANHO], int l, int c) {
    if (c + 3 > TAMANHO) return 0;
    for (int i = 0; i < 3; i++) {
        if (tab[l][c + i] != AGUA) return 0;
    }
    for (int i = 0; i < 3; i++) {
        tab[l][c + i] = NAVIO;
    }
    return 1;
}

int posicionar_vertical(int tab[TAMANHO][TAMANHO], int l, int c) {
    if (l + 3 > TAMANHO) return 0;
    for (int i = 0; i < 3; i++) {
        if (tab[l + i][c] != AGUA) return 0;
    }
    for (int i = 0; i < 3; i++) {
        tab[l + i][c] = NAVIO;
    }
    return 1;
}

int posicionar_diagonal_crescente(int tab[TAMANHO][TAMANHO], int l, int c) {
    if (l + 3 > TAMANHO || c + 3 > TAMANHO) return 0;
    for (int i = 0; i < 3; i++) {
        if (tab[l + i][c + i] != AGUA) return 0;
    }
    for (int i = 0; i < 3; i++) {
        tab[l + i][c + i] = NAVIO;
    }
    return 1;
}

int posicionar_diagonal_decrescente(int tab[TAMANHO][TAMANHO], int l, int c) {
    if (l + 3 > TAMANHO || c - 2 < 0) return 0;
    for (int i = 0; i < 3; i++) {
        if (tab[l + i][c - i] != AGUA) return 0;
    }
    for (int i = 0; i < 3; i++) {
        tab[l + i][c - i] = NAVIO;
    }
    return 1;
}

// Construção de matrizes de habilidades (5x5)
void construir_cone(int m[5][5]) {
    for (int i = 0; i < 5; i++)
        for (int j = 0; j < 5; j++)
            m[i][j] = (j >= 2 - i && j <= 2 + i) ? 1 : 0;
}

void construir_cruz(int m[5][5]) {
    for (int i = 0; i < 5; i++)
        for (int j = 0; j < 5; j++)
            m[i][j] = (i == 2 || j == 2) ? 1 : 0;
}

void construir_octaedro(int m[5][5]) {
    for (int i = 0; i < 5; i++)
        for (int j = 0; j < 5; j++)
            m[i][j] = (abs(i - 2) + abs(j - 2) <= 2) ? 1 : 0;
}

// Aplicar habilidade no tabuleiro
void aplicar_habilidade(int tab[TAMANHO][TAMANHO], int m[5][5], int origem_l, int origem_c) {
    for (int i = 0; i < 5; i++) {
        for (int j = 0; j < 5; j++) {
            int l = origem_l - 2 + i;
            int c = origem_c - 2 + j;
            if (l >= 0 && l < TAMANHO && c >= 0 && c < TAMANHO) {
                if (m[i][j] == 1 && tab[l][c] == AGUA) {
                    tab[l][c] = HABILIDADE;
                }
            }
        }
    }
}

// Exibir tabuleiro
void imprimir(int tab[TAMANHO][TAMANHO]) {
    printf("\nTabuleiro Final:\n\n");
    for (int i = 0; i < TAMANHO; i++) {
        for (int j = 0; j < TAMANHO; j++) {
            if (tab[i][j] == AGUA)
                printf("~ ");
            else if (tab[i][j] == NAVIO)
                printf("N ");
            else if (tab[i][j] == HABILIDADE)
                printf("* ");
        }
        printf("\n");
    }
}

int main() {
    int tabuleiro[TAMANHO][TAMANHO] = {0};

    // Posicionar navios
    posicionar_horizontal(tabuleiro, 1, 1);
    posicionar_vertical(tabuleiro, 4, 5);
    posicionar_diagonal_crescente(tabuleiro, 0, 7);
    posicionar_diagonal_decrescente(tabuleiro, 6, 8);

    // Construir habilidades
    int cone[5][5], cruz[5][5], octaedro[5][5];
    construir_cone(cone);
    construir_cruz(cruz);
    construir_octaedro(octaedro);

    // Aplicar habilidades no tabuleiro
    aplicar_habilidade(tabuleiro, cone, 2, 2);
    aplicar_habilidade(tabuleiro, cruz, 7, 2);
    aplicar_habilidade(tabuleiro, octaedro, 5, 7);

    // Mostrar tabuleiro
    imprimir(tabuleiro);

    return 0;
}
