#include <cstdlib>
#include "TRANSAKSI.h"
#include "TAMPILAN.h"

void createBST(BSTTransaksi &T) {
    /* I.S. : sembarang
       F.S. : pohon kosong (root = NULL) */
    T.root = NULL;
}

adrTransaksi createNodeTransaksi(infotypeTransaksi x) {
    /* I.S. : x terdefinisi
       F.S. : mengembalikan node baru berisi x, left = right = NULL */
    adrTransaksi P = new nodeTransaksi;
    P->info = x;
    P->left = NULL;
    P->right = NULL;
    return P;
}

void insertNode(adrTransaksi &root, adrTransaksi P) {
    /* I.S. : root mungkin kosong, P terdefinisi
       F.S. : P disisipkan sesuai aturan BST (kunci lebih kecil ke kiri,
              lebih besar ke kanan); jika kunci sudah ada, P dibuang */
    if (root == NULL) {
        root = P;
    } else if (P->info.idTransaksi < root->info.idTransaksi) {
        insertNode(root->left, P);
    } else if (P->info.idTransaksi > root->info.idTransaksi) {
        insertNode(root->right, P);
    } else {
        delete P;
    }
}

void insertTransaksi(BSTTransaksi &T, infotypeTransaksi x, bool &berhasil) {
    /* I.S. : T mungkin kosong, x terdefinisi
       F.S. : jika idTransaksi belum ada, node baru disisipkan ke T dan
              berhasil = true; jika sudah ada, T tidak berubah dan
              berhasil = false */
    adrTransaksi P;
    if (searchTransaksi(T.root, x.idTransaksi) == NULL) {
        P = createNodeTransaksi(x);
        insertNode(T.root, P);
        berhasil = true;
    } else {
        berhasil = false;
    }
}

adrTransaksi searchTransaksi(adrTransaksi root, int id) {
    /* I.S. : root mungkin kosong
       F.S. : mengembalikan alamat node dengan kunci id, NULL jika tidak ada */
    adrTransaksi hasil;
    if (root == NULL) {
        hasil = NULL;
    } else if (id == root->info.idTransaksi) {
        hasil = root;
    } else if (id < root->info.idTransaksi) {
        hasil = searchTransaksi(root->left, id);
    } else {
        hasil = searchTransaksi(root->right, id);
    }
    return hasil;
}

adrTransaksi findMinNode(adrTransaksi root) {
    /* I.S. : root mungkin kosong
       F.S. : mengembalikan node dengan kunci terkecil (paling kiri),
              NULL jika pohon kosong */
    adrTransaksi P = root;
    if (P != NULL) {
        while (P->left != NULL) {
            P = P->left;
        }
    }
    return P;
}

adrTransaksi findMaxNode(adrTransaksi root) {
    /* I.S. : root mungkin kosong
       F.S. : mengembalikan node dengan kunci terbesar (paling kanan),
              NULL jika pohon kosong */
    adrTransaksi P = root;
    if (P != NULL) {
        while (P->right != NULL) {
            P = P->right;
        }
    }
    return P;
}

void deleteTransaksi(adrTransaksi &root, int id, bool &berhasil) {
    /* I.S. : root mungkin kosong
       F.S. : jika kunci id ada, node tersebut dihapus dengan tiga kasus:
              (1) daun, (2) satu anak, (3) dua anak (diganti suksesor,
              yaitu node terkecil di subpohon kanan); berhasil = true.
              Jika tidak ada, pohon tidak berubah dan berhasil = false */
    adrTransaksi P;
    adrTransaksi suksesor;
    bool sisa;
    if (root == NULL) {
        berhasil = false;
    } else if (id < root->info.idTransaksi) {
        deleteTransaksi(root->left, id, berhasil);
    } else if (id > root->info.idTransaksi) {
        deleteTransaksi(root->right, id, berhasil);
    } else {
        P = root;
        if (root->left == NULL) {
            root = root->right;
            delete P;
        } else if (root->right == NULL) {
            root = root->left;
            delete P;
        } else {
            suksesor = findMinNode(root->right);
            root->info = suksesor->info;
            deleteTransaksi(root->right, suksesor->info.idTransaksi, sisa);
        }
        berhasil = true;
    }
}

