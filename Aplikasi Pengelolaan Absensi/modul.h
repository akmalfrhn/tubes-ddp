#ifndef MODUL_H
#define MODUL_H

#include <stdio.h>
#include <string.h>
#include <ncurses.h>
#include <stdlib.h>

typedef struct data
{
    char nama[50];
    char NIM[15];
    char kode[10];
    char kelas[3];
    char kehadiran;
    char telepon[15];
    char gender[10];
    char hari[10];
    char TGL[25];
    int batasawalJam, batasakhirJam, batasawalMenit, batasakhirMenit;
} data;

extern data MHS; // Deklarasi global variabel

int homepage();
int opsi();
void admin();
void inputMahasiswa(int i, int n);
void caridataMHS();
void presensi();
void pilihHari();
void rekapdata();

#endif
