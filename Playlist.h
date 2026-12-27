#ifndef PLAYLIST_H_INCLUDED
#define PLAYLIST_H_INCLUDED

#include <iostream>
#include <string>
using namespace std;

struct elemenPlaylist;
struct elemenLagu;

typedef elemenPlaylist *adrPlaylist;
typedef elemenLagu *adrLagu;

struct Playlist {
    string id;
    string nama;
    string deskripsi;
};

struct Lagu {
    string id;
    string judul;
    string artis;
    int durasi;
};

struct elemenLagu {
    Lagu info;
    adrLagu next;
    adrLagu prev;
};

struct elemenPlaylist {
    Playlist info;
    adrPlaylist next;
    adrLagu firstLagu;
};

struct ListPlaylist {
    adrPlaylist first;
};

void createListPlaylist(ListPlaylist &L);
bool isEmptyPlaylist(ListPlaylist L);
bool isEmptyLagu(adrPlaylist p);
adrPlaylist createElemenPlaylist(string id, string nama, string deskripsi);
adrLagu createElemenLagu(string id, string judul, string artis, int durasi);

void insertFirstPlaylist(ListPlaylist &L, adrPlaylist p);
void insertLastPlaylist(ListPlaylist &L, adrPlaylist p);
void insertAfterPlaylist(ListPlaylist &L, adrPlaylist prec, adrPlaylist p);
void deletePlaylist(ListPlaylist &L, string id, adrPlaylist &p);
adrPlaylist searchPlaylist(ListPlaylist L, string id);
adrPlaylist searchPlaylistNama(ListPlaylist L, string nama);

void insertFirstLagu(adrPlaylist &p, adrLagu q);
void insertLastLagu(adrPlaylist &p, adrLagu q);
void insertAfterLagu(adrPlaylist &p, adrLagu prec, adrLagu q);
void deleteLagu(adrPlaylist &p, string id, adrLagu &q);
adrLagu searchLagu(adrPlaylist p, string id);
adrLagu searchLaguJudul(adrPlaylist p, string judul);
void searchLaguSemuaPlaylist(ListPlaylist L, string kata);

void displayDurasi(int detik);
void displayLagu(adrPlaylist p);
void displayList(ListPlaylist L);

int countPlaylist(ListPlaylist L);
int countLagu(adrPlaylist p);
int totalDurasi(adrPlaylist p);
adrPlaylist playlistTerbanyak(ListPlaylist L);
adrPlaylist playlistTersedikit(ListPlaylist L);
adrLagu laguTerpanjang(adrPlaylist p);

#endif
