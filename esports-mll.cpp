#include "multilist.h"

/* ---------- Pengecekan & Inisialisasi List ---------- */
bool ListEmpty(listTurnamen L) {
    return L.first == Nil;
}

bool ListEmptyAnak(listPertandingan L) {
    return L.first == Nil;
}

void CreateList(listTurnamen &L) {
    L.first = Nil;
    L.last = Nil;
}

void CreateListAnak(listPertandingan &L) {
    L.first = Nil;
    L.last = Nil;
}

/* ---------- Manajemen Memori ---------- */
address alokasi(infoTurnamen x) {
    address P = new elemenTurnamen;
    P->info = x;
    P->next = Nil;
    P->prev = Nil;
    CreateListAnak(P->lanak);
    return P;
}

void dealokasi(address P) {
    delete P;
}

addressAnak alokasiAnak(infoPertandingan x) {
    addressAnak P = new elemenPertandingan;
    P->info = x;
    P->next = Nil;
    P->prev = Nil;
    return P;
}

void dealokasiAnak(addressAnak P) {
    delete P;
}

/* ---------- Pencarian Elemen ---------- */
address findElm(listTurnamen L, int id) {
    address P = L.first;
    while (P != Nil && P->info.id != id) {
        P = P->next;
    }
    return P;
}

addressAnak findElmAnak(listPertandingan L, int id) {
    addressAnak P = L.first;
    while (P != Nil && P->info.id != id) {
        P = P->next;
    }
    return P;
}

/* ---------- Penambahan Elemen Parent (Turnamen) ---------- */
void insertFirst(listTurnamen &L, address P) {
    if (ListEmpty(L)) {
        L.first = P;
        L.last = P;
    } else {
        P->next = L.first;
        L.first->prev = P;
        L.first = P;
    }
}

void insertAfter(listTurnamen &L, address P, address Prec) {
    if (Prec == Nil) {
        return;
    }
    P->next = Prec->next;
    P->prev = Prec;
    if (Prec->next != Nil) {
        Prec->next->prev = P;
    } else {
        L.last = P;
    }
    Prec->next = P;
}

void insertLast(listTurnamen &L, address P) {
    if (ListEmpty(L)) {
        L.first = P;
        L.last = P;
    } else {
        P->prev = L.last;
        L.last->next = P;
        L.last = P;
    }
}

/* ---------- Penambahan Elemen Child (Pertandingan) ---------- */
void insertFirstAnak(listPertandingan &L, addressAnak P) {
    if (ListEmptyAnak(L)) {
        L.first = P;
        L.last = P;
    } else {
        P->next = L.first;
        L.first->prev = P;
        L.first = P;
    }
}

void insertAfterAnak(listPertandingan &L, addressAnak P, addressAnak Prec) {
    if (Prec == Nil) {
        return;
    }
    P->next = Prec->next;
    P->prev = Prec;
    if (Prec->next != Nil) {
        Prec->next->prev = P;
    } else {
        L.last = P;
    }
    Prec->next = P;
}

void insertLastAnak(listPertandingan &L, addressAnak P) {
    if (ListEmptyAnak(L)) {
        L.first = P;
        L.last = P;
    } else {
        P->prev = L.last;
        L.last->next = P;
        L.last = P;
    }
}

/* ---------- Penghapusan Elemen Parent (Turnamen) ---------- */
void delFirst(listTurnamen &L, address &P) {
    if (ListEmpty(L)) {
        P = Nil;
        return;
    }
    P = L.first;
    if (L.first == L.last) {
        L.first = Nil;
        L.last = Nil;
    } else {
        L.first = P->next;
        L.first->prev = Nil;
    }
    P->next = Nil;
    P->prev = Nil;
}

void delLast(listTurnamen &L, address &P) {
    if (ListEmpty(L)) {
        P = Nil;
        return;
    }
    P = L.last;
    if (L.first == L.last) {
        L.first = Nil;
        L.last = Nil;
    } else {
        L.last = P->prev;
        L.last->next = Nil;
    }
    P->next = Nil;
    P->prev = Nil;
}

void delAfter(listTurnamen &L, address &P, address Prec) {
    if (Prec == Nil || Prec->next == Nil) {
        P = Nil;
        return;
    }
    P = Prec->next;
    Prec->next = P->next;
    if (P->next != Nil) {
        P->next->prev = Prec;
    } else {
        L.last = Prec;
    }
    P->next = Nil;
    P->prev = Nil;
}

