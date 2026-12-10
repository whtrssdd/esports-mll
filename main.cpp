#include "multilist.h"

/* ---------- Menu Parent (Turnamen) ---------- */
void menuTambahTurnamen(listTurnamen &L) {
    int id;
    cout << "ID turnamen: ";
    cin >> id;
    if (findElm(L, id) != Nil) {
        cout << "ID sudah digunakan." << endl;
        return;
    }
    infoTurnamen x;
    x.id = id;
    cout << "Nama turnamen: ";
    cin >> x.nama;
    cout << "Game: ";
    cin >> x.game;
    cout << "Prize pool (Rp): ";
    cin >> x.prizePool;
    insertLast(L, alokasi(x));
    cout << "Turnamen ditambahkan." << endl;
}

void menuCariTurnamen(listTurnamen L) {
    int id;
    cout << "ID turnamen: ";
    cin >> id;
    address P = findElm(L, id);
    if (P == Nil) {
        cout << "Turnamen tidak ditemukan." << endl;
        return;
    }
    cout << "Ditemukan: " << P->info.nama << " | Game: " << P->info.game
         << " | Prize Pool: Rp " << P->info.prizePool
         << " | Pertandingan: " << nbListAnak(P->lanak) << endl;
}

void menuHapusTurnamen(listTurnamen &L) {
    if (ListEmpty(L)) {
        cout << "Daftar turnamen kosong." << endl;
        return;
    }
    int mode;
    cout << "Hapus (1.First 2.Last 3.After 4.ID): ";
    cin >> mode;
    address P = Nil;
    if (mode == 1) {
        delFirst(L, P);
    } else if (mode == 2) {
        delLast(L, P);
    } else if (mode == 3) {
        int idPrec;
        cout << "ID sebelum: ";
        cin >> idPrec;
        address Prec = findElm(L, idPrec);
        delAfter(L, P, Prec);
    } else if (mode == 4) {
        int id;
        cout << "ID turnamen: ";
        cin >> id;
        if (findElm(L, id) != Nil) {
            delP(L, id);
            cout << "Turnamen dihapus." << endl;
        } else {
            cout << "Turnamen tidak ditemukan." << endl;
        }
        return;
    }
    if (P != Nil) {
        delAllAnak(P->lanak);
        dealokasi(P);
        cout << "Turnamen dihapus." << endl;
    } else {
        cout << "Gagal menghapus turnamen." << endl;
    }
}

/* ---------- Menu Child (Pertandingan) ---------- */
void menuTambahPertandingan(listTurnamen L) {
    int idTurnamen;
    cout << "ID turnamen: ";
    cin >> idTurnamen;
    address induk = findElm(L, idTurnamen);
    if (induk == Nil) {
        cout << "Turnamen tidak ditemukan." << endl;
        return;
    }
    int id;
    cout << "ID pertandingan: ";
    cin >> id;
    if (findElmAnak(induk->lanak, id) != Nil) {
        cout << "ID pertandingan sudah ada." << endl;
        return;
    }
    infoPertandingan x;
    x.id = id;
    cout << "Tim A: ";
    cin >> x.timA;
    cout << "Tim B: ";
    cin >> x.timB;
    cout << "Skor tim A: ";
    cin >> x.skorA;
    cout << "Skor tim B: ";
    cin >> x.skorB;
    int st;
    cout << "Status (1.Dijadwalkan 2.Berlangsung 3.Selesai): ";
    cin >> st;
    if (st == 2) {
        x.status = "Berlangsung";
    } else if (st == 3) {
        x.status = "Selesai";
    } else {
        x.status = "Dijadwalkan";
    }
    insertLastAnak(induk->lanak, alokasiAnak(x));
    cout << "Pertandingan ditambahkan." << endl;
}

void menuCariPertandingan(listTurnamen L) {
    int idTurnamen;
    cout << "ID turnamen: ";
    cin >> idTurnamen;
    address induk = findElm(L, idTurnamen);
    if (induk == Nil) {
        cout << "Turnamen tidak ditemukan." << endl;
        return;
    }
    int idMatch;
    cout << "ID pertandingan: ";
    cin >> idMatch;
    addressAnak Q = findElmAnak(induk->lanak, idMatch);
    if (Q == Nil) {
        cout << "Pertandingan tidak ditemukan." << endl;
        return;
    }
    cout << "Ditemukan: [ID " << Q->info.id << "] " << Q->info.timA << " vs " << Q->info.timB
         << " | Skor: " << Q->info.skorA << " - " << Q->info.skorB
         << " | Status: " << Q->info.status << endl;
}

void menuHapusPertandingan(listTurnamen L) {
    int idTurnamen;
    cout << "ID turnamen: ";
    cin >> idTurnamen;
    address induk = findElm(L, idTurnamen);
    if (induk == Nil || ListEmptyAnak(induk->lanak)) {
        cout << "Data tidak ditemukan atau pertandingan kosong." << endl;
        return;
    }
    int mode;
    cout << "Hapus (1.First 2.Last 3.After 4.ID): ";
    cin >> mode;
    addressAnak Q = Nil;
    if (mode == 1) {
        delFirstAnak(induk->lanak, Q);
    } else if (mode == 2) {
        delLastAnak(induk->lanak, Q);
    } else if (mode == 3) {
        int idPrec;
        cout << "ID sebelum: ";
        cin >> idPrec;
        addressAnak Prec = findElmAnak(induk->lanak, idPrec);
        delAfterAnak(induk->lanak, Q, Prec);
    } else if (mode == 4) {
        int id;
        cout << "ID pertandingan: ";
        cin >> id;
        if (findElmAnak(induk->lanak, id) != Nil) {
            delPAnak(induk->lanak, id);
            cout << "Pertandingan dihapus." << endl;
        } else {
            cout << "Pertandingan tidak ditemukan." << endl;
        }
        return;
    }
    if (Q != Nil) {
        dealokasiAnak(Q);
        cout << "Pertandingan dihapus." << endl;
    } else {
        cout << "Gagal menghapus pertandingan." << endl;
    }
}

