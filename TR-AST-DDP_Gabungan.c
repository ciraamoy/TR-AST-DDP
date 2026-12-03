#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h> /*fungsi terkait waktu*/
#include <windows.h> /* Sleep dan warna ANSI untuk bendera */
#include <conio.h>   /* _getch (password tampil bintang) */

/* FUNGSI BANTU UMUM (layar, membaca input, menunggu Enter) */

/* Hapus layar */
void bersihLayar(void)
{
    system("cls"); //clear screen
}

/* Ganti warna layar: digit pertama = latar, digit kedua = tulisan ("1F" = biru + putih) */
void warna(const char *kode)
{
    char perintah[20]; /*menyimpan perintah*/
    sprintf(perintah, "color %s", kode);
    system(perintah);
}

/* menahan program sebentar sebelum lanjut ke baris berikutnya, 
contoh= supaya user sempat membaca pesan "Login berhasil!" sebelum layar berganti.*/
void jeda(int ms)
{
    fflush(stdout);
    Sleep(ms);
}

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
    sprintf(format, "%%%ds", maks); //hasilnya misal "%49s" = baca maksimal 49 karakter
    if (scanf(format, tujuan) != 1) //mengembalikan nilai kalau berhenti dibaca
    {
        tujuan[0] = '\0'; //kosong kl salah
    }
    bersihkanBuffer(); // kalo ga pake ini program terlihat melewati input begitu saja.
}

/* Membaca satu angka bulat dengan aman.
   Kalau yang diketik bukan angka, hasilnya -1 (tidak crash / tidak looping) */
int bacaInt(void)
{
    char baris[50];
    char *akhir;
    long n;

    if (fgets(baris, sizeof(baris), stdin) == NULL) //klo hasil null gagal dibaca return -1
    {
        return -1;
    }
    n = strtol(baris, &akhir, 10); //ubah teks jadi angka
    if (akhir == baris) /*baris menunjuk ke posisi 0 (awal teks). 
    strtol membaca dari depan seperti jari yang menelusuri teks.
    Setelah selesai, ia menaruh akhir*/
    {
        return -1;
    }
    return (int)n; //mengembalikan angka
}

/* Menunggu user menekan Enter (buffer sudah bersih karena input dibaca per baris) */
void tunggu(void)
{
    bersihkanBuffer();
}

/* Cetak pesan, lalu menunggu Enter */
void tungguPesan(const char *pesan)
{
    printf("\n%s", pesan);
    tunggu();
}

/* 1. PERPUSTAKAAN */

char judul[100][50]; //max 100 buku, karakter max 49, 1 untuk "/0"
char penulis[100][50]; //mengikuti judul
int jumlahBuku = 0;

void tungguEnterPerpus(void) //tunggu di enter untuk kembali ke menu
{
    printf("\nTekan Enter untuk kembali ke menu...");
    tunggu();
}

/* Mencari buku berdasarkan judul. Hasil: index, atau -1 kalau tidak ketemu */
int cariIndex(char cari[])
{
    int i;
    for (i = 0; i < jumlahBuku; i++)
    {
        if (strcmp(judul[i], cari) == 0)
        {
            return i;
        }
    }
    return -1;
}

void tambahBuku(void)
{
    int n, i;

    printf("Tambah Buku Baru\n");
    printf("-----------------\n");
    printf("Masukkan jumlah buku: ");
    n = bacaInt();

    if (n <= 0) // jika n kurang atau 0 
    {
        printf("Input tidak valid! Masukkan angka positif.\n");
    }
    else if (jumlahBuku + n > 100) 
    {
        printf("Jumlah buku melebihi batas!\n");
    }
    else
    {
        for (i = 0; i < n; i++)
        {
            printf("Judul buku ke-%d: ", jumlahBuku + 1);
            bacaKata(judul[jumlahBuku], 49);
            printf("Penulis buku '%s': ", judul[jumlahBuku]);
            bacaKata(penulis[jumlahBuku], 49);
            jumlahBuku++; //jumlah buku bertambah
        }
        printf("Buku berhasil ditambahkan!\n");
    }
}

