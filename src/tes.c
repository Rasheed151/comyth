#include <time.h>
#include <stdio.h>
#include <string.h>
#include <stdbool.h>

#define MAKS_DATA 100
#define MIN_HARI_SEHAT 5   // standar: tiap aspek minimal muncul 5 dari 7 hari
#define FILE_DATA "data/contoh-data"

typedef struct {
    int hari, bulan, tahun;
} tanggal;

typedef struct {
    tanggal tgl;
    bool karbohidrat, protein, serat, vitamin;
} polaMakan;

typedef struct {
    int hari;                            // jumlah hari yang terisi
    int karbo, protein, serat, vitamin;  // total per aspek
} ringkasan;


// ==========================================
// 1. ALAT BANTU
// ==========================================
void bersihkanBuffer() {
    int c;
    while ((c = getchar()) != '\n' && c != EOF);
}

// Valid = ada di kalender DAN tidak melewati hari ini
bool tanggalValid(tanggal t) {
    struct tm tm = {0};
    tm.tm_mday  = t.hari;
    tm.tm_mon   = t.bulan - 1;
    tm.tm_year  = t.tahun - 1900;
    tm.tm_isdst = -1;

    time_t waktu = mktime(&tm);
    return waktu != -1
        && tm.tm_mday == t.hari       // berubah = tanggal tidak ada (mis. 30/02)
        && tm.tm_mon == t.bulan - 1
        && waktu <= time(NULL);       // tidak boleh lewat hari ini
}

bool bacaTanggal(tanggal *t) {
    if (scanf("%d/%d/%d", &t->hari, &t->bulan, &t->tahun) != 3) {
        bersihkanBuffer();
        return false;
    }
    return true;
}

// GATE: ulangi terus sampai tanggal valid
void inputTanggalValid(tanggal *t) {
    while (true) {
        printf("Masukan tanggal (DD/MM/YYYY): ");
        if (bacaTanggal(t) && tanggalValid(*t)) return;
        printf("Tanggal tidak valid!\n");
    }
}

void inputStatus(polaMakan *p) {
    int k, pr, s, v;
    while (true) {
        printf("Status (1=Ya, 0=Tidak) [Karbo Protein Serat Vitamin]: ");
        if (scanf("%d %d %d %d", &k, &pr, &s, &v) == 4 &&
            (k == 0 || k == 1) && (pr == 0 || pr == 1) &&
            (s == 0 || s == 1) && (v == 0 || v == 1)) {
            p->karbohidrat = k;
            p->protein     = pr;
            p->serat       = s;
            p->vitamin     = v;
            return;
        }
        bersihkanBuffer();
        printf("Input salah! Masukan 4 angka, masing-masing 0 atau 1.\n");
    }
}

int cariIndeksTanggal(polaMakan data[], int jumlah, tanggal t) {
    for (int i = 0; i < jumlah; i++) {
        if (data[i].tgl.hari == t.hari && data[i].tgl.bulan == t.bulan && data[i].tgl.tahun == t.tahun)
            return i;
    }
    return -1;
}

// Ubah tanggal jadi nomor hari (untuk menghitung selisih hari)
int nomorHari(tanggal t) {
    struct tm tm = {0};
    tm.tm_mday  = t.hari;
    tm.tm_mon   = t.bulan - 1;
    tm.tm_year  = t.tahun - 1900;
    tm.tm_hour  = 12;
    tm.tm_isdst = -1;
    return (int)(mktime(&tm) / 86400);
}

// Tanggal + n hari (mktime otomatis menangani pergantian bulan/tahun)
tanggal tambahHari(tanggal t, int n) {
    struct tm tm = {0};
    tm.tm_mday  = t.hari + n;
    tm.tm_mon   = t.bulan - 1;
    tm.tm_year  = t.tahun - 1900;
    tm.tm_isdst = -1;
    mktime(&tm);
    tanggal hasil = { tm.tm_mday, tm.tm_mon + 1, tm.tm_year + 1900 };
    return hasil;
}


