#include "CINEMA.h"
#include "TAMPILAN.h"

void createListStudio(ListStudio &C) {
    // [CHILD]
    /* I.S. : sembarang
       F.S. : list studio kosong (first = NULL) */
    C.first = NULL;
}

adrStudio createElmStudio(infotypeStudio x) {
    // [CHILD]
    /* I.S. : x terdefinisi
       F.S. : mengembalikan elemen studio baru berisi x, next = NULL */
    adrStudio P = new elmStudio;
    P->info = x;
    P->next = NULL;
    return P;
}

void insertFirstStudio(ListStudio &C, adrStudio P) {
    // [CHILD]
    /* I.S. : list studio C mungkin kosong, P terdefinisi
       F.S. : P menjadi elemen pertama list studio C */
    P->next = C.first;
    C.first = P;
}

void deleteFirstStudio(ListStudio &C, adrStudio &P) {
    // [CHILD]
    /* I.S. : list studio C mungkin kosong
       F.S. : P = elemen pertama yang dilepas dari C;
              jika C kosong maka P = NULL */
    P = C.first;
    if (P != NULL) {
        C.first = P->next;
        P->next = NULL;
    }
}

void deleteLastStudio(ListStudio &C, adrStudio &P) {
    // [CHILD]
    /* I.S. : list studio C mungkin kosong
       F.S. : P = elemen terakhir yang dilepas dari C;
              jika C kosong maka P = NULL */
    adrStudio Q;
    if (C.first == NULL) {
        P = NULL;
    } else if (C.first->next == NULL) {
        P = C.first;
        C.first = NULL;
    } else {
        Q = C.first;
        while (Q->next->next != NULL) {
            Q = Q->next;
        }
        P = Q->next;
        Q->next = NULL;
    }
}

adrStudio findStudio(ListStudio C, string idStudio) {
    // [CHILD]
    /* I.S. : list studio C mungkin kosong
       F.S. : mengembalikan alamat studio dengan idStudio,
              NULL jika tidak ditemukan */
    adrStudio P = C.first;
    while (P != NULL && P->info.idStudio != idStudio) {
        P = P->next;
    }
    return P;
}

void deleteAllStudio(ListStudio &C) {
    // [CHILD]
    /* I.S. : list studio C mungkin kosong
       F.S. : seluruh elemen C dihapus dan didealokasi, C kosong */
    adrStudio P;
    while (C.first != NULL) {
        deleteFirstStudio(C, P);
        delete P;
    }
}

int countStudio(ListStudio C) {
    // [CHILD]
    /* I.S. : list studio C mungkin kosong
       F.S. : mengembalikan jumlah elemen pada C */
    int n = 0;
    adrStudio P = C.first;
    while (P != NULL) {
        n++;
        P = P->next;
    }
    return n;
}

void createListFilm(ListFilm &L) {
    // [PARENT]
    /* I.S. : sembarang
       F.S. : list film kosong (first = NULL) */
    L.first = NULL;
}

adrFilm createElmFilm(infotypeFilm x) {
    // [PARENT]
    /* I.S. : x terdefinisi
       F.S. : mengembalikan elemen film baru berisi x,
              next = NULL dan list studio kosong */
    adrFilm P = new elmFilm;
    P->info = x;
    P->next = NULL;
    createListStudio(P->daftarStudio);
    return P;
}

void insertLastFilm(ListFilm &L, adrFilm P) {
    // [PARENT]
    /* I.S. : list film L mungkin kosong, P terdefinisi
       F.S. : P menjadi elemen terakhir list film L */
    adrFilm Q;
    if (L.first == NULL) {
        L.first = P;
    } else {
        Q = L.first;
        while (Q->next != NULL) {
            Q = Q->next;
        }
        Q->next = P;
    }
}

void deleteFirstFilm(ListFilm &L, adrFilm &P) {
    // [PARENT]
    /* I.S. : list film L mungkin kosong
       F.S. : P = elemen pertama yang dilepas dari L;
              jika L kosong maka P = NULL */
    P = L.first;
    if (P != NULL) {
        L.first = P->next;
        P->next = NULL;
    }
}

