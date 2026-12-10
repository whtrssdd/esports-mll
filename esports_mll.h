#ifndef MULTILIST_H_INCLUDED
#define MULTILIST_H_INCLUDED

#include <iostream>
#include <string>
using namespace std;

#define Nil NULL

/* ---------- Definisi Tipe & Struktur ADT ---------- */
typedef struct elemenTurnamen *address;
typedef struct elemenPertandingan *addressAnak;

struct infoTurnamen {
    int id;
    string nama;
    string game;
    long long prizePool;
};

struct infoPertandingan {
    int id;
    string timA;
    string timB;
    int skorA;
    int skorB;
    string status;
};

struct elemenPertandingan {
    infoPertandingan info;
    addressAnak next;
    addressAnak prev;
};

struct listPertandingan {
    addressAnak first;
    addressAnak last;
};

struct elemenTurnamen {
    infoTurnamen info;
    listPertandingan lanak;
    address next;
    address prev;
};

struct listTurnamen {
    address first;
    address last;
};

/* ---------- Pengecekan & Inisialisasi List ---------- */
bool ListEmpty(listTurnamen L);
bool ListEmptyAnak(listPertandingan L);
void CreateList(listTurnamen &L);
void CreateListAnak(listPertandingan &L);

/* ---------- Manajemen Memori ---------- */
address alokasi(infoTurnamen x);
void dealokasi(address P);
addressAnak alokasiAnak(infoPertandingan x);
void dealokasiAnak(addressAnak P);

/* ---------- Pencarian Elemen ---------- */
address findElm(listTurnamen L, int id);
addressAnak findElmAnak(listPertandingan L, int id);

/* ---------- Penambahan Elemen Parent (Turnamen) ---------- */
void insertFirst(listTurnamen &L, address P);
void insertAfter(listTurnamen &L, address P, address Prec);
void insertLast(listTurnamen &L, address P);

/* ---------- Penambahan Elemen Child (Pertandingan) ---------- */
void insertFirstAnak(listPertandingan &L, addressAnak P);
void insertAfterAnak(listPertandingan &L, addressAnak P, addressAnak Prec);
void insertLastAnak(listPertandingan &L, addressAnak P);

/* ---------- Penghapusan Elemen Parent (Turnamen) ---------- */
void delFirst(listTurnamen &L, address &P);
void delLast(listTurnamen &L, address &P);
void delAfter(listTurnamen &L, address &P, address Prec);
void delP(listTurnamen &L, int id);

/* ---------- Penghapusan Elemen Child (Pertandingan) ---------- */
void delFirstAnak(listPertandingan &L, addressAnak &P);
void delLastAnak(listPertandingan &L, addressAnak &P);
void delAfterAnak(listPertandingan &L, addressAnak &P, addressAnak Prec);
void delPAnak(listPertandingan &L, int id);

/* ---------- Tampilan & Utilitas ---------- */
void printParent(listTurnamen L);
void printInfoAnak(listPertandingan L);
void printInfo(listTurnamen L);
int nbList(listTurnamen L);
int nbListAnak(listPertandingan L);
void delAllAnak(listPertandingan &L);
void delAll(listTurnamen &L);

#endif
