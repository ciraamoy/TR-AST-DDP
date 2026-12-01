/*
 * TR-AST-DDP - Program Gabungan (versi semua tampilan di tengah layar)
 * Menggabungkan: Perpustakaan, ATM, Batu Gunting Kertas, Rumah Pola,
 *                Bendera, dan Author dalam satu menu utama.
 *
 * Compile (Windows / MinGW) : gcc -g TR-AST-DDP_Gabungan.c -o TR-AST-DDP_Gabungan.exe
 * Compile (Linux / macOS)   : gcc TR-AST-DDP_Gabungan.c -o TR-AST-DDP_Gabungan
 */

#ifndef _WIN32
#define _POSIX_C_SOURCE 200809L /* untuk nanosleep di Linux/macOS */
#endif

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <time.h>
#include <stdarg.h>

#ifdef _WIN32
#include <windows.h>
#include <conio.h>
#include <io.h>
#define ADA_TTY(f) _isatty(_fileno(f))
#else
#include <unistd.h>
#include <termios.h>
#include <sys/ioctl.h>
#define ADA_TTY(f) isatty(fileno(f))
#endif

/* ============================================================
   PENGATURAN POSISI TENGAH
   ------------------------------------------------------------
   gMargin   = jumlah spasi di kiri setiap baris
   gTop      = baris awal (jarak dari atas layar)
   awalBaris = 1 kalau kursor sedang ada di awal baris
   ============================================================ */

static int gMargin = 0;
static int gTop = 0;
static int awalBaris = 1;

void ukuranLayar(int *w, int *h); /* didefinisikan di bagian bawah */

/* Membersihkan layar (Windows: cls, selain itu: clear),
   lalu kursor dipindah ke baris gTop supaya tampilan di tengah vertikal */
void bersihLayar(void)
{
#ifdef _WIN32
    system("cls");
#else
    system("clear");
#endif
    if (gTop > 0)
    {
        printf("\x1b[%d;1H", gTop + 1);
    }
    awalBaris = 1;
}

/* Mengganti warna layar. Kode seperti perintah "color" Windows:
   digit pertama = latar, digit kedua = tulisan (contoh "1F" = biru + putih) */
void warna(const char *kode)
{
#ifdef _WIN32
    char perintah[20];
    sprintf(perintah, "color %s", kode);
    system(perintah);
#else
    int bg, fg, a, b;
    char h[3] = {kode[0], '\0', '\0'};
    bg = (int)strtol(h, NULL, 16);
    h[0] = kode[1];
    fg = (int)strtol(h, NULL, 16);
    a = ((bg & 1) << 2) | (bg & 2) | ((bg & 4) >> 2); /* urutan warna Windows -> ANSI */
    b = ((fg & 1) << 2) | (fg & 2) | ((fg & 4) >> 2);
    printf("\x1b[%d;%dm\x1b[2J\x1b[H", ((bg & 8) ? 100 : 40) + a, ((fg & 8) ? 90 : 30) + b);
    if (gTop > 0)
    {
        printf("\x1b[%d;1H", gTop + 1);
    }
#endif
    awalBaris = 1;
}

/* printf pembungkus: menambahkan margin kiri di setiap awal baris.
   Setelah baris ini, semua printf di program otomatis memakai pf. */
int pf(const char *fmt, ...)
{
    char buf[2048];
    va_list ap;
    int n, i;

    va_start(ap, fmt);
    n = vsnprintf(buf, sizeof(buf), fmt, ap);
    va_end(ap);
    if (n < 0)
    {
        return n;
    }
    if (n >= (int)sizeof(buf))
    {
        n = (int)sizeof(buf) - 1;
    }

    for (i = 0; i < n; i++)
    {
        if (buf[i] == '\n')
        {
            putchar('\n');
            awalBaris = 1;
        }
        else
        {
            if (awalBaris && gMargin > 0)
            {
                fprintf(stdout, "%*s", gMargin, "");
            }
            awalBaris = 0;
            putchar(buf[i]);
        }
    }
    return n;
}

#define printf pf
#undef getchar
#define getchar() (awalBaris = 1, getchar()) /* setelah user menekan Enter, kursor di awal baris */

/* Atur posisi tengah untuk blok tampilan selebar w kolom dan setinggi h baris */
void pusat(int w, int h)
{
    int sw, sh;
    ukuranLayar(&sw, &sh);
    gMargin = (sw - w) / 2;
    gTop = (sh - h) / 2;
    if (gMargin < 0)
        gMargin = 0;
    if (gTop < 0)
        gTop = 0;
}

/* Matikan pemusatan otomatis (untuk layar yang memakai gotoxy) */
void tanpaPusat(void)
{
    gMargin = 0;
    gTop = 0;
}

/* Cetak pesan "Tekan Enter..." tepat di tengah horizontal, lalu menunggu Enter */
void tungguTengah(const char *pesan);

/* ============================================================
   FUNGSI BANTU UMUM
   ============================================================ */

/* Membuang sisa input yang masih tertinggal di buffer */
void bersihkanBuffer(void)
{
    int c;
    while ((c = getchar()) != '\n' && c != EOF)
    {
    }
}

/* Membaca satu kata (tanpa spasi), lalu membuang sisa Enter di buffer */
void bacaKata(char tujuan[], int maks)
{
    char format[16];
    sprintf(format, "%%%ds", maks);
    if (scanf(format, tujuan) != 1)
    {
        tujuan[0] = '\0';
    }
    bersihkanBuffer();
}

/* Menunggu Enter (buffer sudah bersih karena semua input dibaca per baris) */
void tunggu(void)
{
    getchar();
}

void tungguTengah(const char *pesan)
{
    int sw, sh;
    ukuranLayar(&sw, &sh);
    gMargin = (sw - (int)strlen(pesan)) / 2;
    if (gMargin < 0)
        gMargin = 0;
    printf("\n%s", pesan);
    tunggu();
}

