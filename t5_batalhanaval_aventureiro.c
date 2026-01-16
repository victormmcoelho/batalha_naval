#include <stdio.h>
#include <string.h>
#include <stdbool.h>

int backup[10][10], matriz[10][10];

bool tabuleiro(int posicoes[]) { //me desculpem por me avançar no conteúdo do curso e usar um retorno booleano, fiz isso pois simplica o código... :-)
    int i = 0;
    memcpy(backup, matriz, 100 * sizeof(int)); //optei por esse recurso para poder continuar os testes com os mesmos valores em caso de sobreposição
    for (int l = 0; l < 10; l++) {
        for (int c = 0; c < 10; c++) {
            if (posicoes[i] == (l * 10) + c) {
                if (matriz[l][c] == 3) {       
                    printf("\nA posição escolhida não pode ser aplicada pois sobrepoe outro navio no tabuleiro! Tente novamente...");             
                    memcpy(matriz, backup, 100 * sizeof(int)); //voltar como estava antes
                    return false;
                } else {
                    matriz[l][c] = 3;
                    i++;
                }
            } else if (matriz[l][c] != 3) {
                matriz[l][c] = 0;
            }
        }
    }
    printf("\n");
    for (int l = 0; l < 10; l++) { //desenhar o tabuleiro
        for (int c = 0; c < 10; c++) {
            printf("%d  ", matriz[l][c]);
        }   
        printf("\n");
    }
    return true;
}

int main() {

    int n, l, c; //número, linha, coluna

    printf("\nBATALHA NAVAL");
    printf("\n\nInstruções:\n1 - Os navios não podem se sobrepor no tabuleiro\n2 - O tamanho do tabuleiro é 10 linhas por 10 colunas\n3 - A posição 0x0 corresponde à casa superior esquerda");
casas:
    printf("\n\nQuantas casas cada navio vai ocupar no tabuleiro? ");
    scanf("%d", &n);
    if (n > 9) {
        printf("\nO tamanho máximo é 9. Digite novamente...");
        goto casas;
    }

    int navio[n]; //optei por usar um único array que conterá as posições que cada navio ocupará no tabuleiro (sendo que as linhas são múltiplos de 10)

navio1:
    printf("\nA partir de qual posição você deseja adicionar horizontalmente o 1º navio?\nLinha: ");
    scanf("%d", &l);
    printf("Coluna: ");
    scanf("%d", &c);
    if (c + n - 1 > 9) {
        printf("\nA posição escolhida não pode ser aplicada pois o tamanho do navio excede o tabuleiro! Tente novamente...\n");
        goto navio1;
    }

    for (int i = 0; i < n; i++) { //preenchendo o array com as linhas e colunas
        navio[i] = (l * 10) + c + i;
    }
    tabuleiro(navio);

navio2:
    printf("\nA partir de qual posição você deseja adicionar verticalmente o 2º navio?\nLinha: ");
    scanf("%d", &l);
    printf("Coluna: ");
    scanf("%d", &c);
    if (l + n - 1 > 9) {
        printf("\nA posição escolhida não pode ser aplicada pois o tamanho do navio excede o tabuleiro! Tente novamente...\n");
        goto navio2;
    }

    for (int i = 0; i < n; i++) { //preenchendo o array com as linhas e colunas
        navio[i] = ((l * 10) + (i * 10)) + c;
    }
    if (!tabuleiro(navio)) goto navio2;

navio3:
    printf("\nA partir de qual posição você deseja adicionar diagonalmente no sentido direita/abaixo o 3º navio?\nLinha: ");
    scanf("%d", &l);
    printf("Coluna: ");
    scanf("%d", &c);
    if (l + n - 1 > 9 || c + n - 1 > 9) {
        printf("\nA posição escolhida não pode ser aplicada pois o tamanho do navio excede o tabuleiro! Tente novamente...\n");
        goto navio3;
    }

    for (int i = 0; i < n; i++) { //preenchendo o array com as linhas e colunas
        navio[i] = ((l + i) * 10) + c + i;
    }
    if (!tabuleiro(navio)) goto navio3;

navio4:
    printf("\nA partir de qual posição você deseja adicionar diagonalmente no sentido esquerda/acima o 4º navio?\nLinha: ");
    scanf("%d", &l);
    printf("Coluna: ");
    scanf("%d", &c);
    if (l - n - 1 < 0 || c - n - 1 < 0) {
        printf("\nA posição escolhida não pode ser aplicada pois o tamanho do navio excede o tabuleiro! Tente novamente...\n");
        goto navio4;
    }

    int x = 0;
    for (int i = n - 1; i >= 0; i--) { //preenchendo o array com as linhas e colunas
        navio[x++] = ((l - i) * 10) + c - i;
    }
    if (!tabuleiro(navio)) goto navio4;

    return 0;
}