/* ---------- Pengujian Otomatis ---------- */
void check(bool kondisi, string nama, int &pass, int &fail) {
    if (kondisi) {
        cout << "[PASS] " << nama << endl;
        pass++;
    } else {
        cout << "[FAIL] " << nama << endl;
        fail++;
    }
}

void runTests() {
    listTurnamen T;
    CreateList(T);
    int pass = 0, fail = 0;

    check(ListEmpty(T) && findElm(T, 1) == Nil, "List kosong di awal", pass, fail);

    infoTurnamen a;
    a.id = 1; a.nama = "MPL_S1"; a.game = "MLBB"; a.prizePool = 500000000;
    infoTurnamen b;
    b.id = 2; b.nama = "VCT"; b.game = "Valorant"; b.prizePool = 900000000;
    infoTurnamen c;
    c.id = 3; c.nama = "PMPL"; c.game = "PUBGM"; c.prizePool = 300000000;

    insertLast(T, alokasi(b));
    insertFirst(T, alokasi(a));
    insertAfter(T, alokasi(c), findElm(T, 2));
    check(nbList(T) == 3 && findElm(T, 99) == Nil, "Insert & cari 3 parent", pass, fail);

    address t1 = findElm(T, 1);
    address t2 = findElm(T, 2);
    address t3 = findElm(T, 3);

    infoPertandingan p;
    p.timA = "RRQ"; p.timB = "EVOS"; p.skorA = 2; p.skorB = 1; p.status = "Selesai";
    p.id = 102; insertLastAnak(t1->lanak, alokasiAnak(p));
    p.id = 101; insertFirstAnak(t1->lanak, alokasiAnak(p));
    p.id = 103; insertAfterAnak(t1->lanak, alokasiAnak(p), findElmAnak(t1->lanak, 102));
    p.id = 201; insertLastAnak(t2->lanak, alokasiAnak(p));
    p.id = 301; insertLastAnak(t3->lanak, alokasiAnak(p));
    check(nbListAnak(t1->lanak) + nbListAnak(t2->lanak) + nbListAnak(t3->lanak) == 5,
          "Insert 5 child", pass, fail);

    delPAnak(t1->lanak, 102);
    check(nbListAnak(t1->lanak) == 2 && findElmAnak(t1->lanak, 102) == Nil,
          "Hapus child tengah", pass, fail);

    delP(T, 2);
    check(nbList(T) == 2 && findElm(T, 2) == Nil, "Hapus parent tengah beserta child", pass, fail);

    address hapus;
    delFirst(T, hapus);
    delAllAnak(hapus->lanak);
    dealokasi(hapus);
    delLast(T, hapus);
    delAllAnak(hapus->lanak);
    dealokasi(hapus);
    check(ListEmpty(T), "Hapus parent awal & akhir hingga kosong", pass, fail);

    cout << "Hasil: " << pass << " lulus, " << fail << " gagal." << endl;
}

/* ---------- Program Utama ---------- */
int main() {
    listTurnamen L;
    CreateList(L);
    int pilihan;
    do {
        cout << endl << "=== ESPORTS TOURNAMENT MLL ===" << endl
             << "1. Tambah turnamen" << endl
             << "2. Tampilkan turnamen" << endl
             << "3. Cari turnamen" << endl
             << "4. Hapus turnamen" << endl
             << "5. Tambah pertandingan" << endl
             << "6. Cari pertandingan" << endl
             << "7. Tampilkan pertandingan turnamen" << endl
             << "8. Hapus pertandingan" << endl
             << "9. Tampilkan seluruh MLL" << endl
             << "10. Pengujian otomatis" << endl
             << "0. Keluar" << endl;
        cout << "Pilih: ";
        cin >> pilihan;

        switch (pilihan) {
            case 1:  menuTambahTurnamen(L); break;
            case 2:  printParent(L); break;
            case 3:  menuCariTurnamen(L); break;
            case 4:  menuHapusTurnamen(L); break;
            case 5:  menuTambahPertandingan(L); break;
            case 6:  menuCariPertandingan(L); break;
            case 7: {
                int id;
                cout << "ID turnamen: ";
                cin >> id;
                address P = findElm(L, id);
                if (P == Nil) {
                    cout << "Turnamen tidak ditemukan." << endl;
                } else {
                    printInfoAnak(P->lanak);
                }
                break;
            }
            case 8:  menuHapusPertandingan(L); break;
            case 9:  printInfo(L); break;
            case 10: runTests(); break;
            case 0:  cout << "Selesai." << endl; break;
            default: cout << "Pilihan tidak valid." << endl; break;
        }
    } while (pilihan != 0);

    delAll(L);
    return 0;
}
