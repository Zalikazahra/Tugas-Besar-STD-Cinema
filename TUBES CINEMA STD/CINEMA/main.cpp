#include <cstdlib>
#include <ctime>
#include "CINEMA.h"
#include "TRANSAKSI.h"
#include "TAMPILAN.h"

string bacaTeks(string label) {
    /* I.S. : label terdefinisi
       F.S. : mengembalikan satu baris teks yang diketik pengguna */
    string s;
    cout << label;
    getline(cin, s);
    return s;
}

int bacaAngka(string label) {
    /* I.S. : label terdefinisi
       F.S. : mengembalikan bilangan bulat yang diketik pengguna
              (0 jika masukan tidak valid) */
    string s = bacaTeks(label);
    int n = 0;
    int i = 0;
    bool valid = (s.length() > 0);
    while (i < (int)s.length()) {
        if (s[i] >= '0' && s[i] <= '9') {
            n = n * 10 + (s[i] - '0');
        } else {
            valid = false;
        }
        i++;
    }
    if (!valid) {
        n = 0;
    }
    return n;
}

void jeda(string pesan) {
    /* I.S. : pesan terdefinisi
       F.S. : pesan tercetak dan program menunggu pengguna menekan Enter,
              supaya hasil aksi tidak langsung tergulung oleh menu */
    bacaTeks(pesan);
}

void tampilMenu(int &pilihan) {
    /* I.S. : sembarang
       F.S. : menu utama tercetak dan pilihan berisi nomor menu yang
              dimasukkan pengguna */
    cout << "=========================================================" << endl;
    cout << "   CINEMA MOVIE SCHEDULING AND THEATER SYSTEM            " << endl;
    cout << "=========================================================" << endl;
    cout << " 1.  Tambah film (insert last)" << endl;
    cout << " 2.  Tambah jadwal studio ke film (insert first)" << endl;
    cout << " 3.  Tampilkan data (film / jadwal studio)" << endl;
    cout << " 4.  Cari data (film / jadwal studio)" << endl;
    cout << " 5.  Ubah data (film / jadwal studio)" << endl;
    cout << " 6.  Hapus data (film / jadwal studio)" << endl;
    cout << " 7.  Pesan tiket" << endl;
    cout << " 8.  Riwayat transaksi (Binary Search Tree)" << endl;
    cout << " 9.  Laporan" << endl;
    cout << " 0.  Keluar" << endl;
    cout << "---------------------------------------------------------" << endl;
    pilihan = bacaAngka("Pilih menu : ");
    cout << endl;
}

void menuTambahFilm(ListFilm &L) {
    // [PARENT]
    /* I.S. : L terdefinisi
       F.S. : film baru ditambahkan jika ID belum dipakai */
    infotypeFilm x;
    bool ok;
    x.idFilm = bacaTeks("ID Film                  : ");
    x.judul = bacaTeks("Judul                    : ");
    x.genre = bacaTeks("Genre                    : ");
    x.durasi = bacaAngka("Durasi (menit)           : ");
    x.rating = bacaTeks("Rating (SU/13+/17+/21+) : ");
    tambahFilm(L, x, ok);
    if (ok) {
        cout << ">> Film berhasil ditambahkan." << endl;
    } else {
        cout << ">> Gagal: ID film sudah digunakan." << endl;
    }
}

