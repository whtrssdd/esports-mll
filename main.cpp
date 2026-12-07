#include "esports_mll.h"
#include <iostream>
#include <limits>
#include <string>

using namespace std;

template <typename T>
T readNum(const string& prompt) {
    T x;
    while (true) {
        cout << prompt;
        if (cin >> x) {
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            return x;
        }
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        cout << "Input harus berupa angka.\n";
    }
}

string readLine(const string& prompt) {
    cout << prompt;
    string s;
    getline(cin, s);
    return s;
}

string pilihStatus() {
    cout << "Status: 1. Dijadwalkan  2. Berlangsung  3. Selesai\n";
    int st = readNum<int>("Pilih status: ");
    return (st == 2) ? "Berlangsung" : (st == 3) ? "Selesai" : "Dijadwalkan";
}

Turnamen* pilihParent(const ListTurnamen& L) {
    int id = readNum<int>("Masukkan ID turnamen: ");
    Turnamen* p = findParent(L, id);
    if (!p) cout << "Turnamen tidak ditemukan.\n";
    return p;
}

void menuTambahTurnamen(ListTurnamen& L) {
    int id = readNum<int>("ID turnamen: ");
    string nama = readLine("Nama turnamen: ");
    string game = readLine("Game: ");
    long long prize = readNum<long long>("Prize pool (Rp): ");

    if (insertParent(L, createParent(id, nama, game, prize))) cout << "Turnamen ditambahkan.\n";
    else cout << "Gagal: ID sudah digunakan.\n";
}

void menuCariTurnamen(const ListTurnamen& L) {
    cout << "1. Berdasarkan ID\n2. Berdasarkan nama\n";
    int pilih = readNum<int>("Pilih: ");
    Turnamen* p = (pilih == 1) ? pilihParent(L)
                : (pilih == 2) ? findParentByNama(L, readLine("Nama turnamen: "))
                : nullptr;

    if (!p) {
        if (pilih == 2) cout << "Turnamen tidak ditemukan.\n";
        else if (pilih != 1) cout << "Pilihan tidak valid.\n";
        return;
    }
    cout << "Ditemukan: [ID " << p->id << "] " << p->nama
         << " | Game: " << p->game << " | Pertandingan: " << countChildren(p) << "\n";
}

void menuHapusTurnamen(ListTurnamen& L) {
    cout << "1. Delete First\n2. Delete Last\n3. Delete After\n4. Delete by ID\n";
    int pilih = readNum<int>("Pilih: ");
    bool ok = false;

    if (pilih == 1) ok = deleteFirstParent(L);
    else if (pilih == 2) ok = deleteLastParent(L);
    else if (pilih == 3) ok = deleteAfterParent(L, findParent(L, readNum<int>("ID pendahulu (prec): ")));
    else if (pilih == 4) ok = deleteParentById(L, readNum<int>("ID turnamen: "));
    else { cout << "Pilihan tidak valid.\n"; return; }

    cout << (ok ? "Turnamen berhasil dihapus.\n" : "Gagal menghapus turnamen.\n");
}

void menuTambahPertandingan(ListTurnamen& L) {
    Turnamen* p = pilihParent(L);
    if (!p) return;

    int id = readNum<int>("ID pertandingan: ");
    string timA = readLine("Tim A: ");
    string timB = readLine("Tim B: ");
    int skorA = readNum<int>("Skor tim A: ");
    int skorB = readNum<int>("Skor tim B: ");
    string status = pilihStatus();

    if (insertChild(p, createChild(id, timA, timB, skorA, skorB, status))) cout << "Pertandingan ditambahkan.\n";
    else cout << "Gagal: ID pertandingan sudah ada.\n";
}

void menuCariPertandingan(const ListTurnamen& L) {
    cout << "1. Berdasarkan ID turnamen & ID pertandingan\n2. Berdasarkan nama tim\n";
    int pilih = readNum<int>("Pilih: ");

    if (pilih == 1) {
        Turnamen* p = pilihParent(L);
        if (!p) return;
        Pertandingan* c = findChild(p, readNum<int>("ID pertandingan: "));
        if (!c) cout << "Pertandingan tidak ditemukan.\n";
        else printChildLine(c);
    } else if (pilih == 2) {
        findChildByTim(L, readLine("Nama tim: "));
    } else {
        cout << "Pilihan tidak valid.\n";
    }
}

void menuUpdateSkor(ListTurnamen& L) {
    Turnamen* p = pilihParent(L);
    if (!p) return;
    int id = readNum<int>("ID pertandingan: ");
    int skorA = readNum<int>("Skor tim A baru: ");
    int skorB = readNum<int>("Skor tim B baru: ");

    cout << (updateSkor(p, id, skorA, skorB, pilihStatus()) ? "Skor diperbarui.\n" : "Pertandingan tidak ditemukan.\n");
}

