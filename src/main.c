#include <time.h>
#include <stdio.h>
#include <string.h>
#include <stdbool.h>

typedef struct {
    int hari, bulan, tahun;
} tanggal;

typedef struct {
    tanggal tgl;
    bool karbohidrat, protein, serat, vitamin;
} polaMakan;


// ==========================================
// 2. ALAT BANTU FILE (.TXT <-> MEMORI)
// ==========================================
int muatData(char nama[], polaMakan data[]) {
    FILE *file = fopen("data/contoh-data", "r");

    // Baris 1 -> masuk ke variabel 'nama'
    if (fgets(nama, 50, file) != NULL) {
        nama[strcspn(nama, "\n")] = '\0'; // Hapus Enter
    }

    // Baris 2 dst -> masuk ke array 'data'
    int jumlah = 0, k, p, s, v;
    while (fscanf(file, "%d/%d/%d %d %d %d %d",
                  &data[jumlah].tgl.hari, &data[jumlah].tgl.bulan, &data[jumlah].tgl.tahun,
                  &k, &p, &s, &v) == 7) {
        data[jumlah].karbohidrat = k;
        data[jumlah].protein     = p;
        data[jumlah].serat       = s;
        data[jumlah].vitamin     = v;
        jumlah++;
    }

    fclose(file);
    return jumlah;
}

void simpanData(char nama[], polaMakan data[], int jumlah) {
    FILE *file = fopen("data/contoh-data", "w");
    if (file == NULL) return;

    fprintf(file, "%s\n", nama); // Tulis nama di baris 1
    for (int i = 0; i < jumlah; i++) {
        fprintf(file, "%d/%d/%d %d %d %d %d\n",
                data[i].tgl.hari, data[i].tgl.bulan, data[i].tgl.tahun,
                data[i].karbohidrat, data[i].protein, data[i].serat, data[i].vitamin);
    }

    fclose(file);
}


// ==========================================
// 3. ALUR UTAMA PROGRAM (MAIN)
// ==========================================
int main() {
    char nama[50] = "";
    polaMakan data[100];
    int pilihan;

    // Langkah A: Ambil isi data/contoh-data ke memori saat aplikasi dibuka
    int jumlahData = muatData(nama, data);

    // Langkah B: Jika nama masih kosong (pengguna baru), minta input sekali
    if (nama[0] == '\0') {
        printf("Masukan nama anda: ");
        scanf(" %49[^\n]", nama);
        simpanData(nama, data, jumlahData); // Langsung simpan ke data/contoh-data
    }

    // Langkah C: Perulangan Menu Utama
    do {
        printf("\nHalo %s! Apa yang kamu butuhkan?\n", nama);
        printf("1. Input data monitoring\n");
        printf("2. Edit data monitoring\n");
        printf("3. Tampilkan data per minggu\n");
        printf("4. Detail data per minggu\n");
        printf("5. Keluar\n");
        printf("Pilihan (1-5): ");
        scanf("%d", &pilihan);

        switch (pilihan) {
            case 1:
                // Contoh cara memakai variabel yang sudah rapi:
                printf("Masukan tanggal (DD/MM/YYYY): ");
                scanf("%d/%d/%d", &data[jumlahData].tgl.hari, &data[jumlahData].tgl.bulan, &data[jumlahData].tgl.tahun);
                
                int k, p, s, v;
                printf("Status (1=Ya, 0=Tidak) [Karbo Protein Serat Vitamin]: ");
                scanf("%d %d %d %d", &k, &p, &s, &v);
                
                data[jumlahData].karbohidrat = k;
                data[jumlahData].protein     = p;
                data[jumlahData].serat       = s;
                data[jumlahData].vitamin     = v;
                jumlahData++;

                simpanData(nama, data, jumlahData); // Update file .txt
                printf("Data berhasil disimpan!\n");
                break;
            case 2:
                printf(">> Fitur Edit\n");
                break;
            case 3:
                printf(">> Fitur Tampilkan\n");
                break;
            case 4:
                printf(">> Fitur Detail\n");
                break;
            case 5:
                printf("Sampai jumpa, %s!\n", nama);
                break;
            default:
                printf("Nomor tidak valid! Masukan angka 1-5.\n");
        }
    } while (pilihan != 5);

    return 0;
}