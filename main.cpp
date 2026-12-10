#include "multilist.h"

/* ---------- Helper Input ---------- */
int readInt(string prompt) {
    int x;
    cout << prompt;
    while (!(cin >> x)) {
        cin.clear();
        cin.ignore(1000, '\n');
        cout << "Input harus angka: ";
    }
    cin.ignore(1000, '\n');
    return x;
}

long long readLL(string prompt) {
    long long x;
    cout << prompt;
    while (!(cin >> x)) {
        cin.clear();
        cin.ignore(1000, '\n');
        cout << "Input harus angka: ";
    }
    cin.ignore(1000, '\n');
    return x;
}

string readLine(string prompt) {
    string s;
    cout << prompt;
    getline(cin, s);
    return s;
}

/* ---------- Menu Parent (Turnamen) ---------- */
void menuTambahTurnamen(listTurnamen &L) {
    int id = readInt("ID turnamen: ");
    if (findElm(L, id) != Nil) {
        cout << "ID sudah digunakan." << endl;
        return;
    }
    infoTurnamen x;
    x.id = id;
    x.nama = readLine("Nama turnamen: ");
    x.game = readLine("Game: ");
    x.prizePool = readLL("Prize pool (Rp): ");
    insertLast(L, alokasi(x));
    cout << "Turnamen ditambahkan." << endl;
}

void menuCariTurnamen(listTurnamen L) {
    address P = findElm(L, readInt("ID turnamen: "));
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
    int mode = readInt("Hapus (1.First 2.Last 3.After 4.ID): ");
    address P = Nil;
    if (mode == 1) {
        delFirst(L, P);
    } else if (mode == 2) {
        delLast(L, P);
    } else if (mode == 3) {
        address Prec = findElm(L, readInt("ID sebelum: "));
        delAfter(L, P, Prec);
    } else if (mode == 4) {
        int id = readInt("ID turnamen: ");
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
    address induk = findElm(L, readInt("ID turnamen: "));
    if (induk == Nil) {
        cout << "Turnamen tidak ditemukan." << endl;
        return;
    }
    int id = readInt("ID pertandingan: ");
    if (findElmAnak(induk->lanak, id) != Nil) {
        cout << "ID pertandingan sudah ada." << endl;
        return;
    }
    infoPertandingan x;
    x.id = id;
    x.timA = readLine("Tim A: ");
    x.timB = readLine("Tim B: ");
    x.skorA = readInt("Skor tim A: ");
    x.skorB = readInt("Skor tim B: ");
    int st = readInt("Status (1.Dijadwalkan 2.Berlangsung 3.Selesai): ");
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
    address induk = findElm(L, readInt("ID turnamen: "));
    if (induk == Nil) {
        cout << "Turnamen tidak ditemukan." << endl;
        return;
    }
    addressAnak Q = findElmAnak(induk->lanak, readInt("ID pertandingan: "));
    if (Q == Nil) {
        cout << "Pertandingan tidak ditemukan." << endl;
        return;
    }
    cout << "Ditemukan: [ID " << Q->info.id << "] " << Q->info.timA << " vs " << Q->info.timB
         << " | Skor: " << Q->info.skorA << " - " << Q->info.skorB
         << " | Status: " << Q->info.status << endl;
}

void menuHapusPertandingan(listTurnamen L) {
    address induk = findElm(L, readInt("ID turnamen: "));
    if (induk == Nil || ListEmptyAnak(induk->lanak)) {
        cout << "Data tidak ditemukan atau pertandingan kosong." << endl;
        return;
    }
    int mode = readInt("Hapus (1.First 2.Last 3.After 4.ID): ");
    addressAnak Q = Nil;
    if (mode == 1) {
        delFirstAnak(induk->lanak, Q);
    } else if (mode == 2) {
        delLastAnak(induk->lanak, Q);
    } else if (mode == 3) {
        addressAnak Prec = findElmAnak(induk->lanak, readInt("ID sebelum: "));
        delAfterAnak(induk->lanak, Q, Prec);
    } else if (mode == 4) {
        int id = readInt("ID pertandingan: ");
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

    infoTurnamen a = {1, "MPL S1", "MLBB", 500000000};
    infoTurnamen b = {2, "VCT", "Valorant", 900000000};
    infoTurnamen c = {3, "PMPL", "PUBGM", 300000000};
    insertLast(T, alokasi(b));
    insertFirst(T, alokasi(a));
    insertAfter(T, alokasi(c), findElm(T, 2));
    check(nbList(T) == 3 && findElm(T, 99) == Nil, "Insert & cari 3 parent", pass, fail);

    address t1 = findElm(T, 1), t2 = findElm(T, 2), t3 = findElm(T, 3);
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
        cout << "\n=== ESPORTS TOURNAMENT MLL ===\n"
             << "1. Tambah turnamen\n"
             << "2. Tampilkan turnamen\n"
             << "3. Cari turnamen\n"
             << "4. Hapus turnamen\n"
             << "5. Tambah pertandingan\n"
             << "6. Cari pertandingan\n"
             << "7. Tampilkan pertandingan turnamen\n"
             << "8. Hapus pertandingan\n"
             << "9. Tampilkan seluruh MLL\n"
             << "10. Pengujian otomatis\n"
             << "0. Keluar\n";
        pilihan = readInt("Pilih: ");

        switch (pilihan) {
            case 1:  menuTambahTurnamen(L); break;
            case 2:  printParent(L); break;
            case 3:  menuCariTurnamen(L); break;
            case 4:  menuHapusTurnamen(L); break;
            case 5:  menuTambahPertandingan(L); break;
            case 6:  menuCariPertandingan(L); break;
            case 7: {
                address P = findElm(L, readInt("ID turnamen: "));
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