void menuHapusPertandingan(ListTurnamen& L) {
    Turnamen* p = pilihParent(L);
    if (!p) return;

    cout << "1. Delete First\n2. Delete Last\n3. Delete After\n4. Delete by ID\n";
    int pilih = readNum<int>("Pilih: ");
    bool ok = false;

    if (pilih == 1) ok = deleteFirstChild(p);
    else if (pilih == 2) ok = deleteLastChild(p);
    else if (pilih == 3) ok = deleteAfterChild(p, findChild(p, readNum<int>("ID pendahulu (prec): ")));
    else if (pilih == 4) ok = deleteChildById(p, readNum<int>("ID pertandingan: "));
    else { cout << "Pilihan tidak valid.\n"; return; }

    cout << (ok ? "Pertandingan berhasil dihapus.\n" : "Gagal menghapus pertandingan.\n");
}

void check(bool cond, const string& label, int& pass, int& fail) {
    cout << (cond ? "[PASS] " : "[FAIL] ") << label << "\n";
    cond ? pass++ : fail++;
}

void runTests() {
    cout << "\n===== PENGUJIAN OTOMATIS =====\n";
    ListTurnamen T;
    createList(T);
    int pass = 0, fail = 0;

    check(!deleteFirstParent(T) && !deleteLastParent(T), "Delete pada list kosong", pass, fail);
    check(!findParent(T, 99), "Cari parent tidak ditemukan", pass, fail);

    insertParent(T, createParent(1, "MPL S1", "MLBB", 500000000));
    insertParent(T, createParent(2, "VCT", "Valorant", 900000000));
    insertParent(T, createParent(3, "PMPL", "PUBGM", 300000000));
    insertParent(T, createParent(4, "TI", "Dota 2", 1200000000));
    check(countParents(T) == 4, "Insert 4 parent (min. 3)", pass, fail);

    Turnamen* p1 = findParent(T, 1);
    Turnamen* p2 = findParent(T, 2);
    insertChild(p1, createChild(101, "RRQ", "EVOS", 2, 1, "Selesai"));
    insertChild(p1, createChild(102, "ONIC", "BTR", 0, 0, "Dijadwalkan"));
    insertChild(p1, createChild(103, "AE", "ECHO", 2, 0, "Selesai"));
    insertChild(p1, createChild(104, "GEEK", "DEWA", 1, 2, "Selesai"));
    insertChild(p2, createChild(201, "Sentinels", "Fnatic", 1, 2, "Selesai"));
    check(countChildren(p1) + countChildren(p2) == 5, "Insert 5 child (min. 5)", pass, fail);
    check(!findChild(p1, 999), "Cari child tidak ditemukan", pass, fail);

    check(deleteFirstChild(p1) && p1->childHead->id == 102, "Delete First Child", pass, fail);
    check(deleteLastChild(p1) && !findChild(p1, 104), "Delete Last Child", pass, fail);
    check(deleteAfterChild(p1, findChild(p1, 102)) && countChildren(p1) == 1, "Delete After Child", pass, fail);

    check(deleteAfterParent(T, p1) && !findParent(T, 2), "Delete After Parent", pass, fail);
    check(deleteFirstParent(T) && T.head->id == 3, "Delete First Parent", pass, fail);
    check(deleteLastParent(T) && countParents(T) == 1, "Delete Last Parent", pass, fail);
    check(deleteLastParent(T) && !T.head, "Delete Last Parent (sisa 1 elemen)", pass, fail);

    cout << "Hasil: " << pass << " lulus, " << fail << " gagal.\n\n";
}

int main() {
    ListTurnamen L;
    createList(L);
    int pilih;

    do {
        cout << "\n===== ESPORTS TOURNAMENT MANAGEMENT =====\n"
             << "1. Tambah turnamen\n"
             << "2. Tampilkan turnamen\n"
             << "3. Cari turnamen\n"
             << "4. Hapus turnamen (First/Last/After/ID)\n"
             << "5. Tambah pertandingan\n"
             << "6. Cari pertandingan\n"
             << "7. Tampilkan pertandingan turnamen\n"
             << "8. Update skor pertandingan\n"
             << "9. Hapus pertandingan (First/Last/After/ID)\n"
             << "10. Tampilkan seluruh MLL\n"
             << "11. Pengujian otomatis\n"
             << "0. Keluar\n";
        pilih = readNum<int>("Pilih menu: ");

        switch (pilih) {
            case 1:  menuTambahTurnamen(L); break;
            case 2:  printParent(L); break;
            case 3:  menuCariTurnamen(L); break;
            case 4:  menuHapusTurnamen(L); break;
            case 5:  menuTambahPertandingan(L); break;
            case 6:  menuCariPertandingan(L); break;
            case 7:  if (Turnamen* p = pilihParent(L)) printChild(p); break;
            case 8:  menuUpdateSkor(L); break;
            case 9:  menuHapusPertandingan(L); break;
            case 10: printAll(L); break;
            case 11: runTests(); break;
            case 0:  cout << "Program selesai.\n"; break;
            default: cout << "Pilihan tidak valid.\n"; break;
        }
    } while (pilih != 0);

    freeAll(L);
    return 0;
}
