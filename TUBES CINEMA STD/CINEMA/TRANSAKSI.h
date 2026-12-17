#ifndef TRANSAKSI_H_INCLUDED
#define TRANSAKSI_H_INCLUDED

#include <iostream>
#include <string>
using namespace std;

struct infotypeTransaksi {
    int idTransaksi;
    string namaPelanggan;
    string idFilm;
    string judulFilm;
    string idStudio;
    string namaStudio;
    string tipeStudio;
    string jamTayang;
    int jumlahTiket;
    int totalBiaya;
};
typedef struct nodeTransaksi *adrTransaksi;
struct nodeTransaksi {
    infotypeTransaksi info;
    adrTransaksi left;
    adrTransaksi right;
};
struct BSTTransaksi {
    adrTransaksi root;
};

void createBST(BSTTransaksi &T);
adrTransaksi createNodeTransaksi(infotypeTransaksi x);
void insertNode(adrTransaksi &root, adrTransaksi P);
void insertTransaksi(BSTTransaksi &T, infotypeTransaksi x, bool &berhasil);
adrTransaksi searchTransaksi(adrTransaksi root, int id);
adrTransaksi findMinNode(adrTransaksi root);
adrTransaksi findMaxNode(adrTransaksi root);
void deleteTransaksi(adrTransaksi &root, int id, bool &berhasil);
int buatIdTransaksi(BSTTransaksi T);

void showHeaderTransaksi(string judul);
void showTransaksi(adrTransaksi P);
void inOrder(adrTransaksi root);
void preOrder(adrTransaksi root);
void postOrder(adrTransaksi root);

int hitungNode(adrTransaksi root);
int hitungDaun(adrTransaksi root);
int tinggiPohon(adrTransaksi root);
int totalTiketBST(adrTransaksi root);
int totalPendapatanBST(adrTransaksi root);
int hitungTiketTipe(adrTransaksi root, string tipe);
int pendapatanTipe(adrTransaksi root, string tipe);

int hitungPelanggan(adrTransaksi root, string nama);
void cariNamaPelanggan(adrTransaksi root, string nama, bool &ketemu);
void ubahNamaPelanggan(BSTTransaksi &T, int id, string namaBaru, bool &berhasil);

#endif // TRANSAKSI_H_INCLUDED
