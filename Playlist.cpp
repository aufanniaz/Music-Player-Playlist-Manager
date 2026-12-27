#include <iostream>
#include "Playlist.h"

using namespace std;

void createListPlaylist(ListPlaylist &L) {
    L.first = nullptr;
}

bool isEmptyPlaylist(ListPlaylist L) {
    return L.first == nullptr;
}

bool isEmptyLagu(adrPlaylist p) {
    return p->firstLagu == nullptr;
}

adrPlaylist createElemenPlaylist(string id, string nama, string deskripsi) {
    adrPlaylist p = new elemenPlaylist;
    p->info.id = id;
    p->info.nama = nama;
    p->info.deskripsi = deskripsi;
    p->next = nullptr;
    p->firstLagu = nullptr;
    return p;
}

adrLagu createElemenLagu(string id, string judul, string artis, int durasi) {
    adrLagu q = new elemenLagu;
    q->info.id = id;
    q->info.judul = judul;
    q->info.artis = artis;
    q->info.durasi = durasi;
    q->next = nullptr;
    q->prev = nullptr;
    return q;
}

void insertFirstPlaylist(ListPlaylist &L, adrPlaylist p) {
    p->next = L.first;
    L.first = p;
}

void insertLastPlaylist(ListPlaylist &L, adrPlaylist p) {
    if (isEmptyPlaylist(L)) {
        L.first = p;
    } else {
        adrPlaylist r = L.first;
        while (r->next != nullptr) {
            r = r->next;
        }
        r->next = p;
    }
}

void insertAfterPlaylist(ListPlaylist &L, adrPlaylist prec, adrPlaylist p) {
    p->next = prec->next;
    prec->next = p;
}

void deletePlaylist(ListPlaylist &L, string id, adrPlaylist &p) {
    p = searchPlaylist(L, id);
    if (p != nullptr) {
        while (p->firstLagu != nullptr) {
            adrLagu q = p->firstLagu;
            p->firstLagu = q->next;
            delete q;
        }
        if (p == L.first) {
            L.first = p->next;
        } else {
            adrPlaylist r = L.first;
            while (r->next != p) {
                r = r->next;
            }
            r->next = p->next;
        }
        p->next = nullptr;
    }
}

adrPlaylist searchPlaylist(ListPlaylist L, string id) {
    adrPlaylist p = L.first;
    while (p != nullptr && p->info.id != id) {
        p = p->next;
    }
    return p;
}

adrPlaylist searchPlaylistNama(ListPlaylist L, string nama) {
    adrPlaylist p = L.first;
    while (p != nullptr && p->info.nama != nama) {
        p = p->next;
    }
    return p;
}

void insertFirstLagu(adrPlaylist &p, adrLagu q) {
    if (isEmptyLagu(p)) {
        p->firstLagu = q;
    } else {
        q->next = p->firstLagu;
        p->firstLagu->prev = q;
        p->firstLagu = q;
    }
}

void insertLastLagu(adrPlaylist &p, adrLagu q) {
    if (isEmptyLagu(p)) {
        p->firstLagu = q;
    } else {
        adrLagu r = p->firstLagu;
        while (r->next != nullptr) {
            r = r->next;
        }
        q->prev = r;
        r->next = q;
    }
}

void insertAfterLagu(adrPlaylist &p, adrLagu prec, adrLagu q) {
    q->next = prec->next;
    q->prev = prec;
    if (prec->next != nullptr) {
        prec->next->prev = q;
    }
    prec->next = q;
}

void deleteLagu(adrPlaylist &p, string id, adrLagu &q) {
    q = searchLagu(p, id);
    if (q != nullptr) {
        if (q == p->firstLagu) {
            p->firstLagu = q->next;
            if (p->firstLagu != nullptr) {
                p->firstLagu->prev = nullptr;
            }
        } else {
            q->prev->next = q->next;
            if (q->next != nullptr) {
                q->next->prev = q->prev;
            }
        }
        q->next = nullptr;
        q->prev = nullptr;
    }
}