void cariBuku(void)
{
    char cari[50];
    int i;

    printf("Cari Buku\n");
    printf("---------\n");
    printf("Masukkan judul buku: "); 
    bacaKata(cari, 49);//mencari judul buku

    i = cariIndex(cari); // mencari judul buku yang sesuai 
    if (i == -1)
    {
        printf("Buku '%s' tidak ditemukan!\n", cari);
    }
    else
    {
        printf("Judul: %s\n", judul[i]); //menampilkan judul
        printf("Penulis: %s\n", penulis[i]);
    }
}

void ubahPenulis(void)
{
    char cari[50];
    int i;

    printf("Ubah Data Penulis\n");
    printf("-----------------\n");
    printf("Masukkan judul buku yang ingin diubah: ");
    bacaKata(cari, 49);

    i = cariIndex(cari);
    if (i == -1)
    {
        printf("Buku '%s' tidak ditemukan!\n", cari);
    }
    else
    {
        printf("Penulis saat ini: %s\n", penulis[i]);
        printf("Masukkan penulis baru: ");
        bacaKata(penulis[i], 49);
        printf("Penulis berhasil diperbarui!\n");
    }
}

void hapusBuku(void)
{
    char cari[50];
    int i, j; //i = index buku, j = penghitung geser data

    printf("Hapus Buku\n");
    printf("-----------\n");
    printf("Masukkan judul buku yang ingin dihapus: ");
    bacaKata(cari, 49);

    i = cariIndex(cari);
    if (i == -1)
    {
        printf("Buku '%s' tidak ditemukan!\n", cari);
    }
    else
    {
        for (j = i; j < jumlahBuku - 1; j++) 
        {
            strcpy(judul[j], judul[j + 1]); //salin judul berikutnya ke posisi ini 
            strcpy(penulis[j], penulis[j + 1]);
        }
        jumlahBuku--;
        printf("Buku '%s' berhasil dihapus!\n", cari); // berhasil dihapus karena ditimpa
    }
}

void menuPerpustakaan(void)
{
    int pilihan;

    do
    {
        bersihLayar(); // agar program tdk terlihat melewati input begitu saja.
        printf("\n");
        printf("=== PERPUSTAKAAN MINI ===\n");
        printf("1. Tambah Buku\n");
        printf("2. Cari Buku\n");
        printf("3. Ubah Penulis\n");
        printf("4. Hapus Buku\n");
        printf("5. Kembali ke Menu Utama\n");
        printf("Pilih menu: ");
        pilihan = bacaInt();

        bersihLayar();
        printf("\n");

        switch (pilihan)
        {
        case 1:
            tambahBuku();
            tungguEnterPerpus();
            break;
        case 2:
            cariBuku();
            tungguEnterPerpus();
            break;
        case 3:
            ubahPenulis();
            tungguEnterPerpus();
            break;
        case 4:
            hapusBuku();
            tungguEnterPerpus();
            break;
        case 5:
            break;
        default:
            printf("Pilihan tidak valid!\n");
            printf("\nTekan Enter untuk kembali ke menu...");
            tunggu();
        }
    } while (pilihan != 5);
}

/* 2. ATM*/

#define MAX_NASABAH 100 //kapasitas maksimal data nasabah 

struct Nasabah
{
    char nama[50];
    char pin[20];
    long saldo; // saldo (long supaya muat angka besar)
    int totalTransaksi;
};