void menuTambahStudio(ListFilm &L) {
    // [CHILD]
    /* I.S. : L terdefinisi
       F.S. : jadwal studio baru ditambahkan pada film yang dipilih. Pengguna
              hanya memasukkan nomor studio dan jam tayang; ID jadwal, nama
              studio, tipe, harga, dan kapasitas ditentukan otomatis */
    string idFilm;
    int nomor;
    infotypeStudio x;
    int status;
    showDaftarFilm(L);
    idFilm = bacaTeks("ID Film tujuan                 : ");
    showTipeStudio("Pilihan studio:");
    nomor = bacaAngka("Nomor studio (1-10)            : ");
    if (!nomorStudioValid(nomor)) {
        cout << ">> Gagal: nomor studio tidak valid (pilih 1 sampai 10)." << endl;
    } else {
        x.idStudio = buatIdStudio(L);
        isiDataStudioOtomatis(x, nomor);
        x.jamTayang = bacaTeks("Jam Tayang (mis. 19:30)        : ");
        x.tiketTerjual = 0;
        tambahJadwalStudio(L, idFilm, x, status);
        if (status == 1) {
            cout << ">> Jadwal studio berhasil ditambahkan dengan ID " << x.idStudio << "." << endl;
            cout << "   " << x.namaStudio << " (" << x.tipe << ") | Harga "
                 << formatRupiah(x.harga) << " | Kapasitas " << x.kapasitas << " kursi" << endl;
        } else if (status == 0) {
            cout << ">> Gagal: film tidak ditemukan." << endl;
        } else if (status == 2) {
            cout << ">> Gagal: ID jadwal studio sudah dipakai pada film ini." << endl;
        } else if (status == 4) {
            cout << ">> Gagal: format jam tidak valid (gunakan HH:MM, contoh 19:30)." << endl;
        } else {
            cout << ">> Gagal: jadwal bertabrakan dengan jadwal lain di studio tersebut (durasi film dihitung)." << endl;
        }
    }
}

void menuTampil(ListFilm L) {
    // [RELASI PARENT-CHILD]
    /* I.S. : L terdefinisi
       F.S. : submenu tampil tercetak dan sesuai pilihan pengguna, data
              film saja (parent), film beserta studio, atau studio dari satu
              film ditampilkan; pilihan 0 kembali ke menu utama */
    int pilih;
    cout << "----------------- MENU TAMPIL ------------------" << endl;
    cout << " 1. Tampilkan film saja (show parent)" << endl;
    cout << " 2. Tampilkan semua film beserta studio" << endl;
    cout << " 3. Tampilkan studio dari satu film" << endl;
    cout << " 0. Kembali ke menu utama" << endl;
    cout << "------------------------------------------------" << endl;
    pilih = bacaAngka("Pilih menu tampil : ");
    cout << endl;
    if (pilih == 1) {
        showFilm(L);
    } else if (pilih == 2) {
        showFilmDanStudio(L);
    } else if (pilih == 3) {
        showDaftarFilm(L);
        showStudioDariFilm(L, bacaTeks("ID Film : "));
    } else if (pilih == 0) {
        cout << ">> Kembali ke menu utama." << endl;
    } else {
        cout << ">> Pilihan tampil tidak valid." << endl;
    }
}

void menuCariFilm(ListFilm L) {
    // [PARENT]
    /* I.S. : L terdefinisi
       F.S. : data film (jika ada) beserta studionya tercetak */
    adrFilm F;
    showDaftarFilm(L);
    F = findFilm(L, bacaTeks("ID Film : "));
    if (F == NULL) {
        cout << ">> Film tidak ditemukan." << endl;
    } else {
        cout << "[" << F->info.idFilm << "] " << F->info.judul
             << " | Genre: " << F->info.genre
             << " | Durasi: " << F->info.durasi << " menit"
             << " | Rating: " << F->info.rating << endl;
        showStudio(F->daftarStudio);
    }
}

void menuCari(ListFilm L) {
    /* I.S. : L terdefinisi
       F.S. : submenu cari tercetak dan sesuai pilihan pengguna, pencarian
              film berdasarkan ID atau pencarian jadwal berdasarkan nama
              studio dijalankan; pilihan 0 kembali ke menu utama */
    int pilih;
    cout << "------------------ MENU CARI -------------------" << endl;
    cout << " 1. Cari film berdasarkan ID" << endl;
    cout << " 2. Cari jadwal berdasarkan nama studio" << endl;
    cout << " 0. Kembali ke menu utama" << endl;
    cout << "------------------------------------------------" << endl;
    pilih = bacaAngka("Pilih menu cari : ");
    cout << endl;
    if (pilih == 1) {
        menuCariFilm(L);
    } else if (pilih == 2) {
        cariStudioDiSemuaFilm(L, bacaTeks("Nama Studio (mis. Studio 1) : "));
    } else if (pilih == 0) {
        cout << ">> Kembali ke menu utama." << endl;
    } else {
        cout << ">> Pilihan cari tidak valid." << endl;
    }
}

