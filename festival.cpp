#include "festival.h"
#include <iostream>

using namespace std;

void createList(ListPanggung &L) {
    L.first = nullptr;
    L.last = nullptr;
}
bool isEmpty(ListPanggung L) {
    return L.first == nullptr;
}
adrPanggung createParent(string id, string nama, string lokasi, int kapasitas){
    adrPanggung p = new ElmPanggung;
    p->info.idPanggung = id;
    p->info.namaPanggung = nama;
    p->info.lokasi = lokasi;
    p->info.kapasitas = kapasitas;
    p->firstChild = nullptr;
    p->lastChild = nullptr;
    p->next = nullptr;
    p->prev = nullptr;
    return p;
}
void insertParent(ListPanggung &L, adrPanggung p) {
    if (p == nullptr) return;
    if (isEmpty(L)) {
        L.first = p;
        L.last = p;
    } else {
        p->prev = L.last;
        L.last->next = p;
        L.last = p;
    }
}
bool deleteParent(ListPanggung &L, string idPanggung){
    if (isEmpty(L)) return false;
    adrPanggung p = findParent(L, idPanggung);
    if (p == nullptr) return false;

    if (L.first == p && L.last == p) {
        L.first = nullptr;
        L.last = nullptr;
    } else if (p == L.first) {
        L.first = p->next;
        L.first->prev = nullptr;
    } else if (p == L.last) {
        L.last = p->prev;
        L.last->next = nullptr;
    } else {
        p->prev->next = p->next;
        p->next->prev = p->prev;
    }
    adrPenampilan C = p->firstChild;
    while (C != nullptr) {
        adrPenampilan hapus = C;
        C = C->next;
        delete hapus;
    }
    delete p;
    return true;
}
adrPanggung findParent(ListPanggung L, string idPanggung){
    adrPanggung p = L.first;
    while (p != nullptr) {
        if (p->info.idPanggung == idPanggung) return p;
        p = p->next;
    }
    return nullptr;
}
adrPanggung findParentByName(ListPanggung L, string nama){
    adrPanggung p = L.first;
    while (p != nullptr) {
        if (p->info.namaPanggung == nama) return p;
        p = p->next;
    }
    return nullptr;
}
void printParent(ListPanggung L) {
    if (isEmpty(L)) {
        cout << " [!] Data panggung masih kosong." << endl;
        return;
    }
    cout << "No | ID | Nama Panggung | Lokasi | Kapasitas | Jumlah Artis" << endl;
    cout << "------------------------------------------------------------" << endl;
    int no = 1;
    adrPanggung p = L.first;
    while (p != nullptr) {
        cout << no << " | " << p->info.idPanggung << " | " << p->info.namaPanggung << " | " << p->info.lokasi << " | " <<  p->info.kapasitas << " | " << countChild(p) << endl;
        no++;
        p = p->next;
    }
}

