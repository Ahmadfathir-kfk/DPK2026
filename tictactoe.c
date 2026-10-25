
#include <stdio.h>

char C[3][3] = {
    {' ', ' ', ' '},
    {' ', ' ', ' '},
    {' ', ' ', ' '}
};

int main() {
    int baris, kolom;
    char pemain = 'X';

    for (int i = 0; i < 9; i++) {
        // Tampilkan papan
        for (int a = 0; a < 3; a++) {
            for (int b = 0; b < 3; b++) {
                printf("%c ", C[a][b]);
            }
            printf("\n");
        }

        printf("Pemain %c\n", pemain);
        printf("Masukkan baris dan kolom (0-2): ");
        scanf("%d %d", &baris, &kolom);

        if (C[baris][kolom] != ' ') {
            printf("Kotak sudah terisi!\n");
            i--;
            continue;
        }

        C[baris][kolom] = pemain;

        if (pemain == 'X')
            pemain = 'O';
        else
            pemain = 'X';
    }

    // Tampilkan papan akhir
    for (int a = 0; a < 3; a++) {
        for (int b = 0; b < 3; b++) {
            printf("%c ", C[a][b]);
        }
        printf("\n");
    }

    return 0;
}