void menuUbahFilm(ListFilm &L) {
    // [PARENT]
    /* I.S. : L terdefinisi
       F.S. : data film yang dipilih diganti dengan data baru jika ditemukan */
    string idFilm;
    adrFilm F;
    infotypeFilm baru;
    int status;
    showDaftarFilm(L);
    idFilm = bacaTeks("ID Film yang diubah : ");
    F = findFilm(L, idFilm);
    if (F == NULL) {
        cout << ">> Gagal: film tidak ditemukan." << endl;
    } else {
        cout << "Data saat ini: " << F->info.judul << " | " << F->info.genre
             << " | " << F->info.durasi << " menit | " << F->info.rating << endl;
        cout << "Masukkan data baru:" << endl;
        baru.judul = bacaTeks("Judul                    : ");
        baru.genre = bacaTeks("Genre                    : ");
        baru.durasi = bacaAngka("Durasi (menit)           : ");
        baru.rating = bacaTeks("Rating (SU/13+/17+/21+) : ");
        ubahFilm(L, idFilm, baru, status);
        if (status == 1) {
            cout << ">> Data film berhasil diubah." << endl;
        } else {
            cout << ">> Gagal: film tidak ditemukan." << endl;
        }
    }
}

void menuUbahStudio(ListFilm &L) {
    // [CHILD]
    /* I.S. : L terdefinisi
       F.S. : pengguna memilih film dan jadwal dari daftar bernomor, lalu
              memasukkan nomor studio baru dan jam baru; tipe, harga, dan
              kapasitas mengikuti nomor studio baru */
    string idFilm;
    int nomor;
    int nomorBaru;
    int status;
    infotypeStudio baru;
    adrFilm F;
    adrStudio S;
    showDaftarFilm(L);
    idFilm = bacaTeks("ID Film : ");
    F = findFilm(L, idFilm);
    if (F == NULL) {
        cout << ">> Gagal: film tidak ditemukan." << endl;
    } else if (F->daftarStudio.first == NULL) {
        cout << ">> Film ini belum punya jadwal tayang." << endl;
    } else {
        cout << "Jadwal tayang " << F->info.judul << ":" << endl;
        showStudioBernomor(F->daftarStudio);
        nomor = bacaAngka("Pilih nomor jadwal yang diubah : ");
        S = ambilStudioKe(F->daftarStudio, nomor);
        if (S == NULL) {
            cout << ">> Gagal: nomor jadwal tidak valid." << endl;
        } else {
            cout << "Data saat ini: " << S->info.namaStudio << " (" << S->info.tipe << ") | "
                 << S->info.jamTayang << " | " << formatRupiah(S->info.harga) << endl;
            cout << "Masukkan data baru:" << endl;
            showTipeStudio("Pilihan studio:");
            nomorBaru = bacaAngka("Nomor studio baru (1-10)   : ");
            if (!nomorStudioValid(nomorBaru)) {
                cout << ">> Gagal: nomor studio tidak valid (pilih 1 sampai 10)." << endl;
            } else {
                isiDataStudioOtomatis(baru, nomorBaru);
                baru.jamTayang = bacaTeks("Jam Tayang (mis. 19:30)    : ");
                ubahJadwalStudio(L, idFilm, S->info.idStudio, baru, status);
                if (status == 1) {
                    cout << ">> Jadwal studio berhasil diubah menjadi " << baru.namaStudio
                         << " (" << baru.tipe << ") | Harga " << formatRupiah(baru.harga) << "." << endl;
                } else if (status == 3) {
                    cout << ">> Gagal: jadwal bertabrakan dengan jadwal lain di studio tersebut (durasi film dihitung)." << endl;
                } else if (status == 5) {
                    cout << ">> Gagal: format jam tidak valid (gunakan HH:MM, contoh 19:30)." << endl;
                } else if (status == 4) {
                    cout << ">> Gagal: kapasitas studio baru lebih kecil dari tiket yang sudah terjual." << endl;
                } else {
                    cout << ">> Gagal: data tidak ditemukan." << endl;
                }
            }
        }
    }
}

