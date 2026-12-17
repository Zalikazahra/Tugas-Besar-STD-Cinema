#ifndef CINEMA_H_INCLUDED
#define CINEMA_H_INCLUDED

#include <iostream>
#include <string>
using namespace std;

// ======================= CHILD : STUDIO BIOSKOP =======================
struct infotypeStudio {
    string idStudio;
    string namaStudio;
    string tipe;
    string jamTayang;
    int kapasitas;
    int harga;
    int tiketTerjual;
};
typedef struct elmStudio *adrStudio;
struct elmStudio {
    infotypeStudio info;
    adrStudio next;
};
struct ListStudio {
    adrStudio first;
};

void createListStudio(ListStudio &C);
adrStudio createElmStudio(infotypeStudio x);
void insertFirstStudio(ListStudio &C, adrStudio P);
void deleteFirstStudio(ListStudio &C, adrStudio &P);
void deleteLastStudio(ListStudio &C, adrStudio &P);
adrStudio findStudio(ListStudio C, string idStudio);
void deleteAllStudio(ListStudio &C);
int countStudio(ListStudio C);
adrStudio ambilStudioKe(ListStudio C, int nomor);
void showStudio(ListStudio C);
void showStudioBernomor(ListStudio C);
bool nomorStudioValid(int nomor);
string tipeStudioDariNomor(int nomor);
int hargaTipe(string tipe);
int kapasitasTipe(string tipe);
void isiDataStudioOtomatis(infotypeStudio &x, int nomor);
void showTipeStudio(string judul);

// ========================= PARENT : FILM =========================
struct infotypeFilm {
    string idFilm;
    string judul;
    string genre;
    int durasi;
    string rating;
};
typedef struct elmFilm *adrFilm;
struct elmFilm {
    infotypeFilm info;
    adrFilm next;
    ListStudio daftarStudio;   // penghubung ke list CHILD (Studio)
};
struct ListFilm {
    adrFilm first;
};

void createListFilm(ListFilm &L);
adrFilm createElmFilm(infotypeFilm x);
void insertLastFilm(ListFilm &L, adrFilm P);
void deleteFirstFilm(ListFilm &L, adrFilm &P);
void deleteLastFilm(ListFilm &L, adrFilm &P);
adrFilm findFilm(ListFilm L, string idFilm);
void tambahFilm(ListFilm &L, infotypeFilm x, bool &berhasil);
void ubahFilm(ListFilm &L, string idFilm, infotypeFilm baru, int &status);
int countFilm(ListFilm L);
void showDaftarFilm(ListFilm L);
void showFilm(ListFilm L);

// ================== RELASI PARENT (Film) - CHILD (Studio) ==================
int jamKeMenit(string jam);
bool jadwalBentrok(ListFilm L, string namaStudio, string jamTayang, int durasi);
bool jadwalBentrokLain(ListFilm L, adrStudio diri, string namaStudio, string jamTayang, int durasi);
void tambahJadwalStudio(ListFilm &L, string idFilm, infotypeStudio x, int &status);
void ubahJadwalStudio(ListFilm &L, string idFilm, string idStudio, infotypeStudio baru, int &status);
void hapusFilmPertama(ListFilm &L, bool &berhasil);
void hapusFilmTerakhir(ListFilm &L, bool &berhasil);
void hapusStudioPertama(ListFilm &L, string idFilm, bool &berhasil);
void hapusStudioTerakhir(ListFilm &L, string idFilm, bool &berhasil);
string buatIdStudio(ListFilm L);
int hitungJadwalTipe(ListFilm L, string tipe);
int totalStudio(ListFilm L);
void showFilmDanStudio(ListFilm L);
void showStudioDariFilm(ListFilm L, string idFilm);
void cariStudioDiSemuaFilm(ListFilm L, string namaStudio);
void pesanTiket(ListFilm &L, string idFilm, string idStudio, int jumlah, int &status, int &totalBiaya);
void batalkanTiket(ListFilm &L, string idFilm, string judulFilm, string idStudio, string namaStudio, string jamTayang, int jumlah, bool &berhasil);
int totalTiketFilm(adrFilm F);
adrFilm filmTerlaris(ListFilm L);
adrFilm filmTerbanyakStudio(ListFilm L);

#endif // BIOSKOP_H_INCLUDED
