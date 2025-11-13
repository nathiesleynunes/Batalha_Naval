#include <stdio.h>

#define TAM_TABULEIRO 10
#define TAM_NAVIO 3
#define TAM_HABILIDADE 5   // tamanho fixo das matrizes de habilidade

// Função para inicializar o tabuleiro com 0 (água)
void inicializarTabuleiro(int tabuleiro[TAM_TABULEIRO][TAM_TABULEIRO]) {
    for (int i = 0; i < TAM_TABULEIRO; i++)
        for (int j = 0; j < TAM_TABULEIRO; j++)
            tabuleiro[i][j] = 0;
}

// Função para exibir o tabuleiro
void exibirTabuleiro(int tabuleiro[TAM_TABULEIRO][TAM_TABULEIRO]) {
    printf("\n=== TABULEIRO DE BATALHA NAVAL ===\n\n");
    for (int i = 0; i < TAM_TABULEIRO; i++) {
        for (int j = 0; j < TAM_TABULEIRO; j++) {
            if (tabuleiro[i][j] == 0)
                printf("~ ");  // Água
            else if (tabuleiro[i][j] == 3)
                printf("N ");  // Navio
            else if (tabuleiro[i][j] == 5)
                printf("* ");  // Área de habilidade
        }
        printf("\n");
    }
    printf("\nLegenda: ~ = Água | N = Navio | * = Área de Habilidade\n");
}

// Função para posicionar navios (mantendo o código dos desafios anteriores)
void posicionarNavios(int tabuleiro[TAM_TABULEIRO][TAM_TABULEIRO]) {
    // Navio 1 (horizontal)
    int linha_h = 2, col_h = 1;
    for (int j = 0; j < TAM_NAVIO; j++)
        tabuleiro[linha_h][col_h + j] = 3;

    // Navio 2 (vertical)
    int linha_v = 5, col_v = 7;
    for (int i = 0; i < TAM_NAVIO; i++)
        tabuleiro[linha_v + i][col_v] = 3;

    // Navio 3 (diagonal ↘)
    int linha_d1 = 0, col_d1 = 0;
    for (int i = 0; i < TAM_NAVIO; i++)
        tabuleiro[linha_d1 + i][col_d1 + i] = 3;

    // Navio 4 (diagonal ↙)
    int linha_d2 = 1, col_d2 = 8;
    for (int i = 0; i < TAM_NAVIO; i++)
        tabuleiro[linha_d2 + i][col_d2 - i] = 3;
}

// Função para gerar matriz da habilidade em forma de cone
void gerarCone(int habilidade[TAM_HABILIDADE][TAM_HABILIDADE]) {
    for (int i = 0; i < TAM_HABILIDADE; i++) {
        for (int j = 0; j < TAM_HABILIDADE; j++) {
            // quanto mais "para baixo", mais larga a área do cone
            if (j >= (TAM_HABILIDADE/2 - i) && j <= (TAM_HABILIDADE/2 + i))
                habilidade[i][j] = 1;
            else
                habilidade[i][j] = 0;
        }
    }
}

// Função para gerar matriz da habilidade em forma de cruz
void gerarCruz(int habilidade[TAM_HABILIDADE][TAM_HABILIDADE]) {
    int centro = TAM_HABILIDADE / 2;
    for (int i = 0; i < TAM_HABILIDADE; i++) {
        for (int j = 0; j < TAM_HABILIDADE; j++) {
            if (i == centro || j == centro)
                habilidade[i][j] = 1;
            else
                habilidade[i][j] = 0;
        }
    }
}

// Função para gerar matriz da habilidade em forma de octaedro (losango)
void gerarOctaedro(int habilidade[TAM_HABILIDADE][TAM_HABILIDADE]) {
    int centro = TAM_HABILIDADE / 2;
    for (int i = 0; i < TAM_HABILIDADE; i++) {
        for (int j = 0; j < TAM_HABILIDADE; j++) {
            if (abs(i - centro) + abs(j - centro) <= centro)
                habilidade[i][j] = 1;
            else
                habilidade[i][j] = 0;
        }
    }
}

// Função para aplicar habilidade no tabuleiro
void aplicarHabilidade(int tabuleiro[TAM_TABULEIRO][TAM_TABULEIRO],
                       int habilidade[TAM_HABILIDADE][TAM_HABILIDADE],
                       int origemLinha, int origemColuna) {
    int centro = TAM_HABILIDADE / 2;

    for (int i = 0; i < TAM_HABILIDADE; i++) {
        for (int j = 0; j < TAM_HABILIDADE; j++) {
            if (habilidade[i][j] == 1) {
                int linha = origemLinha - centro + i;
                int coluna = origemColuna - centro + j;

                // Verifica se está dentro dos limites do tabuleiro
                if (linha >= 0 && linha < TAM_TABULEIRO &&
                    coluna >= 0 && coluna < TAM_TABULEIRO) {
                    // Marca como área de habilidade (sem sobrescrever navio)
                    if (tabuleiro[linha][coluna] == 0)
                        tabuleiro[linha][coluna] = 5;
                }
            }
        }
    }
}

int main() {
    int tabuleiro[TAM_TABULEIRO][TAM_TABULEIRO];
    int cone[TAM_HABILIDADE][TAM_HABILIDADE];
    int cruz[TAM_HABILIDADE][TAM_HABILIDADE];
    int octaedro[TAM_HABILIDADE][TAM_HABILIDADE];

    // 1️⃣ Inicializa o tabuleiro
    inicializarTabuleiro(tabuleiro);

    // 2️⃣ Posiciona navios
    posicionarNavios(tabuleiro);

    // 3️⃣ Gera matrizes das habilidades
    gerarCone(cone);
    gerarCruz(cruz);
    gerarOctaedro(octaedro);

    // 4️⃣ Aplica as habilidades em diferentes pontos do tabuleiro
    aplicarHabilidade(tabuleiro, cone, 1, 5);       // cone no topo
    aplicarHabilidade(tabuleiro, cruz, 5, 4);       // cruz no centro
    aplicarHabilidade(tabuleiro, octaedro, 8, 3);   // octaedro no canto inferior

    // 5️⃣ Exibe resultado final
    exibirTabuleiro(tabuleiro);

    return 0;
}