void menuUbah(ListFilm &L) {
    /* I.S. : L terdefinisi
       F.S. : submenu ubah tercetak dan sesuai pilihan pengguna, data film
              atau jadwal studio diubah; pilihan 0 kembali ke menu utama */
    int pilih;
    cout << "------------------ MENU UBAH -------------------" << endl;
    cout << " 1. Ubah data film" << endl;
    cout << " 2. Ubah jadwal studio" << endl;
    cout << " 0. Kembali ke menu utama" << endl;
    cout << "------------------------------------------------" << endl;
    pilih = bacaAngka("Pilih menu ubah : ");
    cout << endl;
    if (pilih == 1) {
        menuUbahFilm(L);
    } else if (pilih == 2) {
        menuUbahStudio(L);
    } else if (pilih == 0) {
        cout << ">> Kembali ke menu utama." << endl;
    } else {
        cout << ">> Pilihan ubah tidak valid." << endl;
    }
}

void menuHapusFilm(ListFilm &L, bool dariAwal) {
    // [PARENT]
    /* I.S. : L terdefinisi
       F.S. : jika dariAwal true, film pertama dihapus; jika false, film
              terakhir dihapus (beserta jadwal studionya) */
    bool ok;
    if (dariAwal) {
        hapusFilmPertama(L, ok);
    } else {
        hapusFilmTerakhir(L, ok);
    }
    if (ok) {
        cout << ">> Film dan seluruh jadwal studionya berhasil dihapus." << endl;
    } else {
        cout << ">> Gagal: data film kosong." << endl;
    }
}

void menuHapusStudio(ListFilm &L, bool dariAwal) {
    // [CHILD]
    /* I.S. : L terdefinisi
       F.S. : jika dariAwal true, studio pertama film terpilih dihapus;
              jika false, studio terakhir film terpilih dihapus */
    string idFilm;
    bool ok;
    showDaftarFilm(L);
    idFilm = bacaTeks("ID Film : ");
    if (dariAwal) {
        hapusStudioPertama(L, idFilm, ok);
    } else {
        hapusStudioTerakhir(L, idFilm, ok);
    }
    if (ok) {
        cout << ">> Jadwal studio berhasil dihapus." << endl;
    } else {
        cout << ">> Gagal: film tidak ditemukan atau belum punya jadwal studio." << endl;
    }
}

void menuHapus(ListFilm &L) {
    /* I.S. : L terdefinisi
       F.S. : submenu hapus tercetak dan sesuai pilihan pengguna, salah satu
              dari film pertama, film terakhir, studio pertama, atau studio
              terakhir dihapus; pilihan 0 kembali ke menu utama tanpa perubahan */
    int pilih;
    cout << "------------------ MENU HAPUS ------------------" << endl;
    cout << " 1. Hapus film pertama (delete first)" << endl;
    cout << " 2. Hapus film terakhir (delete last)" << endl;
    cout << " 3. Hapus jadwal studio pertama dari film (delete first)" << endl;
    cout << " 4. Hapus jadwal studio terakhir dari film (delete last)" << endl;
    cout << " 0. Kembali ke menu utama" << endl;
    cout << "------------------------------------------------" << endl;
    pilih = bacaAngka("Pilih menu hapus : ");
    cout << endl;
    if (pilih == 1) {
        menuHapusFilm(L, true);
    } else if (pilih == 2) {
        menuHapusFilm(L, false);
    } else if (pilih == 3) {
        menuHapusStudio(L, true);
    } else if (pilih == 4) {
        menuHapusStudio(L, false);
    } else if (pilih == 0) {
        cout << ">> Kembali ke menu utama." << endl;
    } else {
        cout << ">> Pilihan hapus tidak valid." << endl;
    }
}

void prosesPemesanan(ListFilm &L, BSTTransaksi &T, string idFilm, string idStudio, string nama, int jumlah, int &status, int &idTrx, int &totalBiaya) {
    // [RELASI PARENT-CHILD]
    /* I.S. : L dan T terdefinisi
       F.S. : status sama seperti pesanTiket (1 = berhasil). Jika berhasil,
              tiket terjual pada jadwal bertambah dan satu transaksi baru
              disisipkan ke BST dengan kode acak idTrx; jika gagal,
              idTrx = 0 dan tidak ada yang berubah */
    adrFilm F;
    adrStudio S;
    infotypeTransaksi x;
    bool ok;
    pesanTiket(L, idFilm, idStudio, jumlah, status, totalBiaya);
    idTrx = 0;
    if (status == 1) {
        F = findFilm(L, idFilm);
        S = findStudio(F->daftarStudio, idStudio);
        idTrx = buatIdTransaksi(T);
        x.idTransaksi = idTrx;
        x.namaPelanggan = nama;
        x.idFilm = idFilm;
        x.judulFilm = F->info.judul;
        x.idStudio = idStudio;
        x.namaStudio = S->info.namaStudio;
        x.tipeStudio = S->info.tipe;
        x.jamTayang = S->info.jamTayang;
        x.jumlahTiket = jumlah;
        x.totalBiaya = totalBiaya;
        insertTransaksi(T, x, ok);
    }
}

