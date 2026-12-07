#ifndef ESPORTS_MLL_H
#define ESPORTS_MLL_H

#include <string>
using namespace std;

struct Pertandingan {
    int id;
    string timA;
    string timB;
    int skorA;
    int skorB;
    string status;
    Pertandingan* next;
};

struct Turnamen {
    int id;
    string nama;
    string game;
    long long prizePool;
    Pertandingan* childHead;
    Turnamen* next;
};

struct ListTurnamen {
    Turnamen* head;
};

void createList(ListTurnamen& L);
Turnamen* createParent(int id, const string& nama, const string& game, long long prizePool);
Pertandingan* createChild(int id, const string& timA, const string& timB, int skorA, int skorB, const string& status);

Turnamen* findParent(const ListTurnamen& L, int id);
Turnamen* findParentByNama(const ListTurnamen& L, const string& nama);
bool insertParent(ListTurnamen& L, Turnamen* p);
bool deleteFirstParent(ListTurnamen& L);
bool deleteLastParent(ListTurnamen& L);
bool deleteAfterParent(ListTurnamen& L, Turnamen* prec);
bool deleteParentById(ListTurnamen& L, int id);
void deleteAllChildren(Pertandingan*& head);
void printParent(const ListTurnamen& L);
int countParents(const ListTurnamen& L);

Pertandingan* findChild(const Turnamen* parent, int childId);
bool insertChild(Turnamen* parent, Pertandingan* c);
bool deleteFirstChild(Turnamen* parent);
bool deleteLastChild(Turnamen* parent);
bool deleteAfterChild(Turnamen* parent, Pertandingan* prec);
bool deleteChildById(Turnamen* parent, int childId);
bool updateSkor(Turnamen* parent, int childId, int skorA, int skorB, const string& status);
int countChildren(const Turnamen* parent);
void printChildLine(const Pertandingan* c);
void printChild(const Turnamen* parent);
void findChildByTim(const ListTurnamen& L, const string& tim);

void printAll(const ListTurnamen& L);
void freeAll(ListTurnamen& L);

#endif