/* Membaca satu angka bulat dengan aman.
   Kalau yang diketik bukan angka, hasilnya -1 (tidak crash / tidak looping) */
int bacaInt(void)
{
    char baris[50];
    char *akhir;
    long n;

    if (fgets(baris, sizeof(baris), stdin) == NULL)
    {
        return -1;
    }
    awalBaris = 1;
    n = strtol(baris, &akhir, 10);
    if (akhir == baris)
    {
        return -1;
    }
    return (int)n;
}

/* Cek apakah string isinya angka semua */
int cekAngka(char s[])
{
    size_t i;
    if (strlen(s) == 0)
    {
        return 0;
    }
    for (i = 0; i < strlen(s); i++)
    {
        if (!isdigit((unsigned char)s[i]))
        {
            return 0;
        }
    }
    return 1;
}

/* ============================================================
   1. PERPUSTAKAAN
   ============================================================ */

// ---------- Pengaturan awal ----------
#define T "" /* dulu berisi tab; sekarang posisi diatur oleh pusat() */   // T sekarang kosong, jadi "T" di printf tidak menambah apa-apa

char judul[100][50];    // tempat menyimpan judul buku: maksimal 100 buku, tiap judul maksimal 49 huruf
char penulis[100][50];  // tempat menyimpan nama penulis, urutannya selalu sama dengan judul
int jumlahBuku = 0;     // jumlah buku yang sedang tersimpan (awalnya 0)

// ---------- Menunggu Enter ----------
void tungguEnterPerpus(void)   // fungsi kecil untuk menahan layar sampai user menekan Enter
{
    printf("\n" T "Tekan Enter untuk kembali ke menu...");   // cetak baris kosong, lalu pesan
    tunggu();                                                // diam menunggu user menekan Enter
}

// ---------- Mencari buku ----------
/* Mencari buku berdasarkan judul. Hasil: index, atau -1 kalau tidak ketemu */
int cariIndex(char cari[])     // cari[] = judul yang dicari; hasilnya nomor urut buku
{
    int i;                                      // i = nomor urut buku yang sedang diperiksa
    for (i = 0; i < jumlahBuku; i++)            // periksa buku satu per satu dari yang pertama
    {
        if (strcmp(judul[i], cari) == 0)        // strcmp = 0 artinya kedua teks sama persis
        {
            return i;                           // ketemu: kembalikan nomor urutnya, fungsi selesai
        }
    }
    return -1;                                  // sudah diperiksa semua tapi tidak ada: kembalikan -1
}

// ---------- Menu 1: Tambah buku ----------
void tambahBuku(void)
{
    int n, i;   // n = jumlah buku yang mau ditambah | i = penghitung perulangan

    printf(T "Tambah Buku Baru\n");              // judul layar
    printf(T "-----------------\n");             // garis bawah judul
    printf(T "Masukkan jumlah buku: ");          // tanya mau menambah berapa buku
    n = bacaInt();                               // baca angkanya (-1 kalau bukan angka)

    if (n <= 0)                                  // kalau 0, negatif, atau bukan angka
    {
        printf(T "Input tidak valid! Masukkan angka positif.\n");   // beri tahu input salah
    }
    else if (jumlahBuku + n > 100)               // kalau total buku akan melebihi kapasitas array (100)
    {
        printf(T "Jumlah buku melebihi batas!\n");                  // tolak, tidak ada yang ditambahkan
    }
    else                                         // input benar dan masih muat
    {
        for (i = 0; i < n; i++)                  // ulangi sebanyak n kali (satu putaran = satu buku)
        {
            printf(T "Judul buku ke-%d: ", jumlahBuku + 1);          // tanya judul; %d diisi nomor buku berikutnya
            bacaKata(judul[jumlahBuku], 49);                         // simpan judul di urutan paling belakang
            printf(T "Penulis buku '%s': ", judul[jumlahBuku]);      // tanya penulis; %s diisi judul yang baru diketik
            bacaKata(penulis[jumlahBuku], 49);                       // simpan penulis di urutan yang sama
            jumlahBuku++;                                            // jumlah buku bertambah satu
        }
        printf(T "Buku berhasil ditambahkan!\n");                    // pesan sukses setelah semua selesai
    }
}

// ---------- Menu 2: Cari buku ----------
void cariBuku(void)
{
    char cari[50];   // tempat menyimpan judul yang diketik user
    int i;           // nomor urut buku hasil pencarian

    printf(T "Cari Buku\n");                     // judul layar
    printf(T "---------\n");                     // garis bawah judul
    printf(T "Masukkan judul buku: ");           // minta judul yang dicari
    bacaKata(cari, 49);                          // baca judulnya, simpan di 'cari'

    i = cariIndex(cari);                         // cari judul itu di daftar buku
    if (i == -1)                                 // -1 = tidak ketemu
    {
        printf(T "Buku '%s' tidak ditemukan!\n", cari);   // beri tahu bukunya tidak ada
    }
    else                                         // ketemu
    {
        printf(T "Judul: %s\n", judul[i]);       // tampilkan judulnya
        printf(T "Penulis: %s\n", penulis[i]);   // tampilkan penulisnya (nomor urut i sama)
    }
}

