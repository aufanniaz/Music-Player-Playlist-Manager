#include "Playlist.h"

using namespace std;

string bacaTeks(string pesan) {
    string s;
    cout << pesan;
    getline(cin >> ws, s);
    return s;
}

int bacaAngka(string pesan) {
    string s = bacaTeks(pesan);
    int panjang = s.length();
    if (panjang == 0) {
        return 0;
    }
    if (panjang > 6) {
        return -1;
    }
    int hasil = 0;
    for (int i = 0; i < panjang; i++) {
        if (s[i] < '0' || s[i] > '9') {
            return -1;
        }
        hasil = hasil * 10 + (s[i] - '0');
    }
    return hasil;
}

void isiDataContoh(ListPlaylist &L) {
    adrPlaylist santai = createElemenPlaylist("P01", "Santai", "Lagu buat rebahan");
    adrPlaylist gym = createElemenPlaylist("P02", "Gym", "Semangat olahraga");
    adrPlaylist belajar = createElemenPlaylist("P03", "Belajar", "Fokus ngerjain tugas");
    insertLastPlaylist(L, santai);
    insertLastPlaylist(L, gym);
    insertLastPlaylist(L, belajar);

    insertLastLagu(santai, createElemenLagu("L01", "Sunset Drive", "Chill Band", 200));
    insertLastLagu(santai, createElemenLagu("L02", "Lazy Sunday", "Mellow", 245));
    insertLastLagu(santai, createElemenLagu("L03", "Ocean Breeze", "Chill Band", 187));
    insertLastLagu(gym, createElemenLagu("L04", "Run Faster", "Beat Squad", 210));
    insertLastLagu(gym, createElemenLagu("L05", "Iron Will", "Beat Squad", 195));
}

void hapusSemuaPlaylist(ListPlaylist &L) {
    adrPlaylist p;
    while (!isEmptyPlaylist(L)) {
        deletePlaylist(L, L.first->info.id, p);
        delete p;
    }
}

adrPlaylist pilihPlaylist(ListPlaylist L) {
    string id = bacaTeks("ID playlist : ");
    adrPlaylist p = searchPlaylist(L, id);
    if (p == nullptr) {
        cout << "ID playlist tidak valid. Playlist tidak ditemukan." << endl;
    }
    return p;
}

void tambahPlaylist(ListPlaylist &L, int mode) {
    string id = bacaTeks("ID playlist   : ");
    if (searchPlaylist(L, id) != nullptr) {
        cout << "ID sudah dipakai." << endl;
        return;
    }
    string nama = bacaTeks("Nama playlist : ");
    string deskripsi = bacaTeks("Deskripsi     : ");
    adrPlaylist p = createElemenPlaylist(id, nama, deskripsi);

    if (mode == 1) {
        insertLastPlaylist(L, p);
        cout << "Playlist berhasil ditambahkan." << endl;
    } else if (mode == 2) {
        insertFirstPlaylist(L, p);
        cout << "Playlist berhasil ditambahkan." << endl;
    } else {
        string idAcuan = bacaTeks("Sisipkan setelah ID : ");
        adrPlaylist prec = searchPlaylist(L, idAcuan);
        if (prec != nullptr) {
            insertAfterPlaylist(L, prec, p);
            cout << "Playlist berhasil ditambahkan." << endl;
        } else {
            cout << "ID acuan tidak valid. Playlist acuan tidak ditemukan." << endl;
            delete p;
        }
    }
}

void hapusPlaylist(ListPlaylist &L) {
    string id = bacaTeks("ID playlist yang dihapus : ");
    adrPlaylist p;
    deletePlaylist(L, id, p);
    if (p != nullptr) {
        delete p;
        cout << "Playlist beserta lagunya dihapus." << endl;
    } else {
        cout << "ID playlist tidak valid. Playlist tidak ditemukan." << endl;
    }
}

void cariPlaylist(ListPlaylist L) {
    string nama = bacaTeks("Nama playlist : ");
    adrPlaylist p = searchPlaylistNama(L, nama);
    if (p != nullptr) {
        cout << "Ditemukan: [" << p->info.id << "] " << p->info.nama << endl;
        displayLagu(p);
    } else {
        cout << "Nama playlist tidak valid. Playlist tidak ditemukan." << endl;
    }
}

