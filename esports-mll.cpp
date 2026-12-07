#include "esports_mll.h"
#include <iostream>

static string formatRupiah(long long n) {
    bool neg = n < 0;
    if (neg) n = -n;
    string s = to_string(n);
    for (int i = (int)s.length() - 3; i > 0; i -= 3) {
        s.insert(i, ".");
    }
    return neg ? "-" + s : s;
}

void createList(ListTurnamen& L) {
    L.head = nullptr;
}

Turnamen* createParent(int id, const string& nama, const string& game, long long prizePool) {
    return new Turnamen{id, nama, game, prizePool, nullptr, nullptr};
}

Pertandingan* createChild(int id, const string& timA, const string& timB, int skorA, int skorB, const string& status) {
    return new Pertandingan{id, timA, timB, skorA, skorB, status, nullptr};
}

// --- Parent Operations ---

Turnamen* findParent(const ListTurnamen& L, int id) {
    for (Turnamen* cur = L.head; cur != nullptr; cur = cur->next) {
        if (cur->id == id) return cur;
    }
    return nullptr;
}

Turnamen* findParentByNama(const ListTurnamen& L, const string& nama) {
    for (Turnamen* cur = L.head; cur != nullptr; cur = cur->next) {
        if (cur->nama == nama) return cur;
    }
    return nullptr;
}

bool insertParent(ListTurnamen& L, Turnamen* p) {
    if (!p) return false;
    if (findParent(L, p->id)) {
        delete p;
        return false;
    }
    Turnamen** cur = &L.head;
    while (*cur) cur = &((*cur)->next);
    *cur = p;
    return true;
}

void deleteAllChildren(Pertandingan*& head) {
    while (head) {
        Pertandingan* tmp = head;
        head = head->next;
        delete tmp;
    }
}

bool deleteFirstParent(ListTurnamen& L) {
    if (!L.head) return false;
    Turnamen* del = L.head;
    L.head = del->next;
    deleteAllChildren(del->childHead);
    delete del;
    return true;
}

bool deleteLastParent(ListTurnamen& L) {
    if (!L.head) return false;
    Turnamen** cur = &L.head;
    while ((*cur)->next) cur = &((*cur)->next);
    deleteAllChildren((*cur)->childHead);
    delete *cur;
    *cur = nullptr;
    return true;
}

bool deleteAfterParent(ListTurnamen& L, Turnamen* prec) {
    if (!L.head || !prec || !prec->next) return false;
    Turnamen* del = prec->next;
    prec->next = del->next;
    deleteAllChildren(del->childHead);
    delete del;
    return true;
}

bool deleteParentById(ListTurnamen& L, int id) {
    Turnamen** cur = &L.head;
    while (*cur && (*cur)->id != id) cur = &((*cur)->next);
    if (!*cur) return false;
    Turnamen* del = *cur;
    *cur = del->next;
    deleteAllChildren(del->childHead);
    delete del;
    return true;
}

void printParent(const ListTurnamen& L) {
    if (!L.head) {
        cout << "Daftar turnamen kosong.\n";
        return;
    }
    cout << "=== DAFTAR TURNAMEN ===\n";
    for (const Turnamen* cur = L.head; cur; cur = cur->next) {
        cout << "ID: " << cur->id << " | " << cur->nama
             << " (" << cur->game << ") | Prize Pool: Rp " << formatRupiah(cur->prizePool) << "\n";
    }
}

int countParents(const ListTurnamen& L) {
    int n = 0;
    for (const Turnamen* cur = L.head; cur; cur = cur->next) n++;
    return n;
}

// --- Child Operations ---

Pertandingan* findChild(const Turnamen* parent, int childId) {
    if (!parent) return nullptr;
    for (Pertandingan* cur = parent->childHead; cur; cur = cur->next) {
        if (cur->id == childId) return cur;
    }
    return nullptr;
}

