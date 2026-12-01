#include <stdio.h>  //library input/output 
#include <stdlib.h> //library fungsi umum = system ()

#define MERAH "\x1b[41m"    // \x1b = karakter ESC (perintah, bukan teks)
#define PUTIH "\x1b[47m"    // [41m = perintah "ubah warna merah"
#define RESET "\x1b[0m" 

void menuBendera() {            // Fungsi untuk menggambar bendera
    int tinggi, lebar, i, j;    //i=baris, j=kolom

    printf("\n=== BENDERA ===\n");
    printf("Masukkan tinggi bendera: ");
    scanf("%d", &tinggi);   //membaca & menyimpan

    if (tinggi <= 0) {
        printf("Tinggi harus lebih dari 0!\n");
        return;     //keluar dari fungsi, bendera tidak digambar
    }

    lebar = tinggi * 3;
    printf("\n");

    for (i = 1; i <= tinggi; i++) {   //loop luar = baris
        if (i <= tinggi / 2) {       // setengah atas merah, bawah putih
            printf(MERAH);
        } else {
            printf(PUTIH);
        }

        for (j = 0; j < lebar; j++) {   //loop dalam = kolom
            printf(" ");
        }

        printf(RESET "\n"); // agar warna tidak bocor
    }
}

int main() {
    system("");     // aktifkan warna ANSI di cmd Windows
    menuBendera();  //memanggil fungsi bendera

    printf("\nTekan Enter untuk keluar...");
    getchar();         // membuang karakter = \n Enter sisa dari scanf
    getchar();         // menunggu user menekan Enter (agar jendela tidak langsung tertutup)
    return 0;          // selesai
}