void menuPlaylist(ListPlaylist &L) {
    int pilihan = -1;
    while (pilihan != 0) {
        cout << endl << "--- KELOLA PLAYLIST ---" << endl;
        cout << "1. Tambah playlist di akhir" << endl;
        cout << "2. Tambah playlist di awal" << endl;
        cout << "3. Tambah playlist setelah playlist tertentu" << endl;
        cout << "4. Hapus playlist" << endl;
        cout << "5. Cari playlist" << endl;
        cout << "0. Kembali" << endl;
        pilihan = bacaAngka("Pilih : ");

        if (pilihan >= 1 && pilihan <= 3) {
            tambahPlaylist(L, pilihan);
        } else if (pilihan == 4) {
            hapusPlaylist(L);
        } else if (pilihan == 5) {
            cariPlaylist(L);
        } else if (pilihan != 0) {
            cout << "Menu tidak valid. Pilih angka sesuai daftar menu." << endl;
        }
    }
}

void tambahLagu(ListPlaylist &L, int mode) {
    adrPlaylist p = pilihPlaylist(L);
    if (p == nullptr) {
        return;
    }
    string id = bacaTeks("ID lagu : ");
    if (searchLagu(p, id) != nullptr) {
        cout << "ID lagu sudah ada di playlist ini." << endl;
        return;
    }
    string judul = bacaTeks("Judul   : ");
    string artis = bacaTeks("Artis   : ");
    int durasi = bacaAngka("Durasi (detik) : ");
    if (durasi < 1) {
        cout << "Durasi harus berupa angka lebih dari 0." << endl;
        return;
    }
    adrLagu q = createElemenLagu(id, judul, artis, durasi);

    if (mode == 1) {
        insertLastLagu(p, q);
        cout << "Lagu berhasil ditambahkan ke " << p->info.nama << "." << endl;
    } else if (mode == 2) {
        insertFirstLagu(p, q);
        cout << "Lagu berhasil ditambahkan ke " << p->info.nama << "." << endl;
    } else {
        string idAcuan = bacaTeks("Sisipkan setelah ID lagu : ");
        adrLagu prec = searchLagu(p, idAcuan);
        if (prec != nullptr) {
            insertAfterLagu(p, prec, q);
            cout << "Lagu berhasil ditambahkan ke " << p->info.nama << "." << endl;
        } else {
            cout << "ID lagu acuan tidak valid. Lagu acuan tidak ditemukan." << endl;
            delete q;
        }
    }
}

void hapusLagu(ListPlaylist &L) {
    adrPlaylist p = pilihPlaylist(L);
    if (p == nullptr) {
        return;
    }
    string id = bacaTeks("ID lagu yang dihapus : ");
    adrLagu q;
    deleteLagu(p, id, q);
    if (q != nullptr) {
        delete q;
        cout << "Lagu dihapus." << endl;
    } else {
        cout << "ID lagu tidak valid. Lagu tidak ditemukan." << endl;
    }
}

void cariLagu(ListPlaylist L) {
    adrPlaylist p = pilihPlaylist(L);
    if (p == nullptr) {
        return;
    }
    string judul = bacaTeks("Judul lagu : ");
    adrLagu q = searchLaguJudul(p, judul);
    if (q != nullptr) {
        cout << "Ditemukan: " << q->info.judul << " - " << q->info.artis << " (";
        displayDurasi(q->info.durasi);
        cout << ")" << endl;
    } else {
        cout << "Judul lagu tidak valid. Lagu tidak ditemukan." << endl;
    }
}

void menuLagu(ListPlaylist &L) {
    int pilihan = -1;
    while (pilihan != 0) {
        cout << endl << "--- KELOLA LAGU ---" << endl;
        cout << "1. Tambah lagu di akhir" << endl;
        cout << "2. Tambah lagu di awal" << endl;
        cout << "3. Tambah lagu setelah lagu tertentu" << endl;
        cout << "4. Hapus lagu" << endl;
        cout << "5. Cari lagu di satu playlist" << endl;
        cout << "6. Cari lagu di semua playlist" << endl;
        cout << "0. Kembali" << endl;
        pilihan = bacaAngka("Pilih : ");

        if (pilihan >= 1 && pilihan <= 3) {
            tambahLagu(L, pilihan);
        } else if (pilihan == 4) {
            hapusLagu(L);
        } else if (pilihan == 5) {
            cariLagu(L);
        } else if (pilihan == 6) {
            searchLaguSemuaPlaylist(L, bacaTeks("Judul atau artis : "));
        } else if (pilihan != 0) {
            cout << "Menu tidak valid. Pilih angka sesuai daftar menu." << endl;
        }
    }
}

