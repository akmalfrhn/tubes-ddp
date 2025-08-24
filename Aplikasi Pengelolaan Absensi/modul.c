#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "modul.h"
data MHS;

int homepage()
{
    system("clear");
    printf("==========================================================\n");
    printf("||\t\t       Presensi Mahasiswa      \t\t||\n");
    printf("||\t\t     D3 Teknik Informatika     \t\t||\n");
    printf("||\t\t   Politeknik Negeri Bandung   \t\t||\n");
    return opsi();
};

int opsi()
{
    int pilihan;
    do
    {
        printf("\n\t\t     ****** Beranda ******\t\t\t\n");
        printf("\t\t          1. Admin     \t\t\t\n");
        printf("\t\t          2. Presensi     \t\t\t\n");
        printf("\t\t          3. Rekap Data    \t\t\t\n");
        printf("\t\t          0. Exit         \t\t\t\n");

        printf("\t\t      Masukan Pilihan : ");
        scanf("%d", &pilihan);

        switch(pilihan)
        {
            case 1:
                admin();
                        printf("pilihan");

                break;    
            case 2:
                presensi();
                system("pause");
                break;
            case 3:
                rekapdata();
                break;
            case 0:
                printf("Terimakasih telah menggunakan program ini!\n");
                exit(0);
                break;
            default:
                printf("Kesalahan inputan, pilihan tidak ada dalam daftar\n");
                printf("Silahkan input kembali\n");
                //opsi();
                break;
        }
    }
    while(pilihan != 0);
    return pilihan;  
}


void admin() {
    int pilihan, n;

    do {
        // Clear screen, kompatibel untuk Windows dan macOS/Linux
        #ifdef _WIN32
            system("cls");
        #else
            system("clear");
        #endif

        printf("===========================================\n");
        printf("||\t         Pilih Opsi           \t||\n");
        printf("===========================================\n");
        printf("||\t     1. Input Data Mahasiswa   \t||\n");
        printf("||\t     2. Cari Data Mahasiswa    \t||\n");
        printf("||\t     0. Kembali Ke Beranda    \t||\n");
        printf("===========================================\n");
        printf("\t Masukan Pilihan : ");
        scanf("%d", &pilihan);

        // Bersihkan buffer input untuk menghindari masalah
        while (getchar() != '\n');

        switch (pilihan) {
            case 1:
                printf("Berapa data yg akan ditambahkan: ");
                scanf("%d", &n);
                while (getchar() != '\n'); // Bersihkan buffer lagi
                inputMahasiswa(1, n);
                break;
            case 2:
                caridataMHS();
                break;
            case 0:
                printf("Kembali ke beranda...\n");
                return; // Keluar dari fungsi admin
            default:
                printf("Kesalahan inputan, pilihan tidak ada dalam daftar\n");
                printf("Silahkan input kembali\n");
                break;
        }

        // Pause program (tanpa system("pause"))
        printf("Tekan enter untuk melanjutkan...");
        getchar();
    } while (pilihan != 0);
}

void inputMahasiswa(int i, int n)
{
    //system("cls");
    FILE *fp = fopen("Data_MHS.txt", "a");
    if (!fp)
    {
        perror("Gagal membuka file");
        return;
    }

    for (; i <= n; i++)
    {
        printf("Input Data Mahasiswa Ke-%d\n", i);
        printf("NIM\t: ");
        scanf("%s", MHS.NIM);
        printf("Nama\t: ");
        scanf("%s", MHS.nama);
        printf("No.Telepon\t: ");
        scanf("%s", MHS.telepon);
        printf("Jenis Kelamin\t: ");
        scanf("%s", MHS.gender);
        fwrite(&MHS, sizeof(MHS), 1, fp);
    }

    fclose(fp);
    printf("\nData telah ditambahkan\n");
}

void caridataMHS()
{
    //system("cls");
    char search[15];
    FILE *fp=fopen("Data_MHS.txt", "r");
    if (!fp)
    {
        perror("Gagal membuka file");
        return;
    }

    printf("Masukan NIM yang ingin dicari : ");
    scanf("%s", search);

    int found = 0;
    while(fread(&MHS, sizeof(MHS), 1, fp))
    {
        if(strcmp(MHS.NIM, search)==0)
        {
            printf("Data Mahasiswa:\n");
            printf("NIM: %s\n", MHS.NIM);
            printf("Nama: %s\n", MHS.nama);
            printf("Telepon: %s\n", MHS.telepon);
            printf("Jenis Kelamin: %s\n", MHS.gender);
            found = 1;
            break;
        }
    }

    if(!found)
        printf("Data dengan NIM %s tidak ditemukan.\n", search);

    fclose(fp); 
} 

void presensi()
{
    //system("cls");
    char search[15];
    FILE *fp_mhs = fopen("Data_MHS.txt", "r");
    FILE *fp_presensi = fopen("Presensi_MHS.txt", "a");

    if (!fp_mhs || !fp_presensi)
    {
        perror("Gagal membuka file");
        if (fp_mhs) fclose(fp_mhs);
        if (fp_presensi) fclose(fp_presensi);
        return;
    }

    printf("Masukkan NIM untuk presensi: ");
    scanf("%s", search);

    int found = 0;
    while (fread(&MHS, sizeof(MHS), 1, fp_mhs))
    {
        if (strcmp(MHS.NIM, search) == 0)
        {
            printf("Mahasiswa ditemukan:\n");
            printf("NIM: %s\n", MHS.NIM);
            printf("Nama: %s\n", MHS.nama);

            // Menambahkan data presensi
            printf("Masukkan tanggal presensi (dd/mm/yyyy): ");
            scanf("%s", MHS.TGL);
            printf("Masukkan status kehadiran (Hadir/H): ");
            scanf(" %c", &MHS.kehadiran);

            fwrite(&MHS, sizeof(MHS), 1, fp_presensi);
            printf("Presensi berhasil dicatat.\n");
            found = 1;
            break;
        }
    }

    if(!found)
        printf("Data mahasiswa dengan NIM %s tidak ditemukan.\n", search);

    fclose(fp_mhs);
    fclose(fp_presensi);
}

void rekapdata()
{
    FILE *fp = fopen("Presensi_MHS.txt", "r");
    if (!fp)
    {
        perror("Gagal membuka file presensi");
        return;
    }

    printf("Rekap Data Presensi Mahasiswa:\n");
    while (fread(&MHS, sizeof(MHS), 1, fp))
    {
        printf("NIM: %s | Nama: %s | Tanggal: %s | Kehadiran: %c\n",MHS.NIM, MHS.nama, MHS.TGL, MHS.kehadiran);
    }

    fclose(fp);
}