void deleteLastFilm(ListFilm &L, adrFilm &P) {
    // [PARENT]
    /* I.S. : list film L mungkin kosong
       F.S. : P = elemen terakhir yang dilepas dari L;
              jika L kosong maka P = NULL */
    adrFilm Q;
    if (L.first == NULL) {
        P = NULL;
    } else if (L.first->next == NULL) {
        P = L.first;
        L.first = NULL;
    } else {
        Q = L.first;
        while (Q->next->next != NULL) {
            Q = Q->next;
        }
        P = Q->next;
        Q->next = NULL;
    }
}

adrFilm findFilm(ListFilm L, string idFilm) {
    // [PARENT]
    /* I.S. : list film L mungkin kosong
       F.S. : mengembalikan alamat film dengan idFilm,
              NULL jika tidak ditemukan */
    adrFilm P = L.first;
    while (P != NULL && P->info.idFilm != idFilm) {
        P = P->next;
    }
    return P;
}

int jamKeMenit(string jam) {
    /* I.S. : jam bertipe string, format yang benar "HH:MM" (mis. "19:30")
       F.S. : mengembalikan jam tersebut dalam satuan menit sejak 00:00;
              mengembalikan -1 jika format jam tidak valid */
    int hasil = -1;
    int h;
    int m;
    if (jam.length() == 5 && jam[2] == ':'
        && jam[0] >= '0' && jam[0] <= '9' && jam[1] >= '0' && jam[1] <= '9'
        && jam[3] >= '0' && jam[3] <= '9' && jam[4] >= '0' && jam[4] <= '9') {
        h = (jam[0] - '0') * 10 + (jam[1] - '0');
        m = (jam[3] - '0') * 10 + (jam[4] - '0');
        if (h <= 23 && m <= 59) {
            hasil = h * 60 + m;
        }
    }
    return hasil;
}

bool jadwalBentrok(ListFilm L, string namaStudio, string jamTayang, int durasi) {
    // [RELASI PARENT-CHILD]
    /* I.S. : L mungkin kosong, jamTayang berformat valid, durasi = durasi
              film yang akan dijadwalkan (menit)
       F.S. : mengembalikan true jika rentang tayang baru (jam mulai sampai
              jam mulai + durasi) beririsan dengan jadwal lain di studio
              dengan nama yang sama */
    return jadwalBentrokLain(L, NULL, namaStudio, jamTayang, durasi);
}

void tambahFilm(ListFilm &L, infotypeFilm x, bool &berhasil) {
    // [PARENT]
    /* I.S. : L mungkin kosong, x terdefinisi
       F.S. : jika idFilm belum dipakai, film ditambahkan di akhir (insert last)
              dan berhasil = true; jika sudah ada, L tidak berubah
              dan berhasil = false */
    adrFilm P;
    if (findFilm(L, x.idFilm) == NULL) {
        P = createElmFilm(x);
        insertLastFilm(L, P);
        berhasil = true;
    } else {
        berhasil = false;
    }
}

void tambahJadwalStudio(ListFilm &L, string idFilm, infotypeStudio x, int &status) {
    // [RELASI PARENT-CHILD]
    /* I.S. : L mungkin kosong, x terdefinisi
       F.S. : status = 1 -> studio ditambahkan di awal list studio film (insert first)
              status = 0 -> film tidak ditemukan
              status = 2 -> idStudio sudah dipakai pada film tsb
              status = 3 -> jadwal bentrok (rentang tayang beririsan dengan
                            jadwal lain di studio yang sama)
              status = 4 -> format jam tayang tidak valid (harus HH:MM) */
    adrFilm F = findFilm(L, idFilm);
    adrStudio S;
    if (F == NULL) {
        status = 0;
    } else if (findStudio(F->daftarStudio, x.idStudio) != NULL) {
        status = 2;
    } else if (jamKeMenit(x.jamTayang) < 0) {
        status = 4;
    } else if (jadwalBentrok(L, x.namaStudio, x.jamTayang, F->info.durasi)) {
        status = 3;
    } else {
        x.tiketTerjual = 0;
        S = createElmStudio(x);
        insertFirstStudio(F->daftarStudio, S);
        status = 1;
    }
}