// ==========================================
// 2. ALAT BANTU FILE (.TXT <-> MEMORI)
// ==========================================
int muatData(char nama[], polaMakan data[]) {
    FILE *file = fopen(FILE_DATA, "r");
    if (file == NULL) return 0; // file belum ada = pengguna baru

    if (fgets(nama, 50, file) != NULL) {
        nama[strcspn(nama, "\n")] = '\0';
    }

    int jumlah = 0, k, p, s, v;
    while (jumlah < MAKS_DATA &&
           fscanf(file, "%d/%d/%d %d %d %d %d",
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
    FILE *file = fopen(FILE_DATA, "w");
    if (file == NULL) {
        printf("Gagal menyimpan file! Pastikan folder 'data' sudah ada.\n");
        return;
    }

    fprintf(file, "%s\n", nama);
    for (int i = 0; i < jumlah; i++) {
        fprintf(file, "%d/%d/%d %d %d %d %d\n",
                data[i].tgl.hari, data[i].tgl.bulan, data[i].tgl.tahun,
                data[i].karbohidrat, data[i].protein, data[i].serat, data[i].vitamin);
    }

    fclose(file);
}


// ==========================================
// 3. FITUR: INPUT & EDIT
// ==========================================
void inputData(char nama[], polaMakan data[], int *jumlah) {
    if (*jumlah >= MAKS_DATA) {
        printf("Data penuh! Maksimal %d data.\n", MAKS_DATA);
        return;
    }

    tanggal t;
    inputTanggalValid(&t);

    if (cariIndeksTanggal(data, *jumlah, t) != -1) {
        printf("Data tanggal %d/%d/%d sudah ada. Gunakan menu Edit untuk mengubahnya.\n",
               t.hari, t.bulan, t.tahun);
        return;
    }

    data[*jumlah].tgl = t;
    inputStatus(&data[*jumlah]);
    (*jumlah)++;

    simpanData(nama, data, *jumlah);
    printf("Data berhasil disimpan!\n");
}

void editData(char nama[], polaMakan data[], int jumlah) {
    tanggal t;
    printf("Masukan tanggal yang ingin diedit (DD/MM/YYYY): ");
    if (!bacaTanggal(&t)) {
        printf("Format tanggal salah!\n");
        return;
    }

    int idx = cariIndeksTanggal(data, jumlah, t);
    if (idx == -1) {
        printf("Tanggal %d/%d/%d masih kosong (belum ada data).\n", t.hari, t.bulan, t.tahun);
        return;
    }

    printf("Data saat ini -> Karbo: %d, Protein: %d, Serat: %d, Vitamin: %d\n",
           data[idx].karbohidrat, data[idx].protein, data[idx].serat, data[idx].vitamin);

    printf("Masukan data baru:\n");
    inputStatus(&data[idx]);

    simpanData(nama, data, jumlah);
    printf("Data berhasil diubah!\n");
}


// ==========================================
// 4. FITUR: TAMPIL & DETAIL PER MINGGU
// ==========================================
void tambahKeRingkasan(ringkasan *r, polaMakan d) {
    r->hari++;
    r->karbo   += d.karbohidrat;
    r->protein += d.protein;
    r->serat   += d.serat;
    r->vitamin += d.vitamin;
}

// Tampilkan total + cek standar sehat
void cetakHasil(ringkasan r) {
    printf("Total hari makan -> Karbo: %d, Protein: %d, Serat: %d, Vitamin: %d\n",
           r.karbo, r.protein, r.serat, r.vitamin);

    bool sehat = r.karbo   >= MIN_HARI_SEHAT && r.protein >= MIN_HARI_SEHAT &&
                 r.serat   >= MIN_HARI_SEHAT && r.vitamin >= MIN_HARI_SEHAT;
    printf(sehat ? "Status: sudah makan sehat\n" : "Status: belum makan sehat\n");
}

// MENU 3: bagi data per minggu (minggu ke-1 mulai dari tanggal paling awal)
void tampilPerMinggu(polaMakan data[], int jumlah) {
    if (jumlah == 0) {
        printf("Belum ada data.\n");
        return;
    }

    int awal = nomorHari(data[0].tgl), akhir = awal;
    for (int i = 1; i < jumlah; i++) {
        int n = nomorHari(data[i].tgl);
        if (n < awal)  awal  = n;
        if (n > akhir) akhir = n;
    }

    for (int m = 0; m <= (akhir - awal) / 7; m++) {
        ringkasan r = {0};
        for (int i = 0; i < jumlah; i++) {
            if ((nomorHari(data[i].tgl) - awal) / 7 == m) tambahKeRingkasan(&r, data[i]);
        }
        if (r.hari == 0) continue; // minggu tanpa data sama sekali dilewati

        printf("\n=== Minggu ke-%d ===\n", m + 1);
        if (r.hari < 7) {
            printf("Data minggu ke-%d belum lengkap (%d/7 hari terisi)\n", m + 1, r.hari);
        } else {
            cetakHasil(r);
        }
    }
}

// MENU 4: detail 7 hari mulai dari tanggal yang diinput
void detailPerMinggu(polaMakan data[], int jumlah) {
    tanggal awal;
    printf("Masukan tanggal hari pertama (DD/MM/YYYY): ");
    if (!bacaTanggal(&awal)) {
        printf("Format tanggal salah!\n");
        return;
    }

    ringkasan r = {0};
    printf("\n");
    for (int i = 0; i < 7; i++) {
        tanggal t = tambahHari(awal, i);
        int idx = cariIndeksTanggal(data, jumlah, t);

        printf("%02d/%02d/%d : ", t.hari, t.bulan, t.tahun);
        if (idx == -1) {
            printf("(kosong)\n");
            continue;
        }
        printf("Karbo: %s | Protein: %s | Serat: %s | Vitamin: %s\n",
               data[idx].karbohidrat ? "Ya" : "Tidak",
               data[idx].protein     ? "Ya" : "Tidak",
               data[idx].serat       ? "Ya" : "Tidak",
               data[idx].vitamin     ? "Ya" : "Tidak");
        tambahKeRingkasan(&r, data[idx]);
    }

    printf("\n(%d/7 hari terisi)\n", r.hari);
    cetakHasil(r);
}


// ==========================================
// 5. ALUR UTAMA PROGRAM (MAIN)
// ==========================================
int main() {
    char nama[50] = "";
    polaMakan data[MAKS_DATA];
    int pilihan;

    int jumlahData = muatData(nama, data);

    if (nama[0] == '\0') {
        printf("Masukan nama anda: ");
        scanf(" %49[^\n]", nama);
        simpanData(nama, data, jumlahData);
    }

    do {
        printf("\nHalo %s! Apa yang kamu butuhkan?\n", nama);
        printf("1. Input data monitoring\n");
        printf("2. Edit data monitoring\n");
        printf("3. Tampilkan data per minggu\n");
        printf("4. Detail data per minggu\n");
        printf("5. Keluar\n");
        printf("Pilihan (1-5): ");
        if (scanf("%d", &pilihan) != 1) {
            bersihkanBuffer();
            pilihan = 0;
        }

        switch (pilihan) {
            case 1:
                inputData(nama, data, &jumlahData);
                break;
            case 2:
                editData(nama, data, jumlahData);
                break;
            case 3:
                tampilPerMinggu(data, jumlahData);
                break;
            case 4:
                detailPerMinggu(data, jumlahData);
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