struct Nasabah data[MAX_NASABAH]; //array berisi semua nasabah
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

    bacaKata(teks, 29); //kosong
    if (teks[0] == '\0')
    {
        return -1;
    }

    while (teks[i] != '\0') //periksa setiap karakter sampai akhir teks 
    {
        if (teks[i] < '0' || teks[i] > '9') //di luar '0'-'9' berarti bukan angka 
        {
            return -1;
        }
        hasil = hasil * 10 + (teks[i] - '0'); // menyusun angka digit demi digit 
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
        if (strcmp(data[i].nama, nama) == 0 && strcmp(data[i].pin, pin) == 0) //nama dan PIN harus sama-sama cocok, dicompare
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

    bersihLayar();
    warna("5F"); //latar ungu, tulisan putih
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
    } while (saldo < 0); //ulangi sampai saldo awal valid
    //simpan ke array
    strcpy(data[jumlah].nama, nama);
    strcpy(data[jumlah].pin, pin);
    data[jumlah].saldo = saldo;
    data[jumlah].totalTransaksi = 0; //rekening baru belum punya transaksi
    jumlah++; //jumlah nasabah bertambah

    printf("\nRekening atas nama '%s' berhasil dibuat!\n", nama);
    jedaATM();
}

void lihatNasabah(void)
{
    int i;

    bersihLayar();
    warna("9F"); //latar biru terang, tulisan putih 
    printf("=== DAFTAR NASABAH (ADMIN) ===\n");
    printf("+----+------------------------+------------+-----------------+\n");
    printf("| No | Nama Nasabah           | Saldo      | Total Transaksi |\n");
    printf("+----+------------------------+------------+-----------------+\n");

    for (i = 0; i < jumlah; i++) //baris 1
    {
        printf("| %-2d | %-22s | Rp%-8ld | %-10d kali |\n", //supaya kolom tabel lurus
               i + 1, data[i].nama, data[i].saldo, data[i].totalTransaksi);
    }

    printf("+----+------------------------+------------+-----------------+\n");
    jedaATM();
}

void setorTunai(int idx) //index nasabah yang sedang login 
{
    long nominal;

    bersihLayar();
    warna("2F"); //hijau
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
        data[idx].saldo += nominal; //tambah saldo
        data[idx].totalTransaksi++; //catat transaksi
        printf("Setor berhasil! Saldo sekarang: Rp%ld\n", data[idx].saldo);
        printf("Transaksi ke-%d berhasil dicatat.\n", data[idx].totalTransaksi);
    }
    jedaATM();
}