// ---------- Menu 3: Ubah penulis ----------
void ubahPenulis(void)
{
    char cari[50];   // judul buku yang mau diubah penulisnya
    int i;           // nomor urut buku hasil pencarian

    printf(T "Ubah Data Penulis\n");             // judul layar
    printf(T "-----------------\n");             // garis bawah judul
    printf(T "Masukkan judul buku yang ingin diubah: ");   // minta judul bukunya
    bacaKata(cari, 49);                          // baca judulnya

    i = cariIndex(cari);                         // cari buku itu
    if (i == -1)                                 // tidak ketemu
    {
        printf(T "Buku '%s' tidak ditemukan!\n", cari);    // beri tahu bukunya tidak ada
    }
    else                                         // ketemu
    {
        printf(T "Penulis saat ini: %s\n", penulis[i]);    // tampilkan penulis yang lama
        printf(T "Masukkan penulis baru: ");                // minta penulis yang baru
        bacaKata(penulis[i], 49);                           // simpan, menimpa penulis yang lama
        printf(T "Penulis berhasil diperbarui!\n");         // pesan sukses
    }
}

// ---------- Menu 4: Hapus buku ----------
void hapusBuku(void)
{
    char cari[50];   // judul buku yang mau dihapus
    int i, j;        // i = nomor urut buku yang dihapus | j = penghitung untuk menggeser

    printf(T "Hapus Buku\n");                    // judul layar
    printf(T "-----------\n");                   // garis bawah judul
    printf(T "Masukkan judul buku yang ingin dihapus: ");   // minta judul bukunya
    bacaKata(cari, 49);                          // baca judulnya

    i = cariIndex(cari);                         // cari buku itu
    if (i == -1)                                 // tidak ketemu
    {
        printf(T "Buku '%s' tidak ditemukan!\n", cari);    // beri tahu bukunya tidak ada
    }
    else                                         // ketemu
    {
        for (j = i; j < jumlahBuku - 1; j++)     // mulai dari buku yang dihapus sampai sebelum buku terakhir
        {
            strcpy(judul[j], judul[j + 1]);      // salin judul buku di belakangnya ke posisi ini (menimpa)
            strcpy(penulis[j], penulis[j + 1]);  // salin penulisnya juga
        }
        jumlahBuku--;                            // jumlah buku berkurang satu (buku terakhir yang tersisa diabaikan)
        printf(T "Buku '%s' berhasil dihapus!\n", cari);   // pesan sukses
    }
}

// ---------- Menu utama perpustakaan ----------
void menuPerpustakaan(void)
{
    int pilihan;   // nomor menu yang dipilih user

    do                                           // do-while: isi dikerjakan dulu, baru cek syarat ulang di bawah
    {
        pusat(50, 12);                           // hitung posisi tengah untuk blok selebar 50, setinggi 12
        bersihLayar();                           // hapus layar, kursor ke posisi atas yang sudah dihitung
        printf("\n");                            // satu baris kosong di atas menu
        printf(T "=== PERPUSTAKAAN MINI ===\n"); // judul menu
        printf(T "1. Tambah Buku\n");            // pilihan 1
        printf(T "2. Cari Buku\n");              // pilihan 2
        printf(T "3. Ubah Penulis\n");           // pilihan 3
        printf(T "4. Hapus Buku\n");             // pilihan 4
        printf(T "5. Kembali ke Menu Utama\n");  // pilihan 5
        printf(T "Pilih menu: ");                // minta user memilih
        pilihan = bacaInt();                     // baca angka pilihan

        bersihLayar();                           // hapus layar sebelum menjalankan pilihan
        printf("\n");                            // satu baris kosong di atas

        switch (pilihan)                         // pilih tindakan sesuai angka yang diketik
        {
        case 1:                                  // kalau pilihan = 1
            tambahBuku();                        // jalankan tambah buku
            tungguEnterPerpus();                 // tahan layar sampai Enter
            break;                               // selesai, keluar dari switch
        case 2:                                  // kalau pilihan = 2
            cariBuku();                          // jalankan cari buku
            tungguEnterPerpus();
            break;
        case 3:                                  // kalau pilihan = 3
            ubahPenulis();                       // jalankan ubah penulis
            tungguEnterPerpus();
            break;
        case 4:                                  // kalau pilihan = 4
            hapusBuku();                         // jalankan hapus buku
            tungguEnterPerpus();
            break;
        case 5:                                  // kalau pilihan = 5
            break;                               // tidak melakukan apa-apa, lalu keluar dari perulangan (lihat while di bawah)
        default:                                 // kalau angkanya bukan 1-5 (atau huruf)
            printf(T "Pilihan tidak valid!\n");                       // beri tahu pilihan salah
            printf("\n" T "Tekan Enter untuk kembali ke menu...");    // pesan tunggu Enter
            getchar(); /* tidak ada sisa Enter karena bacaInt memakai fgets */   // diam menunggu Enter
        }
    } while (pilihan != 5);                      // ulangi menu terus, sampai user memilih 5
}

/* ============================================================
   2. ATM
   ============================================================ */

#define MAX_NASABAH 100

struct Nasabah
{
    char nama[50];
    char pin[20];
    long saldo;
    int totalTransaksi;
};

struct Nasabah data[MAX_NASABAH];
int jumlah = 0;

/* Jeda layar sampai user menekan ENTER */
void jedaATM(void)
{
    printf("\nTekan ENTER untuk kembali...");
    tunggu();
}

/* Membaca input angka bulat >= 0 tanpa stdlib/ctype. Hasil -1 jika tidak valid */
long bacaNominal(void)
{
    char teks[30];
    long hasil = 0;
    int i = 0;

    bacaKata(teks, 29);
    if (teks[0] == '\0')
    {
        return -1;
    }

    while (teks[i] != '\0')
    {
        if (teks[i] < '0' || teks[i] > '9')
        {
            return -1;
        }
        hasil = hasil * 10 + (teks[i] - '0');
        i++;
    }
    return hasil;
}

/* Mencari nasabah berdasarkan nama dan PIN. Ketemu: index, tidak: -1 */
int cariNasabah(char nama[], char pin[])
{
    int i;
    for (i = 0; i < jumlah; i++)
    {
        if (strcmp(data[i].nama, nama) == 0 && strcmp(data[i].pin, pin) == 0)
        {
            return i;
        }
    }
    return -1;
}

