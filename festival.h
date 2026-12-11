#ifndef FESTIVAL_H_INCLUDED
#define FESTIVAL_H_INCLUDED

#include <iostream>
#include <string>
using namespace std;

struct Panggung {
    string idPanggung;
    string namaPanggung;
    string lokasi;
    int kapasitas;
};
struct Penampilan {
    string idPenampilan;
    string namaArtis;
    string waktuMulai;
    string waktuSelesai;
};
typedef struct ElmPanggung *adrPanggung;
typedef struct ElmPenampilan *adrPenampilan;

struct ElmPenampilan {
    Penampilan info;
    adrPenampilan next;
};
struct ElmPanggung {
    Panggung info;
    adrPenampilan firstChild;
    adrPenampilan lastChild;
    adrPanggung next;
    adrPanggung prev;
};
struct ListPanggung {
    adrPanggung first;
    adrPanggung last;
};

void createList(ListPanggung &L);
bool isEmpty(ListPanggung L);
adrPanggung createParent(string id, string nama, string lokasi, int kapasitas);
void insertParent(ListPanggung &L, adrPanggung p);
bool deleteParent(ListPanggung &L, string idPanggung);
adrPanggung findParent(ListPanggung L, string idPanggung);
adrPanggung findParentByName(ListPanggung L, string nama);
void printParent(ListPanggung L);

adrPenampilan createChild(string id, string artis, string Mulai, string selesai);
int insertChild(adrPanggung p, adrPenampilan q);
adrPenampilan lepasChild(adrPanggung p, string idPenampilan);
bool deleteChild(adrPanggung p, string idPenampilan);
adrPenampilan findChildInParent(adrPanggung P, string idPenampilan);
adrPenampilan findChild(ListPanggung L, string idPenampilan, adrPanggung &parentnya);
void printChild(adrPanggung p);

void printAll(ListPanggung L);

int countParent(ListPanggung L);
int countChild(adrPanggung p);
bool jadwalBentrok(adrPanggung p, string mulai, string selesai, string abaikanId);
bool artisBentrok(ListPanggung L, string artis, string mulai, string selesai, string abaikanId);
void cariArtis(ListPanggung L, string artis);
bool updateParent(adrPanggung p, string nama, string lokasi, int kapasitas);
bool updateChild(ListPanggung L, adrPanggung p, string idPenampilan, string artis, string mulai, string selesai);
int pindahChild(ListPanggung L, string idPenampilan, string idPanggungTujuan);
void rekapFestival(ListPanggung L);
void hapusSemua(ListPanggung &L);

#endif // FESTIVAL_H_INCLUDED