void tarikTunai(int idx)
{
    long nominal;

    bersihLayar();
    warna("4F"); //merah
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

/*3. BATU GUNTING KERTAS */

void menuBatuGuntingKertas(void)
{
    int kamu, komputer;
    char mainLagi; //y/n

    srand((unsigned)time(NULL)); //memanggil komputer untuk otomatis mengacak

    do
    {
        bersihLayar(); //clear

        printf("=== BATU GUNTING KERTAS ===\n");
        printf("1. Batu\n");
        printf("2. Gunting\n");
        printf("3. Kertas\n");
        printf("Pilihan kamu : ");
        kamu = bacaInt();

        komputer = rand() % 3 + 1; //angka acak 0-2, ditambah 1 jadi 1-3 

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

/*4. RUMAH POLA*/

void menuRumahPola(void)
{
    int pilih, n, i, j; //pilih = menu, n = tinggi pola, i = baris, j = kolom 

    do
    {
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
                tungguPesan("Tekan Enter untuk kembali ke menu...");
                continue; //lompat ke pengecekan while, lalu menu tampil lagi
            }
            bersihLayar();
            printf("\n");
        }

        switch (pilih)
        {
        case 1: //segitiga: baris ke-i berisi i bintang 
            for (i = 1; i <= n; i++)
            {
                for (j = 1; j <= i; j++)
                    printf("* ");
                printf("\n");
            }
            break;
        case 2: //segitiga terbalik
            for (i = n; i >= 1; i--)
            {
                for (j = 1; j <= i; j++)
                    printf("* ");
                printf("\n");
            }
            break;
        case 3: //piramida
            for (i = 1; i <= n; i++) //baris
            {
                for (j = 1; j <= n - i; j++) //Semakin ke bawah, spasinya semakin sedikit
                    printf(" ");
                for (j = 1; j <= 2 * i - 1; j++) //jumlah bintang ganjil (1, 3, 5, ...) agar piramidanya simetris kiri dan kanan.
                    printf("*");
                printf("\n");
            }
            break;
        case 4: //persegi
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
            printf("\nPilihan salah!\n"); //kalo selain 1-5
        }

        if (pilih != 5)
        {
            tungguPesan("Tekan Enter untuk kembali ke menu...");
        }
    } while (pilih != 5);
}

/*5. BENDERA*/

// ---------- Kode warna (macro) ----------
#define MERAH "\x1b[41m"      // \x1b = karakter ESC (tanda perintah, bukan teks) | [41m = "ubah latar jadi merah"
#define PUTIH "\x1b[47m"      // [47m = "ubah latar jadi putih"
#define RESET "\x1b[0;44;97m" // [0;44;97m = "reset atribut lalu kembalikan ke latar biru & teks putih terang"

void menuBendera(void) // fungsi untuk menggambar bendera
{
    int tinggi, lebar, i, j; // tinggi & lebar = ukuran bendera | i = nomor baris | j = nomor kolom

// ---------- Aktifkan warna ANSI di Windows ----------
#ifdef _WIN32 
    {
        HANDLE h = GetStdHandle(STD_OUTPUT_HANDLE); // pegangan (kunci untuk mengatur layar)
        DWORD mode = 0;                             // tempat menyimpan pengaturan layar saat ini
        if (GetConsoleMode(h, &mode))               // memastikan pembacaan berhasil
        {
            SetConsoleMode(h, mode | 0x0004); // agar dapat membaca kode ANSI
        }
    }
#endif 

    // ---------- Minta input tinggi ----------
    bersihLayar();                       // hapus layar, kursor pindah ke posisi atas yang sudah dihitung
    printf("=== BENDERA ===\n");         
    printf("Masukkan tinggi bendera: "); 
    tinggi = bacaInt();                 

    // ---------- Validasi input ----------
    if (tinggi <= 0) // 
    {
        printf("\nTinggi harus lebih dari 0!\n");                   
        tungguPesan("Tekan Enter untuk kembali ke menu utama..."); 
        return;                   
    }

    lebar = tinggi * 3; // lebar dibuat 3 kali tinggi supaya bentuknya persegi panjang

    bersihLayar();            // supaya bendera muncul di posisi baru
    printf("\n");             // satu baris kosong sebagai jarak di atas bendera

    // ---------- Gambar bendera ----------
    for (i = 1; i <= tinggi; i++) // loop luar = baris
    {
        printf(i <= tinggi / 2 ? MERAH : PUTIH); // separuh atas merah, sisanya putih
        for (j = 0; j < lebar; j++)              // loop dalam = kolom
        {
            printf(" "); // print spasi = muncu warna krna kode ansi
        }
        printf(RESET "\n"); // kembalikan warna ke biru, lalu pindah ke baris berikutnya
    }

    tungguPesan("Tekan Enter untuk kembali ke menu utama...");
}

/*6. AUTHOR*/

void menuAuthor(void)
{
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

    tungguPesan("Tekan Enter untuk kembali ke menu utama...");
}

/* ============================================================
   LOGIN DAN MENU UTAMA
   ============================================================ */

#define USER_BENAR "admin" //define = menetapkan
#define PASS_BENAR "admin"

/* Membaca satu baris teks (tanpa Enter di akhir) */
void bacaBaris(char *tujuan, int maks)
{
    size_t n; //panjang text
    if (fgets(tujuan, maks, stdin) == NULL) //gagal baca
    {
        tujuan[0] = '\0';
        return;
    }
    n = strlen(tujuan);
    if (n > 0 && tujuan[n - 1] == '\n') //fgets ikut menyimpan Enter, jadi dibuang
        tujuan[n - 1] = '\0';
}

/* Membaca password, yang tampil hanya tanda bintang */
void bacaPassword(char *tujuan, int maks)
{
    int n = 0, c;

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
    }
    tujuan[n] = '\0';
    printf("\n");
}

/* Karakter kotak. Kalau tampilannya aneh di console, ganti jadi "+", "-", "|" */
#define K_KA "\xE2\x95\x94" /* ╔ */
#define K_KI "\xE2\x95\x97" /* ╗ */
#define K_BA "\xE2\x95\x9A" /* ╚ */
#define K_BI "\xE2\x95\x9D" /* ╝ */
#define K_H "\xE2\x95\x90"  /* ═ */
#define K_V "\xE2\x95\x91"  /* ║ */