void bukaRekening(void)
{
    char nama[50], pin[20];
    long saldo;

    pusat(48, 10);
    bersihLayar();
    warna("5F");
    printf("=== BUKA REKENING BARU ===\n");

    if (jumlah >= MAX_NASABAH)
    {
        printf("Data nasabah sudah penuh!\n");
        jedaATM();
        return;
    }

    printf("Masukkan nama nasabah: ");
    bacaKata(nama, 49);
    printf("Masukkan PIN (tanpa spasi): ");
    bacaKata(pin, 19);

    do
    {
        printf("Masukkan saldo awal: ");
        saldo = bacaNominal();
        if (saldo < 0)
        {
            printf("Input saldo tidak valid! Masukkan angka >= 0.\n");
        }
    } while (saldo < 0);

    strcpy(data[jumlah].nama, nama);
    strcpy(data[jumlah].pin, pin);
    data[jumlah].saldo = saldo;
    data[jumlah].totalTransaksi = 0;
    jumlah++;

    printf("\nRekening atas nama '%s' berhasil dibuat!\n", nama);
    jedaATM();
}

void lihatNasabah(void)
{
    int i;

    pusat(62, jumlah + 8);
    bersihLayar();
    warna("9F");
    printf("=== DAFTAR NASABAH (ADMIN) ===\n");
    printf("+----+------------------------+------------+-----------------+\n");
    printf("| No | Nama Nasabah           | Saldo      | Total Transaksi |\n");
    printf("+----+------------------------+------------+-----------------+\n");

    for (i = 0; i < jumlah; i++)
    {
        printf("| %-2d | %-22s | Rp%-8ld | %-10d kali |\n",
               i + 1, data[i].nama, data[i].saldo, data[i].totalTransaksi);
    }

    printf("+----+------------------------+------------+-----------------+\n");
    jedaATM();
}

void setorTunai(int idx)
{
    long nominal;

    pusat(48, 12);
    bersihLayar();
    warna("2F");
    printf("=== SETOR TUNAI ===\n");
    printf("Nama  : %s\n", data[idx].nama);
    printf("Saldo : Rp%ld\n\n", data[idx].saldo);

    printf("Masukkan jumlah setor: ");
    nominal = bacaNominal();

    if (nominal <= 0)
    {
        printf("Input tidak valid! Masukkan angka > 0.\n");
    }
    else
    {
        data[idx].saldo += nominal;
        data[idx].totalTransaksi++;
        printf("Setor berhasil! Saldo sekarang: Rp%ld\n", data[idx].saldo);
        printf("Transaksi ke-%d berhasil dicatat.\n", data[idx].totalTransaksi);
    }
    jedaATM();
}

void tarikTunai(int idx)
{
    long nominal;

    pusat(48, 12);
    bersihLayar();
    warna("4F");
    printf("=== TARIK TUNAI ===\n");
    printf("Nama  : %s\n", data[idx].nama);
    printf("Saldo : Rp%ld\n\n", data[idx].saldo);

    printf("Masukkan jumlah tarik: ");
    nominal = bacaNominal();

    if (nominal <= 0)
    {
        printf("Input tidak valid! Masukkan angka > 0.\n");
    }
    else if (nominal > data[idx].saldo)
    {
        printf("Saldo tidak cukup!\n");
    }
    else
    {
        data[idx].saldo -= nominal;
        data[idx].totalTransaksi++;
        printf("Tarik berhasil! Saldo sekarang: Rp%ld\n", data[idx].saldo);
        printf("Transaksi ke-%d berhasil dicatat.\n", data[idx].totalTransaksi);
    }
    jedaATM();
}

void menuNasabah(int idx)
{
    int pilih;

    do
    {
        pusat(48, 12);
        bersihLayar();
        warna("1F");

        printf("=== MENU NASABAH ===\n");
        printf("Nama            : %s\n", data[idx].nama);
        printf("Saldo           : Rp%ld\n", data[idx].saldo);
        printf("Total transaksi : %d kali\n", data[idx].totalTransaksi);
        printf("\n1. Setor Tunai\n");
        printf("2. Tarik Tunai\n");
        printf("3. Logout\n");
        printf("Pilih menu: ");
        pilih = bacaInt();

        switch (pilih)
        {
        case 1:
            setorTunai(idx);
            break;
        case 2:
            tarikTunai(idx);
            break;
        case 3:
            break;
        default:
            printf("\nPilihan tidak ada!\n");
            jedaATM();
        }
    } while (pilih != 3);
}

void loginNasabah(void)
{
    char nama[50], pin[20];
    int idx;

    pusat(48, 8);
    bersihLayar();
    warna("6F");
    printf("=== LOGIN NASABAH ===\n");
    printf("Masukkan nama: ");
    bacaKata(nama, 49);
    printf("Masukkan PIN: ");
    bacaKata(pin, 19);

    idx = cariNasabah(nama, pin);

    if (idx == -1)
    {
        printf("\nNama atau PIN salah!\n");
        jedaATM();
    }
    else
    {
        printf("\nLogin berhasil! Selamat datang, %s.\n", data[idx].nama);
        jedaATM();
        menuNasabah(idx);
    }
}

void hapusRekening(void)
{
    char nama[50], pin[20];
    int idx, i;

    pusat(48, 8);
    bersihLayar();
    warna("4F");
    printf("=== HAPUS REKENING ===\n");
    printf("Masukkan nama: ");
    bacaKata(nama, 49);
    printf("Masukkan PIN: ");
    bacaKata(pin, 19);

    idx = cariNasabah(nama, pin);

    if (idx == -1)
    {
        printf("\nNama atau PIN salah! Rekening tidak ditemukan.\n");
    }
    else
    {
        for (i = idx; i < jumlah - 1; i++)
        {
            data[i] = data[i + 1];
        }
        jumlah--;
        printf("\nRekening '%s' berhasil dihapus!\n", nama);
    }
    jedaATM();
}