bool insertChild(Turnamen* parent, Pertandingan* c) {
    if (!parent || !c) {
        delete c;
        return false;
    }
    if (findChild(parent, c->id)) {
        delete c;
        return false;
    }
    Pertandingan** cur = &parent->childHead;
    while (*cur) cur = &((*cur)->next);
    *cur = c;
    return true;
}

bool deleteFirstChild(Turnamen* parent) {
    if (!parent || !parent->childHead) return false;
    Pertandingan* del = parent->childHead;
    parent->childHead = del->next;
    delete del;
    return true;
}

bool deleteLastChild(Turnamen* parent) {
    if (!parent || !parent->childHead) return false;
    Pertandingan** cur = &parent->childHead;
    while ((*cur)->next) cur = &((*cur)->next);
    delete *cur;
    *cur = nullptr;
    return true;
}

bool deleteAfterChild(Turnamen* parent, Pertandingan* prec) {
    if (!parent || !parent->childHead || !prec || !prec->next) return false;
    Pertandingan* del = prec->next;
    prec->next = del->next;
    delete del;
    return true;
}

bool deleteChildById(Turnamen* parent, int childId) {
    if (!parent) return false;
    Pertandingan** cur = &parent->childHead;
    while (*cur && (*cur)->id != childId) cur = &((*cur)->next);
    if (!*cur) return false;
    Pertandingan* del = *cur;
    *cur = del->next;
    delete del;
    return true;
}

bool updateSkor(Turnamen* parent, int childId, int skorA, int skorB, const string& status) {
    Pertandingan* c = findChild(parent, childId);
    if (!c) return false;
    c->skorA = skorA;
    c->skorB = skorB;
    c->status = status;
    return true;
}

int countChildren(const Turnamen* parent) {
    if (!parent) return 0;
    int n = 0;
    for (const Pertandingan* cur = parent->childHead; cur; cur = cur->next) n++;
    return n;
}

void printChildLine(const Pertandingan* c) {
    cout << "    [ID " << c->id << "] " << c->timA << " vs " << c->timB
         << " | Skor: " << c->skorA << " - " << c->skorB
         << " | Status: " << c->status << "\n";
}

void printChild(const Turnamen* parent) {
    if (!parent) {
        cout << "Turnamen tidak ditemukan.\n";
        return;
    }
    cout << "Pertandingan pada \"" << parent->nama << "\":\n";
    if (!parent->childHead) {
        cout << "    (belum ada pertandingan)\n";
        return;
    }
    for (const Pertandingan* cur = parent->childHead; cur; cur = cur->next) {
        printChildLine(cur);
    }
}

void findChildByTim(const ListTurnamen& L, const string& tim) {
    bool found = false;
    for (const Turnamen* p = L.head; p; p = p->next) {
        for (const Pertandingan* c = p->childHead; c; c = c->next) {
            if (c->timA == tim || c->timB == tim) {
                if (!found) cout << "Hasil pencarian tim \"" << tim << "\":\n";
                cout << "  Turnamen: " << p->nama << "\n";
                printChildLine(c);
                found = true;
            }
        }
    }
    if (!found) cout << "Tim \"" << tim << "\" tidak ditemukan.\n";
}

// --- Global Traversal & Cleanup ---

void printAll(const ListTurnamen& L) {
    if (!L.head) {
        cout << "Struktur MLL kosong.\n";
        return;
    }
    for (const Turnamen* p = L.head; p; p = p->next) {
        cout << "[PARENT] ID " << p->id << " - " << p->nama
             << " (" << p->game << ", Rp " << formatRupiah(p->prizePool) << ")\n";
        if (!p->childHead) cout << "    (belum ada pertandingan)\n";
        else {
            for (const Pertandingan* c = p->childHead; c; c = c->next) printChildLine(c);
        }
    }
}

void freeAll(ListTurnamen& L) {
    while (L.head) deleteFirstParent(L);
}