adrPenampilan createChild(string id, string artis, string Mulai, string selesai){
    adrPenampilan q = new ElmPenampilan;
    q->info.idPenampilan = id;
    q->info.namaArtis = artis;
    q->info.waktuMulai = Mulai;
    q->info.waktuSelesai = selesai;
    q->next = nullptr;
    return q;
}
int insertChild(adrPanggung p, adrPenampilan q){
    if (p == nullptr || q == nullptr) return 2;
    if (jadwalBentrok(p, q->info.waktuMulai, q->info.waktuSelesai, "")) return 1;

    if (p->firstChild == nullptr) {
        p->firstChild = q;
        p->lastChild = q;
    } else if (q->info.waktuMulai < p->firstChild->info.waktuMulai) {
        q->next = p->firstChild;
        p->firstChild = q;
    } else if (q->info.waktuMulai >= p->lastChild->info.waktuMulai) {
        p->lastChild->next = q;
        p->lastChild = q;
    } else {
        adrPenampilan prec = p->firstChild;
        while (prec->next != nullptr && prec->next->info.waktuMulai <= q->info.waktuMulai) {
            prec = prec->next;
        }
        q->next = prec->next;
        prec->next = q;
    }
    return 0;
}
adrPenampilan lepasChild(adrPanggung p, string idPenampilan){
    if (p == nullptr || p->firstChild == nullptr) return nullptr;

    adrPenampilan target = nullptr;
    if (p->firstChild->info.idPenampilan == idPenampilan) {
        target = p->firstChild;
        p->firstChild = target->next;
        if (p->firstChild == nullptr) {
            p->lastChild = nullptr;
        }
    } else {
        adrPenampilan prec = p->firstChild;
        while (prec->next != nullptr && prec->next->info.idPenampilan != idPenampilan) {
            prec = prec->next;
        }
        if (prec->next == nullptr) return nullptr;
        target = prec->next;
        prec->next = target->next;
        if (target == p->lastChild) {
            p->lastChild = prec;
        }
    }
    target->next = nullptr;
    return target;
}
bool deleteChild(adrPanggung p, string idPenampilan){
    adrPenampilan q = lepasChild(p, idPenampilan);
    if (q == nullptr) return false;
    delete q;
    return true;
}
adrPenampilan findChildInParent(adrPanggung p, string idPenampilan) {
    if ( p == nullptr) return nullptr;
    adrPenampilan q = p->firstChild;
    while (q != nullptr) {
        if (q->info.idPenampilan == idPenampilan) return q;
        q = q->next;
    }
    return nullptr;
}
adrPenampilan findChild(ListPanggung L, string idPenampilan, adrPanggung &parentnya) {
    parentnya = nullptr;
    adrPanggung p = L.first;
    while (p != nullptr) {
        adrPenampilan q = findChildInParent(p, idPenampilan);
        if (q != nullptr) {
            parentnya = p;
            return q;
        }
        p = p->next;
    }
    return nullptr;
}
void printChild(adrPanggung p){
    if (p == nullptr) {
        cout << "[!] Panggung tidak ditemukan." << endl;
        return;
    }
    cout << " Panggung : " << p->info.namaPanggung << " (" << p->info.idPanggung << ")" << endl;
    if (p->firstChild == nullptr) {
        cout << "[!] Belum ada penampilan pada panggung ini." << endl;
        return;
    }
    cout << " No | ID | Nama Artis | Waktu" << endl;
    cout << "------------------------------------------" << endl;
    int no = 1;
    adrPenampilan q = p->firstChild;
    while (q != nullptr) {
        cout << " " << no << " | " << q->info.idPenampilan << " | " << q->info.namaArtis << " | " << q->info.waktuMulai << " - " << q->info.waktuSelesai << endl;
        no++;
        q = q->next;
    }
}

void printAll(ListPanggung L){
    if (isEmpty(L)) {
        cout << " [!] Data festival masih kosong." << endl;
        return;
    }
    int no = 1;
    adrPanggung p = L.first;
    while (p != nullptr) {
        cout << endl;
        cout << "[" << no << "] PANGGUNG: " << p->info.namaPanggung << " | ID: " << p->info.idPanggung << " | Lokasi: " << p->info.lokasi << " | Kapasitas: " << p->info.kapasitas << endl;
        if (p->firstChild == nullptr) {
            cout << " Penampilan : (Belum ada Penampilan Terjadwal)" << endl;
        } else {
            adrPenampilan q = p->firstChild;
            while (q != nullptr) {
              cout << " Penampilan : " << q->info.waktuMulai << " - " << q->info.waktuSelesai << " | " << q->info.namaArtis << " | ID: " << q->info.idPenampilan << endl;
              q = q->next;
            }
        }
        no++;
        p = p->next;
    }
}

