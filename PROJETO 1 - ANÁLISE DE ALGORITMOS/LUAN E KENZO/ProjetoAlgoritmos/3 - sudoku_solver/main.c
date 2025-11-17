#include <stdio.h>
// gcc main.c -o programa

typedef struct Coordenada
{
    int linha;
    int coluna;
} Coordenada;

void print_tabuleiro(int tabuleiro[9][9])
{
    printf("\n");
    for(int i = 0; i < 9; i++)
    {
        if(i  % 3 == 0 && i != 0)
        {
            printf("_ _ _ _ _ _ _ _ _ _ _ _ _\n\n");
        }
        for(int j = 0; j < 9; j++)
        {
            if(j % 3 == 0 && j != 0)
            {
                printf(" | ");
            }

            if( j == 8)
            {
                printf("%d\n", tabuleiro[i][j]);
            }
            else
            {
                printf("%d ", tabuleiro[i][j]);
            }
        }
    }
}

Coordenada proximo_vazio(int tabuleiro[9][9])
{
    Coordenada c;
    for(int i = 0; i < 9; i++)
    {
        for(int j = 0; j < 9; j++)
        {
            if(tabuleiro[i][j] == 0)
            {
                c.linha = i;
                c.coluna = j;
                return c;
            }
        }
    }
    c.linha = -1;
    c.coluna = -1;
    return c;
}

int posicao_valida(int tabuleiro[9][9], int numero, Coordenada posicao)
{
    // Linha:
    for(int i = 0; i < 9; i++)
    {
        if(tabuleiro[posicao.linha][i] == numero && posicao.coluna != i)
        {
            return 0;
        }
    }

    // Coluna:
    for(int i = 0; i < 9; i++)
    {
        if(tabuleiro[i][posicao.coluna] == numero && posicao.linha != i)
        {
            return 0;
        }
    }

    // Box
    int x_caixa = posicao.coluna / 3; 
    int y_caixa = posicao.linha / 3; 
    for(int i = y_caixa*3; i < (y_caixa*3) + 3; i++)
    {
        for(int j = x_caixa*3; j < (x_caixa*3) + 3; j++)
        {
            if(tabuleiro[i][j] == numero && posicao.coluna != j && posicao.linha != i)
            {
                return 0;
            }
        }
    }

    return 1;
}

int resolver(int tabuleiro[9][9])
{
    Coordenada vazio = proximo_vazio(tabuleiro);
    if(vazio.linha == -1)
    {
        print_tabuleiro(tabuleiro);
        return 1;
    }

    for(int i = 1; i < 10; i++)
    {
        if(posicao_valida(tabuleiro, i, vazio) == 1)
        {
            tabuleiro[vazio.linha][vazio.coluna] = i;
            if(resolver(tabuleiro) == 1)
            {
                return 1;
            }
            tabuleiro[vazio.linha][vazio.coluna] = 0;
        }
    }
    return 0;
}

int main()
{
    int tabuleiro[9][9] = {
    {5, 3, 0, 0, 7, 0, 0, 0, 0},
    {6, 0, 0, 1, 9, 5, 0, 0, 0},
    {0, 9, 8, 0, 0, 0, 0, 6, 0},

    {8, 0, 0, 0, 6, 0, 0, 0, 3},
    {4, 0, 0, 8, 0, 3, 0, 0, 1},
    {7, 0, 0, 0, 2, 0, 0, 0, 6},

    {0, 6, 0, 0, 0, 0, 2, 8, 0},
    {0, 0, 0, 4, 1, 9, 0, 0, 5},
    {0, 0, 0, 0, 8, 0, 0, 7, 9}
    };

    
    resolver(tabuleiro);
    return 0;
}