void menuPesanTiket(ListFilm &L, BSTTransaksi &T) {
    // [RELASI PARENT-CHILD]
    /* I.S. : L dan T terdefinisi
       F.S. : pengguna memilih film, jadwal (dari daftar bernomor), mengisi
              nama dan jumlah tiket; jika valid, transaksi tercatat di BST
              dan rincian pemesanan tercetak */
    string idFilm;
    string nama;
    int nomor;
    int jumlah;
    int status;
    int totalBiaya;
    int idTrx;
    adrFilm F;
    adrStudio S;
    showDaftarFilm(L);
    idFilm = bacaTeks("ID Film : ");
    F = findFilm(L, idFilm);
    if (F == NULL) {
        cout << ">> Gagal: film tidak ditemukan." << endl;
    } else if (F->daftarStudio.first == NULL) {
        cout << ">> Film ini belum punya jadwal tayang." << endl;
    } else {
        cout << "Jadwal tayang " << F->info.judul << ":" << endl;
        showStudioBernomor(F->daftarStudio);
        nomor = bacaAngka("Pilih nomor jadwal : ");
        S = ambilStudioKe(F->daftarStudio, nomor);
        if (S == NULL) {
            cout << ">> Gagal: nomor jadwal tidak valid." << endl;
        } else {
            nama = bacaTeks("Nama pelanggan     : ");
            jumlah = bacaAngka("Jumlah tiket       : ");
            prosesPemesanan(L, T, idFilm, S->info.idStudio, nama, jumlah, status, idTrx, totalBiaya);
            if (status == 1) {
                cout << ">> Pemesanan berhasil." << endl;
                cout << endl;
                cout << "------------- RINCIAN PEMESANAN -------------" << endl;
                cout << "Kode transaksi: #" << idTrx << endl;
                cout << "Pelanggan     : " << nama << endl;
                cout << "Film          : " << F->info.judul << endl;
                cout << "Studio        : " << S->info.namaStudio << " (" << S->info.idStudio << ")" << endl;
                cout << "Tipe studio   : " << S->info.tipe << endl;
                cout << "Jam Tayang    : " << S->info.jamTayang << endl;
                cout << "Harga / tiket : " << formatRupiah(S->info.harga) << endl;
                cout << "Jumlah tiket  : " << jumlah << endl;
                cout << "TOTAL BIAYA   : " << formatRupiah(totalBiaya) << endl;
                cout << "Sisa kursi    : " << (S->info.kapasitas - S->info.tiketTerjual) << endl;
                cout << "---------------------------------------------" << endl;
            } else if (status == 3) {
                cout << ">> Gagal: sisa kursi tidak cukup." << endl;
            } else if (status == 4) {
                cout << ">> Gagal: jumlah tiket tidak valid." << endl;
            } else {
                cout << ">> Gagal: pemesanan tidak dapat diproses." << endl;
            }
        }
    }
}

void menuTampilTransaksi(BSTTransaksi T, int jenis) {
    /* I.S. : T terdefinisi, jenis = 1 (in-order), 2 (pre-order), 3 (post-order)
       F.S. : seluruh transaksi tercetak dalam tabel sesuai jenis penelusuran;
              jika pohon kosong tercetak pesan */
    if (T.root == NULL) {
        cout << ">> Belum ada transaksi." << endl;
    } else {
        if (jenis == 1) {
            showHeaderTransaksi("Transaksi (in-order: kiri, akar, kanan = urut kode naik)");
            inOrder(T.root);
        } else if (jenis == 2) {
            showHeaderTransaksi("Transaksi (pre-order: akar, kiri, kanan)");
            preOrder(T.root);
        } else {
            showHeaderTransaksi("Transaksi (post-order: kiri, kanan, akar)");
            postOrder(T.root);
        }
        cout << "Total: " << hitungNode(T.root) << " transaksi" << endl;
    }
}