int buatIdTransaksi(BSTTransaksi T) {
    /* I.S. : T mungkin kosong (srand sudah dipanggil di program utama)
       F.S. : mengembalikan kode transaksi acak 4 digit (1000-9999) yang
              belum dipakai di T; kode acak membuat bentuk pohon cenderung seimbang (BST ini tidak menyeimbangkan diri) */
    int id;
    do {
        id = 1000 + rand() % 9000;
    } while (searchTransaksi(T.root, id) != NULL);
    return id;
}

void showHeaderTransaksi(string judul) {
    /* I.S. : judul terdefinisi
       F.S. : judul dan baris kepala tabel transaksi tercetak */
    cout << judul << endl;
    cout << " " << rataKiri("KODE", 4)
         << " | " << rataKiri("PELANGGAN", 10)
         << " | " << rataKiri("FILM", 17)
         << " | " << rataKiri("STUDIO / JAM", 15)
         << " | " << rataKiri("TIPE", 12)
         << " | " << rataKanan("TIKET", 5)
         << " | " << rataKanan("TOTAL", 11) << endl;
    cout << string(6, '-') << "+" << string(12, '-') << "+" << string(19, '-')
         << "+" << string(17, '-') << "+" << string(14, '-') << "+" << string(7, '-')
         << "+" << string(12, '-') << endl;
}

void showTransaksi(adrTransaksi P) {
    /* I.S. : P tidak NULL
       F.S. : satu baris tabel untuk transaksi P tercetak (kolom sejajar) */
    cout << " " << rataKiri(intKeString(P->info.idTransaksi), 4)
         << " | " << rataKiri(P->info.namaPelanggan, 10)
         << " | " << rataKiri(P->info.judulFilm, 17)
         << " | " << rataKiri(P->info.namaStudio + " " + P->info.jamTayang, 15)
         << " | " << rataKiri(P->info.tipeStudio, 12)
         << " | " << rataKanan(intKeString(P->info.jumlahTiket), 5)
         << " | " << rataKanan(formatRupiah(P->info.totalBiaya), 11) << endl;
}

void inOrder(adrTransaksi root) {
    /* I.S. : root mungkin kosong
       F.S. : transaksi tercetak urut kiri - akar - kanan (urut kode naik) */
    if (root != NULL) {
        inOrder(root->left);
        showTransaksi(root);
        inOrder(root->right);
    }
}

void preOrder(adrTransaksi root) {
    /* I.S. : root mungkin kosong
       F.S. : transaksi tercetak urut akar - kiri - kanan */
    if (root != NULL) {
        showTransaksi(root);
        preOrder(root->left);
        preOrder(root->right);
    }
}

void postOrder(adrTransaksi root) {
    /* I.S. : root mungkin kosong
       F.S. : transaksi tercetak urut kiri - kanan - akar */
    if (root != NULL) {
        postOrder(root->left);
        postOrder(root->right);
        showTransaksi(root);
    }
}

int hitungNode(adrTransaksi root) {
    /* I.S. : root mungkin kosong
       F.S. : mengembalikan jumlah node pada pohon */
    int n;
    if (root == NULL) {
        n = 0;
    } else {
        n = 1 + hitungNode(root->left) + hitungNode(root->right);
    }
    return n;
}

int hitungDaun(adrTransaksi root) {
    /* I.S. : root mungkin kosong
       F.S. : mengembalikan jumlah daun (node tanpa anak) */
    int n;
    if (root == NULL) {
        n = 0;
    } else if (root->left == NULL && root->right == NULL) {
        n = 1;
    } else {
        n = hitungDaun(root->left) + hitungDaun(root->right);
    }
    return n;
}