adrLagu searchLagu(adrPlaylist p, string id) {
    adrLagu q = p->firstLagu;
    while (q != nullptr && q->info.id != id) {
        q = q->next;
    }
    return q;
}

adrLagu searchLaguJudul(adrPlaylist p, string judul) {
    adrLagu q = p->firstLagu;
    while (q != nullptr && q->info.judul != judul) {
        q = q->next;
    }
    return q;
}

void searchLaguSemuaPlaylist(ListPlaylist L, string kata) {
    bool ditemukan = false;
    adrPlaylist p = L.first;
    while (p != nullptr) {
        adrLagu q = p->firstLagu;
        while (q != nullptr) {
            if (q->info.judul == kata || q->info.artis == kata) {
                cout << "  [" << p->info.nama << "] " << q->info.id << " | "
                     << q->info.judul << " - " << q->info.artis << " (";
                displayDurasi(q->info.durasi);
                cout << ")" << endl;
                ditemukan = true;
            }
            q = q->next;
        }
        p = p->next;
    }
    if (!ditemukan) {
        cout << "  Lagu tidak ditemukan." << endl;
    }
}

void displayDurasi(int detik) {
    int menit = detik / 60;
    int sisa = detik % 60;
    cout << menit << ":";
    if (sisa < 10) {
        cout << "0";
    }
    cout << sisa;
}

void displayLagu(adrPlaylist p) {
    if (isEmptyLagu(p)) {
        cout << "    (belum ada lagu)" << endl;
        return;
    }
    int no = 1;
    adrLagu q = p->firstLagu;
    while (q != nullptr) {
        cout << "    " << no << ". [" << q->info.id << "] " << q->info.judul
             << " - " << q->info.artis << " (";
        displayDurasi(q->info.durasi);
        cout << ")" << endl;
        no++;
        q = q->next;
    }
}

void displayList(ListPlaylist L) {
    if (isEmptyPlaylist(L)) {
        cout << "Belum ada playlist." << endl;
        return;
    }
    adrPlaylist p = L.first;
    while (p != nullptr) {
        cout << endl << "Playlist [" << p->info.id << "] " << p->info.nama
             << " - " << p->info.deskripsi << endl;
        cout << "  Jumlah lagu: " << countLagu(p) << " | Total durasi: ";
        displayDurasi(totalDurasi(p));
        cout << endl;
        displayLagu(p);
        p = p->next;
    }
}

int countPlaylist(ListPlaylist L) {
    int jumlah = 0;
    adrPlaylist p = L.first;
    while (p != nullptr) {
        jumlah++;
        p = p->next;
    }
    return jumlah;
}

int countLagu(adrPlaylist p) {
    int jumlah = 0;
    adrLagu q = p->firstLagu;
    while (q != nullptr) {
        jumlah++;
        q = q->next;
    }
    return jumlah;
}

int totalDurasi(adrPlaylist p) {
    int total = 0;
    adrLagu q = p->firstLagu;
    while (q != nullptr) {
        total = total + q->info.durasi;
        q = q->next;
    }
    return total;
}

adrPlaylist playlistTerbanyak(ListPlaylist L) {
    adrPlaylist hasil = L.first;
    adrPlaylist p = L.first;
    while (p != nullptr) {
        if (countLagu(p) > countLagu(hasil)) {
            hasil = p;
        }
        p = p->next;
    }
    return hasil;
}

adrPlaylist playlistTersedikit(ListPlaylist L) {
    adrPlaylist hasil = L.first;
    adrPlaylist p = L.first;
    while (p != nullptr) {
        if (countLagu(p) < countLagu(hasil)) {
            hasil = p;
        }
        p = p->next;
    }
    return hasil;
}

adrLagu laguTerpanjang(adrPlaylist p) {
    adrLagu hasil = p->firstLagu;
    adrLagu q = p->firstLagu;
    while (q != nullptr) {
        if (q->info.durasi > hasil->info.durasi) {
            hasil = q;
        }
        q = q->next;
    }
    return hasil;
}