void hapusFilmPertama(ListFilm &L, bool &berhasil) {
    // [RELASI PARENT-CHILD]
    /* I.S. : L mungkin kosong
       F.S. : jika L tidak kosong, film pertama beserta seluruh jadwal
              studionya dihapus dan berhasil = true;
              jika kosong, berhasil = false */
    adrFilm P;
    deleteFirstFilm(L, P);
    if (P == NULL) {
        berhasil = false;
    } else {
        deleteAllStudio(P->daftarStudio);
        delete P;
        berhasil = true;
    }
}

void hapusFilmTerakhir(ListFilm &L, bool &berhasil) {
    // [RELASI PARENT-CHILD]
    /* I.S. : L mungkin kosong
       F.S. : jika L tidak kosong, film terakhir beserta seluruh jadwal
              studionya dihapus dan berhasil = true;
              jika kosong, berhasil = false */
    adrFilm P;
    deleteLastFilm(L, P);
    if (P == NULL) {
        berhasil = false;
    } else {
        deleteAllStudio(P->daftarStudio);
        delete P;
        berhasil = true;
    }
}

void hapusStudioPertama(ListFilm &L, string idFilm, bool &berhasil) {
    // [RELASI PARENT-CHILD]
    /* I.S. : L mungkin kosong
       F.S. : jika film ditemukan dan punya studio, studio pertama
              (jadwal terbaru) dihapus dan berhasil = true;
              jika tidak, berhasil = false */
    adrFilm F = findFilm(L, idFilm);
    adrStudio S;
    if (F == NULL) {
        berhasil = false;
    } else {
        deleteFirstStudio(F->daftarStudio, S);
        if (S == NULL) {
            berhasil = false;
        } else {
            delete S;
            berhasil = true;
        }
    }
}

void hapusStudioTerakhir(ListFilm &L, string idFilm, bool &berhasil) {
    // [RELASI PARENT-CHILD]
    /* I.S. : L mungkin kosong
       F.S. : jika film ditemukan dan punya studio, studio terakhir
              (jadwal terlama) dihapus dan berhasil = true;
              jika tidak, berhasil = false */
    adrFilm F = findFilm(L, idFilm);
    adrStudio S;
    if (F == NULL) {
        berhasil = false;
    } else {
        deleteLastStudio(F->daftarStudio, S);
        if (S == NULL) {
            berhasil = false;
        } else {
            delete S;
            berhasil = true;
        }
    }
}

void pesanTiket(ListFilm &L, string idFilm, string idStudio, int jumlah, int &status, int &totalBiaya) {
    // [RELASI PARENT-CHILD]
    /* I.S. : L mungkin kosong
       F.S. : status = 1 -> tiketTerjual studio bertambah sebanyak jumlah
                            dan totalBiaya = harga tiket x jumlah
              status = 0 -> film tidak ditemukan
              status = 2 -> jadwal studio tidak ditemukan pada film tsb
              status = 3 -> sisa kursi tidak cukup
              status = 4 -> jumlah tiket tidak valid (<= 0)
              Untuk status selain 1, totalBiaya = 0 */
    adrFilm F = findFilm(L, idFilm);
    adrStudio S;
    totalBiaya = 0;
    if (F == NULL) {
        status = 0;
    } else {
        S = findStudio(F->daftarStudio, idStudio);
        if (S == NULL) {
            status = 2;
        } else if (jumlah <= 0) {
            status = 4;
        } else if (S->info.tiketTerjual + jumlah > S->info.kapasitas) {
            status = 3;
        } else {
            S->info.tiketTerjual = S->info.tiketTerjual + jumlah;
            totalBiaya = S->info.harga * jumlah;
            status = 1;
        }
    }
}

int totalTiketFilm(adrFilm F) {
    // [RELASI PARENT-CHILD]
    /* I.S. : F terdefinisi (tidak NULL)
       F.S. : mengembalikan total tiket terjual dari seluruh studio film F */
    int total = 0;
    adrStudio S = F->daftarStudio.first;
    while (S != NULL) {
        total = total + S->info.tiketTerjual;
        S = S->next;
    }
    return total;
}

adrFilm filmTerlaris(ListFilm L) {
    // [RELASI PARENT-CHILD]
    /* I.S. : L mungkin kosong
       F.S. : mengembalikan film dengan total tiket terjual terbanyak,
              NULL jika L kosong */
    adrFilm P = L.first;
    adrFilm maks = L.first;
    while (P != NULL) {
        if (totalTiketFilm(P) > totalTiketFilm(maks)) {
            maks = P;
        }
        P = P->next;
    }
    return maks;
}

