#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int main() {

    int marble_height, marble_width, num_pieces;    

    scanf("%d %d", &marble_height, &marble_width);
    scanf("%d", &num_pieces);

    marble_height++;
    marble_width++;

    int** matrix = (int**)malloc(marble_height * sizeof(int*));
    int i = 0;
    for (; i < marble_height; i++) {
        matrix[i] = (int*)malloc(marble_width * sizeof(int));
    }
    int j = 0;
    for (; j < num_pieces; j++) {
        int piece_height, piece_width, price;
        scanf("%d %d %d", &piece_height, &piece_width, &price);

        if (piece_height < marble_height && piece_width < marble_width) {
            matrix[piece_height][piece_width] = price;
        }

        if (piece_width < marble_height && piece_height < marble_width) {
            matrix[piece_width][piece_height] = price;
        }
    }
    int line = 1;
    for (; line < marble_height; line++) {
        int column = 1;
        for (; column < marble_width; column++) {
            int curr_max = 0;
            int k = 1;
            for (; k <= line; k++) {
                int calc_pre = matrix[line - k][column] + matrix[k][column];
                curr_max = (curr_max < calc_pre) ? calc_pre : curr_max;
            }
            int l = 1;
            for (; l <= column; l++) {
                int calc_pre = matrix[line][column - l] + matrix[line][l];
                curr_max = (curr_max < calc_pre) ? calc_pre : curr_max;
            }

            matrix[line][column] = curr_max;
        }
    }
    printf("%d\n", matrix[marble_height - 1][marble_width - 1]);

    int f = 0;
    for (; f < marble_height; f++) {
        free(matrix[f]);
    }

    free(matrix);
    return 0;
}