/* Persiapan untuk layar login: UTF-8 (karakter kotak) dan kode ANSI (pindah kursor) */
void siapkanConsole(void)
{
    HANDLE h = GetStdHandle(STD_OUTPUT_HANDLE);
    DWORD mode = 0;
    SetConsoleOutputCP(65001);
    if (GetConsoleMode(h, &mode))
    {
        SetConsoleMode(h, mode | 0x0004); /* ENABLE_VIRTUAL_TERMINAL_PROCESSING | mengaktifkan ansi*/
    }
}

/* Ukuran jendela console. Kalau gagal dibaca, dianggap 120 x 30 */
void ukuranLayar(int *w, int *h)
{
    CONSOLE_SCREEN_BUFFER_INFO info;
    *w = 120;
    *h = 30; //cadangan
    if (GetConsoleScreenBufferInfo(GetStdHandle(STD_OUTPUT_HANDLE), &info))
    {
        *w = info.srWindow.Right - info.srWindow.Left + 1; //lebar
        *h = info.srWindow.Bottom - info.srWindow.Top + 1; //tinggi
    }
}

/* agar bisa mencetak teks di tengah layar, 
membuat kotak bingkai, atau menata tampilan menu 
tanpa harus mencetak spasi dan enter (\n) berkali-kali. */
void gotoxy(int x, int y)
{
    printf("\x1b[%d;%dH", y + 1, x + 1);
}

/* mirip kaya if else, jika:
0 =  saat animasi login berjalan, Kursor disembunyikan supaya tidak ada garis berkedip yang lompat-lompat mengganggu pemandangan animasi.
1 =  saat user mengetik username & password, Kursor dimunculkan kembali supaya user tahu di mana posisi mereka sedang mengetik. */
void kursor(int tampil)
{
    printf(tampil ? "\x1b[?25h" : "\x1b[?25l");
    fflush(stdout);
}

/* Mencetak teks di tengah layar pada baris y */
void teksTengah(int y, const char *teks)
{
    int sw, sh;
    ukuranLayar(&sw, &sh);
    gotoxy((sw - (int)strlen(teks)) / 2, y); //kolom tengah dikurangi setengah panjang teks
    printf("%s", teks);
}

/* Menggambar kotak garis ganda (x, y = pojok kiri atas) */
void kotak(int x, int y, int w, int h)
{
    int i, j;
    for (i = 0; i < h; i++) //╔══════╗
    {
        gotoxy(x, y + i);
        if (i == 0 || i == h - 1) //╔══════╗  
                                 // ║      ║  
                                 // ║      ║  
                                 // ║      ║
        {
            printf(i == 0 ? K_KA : K_BA); //╔
            for (j = 0; j < w - 2; j++) //╚════
                printf(K_H);
            printf(i == 0 ? K_KI : K_BI); //╚════╝
        }
        else
        {
            printf(K_V); //║ kiri
            gotoxy(x + w - 1, y + i);//kursor (garis kedip") melompat ke kanan
            printf(K_V); //║   ║ ujung kanan
        }
    }
}

/* Animasi kotak yang membesar dari tengah layar sampai ukuran kotak login */
void animasiKotak(int lebar, int tinggi)
{
    int sw, sh, langkah, w, h;

    ukuranLayar(&sw, &sh);
    warna("8F"); //latar abu, tulisan putih
    kursor(0); //sembunyikan kursor selama animasi

    for (langkah = 1; langkah <= 14; langkah++) //14 frame animasi
    {
        w = 3 + (lebar - 3) * langkah / 14; /* lebar naik bertahap dari 3 ke lebar akhir */
        h = 3 + (tinggi - 3) * langkah / 14; //tinggi naik bertahap dari 3 ke tinggi akhir 
        printf("\x1b[2J"); /* hapus layar */
        kotak((sw - w) / 2, (sh - h) / 2, w, h); //kotak ditengah
        jeda(45); //jeda 45 ms antar frame
    }
}