void menuCariKode(BSTTransaksi T) {
    /* I.S. : T terdefinisi
       F.S. : transaksi dengan kode yang dimasukkan tercetak jika ada */
    int id = bacaAngka("Kode transaksi : ");
    adrTransaksi P = searchTransaksi(T.root, id);
    if (P == NULL) {
        cout << ">> Transaksi tidak ditemukan." << endl;
    } else {
        showHeaderTransaksi("Hasil pencarian:");
        showTransaksi(P);
    }
}

void menuCariNama(BSTTransaksi T) {
    /* I.S. : T terdefinisi
       F.S. : seluruh transaksi milik pelanggan yang dimasukkan tercetak
              dalam tabel, atau pesan jika tidak ada */
    string nama = bacaTeks("Nama pelanggan : ");
    bool ketemu = false;
    if (hitungPelanggan(T.root, nama) == 0) {
        cout << ">> Tidak ada transaksi atas nama " << nama << "." << endl;
    } else {
        showHeaderTransaksi("Transaksi atas nama " + nama + ":");
        cariNamaPelanggan(T.root, nama, ketemu);
    }
}

void menuUbahNama(BSTTransaksi &T) {
    /* I.S. : T terdefinisi
       F.S. : nama pelanggan pada transaksi yang dipilih diganti jika ada */
    int id = bacaAngka("Kode transaksi : ");
    adrTransaksi P = searchTransaksi(T.root, id);
    string namaBaru;
    bool ok;
    if (P == NULL) {
        cout << ">> Transaksi tidak ditemukan." << endl;
    } else {
        showHeaderTransaksi("Data transaksi saat ini:");
        showTransaksi(P);
        namaBaru = bacaTeks("Nama pelanggan baru : ");
        ubahNamaPelanggan(T, id, namaBaru, ok);
        if (ok) {
            cout << ">> Nama pelanggan berhasil diubah." << endl;
        } else {
            cout << ">> Gagal mengubah nama pelanggan." << endl;
        }
    }
}

void menuBatalTransaksi(BSTTransaksi &T, ListFilm &L) {
    /* I.S. : T dan L terdefinisi
       F.S. : jika kode ditemukan, transaksi dihapus dari BST dan kursi
              dikembalikan ke jadwal terkait (bila jadwalnya masih ada) */
    int id = bacaAngka("Kode transaksi yang dibatalkan : ");
    adrTransaksi P = searchTransaksi(T.root, id);
    infotypeTransaksi x;
    bool kembali;
    bool ok;
    if (P == NULL) {
        cout << ">> Transaksi tidak ditemukan." << endl;
    } else {
        x = P->info;
        batalkanTiket(L, x.idFilm, x.judulFilm, x.idStudio, x.namaStudio, x.jamTayang, x.jumlahTiket, kembali);
        deleteTransaksi(T.root, id, ok);
        cout << ">> Transaksi #" << x.idTransaksi << " (" << x.namaPelanggan
             << ") dibatalkan. Dana kembali: " << formatRupiah(x.totalBiaya) << endl;
        if (kembali) {
            cout << ">> " << x.jumlahTiket << " kursi dikembalikan ke jadwal "
                 << x.namaStudio << " " << x.jamTayang << "." << endl;
        } else {
            cout << ">> Jadwal sudah tidak ada atau berubah, kursi tidak dikembalikan." << endl;
        }
    }
}

void menuInfoBST(BSTTransaksi T) {
    /* I.S. : T terdefinisi
       F.S. : informasi pohon (jumlah node, daun, tinggi, akar, kode
              terkecil dan terbesar) tercetak */
    if (T.root == NULL) {
        cout << ">> Belum ada transaksi." << endl;
    } else {
        cout << "Jumlah node (transaksi) : " << hitungNode(T.root) << endl;
        cout << "Jumlah daun             : " << hitungDaun(T.root) << endl;
        cout << "Tinggi pohon            : " << tinggiPohon(T.root) << endl;
        cout << "Kode akar (root)        : #" << T.root->info.idTransaksi << endl;
        cout << "Kode terkecil           : #" << findMinNode(T.root)->info.idTransaksi << endl;
        cout << "Kode terbesar           : #" << findMaxNode(T.root)->info.idTransaksi << endl;
    }
}

