#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "projectpatir.h"

#define FILE_DATA "data_mahasiswa.txt"

// Menghapus karakter Enter
void hapusEnter(char *teks) {
    teks[strcspn(teks, "\n")] = '\0';
}

// Menginput teks
void inputTeks(const char *pesan, char *teks, int ukuran) {
    printf("%s", pesan);

    if (fgets(teks, ukuran, stdin) != NULL) {
        hapusEnter(teks);
    }
}

// Mencari mahasiswa berdasarkan NIM
int cariMahasiswa(DataMahasiswa *data, int jumlah, const char *nim) {
    for (int i = 0; i < jumlah; i++) {
        if (strcmp(data[i].mhs.nim, nim) == 0) {
            return i;
        }
    }

    return -1;
}

// Menyimpan data ke file TXT
void simpanFile(DataMahasiswa *data, int jumlah) {
    FILE *file = fopen(FILE_DATA, "w");

    if (file == NULL) {
        printf("Gagal membuka file!\n");
        return;
    }

    for (int i = 0; i < jumlah; i++) {
        fprintf(file, "M|%s|%s|%s\n",
                data[i].mhs.nim,
                data[i].mhs.nama,
                data[i].mhs.jurusan);

        for (int j = 0; j < data[i].jumlahKRS; j++) {
            fprintf(file, "K|%s|%s|%s\n",
                    data[i].mhs.nim,
                    data[i].krs[j].kode,
                    data[i].krs[j].nama);
        }
    }

    fclose(file);
}

// Membaca data dari file TXT
void bacaFile(DataMahasiswa **data, int *jumlah) {
    FILE *file = fopen(FILE_DATA, "r");
    char baris[256];

    *data = NULL;
    *jumlah = 0;

    if (file == NULL) {
        return;
    }

    while (fgets(baris, sizeof(baris), file)) {
        char *jenis = strtok(baris, "|\n");

        if (jenis == NULL) {
            continue;
        }

        if (strcmp(jenis, "M") == 0) {
            char *nim = strtok(NULL, "|\n");
            char *nama = strtok(NULL, "|\n");
            char *jurusan = strtok(NULL, "|\n");

            if (!nim || !nama || !jurusan) {
                continue;
            }

            DataMahasiswa *baru = realloc(
                *data, (*jumlah + 1) * sizeof(DataMahasiswa)
            );

            if (baru == NULL) {
                break;
            }

            *data = baru;

            int i = *jumlah;

            strcpy((*data)[i].mhs.nim, nim);
            strcpy((*data)[i].mhs.nama, nama);
            strcpy((*data)[i].mhs.jurusan, jurusan);

            (*data)[i].krs = NULL;
            (*data)[i].jumlahKRS = 0;

            (*jumlah)++;
        }

        else if (strcmp(jenis, "K") == 0) {
            char *nim = strtok(NULL, "|\n");
            char *kode = strtok(NULL, "|\n");
            char *namaMK = strtok(NULL, "|\n");

            if (!nim || !kode || !namaMK) {
                continue;
            }

            int i = cariMahasiswa(*data, *jumlah, nim);

            if (i == -1) {
                continue;
            }

            KRS *baru = realloc(
                (*data)[i].krs,
                ((*data)[i].jumlahKRS + 1) * sizeof(KRS)
            );

            if (baru == NULL) {
                continue;
            }

            (*data)[i].krs = baru;

            strcpy(baru[(*data)[i].jumlahKRS].kode, kode);
            strcpy(baru[(*data)[i].jumlahKRS].nama, namaMK);

            (*data)[i].jumlahKRS++;
        }
    }

    fclose(file);
}

// Menambahkan mahasiswa
void tambahMahasiswa(DataMahasiswa **data, int *jumlah) {
    Mahasiswa m;

    inputTeks("NIM: ", m.nim, MAX_NIM);

    if (cariMahasiswa(*data, *jumlah, m.nim) != -1) {
        printf("NIM sudah terdaftar!\n");
        return;
    }

    inputTeks("Nama: ", m.nama, MAX_NAMA);
    inputTeks("Jurusan: ", m.jurusan, MAX_JURUSAN);

    DataMahasiswa *baru = realloc(
        *data, (*jumlah + 1) * sizeof(DataMahasiswa)
    );

    if (baru == NULL) {
        printf("Memori tidak cukup!\n");
        return;
    }

    *data = baru;

    (*data)[*jumlah].mhs = m;
    (*data)[*jumlah].krs = NULL;
    (*data)[*jumlah].jumlahKRS = 0;

    (*jumlah)++;

    simpanFile(*data, *jumlah);

    printf("Mahasiswa berhasil ditambahkan.\n");
}

// Menambahkan KRS mahasiswa
void tambahKRS(DataMahasiswa *data, int jumlah) {
    char nim[MAX_NIM];

    inputTeks("Masukkan NIM mahasiswa: ", nim, MAX_NIM);

    int i = cariMahasiswa(data, jumlah, nim);

    if (i == -1) {
        printf("Mahasiswa tidak ditemukan!\n");
        return;
    }

    KRS k;

    inputTeks("Kode mata kuliah: ", k.kode, MAX_KODE);
    inputTeks("Nama mata kuliah: ", k.nama, MAX_MK);

    KRS *baru = realloc(
        data[i].krs,
        (data[i].jumlahKRS + 1) * sizeof(KRS)
    );

    if (baru == NULL) {
        printf("Memori tidak cukup!\n");
        return;
    }

    data[i].krs = baru;

    data[i].krs[data[i].jumlahKRS] = k;
    data[i].jumlahKRS++;

    simpanFile(data, jumlah);

    printf("KRS berhasil ditambahkan.\n");
}

