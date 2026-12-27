#ifndef MLL_H_INCLUDED
#define MLL_H_INCLUDED

#include <iostream>
#include <iomanip>
#include <string>
using namespace std;

struct InfoMahasiswa {
    string nim;
    string nama;
    int semester;
    double ipk;
};

struct InfoMatakuliah {
    string kodeMK;
    string namaMK;
    int sks;
    int kapasitas;
};

struct InfoKRS {
    string tahunAkademik;
    string semesterPengambilan;
    string nilaiAkhir;
    string statusMK;
};

typedef struct ElmParent *adrParent;
typedef struct ElmChild *adrChild;
typedef struct ElmRelasi *adrRelasi;

struct ElmRelasi {
    InfoKRS info;
    adrChild toChild;
    adrRelasi next;
};

struct ElmParent {
    InfoMahasiswa info;
    adrParent next;
    adrRelasi firstRelasi;
};

struct ElmChild {
    InfoMatakuliah info;
    adrChild next;
};

struct ListMLL {
    adrParent firstParent;
    adrChild firstChild;
};

void createList(ListMLL &L);
adrParent alokasiParent(InfoMahasiswa x);
adrChild alokasiChild(InfoMatakuliah x);
adrRelasi alokasiRelasi(InfoKRS x, adrChild targetChild);

void insertLastParent(ListMLL &L, InfoMahasiswa x);
void insertLastChild(ListMLL &L, InfoMatakuliah x);
bool insertRelation(ListMLL &L, string nim, string kodeMK, InfoKRS krs);
adrParent findParent(ListMLL L, string nim);
adrChild findChild(ListMLL L, string kodeMK);
void showAllParent(ListMLL L);
void showAllChild(ListMLL L);
void showChildFromParent(ListMLL L, string nim);

bool deleteParent(ListMLL &L, string nim);
bool deleteChild(ListMLL &L, string kodeMK);
bool deleteRelation(ListMLL &L, string nim, string kodeMK);
adrRelasi findRelation(ListMLL L, string nim, string kodeMK);
void showAllParentWithChild(ListMLL L);
void showParentFromChild(ListMLL L, string kodeMK);
void countRelationEachParent(ListMLL L);

void showAllChildWithParent(ListMLL L);
int countRelationOfChild(ListMLL L, string kodeMK);
int countChildWithoutRelation(ListMLL L);
bool editRelation(ListMLL &L, string nim, string kodeLama, string kodeBaru);
double konversiNilaiKeBobot(string nilai);
void hitungIPK(ListMLL &L, string nim);

#endif