void delP(listTurnamen &L, int id) {
    address P = findElm(L, id);
    if (P == Nil) {
        return;
    }
    address hapus;
    if (P == L.first) {
        delFirst(L, hapus);
    } else if (P == L.last) {
        delLast(L, hapus);
    } else {
        delAfter(L, hapus, P->prev);
    }
    delAllAnak(hapus->lanak);
    dealokasi(hapus);
}

/* ---------- Penghapusan Elemen Child (Pertandingan) ---------- */
void delFirstAnak(listPertandingan &L, addressAnak &P) {
    if (ListEmptyAnak(L)) {
        P = Nil;
        return;
    }
    P = L.first;
    if (L.first == L.last) {
        L.first = Nil;
        L.last = Nil;
    } else {
        L.first = P->next;
        L.first->prev = Nil;
    }
    P->next = Nil;
    P->prev = Nil;
}

void delLastAnak(listPertandingan &L, addressAnak &P) {
    if (ListEmptyAnak(L)) {
        P = Nil;
        return;
    }
    P = L.last;
    if (L.first == L.last) {
        L.first = Nil;
        L.last = Nil;
    } else {
        L.last = P->prev;
        L.last->next = Nil;
    }
    P->next = Nil;
    P->prev = Nil;
}

void delAfterAnak(listPertandingan &L, addressAnak &P, addressAnak Prec) {
    if (Prec == Nil || Prec->next == Nil) {
        P = Nil;
        return;
    }
    P = Prec->next;
    Prec->next = P->next;
    if (P->next != Nil) {
        P->next->prev = Prec;
    } else {
        L.last = Prec;
    }
    P->next = Nil;
    P->prev = Nil;
}

void delPAnak(listPertandingan &L, int id) {
    addressAnak P = findElmAnak(L, id);
    if (P == Nil) {
        return;
    }
    addressAnak hapus;
    if (P == L.first) {
        delFirstAnak(L, hapus);
    } else if (P == L.last) {
        delLastAnak(L, hapus);
    } else {
        delAfterAnak(L, hapus, P->prev);
    }
    dealokasiAnak(hapus);
}

/* ---------- Tampilan & Utilitas ---------- */
void printParent(listTurnamen L) {
    if (ListEmpty(L)) {
        cout << "Daftar turnamen kosong." << endl;
        return;
    }
    address P = L.first;
    while (P != Nil) {
        cout << "ID: " << P->info.id
             << " | Nama: " << P->info.nama
             << " | Game: " << P->info.game
             << " | Prize Pool: Rp " << P->info.prizePool << endl;
        P = P->next;
    }
}

void printInfoAnak(listPertandingan L) {
    if (ListEmptyAnak(L)) {
        cout << "    (belum ada pertandingan)" << endl;
        return;
    }
    addressAnak Q = L.first;
    while (Q != Nil) {
        cout << "    [ID " << Q->info.id << "] " << Q->info.timA << " vs " << Q->info.timB
             << " | Skor: " << Q->info.skorA << " - " << Q->info.skorB
             << " | Status: " << Q->info.status << endl;
        Q = Q->next;
    }
}

void printInfo(listTurnamen L) {
    if (ListEmpty(L)) {
        cout << "Struktur kosong." << endl;
        return;
    }
    address P = L.first;
    while (P != Nil) {
        cout << "[TURNAMEN] ID " << P->info.id << " - " << P->info.nama
             << " (" << P->info.game << ", Rp " << P->info.prizePool << ")" << endl;
        printInfoAnak(P->lanak);
        P = P->next;
    }
}

int nbList(listTurnamen L) {
    int n = 0;
    address P = L.first;
    while (P != Nil) {
        n++;
        P = P->next;
    }
    return n;
}

int nbListAnak(listPertandingan L) {
    int n = 0;
    addressAnak Q = L.first;
    while (Q != Nil) {
        n++;
        Q = Q->next;
    }
    return n;
}

void delAllAnak(listPertandingan &L) {
    addressAnak Q;
    while (!ListEmptyAnak(L)) {
        delFirstAnak(L, Q);
        dealokasiAnak(Q);
    }
}

void delAll(listTurnamen &L) {
    address P;
    while (!ListEmpty(L)) {
        delFirst(L, P);
        delAllAnak(P->lanak);
        dealokasi(P);
    }
}
