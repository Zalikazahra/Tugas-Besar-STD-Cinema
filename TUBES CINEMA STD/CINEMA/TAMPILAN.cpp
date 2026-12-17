#include "tampilan.h"

string intKeString(int n) {
    /* I.S. : n bilangan bulat
       F.S. : mengembalikan n dalam bentuk string (mis. 120 menjadi "120") */
    string hasil = "";
    int sisa = n;
    if (n < 0) {
        sisa = -n;
    }
    if (sisa == 0) {
        hasil = "0";
    }
    while (sisa > 0) {
        hasil = string(1, (char)('0' + sisa % 10)) + hasil;
        sisa = sisa / 10;
    }
    if (n < 0) {
        hasil = "-" + hasil;
    }
    return hasil;
}

string formatRupiah(int n) {
    /* I.S. : n >= 0
       F.S. : mengembalikan n sebagai rupiah dengan titik pemisah ribuan
              (mis. 180000 menjadi "Rp180.000") */
    string angka = "";
    int sisa = n;
    int hitung = 0;
    if (sisa <= 0) {
        angka = "0";
    }
    while (sisa > 0) {
        if (hitung > 0 && hitung % 3 == 0) {
            angka = "." + angka;
        }
        angka = string(1, (char)('0' + sisa % 10)) + angka;
        sisa = sisa / 10;
        hitung++;
    }
    return "Rp" + angka;
}

string rataKiri(string s, int lebar) {
    /* I.S. : s dan lebar terdefinisi
       F.S. : mengembalikan teks dengan panjang tepat lebar, rata kiri;
              kekurangan diisi spasi, kelebihan dipotong dan diakhiri titik */
    string hasil = s;
    if ((int)hasil.length() > lebar && lebar > 1) {
        hasil = hasil.substr(0, lebar - 1) + ".";
    }
    while ((int)hasil.length() < lebar) {
        hasil = hasil + " ";
    }
    return hasil;
}

string rataKanan(string s, int lebar) {
    /* I.S. : s dan lebar terdefinisi
       F.S. : mengembalikan teks dengan panjang tepat lebar, rata kanan;
              kekurangan diisi spasi di kiri */
    string hasil = s;
    if ((int)hasil.length() > lebar && lebar > 1) {
        hasil = hasil.substr(0, lebar - 1) + ".";
    }
    while ((int)hasil.length() < lebar) {
        hasil = " " + hasil;
    }
    return hasil;
}