// Menghapus KRS tanpa menghapus mahasiswa
void hapusKRS(DataMahasiswa *data, int jumlah) {
    char nim[MAX_NIM];
    char kode[MAX_KODE];

    inputTeks("NIM mahasiswa: ", nim, MAX_NIM);

    int i = cariMahasiswa(data, jumlah, nim);

    if (i == -1) {
        printf("Mahasiswa tidak ditemukan!\n");
        return;
    }

    if (data[i].jumlahKRS == 0) {
        printf("Mahasiswa ini belum memiliki KRS.\n");
        return;
    }

    printf("Daftar KRS %s:\n", data[i].mhs.nama);

    for (int j = 0; j < data[i].jumlahKRS; j++) {
        printf("%d. %s - %s\n",
               j + 1,
               data[i].krs[j].kode,
               data[i].krs[j].nama);
    }

    inputTeks("Kode mata kuliah yang ingin dihapus: ",
              kode, MAX_KODE);

    int posisi = -1;

    for (int j = 0; j < data[i].jumlahKRS; j++) {
        if (strcmp(data[i].krs[j].kode, kode) == 0) {
            posisi = j;
            break;
        }
    }

    if (posisi == -1) {
        printf("Kode mata kuliah tidak ditemukan.\n");
        return;
    }

    // Menggeser data KRS setelah data dihapus
    for (int j = posisi; j < data[i].jumlahKRS - 1; j++) {
        data[i].krs[j] = data[i].krs[j + 1];
    }

    data[i].jumlahKRS--;

    // Mengatur kembali memori KRS
    if (data[i].jumlahKRS == 0) {
        free(data[i].krs);
        data[i].krs = NULL;
    } else {
        KRS *baru = realloc(
            data[i].krs,
            data[i].jumlahKRS * sizeof(KRS)
        );

        if (baru != NULL) {
            data[i].krs = baru;
        }
    }

    simpanFile(data, jumlah);

    printf("KRS berhasil dihapus.\n");
    printf("Data mahasiswa tetap tersimpan.\n");
}

// Menampilkan seluruh data mahasiswa
void tampilData(DataMahasiswa *data, int jumlah) {
    if (jumlah == 0) {
        printf("Belum ada data mahasiswa.\n");
        return;
    }

    
    for (int i = 0; i < jumlah; i++) {
        printf("\nData Mahasiswa\n");
        printf("NIM     : %s\n", data[i].mhs.nim);
        printf("Nama    : %s\n", data[i].mhs.nama);
        printf("Jurusan : %s\n", data[i].mhs.jurusan);

        printf("Daftar KRS:\n");

        if (data[i].jumlahKRS == 0) {
            printf("Belum ada KRS.\n");
        }

        for (int j = 0; j < data[i].jumlahKRS; j++) {
            printf("%s - %s\n",
                   data[i].krs[j].kode,
                   data[i].krs[j].nama);
        }
    }
}

// Menghapus seluruh data mahasiswa
void hapusMahasiswa(DataMahasiswa **data, int *jumlah) {
    char nim[MAX_NIM];

    inputTeks("NIM mahasiswa yang dihapus: ", nim, MAX_NIM);

    int i = cariMahasiswa(*data, *jumlah, nim);

    if (i == -1) {
        printf("Mahasiswa tidak ditemukan!\n");
        return;
    }

    free((*data)[i].krs);

    // Menggeser data mahasiswa
    for (int j = i; j < *jumlah - 1; j++) {
        (*data)[j] = (*data)[j + 1];
    }

    (*jumlah)--;

    if (*jumlah == 0) {
        free(*data);
        *data = NULL;
    } else {
        DataMahasiswa *baru = realloc(
            *data, *jumlah * sizeof(DataMahasiswa)
        );

        if (baru != NULL) {
            *data = baru;
        }
    }

    simpanFile(*data, *jumlah);

    printf("Mahasiswa berhasil dihapus.\n");
}

// Menu utama program
int main(void) {
    DataMahasiswa *data = NULL;
    int jumlah = 0;
    int pilihan;

    bacaFile(&data, &jumlah);

    do {
        printf("\nMENU DATA MAHASISWA\n");
        printf("1. Tambah mahasiswa\n");
        printf("2. Tambah KRS\n");
        printf("3. Hapus KRS\n");
        printf("4. Tampilkan data\n");
        printf("5. Hapus mahasiswa\n");
        printf("0. Keluar\n");
        printf("Pilihan: ");

        if (scanf("%d", &pilihan) != 1) {
            int c;

            while ((c = getchar()) != '\n' && c != EOF) {
            }

            pilihan = -1;
        } else {
            int c;

            while ((c = getchar()) != '\n' && c != EOF) {
            }
        }

        switch (pilihan) {
            case 1:
                tambahMahasiswa(&data, &jumlah);
                break;

            case 2:
                tambahKRS(data, jumlah);
                break;

            case 3:
                hapusKRS(data, jumlah);
                break;

            case 4:
                tampilData(data, jumlah);
                break;

            case 5:
                hapusMahasiswa(&data, &jumlah);
                break;

            case 0:
                printf("Program selesai.\n");
                break;

            default:
                printf("Pilihan tidak valid.\n");
        }

    } while (pilihan != 0);

    // Membebaskan memori sebelum program selesai
    for (int i = 0; i < jumlah; i++) {
        free(data[i].krs);
    }

    free(data);

    return 0;
}