int countParent(ListPanggung L){
    int n = 0;
    adrPanggung p = L.first;
    while (p != nullptr) {
        n++;
        p = p->next;
    }
    return n;
}
int countChild(adrPanggung p){
    int n = 0;
    if (p == nullptr) return 0;
    adrPenampilan q = p->firstChild;
    while (q != nullptr) {
        n++;
        q = q->next;
    }
    return n;
}
bool jadwalBentrok(adrPanggung p, string mulai, string selesai, string abaikanId){
    if (p == nullptr) return false;
    adrPenampilan q = p->firstChild;
    while (q != nullptr) {
        if (q->info.idPenampilan != abaikanId) {
            if (mulai < q->info.waktuSelesai && q->info.waktuMulai < selesai) {
                return true;
            }
        }
        q = q->next;
    }
    return false;
}
bool artisBentrok(ListPanggung L, string artis, string mulai, string selesai, string abaikanId){
    adrPanggung p = L.first;
    while (p != nullptr) {
        adrPenampilan q = p->firstChild;
        while (q != nullptr) {
            if (q->info.namaArtis == artis && q->info.idPenampilan != abaikanId) {
                if (mulai < q->info.waktuSelesai && q->info.waktuMulai < selesai) {
                    return true;
                }
            }
            q = q->next;
        }
        p = p->next;
    }
    return false;
}
void cariArtis(ListPanggung L, string artis){
    if (isEmpty(L)) {
        cout << " [!] Data festival masih kosong." << endl;
        return;
    }
    bool ada = false;
    adrPanggung p = L.first;
    while (p != nullptr) {
        adrPenampilan q = p->firstChild;
        while (q != nullptr) {
            if (q->info.namaArtis == artis) {
                if (!ada) {
                    cout << " Jadwal untuk artis \"" << artis << "\":" << endl;
                }
                cout << " Penampilan : " << q->info.waktuMulai << " - " << q->info.waktuSelesai << " di " << p->info.namaPanggung << " (ID: " << q->info.idPenampilan << ")" << endl;
                     ada = true;
            }
            q = q->next;
        }
        p = p->next;
    }
    if (!ada) {
        cout << " [!] Artis \"" << artis << "\" tidak ditemukan pada lineup." << endl;
    }
}
bool updateParent(adrPanggung p, string nama, string lokasi, int kapasitas){
    if (p == nullptr) return false;
    p->info.namaPanggung = nama;
    p->info.lokasi = lokasi;
    p->info.kapasitas = kapasitas;
    return true;
}
bool updateChild(ListPanggung L, adrPanggung p, string idPenampilan, string artis, string mulai, string selesai) {
    adrPenampilan q = findChildInParent(p, idPenampilan);
    if (q == nullptr) return false;
    if (jadwalBentrok(p, mulai, selesai, idPenampilan)) return false;
    if (artisBentrok(L, artis, mulai, selesai, idPenampilan)) return false;

    adrPenampilan lepas = lepasChild(p, idPenampilan);
    lepas->info.namaArtis = artis;
    lepas->info.waktuMulai = mulai;
    lepas->info.waktuSelesai = selesai;
    insertChild(p, lepas);
    return true;

}
int pindahChild(ListPanggung L, string idPenampilan, string idPanggungTujuan){
    adrPanggung asal = nullptr;
    adrPenampilan q = findChild(L, idPenampilan, asal);
    if (q == nullptr) return 1;
    adrPanggung tujuan = findParent(L, idPanggungTujuan);
    if (tujuan == nullptr) return 2;
    if (tujuan == asal) return 5;
    if (jadwalBentrok(tujuan, q->info.waktuMulai, q->info.waktuSelesai, "")) return 3;
    if (artisBentrok(L, q->info.namaArtis, q->info.waktuMulai, q->info.waktuSelesai, idPenampilan)) return 4;

    adrPenampilan lepas = lepasChild(asal, idPenampilan);
    insertChild(tujuan, lepas);
    return 0;
}
void rekapFestival(ListPanggung L){
    if (isEmpty(L)) {
        cout << " [!] Data festival masih kosong." << endl;
        return;
    }
    int totalArtis = 0;
    int totalKap = 0;
    adrPanggung terpadat = nullptr;
    adrPanggung p = L.first;

    cout << " Panggung | Jumlah Artis | Rentang Waktu" << endl;
    cout << "------------------------------------------" << endl;
    while (p != nullptr) {
        int n = countChild(p);
        cout << " " << p->info.namaPanggung << " | " << n << " | ";
        if (p->firstChild == nullptr) {
            cout << "-" << endl;
        } else {
            cout << p->firstChild->info.waktuMulai << " - " << p->lastChild->info.waktuSelesai << endl;
        }
        totalArtis = totalArtis + n;
        totalKap = totalKap + p->info.kapasitas;
        if (terpadat == nullptr || n > countChild(terpadat)) {
            terpadat = p;
        }
        p = p->next;
    }
    cout << " ------------------------------------------ " << endl;
    cout << " Total Panggung                  : " << countParent(L) << endl;
    cout << " Total Penampilan                : " << totalArtis << endl;
    cout << " Total kapasitas semua stage     : " << totalKap << " orang" << endl;
    if (countChild(terpadat) > 0) {
        cout << " Panggung terpadat           : " << terpadat->info.namaPanggung
             << " (" << countChild(terpadat) << " penampilan)" << endl;
    }
}
void hapusSemua(ListPanggung &L) {
    while (!isEmpty(L)) {
        deleteParent(L, L.first->info.idPanggung);
    }
}