void menuATM(void)
{
    int pilih;

    do
    {
        pusat(48, 10);
        bersihLayar();
        warna("1F");
        printf("=== ATM SEDERHANA ===\n");
        printf("1. Buka Rekening\n");
        printf("2. Lihat Semua Nasabah\n");
        printf("3. Login Nasabah\n");
        printf("4. Hapus Rekening\n");
        printf("5. Kembali ke Menu Utama\n");
        printf("\nPilih menu: ");
        pilih = bacaInt();

        switch (pilih)
        {
        case 1:
            bukaRekening();
            break;
        case 2:
            lihatNasabah();
            break;
        case 3:
            loginNasabah();
            break;
        case 4:
            hapusRekening();
            break;
        case 5:
            break;
        default:
            printf("\nPilihan tidak ada!\n");
            jedaATM();
        }
    } while (pilih != 5);
}

/* ============================================================
   3. BATU GUNTING KERTAS
   ============================================================ */

void menuBatuGuntingKertas(void)
{
    int kamu, komputer;
    char mainLagi;

    srand((unsigned)time(NULL));

    do
    {
        pusat(34, 12);
        bersihLayar();

        printf("=== BATU GUNTING KERTAS ===\n");
        printf("1. Batu\n");
        printf("2. Gunting\n");
        printf("3. Kertas\n");
        printf("Pilihan kamu : ");
        kamu = bacaInt();

        komputer = rand() % 3 + 1;

        printf("\nKamu     : ");
        if (kamu == 1)
            printf("Batu\n");
        else if (kamu == 2)
            printf("Gunting\n");
        else if (kamu == 3)
            printf("Kertas\n");
        else
            printf("Tidak valid\n");

        printf("Komputer : ");
        if (komputer == 1)
            printf("Batu\n");
        else if (komputer == 2)
            printf("Gunting\n");
        else
            printf("Kertas\n");

        if (kamu < 1 || kamu > 3)
        {
            printf("Pilihan tidak valid!\n");
        }
        else if (kamu == komputer)
        {
            printf("Hasil : SERI!\n");
        }
        else if ((kamu == 1 && komputer == 2) ||
                 (kamu == 2 && komputer == 3) ||
                 (kamu == 3 && komputer == 1))
        {
            printf("Hasil : KAMU MENANG!\n");
        }
        else
        {
            printf("Hasil : KOMPUTER MENANG!\n");
        }

        printf("Main lagi? (y/n): ");
        scanf(" %c", &mainLagi);
        bersihkanBuffer();
    } while (mainLagi == 'y' || mainLagi == 'Y');
}

/* ============================================================
   4. RUMAH POLA
   ============================================================ */

void menuRumahPola(void)
{
    int pilih, n, i, j, lebarPola;

    do
    {
        pusat(34, 10);
        bersihLayar();
        printf("=== RUMAH POLA ===\n");
        printf("1. Segitiga\n");
        printf("2. Segitiga Terbalik\n");
        printf("3. Piramida\n");
        printf("4. Persegi\n");
        printf("5. Kembali ke Menu Utama\n");
        printf("Pilihan : ");
        pilih = bacaInt();

        n = 0;
        if (pilih >= 1 && pilih <= 4)
        {
            printf("Tinggi : ");
            n = bacaInt();
            if (n <= 0)
            {
                printf("\nTinggi harus lebih dari 0!\n");
                tungguTengah("Tekan Enter untuk kembali ke menu...");
                continue;
            }
            /* pola digambar di tengah sesuai lebarnya */
            lebarPola = (pilih == 3) ? 2 * n - 1 : 2 * n;
            pusat(lebarPola, n + 4);
            bersihLayar();
            printf("\n");
        }

        switch (pilih)
        {
        case 1:
            for (i = 1; i <= n; i++)
            {
                for (j = 1; j <= i; j++)
                    printf("* ");
                printf("\n");
            }
            break;
        case 2:
            for (i = n; i >= 1; i--)
            {
                for (j = 1; j <= i; j++)
                    printf("* ");
                printf("\n");
            }
            break;
        case 3:
            for (i = 1; i <= n; i++)
            {
                for (j = 1; j <= n - i; j++)
                    printf(" ");
                for (j = 1; j <= 2 * i - 1; j++)
                    printf("*");
                printf("\n");
            }
            break;
        case 4:
            for (i = 1; i <= n; i++)
            {
                for (j = 1; j <= n; j++)
                    printf("* ");
                printf("\n");
            }
            break;
        case 5:
            break;
        default:
            printf("\nPilihan salah!\n");
        }

        if (pilih != 5)
        {
            tungguTengah("Tekan Enter untuk kembali ke menu...");
        }
    } while (pilih != 5);
}

/* ============================================================
   5. BENDERA
   ============================================================ */

// ---------- Kode warna (macro) ----------
#define MERAH "\x1b[41m"   // \x1b = karakter ESC (tanda perintah, bukan teks) | [41m = "ubah latar jadi merah"
#define PUTIH "\x1b[47m"   // [47m = "ubah latar jadi putih"
#define RESET "\x1b[0m"    // [0m = "kembalikan warna ke bawaan terminal"