adrFilm filmTerbanyakStudio(ListFilm L) {
    // [RELASI PARENT-CHILD]
    /* I.S. : L mungkin kosong
       F.S. : mengembalikan film dengan jumlah studio terbanyak,
              NULL jika L kosong */
    adrFilm P = L.first;
    adrFilm maks = L.first;
    while (P != NULL) {
        if (countStudio(P->daftarStudio) > countStudio(maks->daftarStudio)) {
            maks = P;
        }
        P = P->next;
    }
    return maks;
}

int totalStudio(ListFilm L) {
    // [RELASI PARENT-CHILD]
    /* I.S. : L mungkin kosong
       F.S. : mengembalikan total seluruh jadwal studio dari semua film */
    int total = 0;
    adrFilm P = L.first;
    while (P != NULL) {
        total = total + countStudio(P->daftarStudio);
        P = P->next;
    }
    return total;
}

void showStudio(ListStudio C) {
    // [CHILD]
    /* I.S. : list studio C mungkin kosong
       F.S. : seluruh studio pada C tercetak ke layar */
    adrStudio S = C.first;
    if (S == NULL) {
        cout << "      (belum ada jadwal studio)" << endl;
    } else {
        while (S != NULL) {
            cout << "      -> [" << S->info.idStudio << "] "
                 << S->info.namaStudio << " (" << S->info.tipe << ")"
                 << " | Jam: " << S->info.jamTayang
                 << " | Harga: " << formatRupiah(S->info.harga)
                 << " | Terjual: " << S->info.tiketTerjual
                 << "/" << S->info.kapasitas
                 << " (sisa " << (S->info.kapasitas - S->info.tiketTerjual) << ")" << endl;
            S = S->next;
        }
    }
}

void showFilmDanStudio(ListFilm L) {
    // [RELASI PARENT-CHILD]
    /* I.S. : list film L mungkin kosong
       F.S. : seluruh film beserta studionya tercetak ke layar */
    adrFilm F = L.first;
    if (F == NULL) {
        cout << "Data film masih kosong." << endl;
    } else {
        while (F != NULL) {
            cout << "[" << F->info.idFilm << "] " << F->info.judul
                 << " | Genre: " << F->info.genre
                 << " | Durasi: " << F->info.durasi << " menit"
                 << " | Rating: " << F->info.rating << endl;
            showStudio(F->daftarStudio);
            cout << endl;
            F = F->next;
        }
    }
}

void showStudioDariFilm(ListFilm L, string idFilm) {
    // [RELASI PARENT-CHILD]
    /* I.S. : L mungkin kosong
       F.S. : studio milik film idFilm tercetak; jika film tidak ada,
              tercetak pesan bahwa film tidak ditemukan */
    adrFilm F = findFilm(L, idFilm);
    if (F == NULL) {
        cout << "Film dengan ID " << idFilm << " tidak ditemukan." << endl;
    } else {
        cout << "Film: " << F->info.judul << " (" << countStudio(F->daftarStudio)
             << " studio)" << endl;
        showStudio(F->daftarStudio);
    }
}

void cariStudioDiSemuaFilm(ListFilm L, string namaStudio) {
    // [RELASI PARENT-CHILD]
    /* I.S. : L mungkin kosong
       F.S. : seluruh jadwal pada studio bernama namaStudio beserta
              film-nya tercetak; jika tidak ada tercetak pesan */
    adrFilm F = L.first;
    adrStudio S;
    bool ketemu = false;
    while (F != NULL) {
        S = F->daftarStudio.first;
        while (S != NULL) {
            if (S->info.namaStudio == namaStudio) {
                cout << "  " << S->info.namaStudio << " (" << S->info.tipe << ") | Jam " << S->info.jamTayang
                     << " -> " << F->info.judul << " [" << S->info.idStudio << "]" << endl;
                ketemu = true;
            }
            S = S->next;
        }
        F = F->next;
    }
    if (!ketemu) {
        cout << "Tidak ada jadwal untuk " << namaStudio << "." << endl;
    }
}

