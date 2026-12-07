#ifndef PROJECTPATIR_H
#define PROJECTPATIR_H

#define MAX_NIM 20
#define MAX_NAMA 60
#define MAX_JURUSAN 60
#define MAX_KODE 20
#define MAX_MK 60

typedef struct {
    char nim[MAX_NIM];
    char nama[MAX_NAMA];
    char jurusan[MAX_JURUSAN];
} Mahasiswa;

typedef struct {
    char kode[MAX_KODE];
    char nama[MAX_MK];
} KRS;

typedef struct {
    Mahasiswa mhs;
    KRS *krs;
    int jumlahKRS;
} DataMahasiswa;

#endif 