void menuBendera(void)     // fungsi untuk menggambar bendera
{
    int tinggi, lebar, i, j;   // tinggi & lebar = ukuran bendera | i = nomor baris | j = nomor kolom

// ---------- Aktifkan warna ANSI di Windows ----------
#ifdef _WIN32                  // bagian ini hanya ikut dikompilasi kalau di Windows
    {
        HANDLE h = GetStdHandle(STD_OUTPUT_HANDLE);   // ambil "pegangan" ke layar console (kunci untuk mengatur layar)
        DWORD mode = 0;                               // tempat menyimpan pengaturan layar saat ini
        if (GetConsoleMode(h, &mode))                 // baca pengaturan layar ke 'mode'; if memastikan pembacaan berhasil
        {
            SetConsoleMode(h, mode | 0x0004);         // tambahkan fitur "mengerti kode ANSI" tanpa mengubah pengaturan lain
        }
    }
#endif                         // akhir bagian khusus Windows

// ---------- Minta input tinggi ----------
    pusat(30, 4);              // hitung posisi tengah untuk blok selebar 30 kolom, setinggi 4 baris
    bersihLayar();             // hapus layar, kursor pindah ke posisi atas yang sudah dihitung
    printf("=== BENDERA ===\n");                  // cetak judul
    printf("Masukkan tinggi bendera: ");           // minta user mengetik tinggi
    tinggi = bacaInt();        // baca angka dari keyboard (hasil -1 kalau yang diketik bukan angka)

// ---------- Validasi input ----------
    if (tinggi <= 0)           // tinggi 0, negatif, atau huruf (-1) dianggap tidak valid
    {
        printf("\nTinggi harus lebih dari 0!\n");                       // pesan kesalahan
        tungguTengah("Tekan Enter untuk kembali ke menu utama...");     // tampilkan pesan di tengah, tunggu Enter
        return;                // keluar dari fungsi, bendera tidak digambar
    }

// ---------- Hitung ukuran dan posisi ----------
    lebar = tinggi * 3;        // lebar dibuat 3 kali tinggi supaya bentuknya persegi panjang

    /* bendera digambar di tengah sesuai ukurannya */
    pusat(lebar, tinggi + 4);  // hitung ulang posisi tengah sesuai ukuran bendera (+4 untuk judul dan pesan)
    bersihLayar();             // hapus layar lagi supaya bendera muncul di posisi baru
    printf("\n");              // satu baris kosong sebagai jarak di atas bendera

// ---------- Gambar bendera ----------
    for (i = 1; i <= tinggi; i++)         // loop luar: ulangi untuk setiap BARIS, dari 1 sampai tinggi
    {
        printf(i <= tinggi / 2 ? MERAH : PUTIH);   // separuh atas (i <= tinggi/2) pakai merah, sisanya putih
        for (j = 0; j < lebar; j++)       // loop dalam: ulangi untuk setiap KOLOM sebanyak lebar
        {
            printf(" ");                  // spasi berlatar warna terlihat sebagai blok warna
        }
        printf(RESET "\n");               // kembalikan warna, lalu pindah ke baris berikutnya (supaya warna tidak "bocor")
    }

    tungguTengah("Tekan Enter untuk kembali ke menu utama...");   // pesan di tengah, tunggu Enter lalu kembali ke menu
}

/* ============================================================
   6. AUTHOR
   ============================================================ */

void menuAuthor(void)
{
    pusat(48, 28);
    bersihLayar();
    printf("================= THE AUTHOR ===================\n\n\n");

    printf("NAMA    : Andini Citra Kharisma Putri\n");
    printf("NIM     : 672026093\n\n\n");

    printf("NAMA    : Mohammad Axel Allan Raditiya\n");
    printf("NIM     : 672026087\n\n\n");

    printf("NAMA    : Azizta Ollie Fredyatama\n");
    printf("NIM     : 672026077\n\n\n");

    printf("NAMA    : Satria Bisma Setiawan\n");
    printf("NIM     : 672026092\n\n\n");

    printf("NAMA    : Andrew Chrystian\n");
    printf("NIM     : 672026102\n\n\n");

    printf("================= THE AUTHOR ===================\n");

    tungguTengah("Tekan Enter untuk kembali ke menu utama...");
}

/* ============================================================
   TAMPILAN & ANIMASI (layar sambutan, login, menu utama)
   ============================================================ */

/* Karakter kotak. Kalau tampilannya aneh di console, ganti jadi "+", "-", "|", "#" */
#define K_KA "\xE2\x95\x94"  /* ╔ */
#define K_KI "\xE2\x95\x97"  /* ╗ */
#define K_BA "\xE2\x95\x9A"  /* ╚ */
#define K_BI "\xE2\x95\x9D"  /* ╝ */
#define K_H "\xE2\x95\x90"   /* ═ */
#define K_V "\xE2\x95\x91"   /* ║ */
#define K_ISI "\xE2\x96\x88" /* █ */

#define USER_BENAR "admin"
#define PASS_BENAR "admin"

/* Jeda dalam milidetik */
void jeda(int ms)
{
    fflush(stdout);
#ifdef _WIN32
    Sleep(ms);
#else
    struct timespec ts;
    ts.tv_sec = ms / 1000;
    ts.tv_nsec = (long)(ms % 1000) * 1000000L;
    nanosleep(&ts, NULL);
#endif
}

/* Pindah kursor ke kolom x, baris y (mulai dari 0) */
void gotoxy(int x, int y)
{
    printf("\x1b[%d;%dH", y + 1, x + 1);
}

void kursor(int tampil)
{
    printf(tampil ? "\x1b[?25h" : "\x1b[?25l");
    fflush(stdout);
}

/* Mengambil ukuran jendela console. Kalau gagal, dianggap 120 x 30 */
void ukuranLayar(int *w, int *h)
{
    *w = 120;
    *h = 30;
#ifdef _WIN32
    {
        CONSOLE_SCREEN_BUFFER_INFO info;
        if (GetConsoleScreenBufferInfo(GetStdHandle(STD_OUTPUT_HANDLE), &info))
        {
            *w = info.srWindow.Right - info.srWindow.Left + 1;
            *h = info.srWindow.Bottom - info.srWindow.Top + 1;
        }
    }
#else
    {
        struct winsize ws;
        if (ioctl(STDOUT_FILENO, TIOCGWINSZ, &ws) == 0 && ws.ws_col > 0 && ws.ws_row > 0)
        {
            *w = ws.ws_col;
            *h = ws.ws_row;
        }
    }
#endif
}