bool jadwalBentrokLain(ListFilm L, adrStudio diri, string namaStudio, string jamTayang, int durasi) {
    // [RELASI PARENT-CHILD]
    /* I.S. : L mungkin kosong, diri = studio yang sedang diubah (NULL jika
              jadwal baru), jamTayang berformat valid, durasi dalam menit
       F.S. : mengembalikan true jika rentang tayang baru beririsan dengan
              studio LAIN (selain diri) yang bernama sama; rentang tiap
              jadwal = jam mulai sampai jam mulai + durasi filmnya */
    bool bentrok = false;
    int mulaiBaru = jamKeMenit(jamTayang);
    int selesaiBaru = mulaiBaru + durasi;
    int mulai;
    int selesai;
    adrFilm F = L.first;
    adrStudio S;
    while (F != NULL && !bentrok) {
        S = F->daftarStudio.first;
        while (S != NULL && !bentrok) {
            if (S != diri && S->info.namaStudio == namaStudio) {
                mulai = jamKeMenit(S->info.jamTayang);
                selesai = mulai + F->info.durasi;
                if (mulaiBaru < selesai && mulai < selesaiBaru) {
                    bentrok = true;
                }
            }
            S = S->next;
        }
        F = F->next;
    }
    return bentrok;
}

void ubahFilm(ListFilm &L, string idFilm, infotypeFilm baru, int &status) {
    // [PARENT]
    /* I.S. : L mungkin kosong, baru terdefinisi
       F.S. : status = 1 -> data film idFilm diganti dengan baru (ID tetap)
              status = 0 -> film tidak ditemukan */
    adrFilm F = findFilm(L, idFilm);
    if (F == NULL) {
        status = 0;
    } else {
        baru.idFilm = F->info.idFilm;
        F->info = baru;
        status = 1;
    }
}

void ubahJadwalStudio(ListFilm &L, string idFilm, string idStudio, infotypeStudio baru, int &status) {
    // [RELASI PARENT-CHILD]
    /* I.S. : L mungkin kosong, baru terdefinisi
       F.S. : status = 1 -> data studio diganti dengan baru (ID dan tiket
                            terjual tetap)
              status = 0 -> film tidak ditemukan
              status = 2 -> jadwal studio tidak ditemukan
              status = 3 -> rentang tayang baru bentrok dengan jadwal lain
              status = 4 -> kapasitas baru kurang dari tiket yang sudah terjual
              status = 5 -> format jam tayang tidak valid (harus HH:MM) */
    adrFilm F = findFilm(L, idFilm);
    adrStudio S;
    if (F == NULL) {
        status = 0;
    } else {
        S = findStudio(F->daftarStudio, idStudio);
        if (S == NULL) {
            status = 2;
        } else if (jamKeMenit(baru.jamTayang) < 0) {
            status = 5;
        } else if (baru.kapasitas < S->info.tiketTerjual) {
            status = 4;
        } else if (jadwalBentrokLain(L, S, baru.namaStudio, baru.jamTayang, F->info.durasi)) {
            status = 3;
        } else {
            baru.idStudio = S->info.idStudio;
            baru.tiketTerjual = S->info.tiketTerjual;
            S->info = baru;
            status = 1;
        }
    }
}

string buatIdStudio(ListFilm L) {
    // [RELASI PARENT-CHILD]
    /* I.S. : L mungkin kosong
       F.S. : mengembalikan ID jadwal baru berformat "Sxx" (huruf S diikuti
              nomor urut) yang belum dipakai jadwal mana pun di seluruh film:
              angka terbesar yang sudah ada ditambah 1 */
    int maks = 0;
    int angka;
    int i;
    int sisa;
    adrFilm F = L.first;
    adrStudio S;
    string angkaStr = "";
    while (F != NULL) {
        S = F->daftarStudio.first;
        while (S != NULL) {
            angka = 0;
            i = 1;
            while (i < (int)S->info.idStudio.length()) {
                if (S->info.idStudio[i] >= '0' && S->info.idStudio[i] <= '9') {
                    angka = angka * 10 + (S->info.idStudio[i] - '0');
                }
                i++;
            }
            if (angka > maks) {
                maks = angka;
            }
            S = S->next;
        }
        F = F->next;
    }
    sisa = maks + 1;
    while (sisa > 0) {
        angkaStr = string(1, (char)('0' + sisa % 10)) + angkaStr;
        sisa = sisa / 10;
    }
    if (angkaStr.length() < 2) {
        angkaStr = "0" + angkaStr;
    }
    return "S" + angkaStr;
}

