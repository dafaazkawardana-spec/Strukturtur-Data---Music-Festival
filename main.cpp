#include "festival.h"
#include <iostream>
#include <string>

using namespace std;

int main() {
    ListPanggung L;
    createList(L);

    int pilihan = -1;
    while (pilihan != 0) {
        cout << "\n=============================================" << endl;
        cout << "        SISTEM MANAJEMEN FESTIVAL MUSIK      " << endl;
        cout << "=============================================" << endl;
        cout << "1.  Tambah Panggung" << endl;
        cout << "2.  Hapus Panggung" << endl;
        cout << "3.  Ubah Data Panggung" << endl;
        cout << "4.  Tampilkan Semua Panggung" << endl;
        cout << "5.  Tambah Jadwal Penampilan" << endl;
        cout << "6.  Hapus Jadwal Penampilan" << endl;
        cout << "7.  Ubah Jadwal Penampilan" << endl;
        cout << "8.  Pindahkan Penampilan ke Panggung Lain" << endl;
        cout << "9.  Tampilkan Penampilan di Panggung Tertentu" << endl;
        cout << "10. Cari Jadwal Artis" << endl;
        cout << "11. Tampilkan Semua Jadwal Festival" << endl;
        cout << "12. Rekapitulasi Festival" << endl;
        cout << "13. Hapus Semua Data" << endl;
        cout << "0.  Keluar" << endl;
        cout << "---------------------------------------------" << endl;
        cout << "Pilih menu: ";
        cin >> pilihan;
        cin.ignore();

        if (pilihan == 1) {
            string id, nama, lokasi;
            int kapasitas;
            cout << "ID Panggung   : "; getline(cin, id);
            if (findParent(L, id) != nullptr) {
                cout << "[!] ID Panggung sudah digunakan." << endl;
            } else {
                cout << "Nama Panggung : "; getline(cin, nama);
                cout << "Lokasi        : "; getline(cin, lokasi);
                cout << "Kapasitas     : "; cin >> kapasitas;
                cin.ignore();

                adrPanggung p = createParent(id, nama, lokasi, kapasitas);
                insertParent(L, p);
                cout << "[+] Panggung berhasil ditambahkan." << endl;
            }
        } else if (pilihan == 2) {
            string id;
            cout << "ID Panggung yang dihapus: "; getline(cin, id);
            if (deleteParent(L, id)) {
                cout << "[+] Panggung berhasil dihapus." << endl;
            } else {
                cout << "[!] Panggung tidak ditemukan." << endl;
            }
        } else if (pilihan == 3) {
            string id;
            cout << "ID Panggung yang diubah: "; getline(cin, id);
            adrPanggung p = findParent(L, id);
            if (p == nullptr) {
                cout << "[!] Panggung tidak ditemukan." << endl;
            } else {
                string nama, lokasi;
                int kapasitas;
                cout << "Nama Panggung baru : "; getline(cin, nama);
                cout << "Lokasi baru        : "; getline(cin, lokasi);
                cout << "Kapasitas baru     : "; cin >> kapasitas;
                cin.ignore();

                updateParent(p, nama, lokasi, kapasitas);
                cout << "[+] Data panggung berhasil diperbarui." << endl;
            }
        } else if (pilihan == 4) {
            printParent(L);
        } else if (pilihan == 5) {
            string idPanggung;
            cout << "ID Panggung tujuan: "; getline(cin, idPanggung);
            adrPanggung p = findParent(L, idPanggung);
            if (p == nullptr) {
                cout << "[!] Panggung tidak ditemukan." << endl;
            } else {
                string idPenampilan, artis, mulai, selesai;
                cout << "ID Penampilan        : "; getline(cin, idPenampilan);
                adrPanggung temp = nullptr;
                if (findChild(L, idPenampilan, temp) != nullptr) {
                    cout << "[!] ID Penampilan sudah digunakan." << endl;
                } else {
                    cout << "Nama Artis           : "; getline(cin, artis);
                    cout << "Waktu Mulai (HH:MM)  : "; getline(cin, mulai);
                    cout << "Waktu Selesai (HH:MM): "; getline(cin, selesai);

                    if (artisBentrok(L, artis, mulai, selesai, "")) {
                        cout << "[!] Gagal: Artis sudah terjadwal di panggung lain pada jam tersebut." << endl;
                    } else {
                        adrPenampilan q = createChild(idPenampilan, artis, mulai, selesai);
                        int status = insertChild(p, q);
                        if (status == 0) {
                            cout << "[+] Jadwal penampilan berhasil ditambahkan." << endl;
                        } else if (status == 1) {
                            cout << "[!] Gagal: Jadwal bentrok di panggung ini." << endl;
                            delete q;
                        } else {
                            cout << "[!] Gagal menambahkan penampilan." << endl;
                            delete q;
                        }
                    }
                }
            }
        } else if (pilihan == 6) {
            string idPanggung, idPenampilan;
            cout << "ID Panggung   : "; getline(cin, idPanggung);
            adrPanggung p = findParent(L, idPanggung);
            if (p == nullptr) {
                cout << "[!] Panggung tidak ditemukan." << endl;
            } else {
                cout << "ID Penampilan : "; getline(cin, idPenampilan);
                if (deleteChild(p, idPenampilan)) {
                    cout << "[+] Penampilan berhasil dihapus." << endl;
                } else {
                    cout << "[!] Penampilan tidak ditemukan di panggung ini." << endl;
                }
            }
        } else if (pilihan == 7) {
            string idPanggung, idPenampilan;
            cout << "ID Panggung   : "; getline(cin, idPanggung);
            adrPanggung p = findParent(L, idPanggung);
            if (p == nullptr) {
                cout << "[!] Panggung tidak ditemukan." << endl;
            } else {
                cout << "ID Penampilan : "; getline(cin, idPenampilan);
                string artis, mulai, selesai;
                cout << "Nama Artis baru           : "; getline(cin, artis);
                cout << "Waktu Mulai baru (HH:MM)  : "; getline(cin, mulai);
                cout << "Waktu Selesai baru (HH:MM): "; getline(cin, selesai);

                if (updateChild(L, p, idPenampilan, artis, mulai, selesai)) {
                    cout << "[+] Jadwal penampilan berhasil diperbarui." << endl;
                } else {
                    cout << "[!] Gagal memperbarui (data tidak ditemukan atau jadwal bentrok)." << endl;
                }
            }
        } else if (pilihan == 8) {
            string idPenampilan, idTujuan;
            cout << "ID Penampilan yang dipindah : "; getline(cin, idPenampilan);
            cout << "ID Panggung tujuan          : "; getline(cin, idTujuan);

            int status = pindahChild(L, idPenampilan, idTujuan);
            if (status == 0) {
                cout << "[+] Penampilan berhasil dipindahkan." << endl;
            } else if (status == 1) {
                cout << "[!] ID Penampilan tidak ditemukan." << endl;
            } else if (status == 2) {
                cout << "[!] ID Panggung tujuan tidak ditemukan." << endl;
            } else if (status == 3) {
                cout << "[!] Gagal: Jadwal bentrok di panggung tujuan." << endl;
            } else if (status == 4) {
                cout << "[!] Gagal: Artis bentrok dengan jadwalnya di panggung lain." << endl;
            } else if (status == 5) {
                cout << "[!] Panggung tujuan sama dengan panggung asal." << endl;
            }
        } else if (pilihan == 9) {
            string idPanggung;
            cout << "ID Panggung: "; getline(cin, idPanggung);
            adrPanggung p = findParent(L, idPanggung);
            printChild(p);
        } else if (pilihan == 10) {
            string artis;
            cout << "Nama Artis yang dicari: "; getline(cin, artis);
            cariArtis(L, artis);
        } else if (pilihan == 11) {
            printAll(L);
        } else if (pilihan == 12) {
            rekapFestival(L);
        } else if (pilihan == 13) {
            hapusSemua(L);
            cout << "[+] Semua data festival telah dihapus." << endl;
        } else if (pilihan == 0) {
            hapusSemua(L);
            cout << "Program selesai." << endl;
        } else {
            cout << "[!] Pilihan tidak valid." << endl;
        }
    }

    return 0;
}