/* Persiapan awal: UTF-8 untuk karakter kotak, dan warna ANSI di Windows */
void siapkanConsole(void)
{
#ifdef _WIN32
    HANDLE h = GetStdHandle(STD_OUTPUT_HANDLE);
    DWORD mode = 0;
    SetConsoleOutputCP(65001);
    if (GetConsoleMode(h, &mode))
    {
        SetConsoleMode(h, mode | 0x0004); /* ENABLE_VIRTUAL_TERMINAL_PROCESSING */
    }
#endif
}

/* Mencetak teks di tengah layar pada baris y */
void teksTengah(int y, const char *teks)
{
    int w, h;
    ukuranLayar(&w, &h);
    gotoxy((w - (int)strlen(teks)) / 2, y);
    printf("%s", teks);
}

/* Menggambar kotak garis ganda */
void kotak(int x, int y, int w, int h)
{
    int i, j;
    gotoxy(x, y);
    printf(K_KA);
    for (j = 0; j < w - 2; j++)
        printf(K_H);
    printf(K_KI);
    for (i = 1; i < h - 1; i++)
    {
        gotoxy(x, y + i);
        printf(K_V);
        gotoxy(x + w - 1, y + i);
        printf(K_V);
    }
    gotoxy(x, y + h - 1);
    printf(K_BA);
    for (j = 0; j < w - 2; j++)
        printf(K_H);
    printf(K_BI);
}

/* Menghapus garis kotak (untuk animasi kotak yang membesar) */
void hapusKotak(int x, int y, int w, int h)
{
    int i;
    gotoxy(x, y);
    printf("%*s", w, "");
    gotoxy(x, y + h - 1);
    printf("%*s", w, "");
    for (i = 1; i < h - 1; i++)
    {
        gotoxy(x, y + i);
        printf(" ");
        gotoxy(x + w - 1, y + i);
        printf(" ");
    }
}

/* Layar sambutan abu-abu dengan progress bar */
void layarSambutan(void)
{
    int sw, sh, p, i, terisi;
    int lebarBar = 44;
    int xBar, yBar;
    char teks[40];

    ukuranLayar(&sw, &sh);
    xBar = (sw - lebarBar) / 2;
    yBar = sh / 2;

    bersihLayar();
    warna("8F");
    kursor(0);

    teksTengah(yBar - 4, "SELAMAT DATANG DI TUGAS RANCANG KELOMPOK");
    kotak(xBar, yBar, lebarBar, 3);

    for (p = 0; p <= 100; p += 2)
    {
        sprintf(teks, "Loading : %3d %%", p);
        teksTengah(yBar - 2, teks);

        terisi = (lebarBar - 2) * p / 100;
        gotoxy(xBar + 1, yBar + 1);
        for (i = 0; i < terisi; i++)
            printf(K_ISI);
        jeda(35);
    }
    jeda(400);
}

/* Animasi kotak yang membesar dari tengah layar sampai ukuran kotak login */
void animasiKotak(int lebar, int tinggi)
{
    int sw, sh, langkah;
    int n = 14;
    int w, h, x, y;
    int xLama = 0, yLama = 0, wLama = 0, hLama = 0;

    ukuranLayar(&sw, &sh);
    bersihLayar();
    warna("8F");
    kursor(0);

    for (langkah = 1; langkah <= n; langkah++)
    {
        w = 3 + (lebar - 3) * langkah / n;
        h = 3 + (tinggi - 3) * langkah / n;
        x = (sw - w) / 2;
        y = (sh - h) / 2;
        if (wLama > 0)
            hapusKotak(xLama, yLama, wLama, hLama);
        kotak(x, y, w, h);
        xLama = x;
        yLama = y;
        wLama = w;
        hLama = h;
        jeda(45);
    }
}

/* Membaca satu baris teks (tanpa Enter di akhir) */
void bacaBaris(char *tujuan, int maks)
{
    size_t n;
    if (fgets(tujuan, maks, stdin) == NULL)
    {
        tujuan[0] = '\0';
        return;
    }
    awalBaris = 1;
    n = strlen(tujuan);
    if (n > 0 && tujuan[n - 1] == '\n')
        tujuan[n - 1] = '\0';
}

/* Membaca password, yang tampil hanya tanda bintang */
void bacaPassword(char *tujuan, int maks)
{
    int n = 0, c;

    if (!ADA_TTY(stdin))
    { /* kalau input dari file/pipe */
        bacaBaris(tujuan, maks);
        return;
    }
#ifdef _WIN32
    while ((c = _getch()) != '\r' && c != '\n')
    {
        if (c == '\b')
        {
            if (n > 0)
            {
                n--;
                printf("\b \b");
            }
        }
        else if (c >= 32 && c < 127 && n < maks - 1)
        {
            tujuan[n++] = (char)c;
            printf("*");
        }
        fflush(stdout);
    }
#else
    {
        struct termios lama, baru;
        tcgetattr(STDIN_FILENO, &lama);
        baru = lama;
        baru.c_lflag &= ~(tcflag_t)(ICANON | ECHO);
        tcsetattr(STDIN_FILENO, TCSANOW, &baru);
        while ((c = getchar()) != '\n' && c != '\r' && c != EOF)
        {
            if (c == 127 || c == '\b')
            {
                if (n > 0)
                {
                    n--;
                    printf("\b \b");
                }
            }
            else if (c >= 32 && c < 127 && n < maks - 1)
            {
                tujuan[n++] = (char)c;
                printf("*");
            }
            fflush(stdout);
        }
        tcsetattr(STDIN_FILENO, TCSANOW, &lama);
    }
#endif
    tujuan[n] = '\0';
}