adrStudio ambilStudioKe(ListStudio C, int nomor) {
    // [CHILD]
    /* I.S. : list studio C mungkin kosong
       F.S. : mengembalikan alamat studio pada urutan ke-nomor (mulai dari 1);
              NULL jika nomor di luar jangkauan */
    adrStudio S = C.first;
    int i = 1;
    while (S != NULL && i < nomor) {
        S = S->next;
        i++;
    }
    if (nomor < 1) {
        S = NULL;
    }
    return S;
}

void showStudioBernomor(ListStudio C) {
    // [CHILD]
    /* I.S. : list studio C mungkin kosong
       F.S. : seluruh jadwal studio pada C tercetak lengkap dengan nomor urut */
    adrStudio S = C.first;
    int nomor = 1;
    while (S != NULL) {
        cout << "  " << nomor << ". " << S->info.namaStudio << " (" << S->info.tipe << ")"
             << " | Jam: " << S->info.jamTayang
             << " | Harga: " << formatRupiah(S->info.harga)
             << " | Sisa kursi: " << (S->info.kapasitas - S->info.tiketTerjual) << endl;
        S = S->next;
        nomor++;
    }
}

void showDaftarFilm(ListFilm L) {
    // [PARENT]
    /* I.S. : list film L mungkin kosong
       F.S. : daftar ID dan judul seluruh film tercetak; jika kosong,
              tercetak pesan bahwa data film masih kosong */
    adrFilm F = L.first;
    if (F == NULL) {
        cout << "Data film masih kosong." << endl;
    } else {
        cout << "Daftar film:" << endl;
        while (F != NULL) {
            cout << "  [" << F->info.idFilm << "] " << F->info.judul << endl;
            F = F->next;
        }
    }
}

int countFilm(ListFilm L) {
    // [PARENT]
    /* I.S. : L mungkin kosong
       F.S. : mengembalikan jumlah film pada L */
    int n = 0;
    adrFilm F = L.first;
    while (F != NULL) {
        n++;
        F = F->next;
    }
    return n;
}

void batalkanTiket(ListFilm &L, string idFilm, string judulFilm, string idStudio, string namaStudio, string jamTayang, int jumlah, bool &berhasil) {
    // [RELASI PARENT-CHILD]
    /* I.S. : L mungkin kosong, data (film, studio, jam, jumlah) berasal dari
              transaksi yang dibatalkan
       F.S. : jika film dan jadwalnya masih ada dan datanya sama dengan
              transaksi (judul, nama studio, jam), tiket terjual dikurangi
              sebanyak jumlah dan berhasil = true; jika tidak, L tidak
              berubah dan berhasil = false */
    adrFilm F = findFilm(L, idFilm);
    adrStudio S;
    berhasil = false;
    if (F != NULL && F->info.judul == judulFilm) {
        S = findStudio(F->daftarStudio, idStudio);
        if (S != NULL && S->info.namaStudio == namaStudio && S->info.jamTayang == jamTayang) {
            S->info.tiketTerjual = S->info.tiketTerjual - jumlah;
            if (S->info.tiketTerjual < 0) {
                S->info.tiketTerjual = 0;
            }
            berhasil = true;
        }
    }
}

void showFilm(ListFilm L) {
    // [PARENT]
    /* I.S. : list film L mungkin kosong
       F.S. : seluruh film pada L tercetak dalam tabel (tanpa jadwal
              studionya); jika kosong, tercetak pesan */
    adrFilm F = L.first;
    int n = 0;
    if (F == NULL) {
        cout << "Data film masih kosong." << endl;
    } else {
        cout << "Daftar film (show parent):" << endl;
        cout << " " << rataKiri("ID", 5)
             << " | " << rataKiri("JUDUL", 22)
             << " | " << rataKiri("GENRE", 12)
             << " | " << rataKanan("DURASI", 9)
             << " | " << rataKiri("RATING", 6) << endl;
        cout << string(7, '-') << "+" << string(24, '-') << "+" << string(14, '-')
             << "+" << string(11, '-') << "+" << string(7, '-') << endl;
        while (F != NULL) {
            cout << " " << rataKiri(F->info.idFilm, 5)
                 << " | " << rataKiri(F->info.judul, 22)
                 << " | " << rataKiri(F->info.genre, 12)
                 << " | " << rataKanan(intKeString(F->info.durasi) + " menit", 9)
                 << " | " << rataKiri(F->info.rating, 6) << endl;
            n++;
            F = F->next;
        }
        cout << "Total: " << n << " film" << endl;
    }
}