void menuRiwayat(BSTTransaksi &T, ListFilm &L) {
    /* I.S. : T dan L terdefinisi
       F.S. : submenu riwayat transaksi tercetak dan sesuai pilihan pengguna
              operasi BST dijalankan; pilihan 0 kembali ke menu utama */
    int pilih;
    cout << "------------ RIWAYAT TRANSAKSI (BST) -------------" << endl;
    cout << " 1. Tampilkan transaksi (in-order, urut kode)" << endl;
    cout << " 2. Tampilkan transaksi (pre-order)" << endl;
    cout << " 3. Tampilkan transaksi (post-order)" << endl;
    cout << " 4. Cari transaksi berdasarkan kode" << endl;
    cout << " 5. Cari transaksi berdasarkan nama pelanggan" << endl;
    cout << " 6. Ubah nama pelanggan pada transaksi" << endl;
    cout << " 7. Batalkan transaksi (hapus node)" << endl;
    cout << " 8. Info pohon (node, tinggi, kode terkecil/terbesar)" << endl;
    cout << " 0. Kembali ke menu utama" << endl;
    cout << "--------------------------------------------------" << endl;
    pilih = bacaAngka("Pilih menu riwayat : ");
    cout << endl;
    if (pilih >= 1 && pilih <= 3) {
        menuTampilTransaksi(T, pilih);
    } else if (pilih == 4) {
        menuCariKode(T);
    } else if (pilih == 5) {
        menuCariNama(T);
    } else if (pilih == 6) {
        menuUbahNama(T);
    } else if (pilih == 7) {
        menuBatalTransaksi(T, L);
    } else if (pilih == 8) {
        menuInfoBST(T);
    } else if (pilih == 0) {
        cout << ">> Kembali ke menu utama." << endl;
    } else {
        cout << ">> Pilihan riwayat tidak valid." << endl;
    }
}

void cetakBarisTipe(ListFilm L, BSTTransaksi T, string tipe) {
    /* I.S. : L dan T terdefinisi, tipe = nama tipe studio
       F.S. : satu baris laporan untuk tipe studio tersebut tercetak
              (harga, jumlah jadwal, tiket terjual, dan pendapatan) */
    cout << " " << rataKiri(tipe, 12)
         << " | " << rataKanan(formatRupiah(hargaTipe(tipe)), 10)
         << " | " << rataKanan(intKeString(hitungJadwalTipe(L, tipe)), 6)
         << " | " << rataKanan(intKeString(hitungTiketTipe(T.root, tipe)), 6)
         << " | " << rataKanan(formatRupiah(pendapatanTipe(T.root, tipe)), 12) << endl;
}

void menuLaporan(ListFilm L, BSTTransaksi T) {
    // [RELASI PARENT-CHILD]
    /* I.S. : L dan T terdefinisi
       F.S. : ringkasan data film, jadwal, film terlaris, transaksi, dan
              rincian per tipe studio (Regular, IMAX, The Premiere) tercetak */
    adrFilm A = filmTerbanyakStudio(L);
    adrFilm B = filmTerlaris(L);
    cout << "Total film                       : " << countFilm(L) << endl;
    cout << "Total jadwal studio              : " << totalStudio(L) << endl;
    if (A != NULL) {
        cout << "Film dengan studio terbanyak     : " << A->info.judul
             << " (" << countStudio(A->daftarStudio) << " studio)" << endl;
        cout << "Film terlaris                    : " << B->info.judul
             << " (" << totalTiketFilm(B) << " tiket)" << endl;
    }
    cout << "Total transaksi                  : " << hitungNode(T.root) << endl;
    cout << "Total tiket pada transaksi       : " << totalTiketBST(T.root) << endl;
    cout << "Total pendapatan                 : " << formatRupiah(totalPendapatanBST(T.root)) << endl;
    cout << endl;
    cout << "Laporan per tipe studio:" << endl;
    cout << " " << rataKiri("TIPE", 12) << " | " << rataKanan("HARGA", 10)
         << " | " << rataKanan("JADWAL", 6) << " | " << rataKanan("TIKET", 6)
         << " | " << rataKanan("PENDAPATAN", 12) << endl;
    cout << string(14, '-') << "+" << string(12, '-') << "+" << string(8, '-')
         << "+" << string(8, '-') << "+" << string(13, '-') << endl;
    cetakBarisTipe(L, T, "Regular");
    cetakBarisTipe(L, T, "IMAX");
    cetakBarisTipe(L, T, "The Premiere");
}