/* Animasi Layar login. Hasil: 1 kalau berhasil, 0 kalau gagal 3 kali */
int layarLogin(void)
{
    int sw, sh, percobaan;
    int lebar = 46, tinggi = 11; // ukuran kotak login
    int x, y; //posisi pojoko kiri kotak atas
    char user[40], pass[40];

    siapkanConsole();
    ukuranLayar(&sw, &sh);
    x = (sw - lebar) / 2; // agar posisi ditengah
    y = (sh - tinggi) / 2;

    animasiKotak(lebar, tinggi);

    for (percobaan = 1; percobaan <= 3; percobaan++)
    {
        if (percobaan > 1) //percobaan ulang: gambar ulang kotak
        {
            printf("\x1b[2J");
            kotak(x, y, lebar, tinggi);
        }
        teksTengah(y + 2, "=== LOGIN ===");
        gotoxy(x + 7, y + 5);
        printf("USERNAME : ");
        kursor(1);
        bacaBaris(user, sizeof(user));
        gotoxy(x + 7, y + 7);
        printf("PASSWORD : ");
        bacaPassword(pass, sizeof(pass)); //bintang
        kursor(0);

        if (strcmp(user, USER_BENAR) == 0 && strcmp(pass, PASS_BENAR) == 0) //usn dan pw harus bener
        {
            teksTengah(y + tinggi + 1, "Login berhasil! Selamat datang.");
            jeda(1000); // 1 detik jeda
            kursor(1);
            return 1; //benar
        }

        teksTengah(y + tinggi + 1, "Username/Password Salah.");
        if (percobaan < 3)
        {
            char sisa[40];
            sprintf(sisa, "Sisa percobaan : %d", 3 - percobaan); //tampilkan sisa kesempatan 
            teksTengah(y + tinggi + 2, sisa);
        }
        jeda(1500);
    }

    teksTengah(y + tinggi + 4, "Gagal login 3 kali. Program ditutup.");
    jeda(1500);
    kursor(1);
    return 0; // gagal
}

/* Menu utama (biru). Hasil: nomor yang dipilih, -1 kalau tidak valid */
int tampilMenuUtama(void)
{
    int pilih;

    warna("1F");
    bersihLayar();

    printf("**************************************************\n");
    printf("*                    KELOMPOK                    *\n");
    printf("**************************************************\n");
    printf("*                     Menu :                     *\n");
    printf("* 1. Perpustakaan Mini                           *\n");
    printf("* 2. ATM Sederhana                               *\n");
    printf("* 3. Batu Gunting Kertas                         *\n");
    printf("* 4. Rumah Pola                                  *\n");
    printf("* 5. Bendera                                     *\n");
    printf("* 6. Author                                      *\n");
    printf("* 7. Exit                                        *\n");
    printf("**************************************************\n");
    printf("\nPilihan : ");

    pilih = bacaInt();
    if (pilih < 1 || pilih > 7)
    {
        printf("\nPilihan tidak tersedia, coba lagi.\n");
        jeda(1300);
        return -1;
    }
    return pilih;
}

/* ============================================================
   UTAMA: alur program dari awal sampai akhir
   ============================================================ */

int main(void)
{
    int pilih;

    if (!layarLogin()) /* 1. animasi kotak + login (3x salah = keluar) */
    {
        warna("07");
        bersihLayar();
        return 0;
    }

    do /* 2. menu utama, berulang sampai pilih 7 (Exit) */
    {
        pilih = tampilMenuUtama();
        if (pilih == -1 || pilih == 7)
        {
            continue; /* salah pilih: tampilkan menu lagi | Exit: keluar dari loop */
        }

        /* 3. jalankan program yang dipilih */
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

    /* 4. penutup */
    bersihLayar();
    printf("Terima kasih sudah menggunakan program ini!\n");
    jeda(1200);
    warna("07");
    bersihLayar();
    return 0;
}