bool nomorStudioValid(int nomor) {
    // [CHILD]
    /* I.S. : nomor terdefinisi
       F.S. : mengembalikan true jika nomor berada pada rentang 1 sampai 10 */
    return (nomor >= 1 && nomor <= 10);
}

string tipeStudioDariNomor(int nomor) {
    // [CHILD]
    /* I.S. : nomor terdefinisi
       F.S. : mengembalikan tipe studio: "Regular" (1-5), "IMAX" (6-7),
              "The Premiere" (8-10), atau "-" jika nomor tidak valid */
    string tipe;
    if (nomor >= 1 && nomor <= 5) {
        tipe = "Regular";
    } else if (nomor >= 6 && nomor <= 7) {
        tipe = "IMAX";
    } else if (nomor >= 8 && nomor <= 10) {
        tipe = "The Premiere";
    } else {
        tipe = "-";
    }
    return tipe;
}

int hargaTipe(string tipe) {
    // [CHILD]
    /* I.S. : tipe terdefinisi
       F.S. : mengembalikan harga tiket untuk tipe studio tersebut
              (Regular 40.000, IMAX 75.000, The Premiere 100.000);
              0 jika tipe tidak dikenal */
    int harga = 0;
    if (tipe == "Regular") {
        harga = 40000;
    } else if (tipe == "IMAX") {
        harga = 75000;
    } else if (tipe == "The Premiere") {
        harga = 100000;
    }
    return harga;
}

int kapasitasTipe(string tipe) {
    // [CHILD]
    /* I.S. : tipe terdefinisi
       F.S. : mengembalikan kapasitas kursi untuk tipe studio tersebut
              (Regular 100, IMAX 120, The Premiere 50); 0 jika tipe tidak dikenal */
    int kapasitas = 0;
    if (tipe == "Regular") {
        kapasitas = 100;
    } else if (tipe == "IMAX") {
        kapasitas = 120;
    } else if (tipe == "The Premiere") {
        kapasitas = 50;
    }
    return kapasitas;
}

void isiDataStudioOtomatis(infotypeStudio &x, int nomor) {
    // [CHILD]
    /* I.S. : nomor berada pada rentang 1 sampai 10
       F.S. : namaStudio, tipe, harga, dan kapasitas pada x terisi otomatis
              sesuai nomor studio */
    x.namaStudio = "Studio " + intKeString(nomor);
    x.tipe = tipeStudioDariNomor(nomor);
    x.harga = hargaTipe(x.tipe);
    x.kapasitas = kapasitasTipe(x.tipe);
}

int hitungJadwalTipe(ListFilm L, string tipe) {
    // [RELASI PARENT-CHILD]
    /* I.S. : L mungkin kosong
       F.S. : mengembalikan jumlah jadwal studio bertipe tipe di seluruh film */
    int n = 0;
    adrFilm F = L.first;
    adrStudio S;
    while (F != NULL) {
        S = F->daftarStudio.first;
        while (S != NULL) {
            if (S->info.tipe == tipe) {
                n++;
            }
            S = S->next;
        }
        F = F->next;
    }
    return n;
}

void showTipeStudio(string judul) {
    // [CHILD]
    /* I.S. : judul terdefinisi
       F.S. : judul dan daftar tipe studio beserta harga dan kapasitasnya
              tercetak */
    cout << judul << endl;
    cout << "  Studio 1-5  : " << rataKiri("Regular", 13) << formatRupiah(hargaTipe("Regular"))
         << " | " << kapasitasTipe("Regular") << " kursi" << endl;
    cout << "  Studio 6-7  : " << rataKiri("IMAX", 13) << formatRupiah(hargaTipe("IMAX"))
         << " | " << kapasitasTipe("IMAX") << " kursi" << endl;
    cout << "  Studio 8-10 : " << rataKiri("The Premiere", 13) << formatRupiah(hargaTipe("The Premiere"))
         << " | " << kapasitasTipe("The Premiere") << " kursi" << endl;
}