void isiFilm(ListFilm &L, string id, string judul, string genre, int durasi, string rating) {
    /* I.S. : L terdefinisi
       F.S. : satu film ditambahkan ke L (jika ID belum dipakai) */
    infotypeFilm f;
    bool ok;
    f.idFilm = id;
    f.judul = judul;
    f.genre = genre;
    f.durasi = durasi;
    f.rating = rating;
    tambahFilm(L, f, ok);
}

void isiStudio(ListFilm &L, string idFilm, string id, int nomor, string jam) {
    /* I.S. : L terdefinisi, nomor studio 1 sampai 10
       F.S. : satu jadwal studio ditambahkan ke film idFilm (jika valid);
              nama studio, tipe, harga, dan kapasitas terisi otomatis */
    infotypeStudio s;
    int status;
    s.idStudio = id;
    isiDataStudioOtomatis(s, nomor);
    s.jamTayang = jam;
    s.tiketTerjual = 0;
    tambahJadwalStudio(L, idFilm, s, status);
}

void isiTransaksi(ListFilm &L, BSTTransaksi &T, string idFilm, string idStudio, string nama, int jumlah) {
    /* I.S. : L dan T terdefinisi
       F.S. : satu pemesanan tiket tercatat (tiket terjual bertambah dan
              transaksi masuk ke BST) jika valid */
    int status;
    int idTrx;
    int biaya;
    prosesPemesanan(L, T, idFilm, idStudio, nama, jumlah, status, idTrx, biaya);
}

void isiDataAwal(ListFilm &L, BSTTransaksi &T) {
    /* I.S. : L dan T kosong
       F.S. : L berisi beberapa film dan jadwal studio contoh, T berisi
              beberapa transaksi contoh */
    isiFilm(L, "F01", "Avengers: Endgame", "Action", 181, "13+");
    isiFilm(L, "F02", "Inside Out 2", "Animasi", 96, "SU");
    isiFilm(L, "F03", "Pengabdi Setan 2", "Horor", 119, "17+");

    isiStudio(L, "F01", "S01", 1, "13:00");
    isiStudio(L, "F01", "S02", 2, "16:00");
    isiStudio(L, "F01", "S03", 6, "19:30");
    isiStudio(L, "F02", "S04", 4, "14:00");
    isiStudio(L, "F03", "S05", 5, "21:00");
    isiStudio(L, "F03", "S06", 8, "19:00");

    isiTransaksi(L, T, "F01", "S03", "Jihan", 5);
    isiTransaksi(L, T, "F02", "S04", "Zalika", 10);
    isiTransaksi(L, T, "F01", "S03", "Ollie", 3);
    isiTransaksi(L, T, "F03", "S05", "Mingyu", 4);
    isiTransaksi(L, T, "F02", "S04", "Keonho", 2);
    isiTransaksi(L, T, "F03", "S06", "Jaehyun", 2);
}

int main() {
    ListFilm L;
    BSTTransaksi T;
    int pilihan = -1;

    srand((unsigned int)time(NULL));
    createListFilm(L);
    createBST(T);
    isiDataAwal(L, T);

    while (pilihan != 0) {
        tampilMenu(pilihan);
        if (pilihan == 1) {
            menuTambahFilm(L);
        } else if (pilihan == 2) {
            menuTambahStudio(L);
        } else if (pilihan == 3) {
            menuTampil(L);
        } else if (pilihan == 4) {
            menuCari(L);
        } else if (pilihan == 5) {
            menuUbah(L);
        } else if (pilihan == 6) {
            menuHapus(L);
        } else if (pilihan == 7) {
            menuPesanTiket(L, T);
        } else if (pilihan == 8) {
            menuRiwayat(T, L);
        } else if (pilihan == 9) {
            menuLaporan(L, T);
        } else if (pilihan == 0) {
            cout << "Terima kasih. Program selesai." << endl;
        } else {
            cout << ">> Menu tidak valid." << endl;
        }
        if (pilihan != 0) {
            cout << endl;
            jeda("Tekan Enter untuk kembali ke menu...");
        }
        cout << endl;
    }
    return 0;
}