/* Layar login. Hasil: 1 kalau berhasil, 0 kalau gagal 3 kali */
int layarLogin(void)
{
    int sw, sh, percobaan;
    int lebar = 46, tinggi = 11;
    int x, y;
    char user[40], pass[40];

    ukuranLayar(&sw, &sh);
    x = (sw - lebar) / 2;
    y = (sh - tinggi) / 2;

    animasiKotak(lebar, tinggi);

    for (percobaan = 1; percobaan <= 3; percobaan++)
    {
        if (percobaan > 1)
        {
            bersihLayar();
            warna("8F");
            kotak(x, y, lebar, tinggi);
        }
        teksTengah(y + 2, "=== LOGIN ===");
        gotoxy(x + 7, y + 5);
        printf("USERNAME : ");
        kursor(1);
        bacaBaris(user, sizeof(user));
        gotoxy(x + 7, y + 7);
        printf("PASSWORD : ");
        bacaPassword(pass, sizeof(pass));
        kursor(0);

        if (strcmp(user, USER_BENAR) == 0 && strcmp(pass, PASS_BENAR) == 0)
        {
            teksTengah(y + tinggi + 1, "Login berhasil! Selamat datang.");
            jeda(1000);
            return 1;
        }

        teksTengah(y + tinggi + 1, "Username/Password Salah.");
        if (percobaan < 3)
        {
            char sisa[40];
            sprintf(sisa, "Sisa percobaan : %d", 3 - percobaan);
            teksTengah(y + tinggi + 2, sisa);
        }
        jeda(1500);
    }

    teksTengah(y + tinggi + 4, "Gagal login 3 kali. Program ditutup.");
    jeda(1500);
    return 0;
}

/* Animasi "Loading..." singkat antar halaman */
void animasiLoading(void)
{
    int sw, sh, i;
    const char *titik[] = {"Loading   ", "Loading.  ", "Loading.. ", "Loading..."};

    ukuranLayar(&sw, &sh);
    bersihLayar();
    kursor(0);
    for (i = 0; i < 8; i++)
    {
        teksTengah(sh / 2, titik[i % 4]);
        jeda(110);
    }
    bersihLayar();
    kursor(1);
}

/* Mencetak satu baris menu berbingkai bintang, lebar tetap */
void barisBintang(int x, int y, int lebar, const char *teks, int tengah)
{
    char baris[100];
    int i, len = (int)strlen(teks), awal;

    for (i = 0; i < lebar; i++)
        baris[i] = ' ';
    baris[0] = '*';
    baris[lebar - 1] = '*';
    awal = tengah ? (lebar - len) / 2 : 2;
    for (i = 0; i < len && awal + i < lebar - 1; i++)
        baris[awal + i] = teks[i];
    baris[lebar] = '\0';
    gotoxy(x, y);
    printf("%s", baris);
}

/* Menu utama (biru) di tengah layar. Hasil: nomor yang dipilih, -1 kalau tidak valid */
int tampilMenuUtama(void)
{
    const char *item[] = {
        "1. Perpustakaan Mini",
        "2. ATM Sederhana",
        "3. Batu Gunting Kertas",
        "4. Rumah Pola",
        "5. Bendera",
        "6. Author",
        "7. Exit"};
    int sw, sh, i, x, y;
    int lebar = 50;
    char garis[100];

    ukuranLayar(&sw, &sh);
    x = (sw - lebar) / 2;
    y = (sh - 15) / 2;
    if (y < 0)
        y = 0;

    bersihLayar();
    warna("1F");
    kursor(1);

    for (i = 0; i < lebar; i++)
        garis[i] = '*';
    garis[lebar] = '\0';

    gotoxy(x, y);
    printf("%s", garis);
    barisBintang(x, y + 1, lebar, "KELOMPOK", 1);
    gotoxy(x, y + 2);
    printf("%s", garis);
    barisBintang(x, y + 3, lebar, "Menu :", 1);
    for (i = 0; i < 7; i++)
    {
        barisBintang(x, y + 4 + i, lebar, item[i], 0);
    }
    gotoxy(x, y + 11);
    printf("%s", garis);

    gotoxy(x, y + 13);
    printf("Pilihan : ");
    fflush(stdout);

    i = bacaInt();
    if (i < 1 || i > 7)
    {
        gotoxy(x, y + 15);
        printf("Pilihan tidak tersedia, coba lagi.");
        jeda(1300);
        return -1;
    }
    return i;
}

/* ============================================================
   MAIN
   ============================================================ */

int main(void)
{
    int pilih;

    siapkanConsole();
    layarSambutan();

    if (!layarLogin())
    {
        warna("07");
        kursor(1);
        bersihLayar();
        return 0;
    }

    do
    {
        tanpaPusat(); /* menu utama & loading memakai gotoxy sendiri */
        pilih = tampilMenuUtama();
        if (pilih == -1 || pilih == 7)
        {
            continue;
        }

        animasiLoading();

        switch (pilih)
        {
        case 1:
            menuPerpustakaan();
            break;
        case 2:
            menuATM();
            break;
        case 3:
            menuBatuGuntingKertas();
            break;
        case 4:
            menuRumahPola();
            break;
        case 5:
            menuBendera();
            break;
        case 6:
            menuAuthor();
            break;
        }
    } while (pilih != 7);

    tanpaPusat();
    bersihLayar();
    teksTengah(12, "Terima kasih sudah menggunakan program ini!");
    jeda(1200);
    warna("07");
    kursor(1);
    bersihLayar();
    return 0;
}