void tampilLaguPlaylist(ListPlaylist L) {
    adrPlaylist p = pilihPlaylist(L);
    if (p != nullptr) {
        cout << "Playlist " << p->info.nama << ":" << endl;
        displayLagu(p);
    }
}

void putarPlaylist(ListPlaylist L) {
    adrPlaylist p = pilihPlaylist(L);
    if (p == nullptr) {
        return;
    }
    if (isEmptyLagu(p)) {
        cout << "Playlist kosong, tidak ada lagu untuk diputar." << endl;
        return;
    }
    adrLagu q = p->firstLagu;
    string perintah = "";
    while (perintah != "s") {
        cout << endl << ">> Sedang diputar: " << q->info.judul << " - "
             << q->info.artis << " (";
        displayDurasi(q->info.durasi);
        cout << ")" << endl;
        perintah = bacaTeks("[n] Next  [p] Prev  [s] Stop : ");
        if (perintah == "n") {
            if (q->next != nullptr) {
                q = q->next;
            } else {
                q = p->firstLagu;
            }
        } else if (perintah == "p") {
            if (q->prev != nullptr) {
                q = q->prev;
            } else {
                while (q->next != nullptr) {
                    q = q->next;
                }
            }
        } else if (perintah == "") {
            perintah = "s";
        } else if (perintah != "s") {
            cout << "Perintah tidak dikenal." << endl;
        }
    }
    cout << "Pemutaran dihentikan." << endl;
}

void tampilStatistik(ListPlaylist L) {
    if (isEmptyPlaylist(L)) {
        cout << "Belum ada playlist." << endl;
        return;
    }
    cout << endl << "--- STATISTIK ---" << endl;
    cout << "Jumlah playlist : " << countPlaylist(L) << endl;
    adrPlaylist p = L.first;
    while (p != nullptr) {
        cout << "- " << p->info.nama << ": " << countLagu(p) << " lagu, ";
        displayDurasi(totalDurasi(p));
        cout << endl;
        if (!isEmptyLagu(p)) {
            adrLagu terpanjang = laguTerpanjang(p);
            cout << "  Lagu terpanjang: " << terpanjang->info.judul << " (";
            displayDurasi(terpanjang->info.durasi);
            cout << ")" << endl;
        }
        p = p->next;
    }
    adrPlaylist terbanyak = playlistTerbanyak(L);
    adrPlaylist tersedikit = playlistTersedikit(L);
    cout << "Lagu terbanyak  : " << terbanyak->info.nama
         << " (" << countLagu(terbanyak) << ")" << endl;
    cout << "Lagu tersedikit : " << tersedikit->info.nama
         << " (" << countLagu(tersedikit) << ")" << endl;
}

void tampilMenuUtama() {
    cout << endl << "===== MUSIC PLAYER & PLAYLIST MANAGER =====" << endl;
    cout << "1. Kelola Playlist" << endl;
    cout << "2. Kelola Lagu" << endl;
    cout << "3. Tampilkan Semua Playlist dan Lagu" << endl;
    cout << "4. Tampilkan Lagu dari Satu Playlist" << endl;
    cout << "5. Putar Playlist" << endl;
    cout << "6. Statistik" << endl;
    cout << "0. Keluar" << endl;
}

int main() {
    ListPlaylist L;
    createListPlaylist(L);
    isiDataContoh(L);

    int pilihan = -1;
    while (pilihan != 0) {
        tampilMenuUtama();
        pilihan = bacaAngka("Pilih : ");

        if (pilihan == 1) {
            menuPlaylist(L);
        } else if (pilihan == 2) {
            menuLagu(L);
        } else if (pilihan == 3) {
            displayList(L);
        } else if (pilihan == 4) {
            tampilLaguPlaylist(L);
        } else if (pilihan == 5) {
            putarPlaylist(L);
        } else if (pilihan == 6) {
            tampilStatistik(L);
        } else if (pilihan == 0) {
            cout << "Terima kasih!" << endl;
        } else {
            cout << "Menu tidak valid. Pilih angka sesuai daftar menu." << endl;
        }
    }

    hapusSemuaPlaylist(L);
    return 0;
}