int tinggiPohon(adrTransaksi root) {
    /* I.S. : root mungkin kosong
       F.S. : mengembalikan tinggi pohon (jumlah level; pohon kosong = 0) */
    int kiri;
    int kanan;
    int tinggi;
    if (root == NULL) {
        tinggi = 0;
    } else {
        kiri = tinggiPohon(root->left);
        kanan = tinggiPohon(root->right);
        if (kiri > kanan) {
            tinggi = 1 + kiri;
        } else {
            tinggi = 1 + kanan;
        }
    }
    return tinggi;
}

int totalTiketBST(adrTransaksi root) {
    /* I.S. : root mungkin kosong
       F.S. : mengembalikan jumlah seluruh tiket pada semua transaksi */
    int n;
    if (root == NULL) {
        n = 0;
    } else {
        n = root->info.jumlahTiket + totalTiketBST(root->left) + totalTiketBST(root->right);
    }
    return n;
}

int totalPendapatanBST(adrTransaksi root) {
    /* I.S. : root mungkin kosong
       F.S. : mengembalikan jumlah seluruh total biaya semua transaksi */
    int n;
    if (root == NULL) {
        n = 0;
    } else {
        n = root->info.totalBiaya + totalPendapatanBST(root->left) + totalPendapatanBST(root->right);
    }
    return n;
}

void cariNamaPelanggan(adrTransaksi root, string nama, bool &ketemu) {
    /* I.S. : root mungkin kosong, ketemu sudah diisi (false) oleh pemanggil
       F.S. : seluruh transaksi milik pelanggan bernama nama tercetak
              (urut kode); ketemu = true jika ada minimal satu */
    if (root != NULL) {
        cariNamaPelanggan(root->left, nama, ketemu);
        if (root->info.namaPelanggan == nama) {
            showTransaksi(root);
            ketemu = true;
        }
        cariNamaPelanggan(root->right, nama, ketemu);
    }
}

void ubahNamaPelanggan(BSTTransaksi &T, int id, string namaBaru, bool &berhasil) {
    /* I.S. : T mungkin kosong
       F.S. : jika transaksi dengan kode id ada, nama pelanggannya diganti
              namaBaru dan berhasil = true; jika tidak, berhasil = false */
    adrTransaksi P = searchTransaksi(T.root, id);
    if (P == NULL) {
        berhasil = false;
    } else {
        P->info.namaPelanggan = namaBaru;
        berhasil = true;
    }
}

int hitungPelanggan(adrTransaksi root, string nama) {
    /* I.S. : root mungkin kosong
       F.S. : mengembalikan jumlah transaksi milik pelanggan bernama nama */
    int n;
    if (root == NULL) {
        n = 0;
    } else {
        n = hitungPelanggan(root->left, nama) + hitungPelanggan(root->right, nama);
        if (root->info.namaPelanggan == nama) {
            n++;
        }
    }
    return n;
}

int hitungTiketTipe(adrTransaksi root, string tipe) {
    /* I.S. : root mungkin kosong
       F.S. : mengembalikan jumlah tiket pada transaksi bertipe studio tipe */
    int n;
    if (root == NULL) {
        n = 0;
    } else {
        n = hitungTiketTipe(root->left, tipe) + hitungTiketTipe(root->right, tipe);
        if (root->info.tipeStudio == tipe) {
            n = n + root->info.jumlahTiket;
        }
    }
    return n;
}

int pendapatanTipe(adrTransaksi root, string tipe) {
    /* I.S. : root mungkin kosong
       F.S. : mengembalikan jumlah total biaya pada transaksi bertipe studio tipe */
    int n;
    if (root == NULL) {
        n = 0;
    } else {
        n = pendapatanTipe(root->left, tipe) + pendapatanTipe(root->right, tipe);
        if (root->info.tipeStudio == tipe) {
            n = n + root->info.totalBiaya;
        }
    }
    return n;
}
