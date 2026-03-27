#include <stdio.h>
#include <stdlib.h>
#include <string.h>

char game[3][3];
char player1[50], player2[50];

void inicializarMatriz() {
    int i,j;
    for(i = 0; i<3; i++) {
        for (j = 0; j<3; j++) {
            game[i][j] = 'v';
        }
    }
}

int isValid(char key) {
    // aspas duplas é string, aspas unicas é caracter
    if (key == 'x' || key == 'o')
        return 1;
    else 
        return 0;
}

int validCordinates(int x, int y) {
    if(x >= 0 && x < 3) {
        if (y >= 0 && y < 3)
            return 1;
    }
    return 0;
}

int voidPosition(int x, int y) {
    if (game[x][y] != 'x' && game[x][y] != 'o')
        return 1;
    return 0;
}

int winRows() {
    int i, j, igual = 1;
    for (i = 0; i<3; i++) {
        for (j = 0; j<2; j++) {
            if(isValid(game[i][j]) && game[i][j] == game[i][j+1])
                igual++;
        }
        if (igual == 3)
            return 1;
        igual = 1;
    }
    return 0;
}

int winColumns() {
    int i, j, igual = 1;
    for (i = 0; i<3; i++) {
        for (j = 0; j<2; j++) {
            if(isValid(game[j][i]) && game[j][i] == game[j+1][i])
                igual++;
        }
        if (igual == 3)
            return 1;
        igual = 1;
    }
    return 0;
}

int winMainDiag() {
    int i, igual = 1;
    for (i = 0; i<2; i++) {
        if(isValid(game[i][i]) && game[i][i] == game[i+1][i+1])
            igual++; 
    }
    if (igual == 3)
        return 1;
    else
        return 0;
}

int winSecDiag() {
    int i, igual = 1;
    for (i = 0; i<2; i++) {
        if(isValid(game[i][3-i-1]) && game[i][3-i-1] == game[i+1][3-i-2])
            igual++; 
    }
    if (igual == 3)
        return 1;
    else
        return 0;
}

// 00 01 02  3 -i -1 = 2
// 10 11 12  3 - 1 - 1 = 1
// 20 21 22  3 - 2 - 1 = 0

// 02 11 20

void imprimir() {
    int lin, col;

    printf("\n\t   0   1   2\n");
    for (lin = 0; lin < 3; lin++) {
        printf("\t%d ", lin);
        for (col = 0; col < 3; col++) {
            if (col < 2)
                printf(" %c |", game[lin][col]);
            else
                printf(" %c ", game[lin][col]);
        }
        if (lin < 2)
            printf("\n\t --------\n");
    }
}

void jogar() {
    int x, y, valida, jogadas = 0, win = 0, ordem = 1;

    do {
        do {
            imprimir();
            printf("\nDigite a coordenada que deseja jogar: ");
            scanf("%d%d", &x, &y);
            valida = validCordinates(x, y);
            if (valida == 1)
                valida += voidPosition(x, y);
        } while (valida != 2);
        if (ordem == 1)
            game[x][y] = 'x';
        else
            game[x][y] = 'o';
        jogadas++;
        ordem++;
        if (ordem == 3)
            ordem = 1;
        win += winRows();
        win += winColumns();
        win += winMainDiag();
        win += winSecDiag();
    } while (win == 0 && jogadas < 9);

    if (win != 0) {
        imprimir();
        if (ordem - 1 == 1)
            printf("\nParabens. Voce venceu %s\n", player1);
        else
            printf("\nParabens. Voce venceu %s\n", player2);
    } else
        printf("\nQue feio. Ninguem venceu!\n\n");
}
int main() {
    // int = %d (4 bytes)
    // float = %f ou %.1f (4 bytes)
    // double = %lf ou %.15lf (8 bytes)
    // char = %c (1 byte)
    // char[] array = %s (tamanho variado)
    // bool = %d (1 bytes, precisa de <stdbool.h>)

    int op;

    printf("Jogador 1 digite seu nome: ");
    fgets(player1, 50, stdin);
    player1[strcspn(player1, "\n")] = '\0';

    printf("Jogador 2 digite seu nome: ");
    fgets(player2, 50, stdin);
    player2[strcspn(player2, "\n")] = '\0';

    do {
        inicializarMatriz();
        jogar();
        printf("Deseja jogar novamente?\n1 - Sim\n2 - Nao\n");
        scanf("%d", &op);
    } while (op == 1);
    
    return 0;
}