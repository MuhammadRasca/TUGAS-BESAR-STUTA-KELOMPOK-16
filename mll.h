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
```[cite: 15]

### 2. `mll.cpp`
```cpp
#include "mll.h"

void createList(ListMLL &L) {
    L.firstParent = nullptr;
    L.firstChild = nullptr;
}

adrParent alokasiParent(InfoMahasiswa x) {
    adrParent P = new ElmParent;
    P->info = x;
    P->next = nullptr;
    P->firstRelasi = nullptr;
    return P;
}

adrChild alokasiChild(InfoMatakuliah x) {
    adrChild C = new ElmChild;
    C->info = x;
    C->next = nullptr;
    return C;
}

adrRelasi alokasiRelasi(InfoKRS x, adrChild targetChild) {
    adrRelasi R = new ElmRelasi;
    R->info = x;
    R->toChild = targetChild;
    R->next = nullptr;
    return R;
}

void insertLastParent(ListMLL &L, InfoMahasiswa x) {
    adrParent P = alokasiParent(x);
    if (L.firstParent == nullptr) {
        L.firstParent = P;
    } else {
        adrParent temp = L.firstParent;
        while (temp->next != nullptr) {
            temp = temp->next;
        }
        temp->next = P;
    }
}

void insertLastChild(ListMLL &L, InfoMatakuliah x) {
    adrChild C = alokasiChild(x);
    if (L.firstChild == nullptr) {
        L.firstChild = C;
    } else {
        adrChild temp = L.firstChild;
        while (temp->next != nullptr) {
            temp = temp->next;
        }
        temp->next = C;
    }
}

adrParent findParent(ListMLL L, string nim) {
    adrParent temp = L.firstParent;
    while (temp != nullptr) {
        if (temp->info.nim == nim) {
            return temp;
        }
        temp = temp->next;
    }
    return nullptr;
}

adrChild findChild(ListMLL L, string kodeMK) {
    adrChild temp = L.firstChild;
    while (temp != nullptr) {
        if (temp->info.kodeMK == kodeMK) {
            return temp;
        }
        temp = temp->next;
    }
    return nullptr;
}

bool insertRelation(ListMLL &L, string nim, string kodeMK, InfoKRS krs) {
    adrParent P = findParent(L, nim);
    adrChild C = findChild(L, kodeMK);
    if (P == nullptr || C == nullptr) {
        return false;
    }
    adrRelasi R = alokasiRelasi(krs, C);
    if (P->firstRelasi == nullptr) {
        P->firstRelasi = R;
    } else {
        adrRelasi temp = P->firstRelasi;
        while (temp->next != nullptr) {
            temp = temp->next;
        }
        temp->next = R;
    }
    return true;
}

void showAllParent(ListMLL L) {
    cout << "\n=== DAFTAR MAHASISWA (PARENT) ===\n";
    if (L.firstParent == nullptr) {
        cout << "Kosong.\n";
        return;
    }
    adrParent temp = L.firstParent;
    while (temp != nullptr) {
        cout << "[" << temp->info.nim << "] " << temp->info.nama
             << " | Semester: " << temp->info.semester
             << " | IPK: " << fixed << setprecision(2) << temp->info.ipk << "\n";
        temp = temp->next;
    }
}

void showAllChild(ListMLL L) {
    cout << "\n=== DAFTAR MATA KULIAH (CHILD) ===\n";
    if (L.firstChild == nullptr) {
        cout << "Kosong.\n";
        return;
    }
    adrChild temp = L.firstChild;
    while (temp != nullptr) {
        cout << "[" << temp->info.kodeMK << "] " << temp->info.namaMK
             << " | SKS: " << temp->info.sks
             << " | Kapasitas: " << temp->info.kapasitas << "\n";
        temp = temp->next;
    }
}

void showChildFromParent(ListMLL L, string nim) {
    adrParent P = findParent(L, nim);
    if (P == nullptr) {
        cout << "\nMahasiswa dengan NIM " << nim << " tidak ditemukan.\n";
        return;
    }
    cout << "\n=== MATA KULIAH YANG DIAMBIL: " << P->info.nama << " ===\n";
    adrRelasi rel = P->firstRelasi;
    if (rel == nullptr) {
        cout << "Belum ada mata kuliah yang diambil mahasiswa ini.\n";
        return;
    }
    while (rel != nullptr) {
        if (rel->toChild != nullptr) {
            adrChild c = rel->toChild;
            cout << "- [" << c->info.kodeMK << "] " << c->info.namaMK
                 << " (" << c->info.sks << " SKS)"
                 << " | " << rel->info.tahunAkademik
                 << " " << rel->info.semesterPengambilan
                 << " | Nilai: " << rel->info.nilaiAkhir
                 << " | Status: " << rel->info.statusMK << "\n";
        }
        rel = rel->next;
    }
}

bool deleteParent(ListMLL &L, string nim) {
    adrParent P = findParent(L, nim);
    if (P == nullptr) {
        return false;
    }
    adrRelasi R = P->firstRelasi;
    while (R != nullptr) {
        adrRelasi hapus = R;
        R = R->next;
        delete hapus;
    }
    if (L.firstParent == P) {
        L.firstParent = P->next;
    } else {
        adrParent prev = L.firstParent;
        while (prev->next != P) {
            prev = prev->next;
        }
        prev->next = P->next;
    }
    delete P;
    return true;
}

bool deleteChild(ListMLL &L, string kodeMK) {
    adrChild C = findChild(L, kodeMK);
    if (C == nullptr) {
        return false;
    }
    adrParent P = L.firstParent;
    while (P != nullptr) {
        adrRelasi prevR = nullptr;
        adrRelasi R = P->firstRelasi;
        while (R != nullptr) {
            adrRelasi nextR = R->next;
            if (R->toChild == C) {
                if (prevR == nullptr) {
                    P->firstRelasi = nextR;
                } else {
                    prevR->next = nextR;
                }
                delete R;
            } else {
                prevR = R;
            }
            R = nextR;
        }
        P = P->next;
    }
    if (L.firstChild == C) {
        L.firstChild = C->next;
    } else {
        adrChild prev = L.firstChild;
        while (prev->next != C) {
            prev = prev->next;
        }
        prev->next = C->next;
    }
    delete C;
    return true;
}

bool deleteRelation(ListMLL &L, string nim, string kodeMK) {
    adrParent P = findParent(L, nim);
    if (P == nullptr) {
        return false;
    }
    adrRelasi prevR = nullptr;
    adrRelasi R = P->firstRelasi;
    while (R != nullptr) {
        if (R->toChild != nullptr && R->toChild->info.kodeMK == kodeMK) {
            if (prevR == nullptr) {
                P->firstRelasi = R->next;
            } else {
                prevR->next = R->next;
            }
            delete R;
            return true;
        }
        prevR = R;
        R = R->next;
    }
    return false;
}

adrRelasi findRelation(ListMLL L, string nim, string kodeMK) {
    adrParent P = findParent(L, nim);
    if (P == nullptr) {
        return nullptr;
    }
    adrRelasi R = P->firstRelasi;
    while (R != nullptr) {
        if (R->toChild != nullptr && R->toChild->info.kodeMK == kodeMK) {
            return R;
        }
        R = R->next;
    }
    return nullptr;
}

void showAllParentWithChild(ListMLL L) {
    cout << "\n=== SETIAP MAHASISWA BESERTA MATA KULIAHNYA ===\n";
    if (L.firstParent == nullptr) {
        cout << "Kosong.\n";
        return;
    }
    adrParent P = L.firstParent;
    while (P != nullptr) {
        cout << "[" << P->info.nim << "] " << P->info.nama << "\n";
        adrRelasi R = P->firstRelasi;
        if (R == nullptr) {
            cout << "   (belum mengambil mata kuliah)\n";
        }
        while (R != nullptr) {
            if (R->toChild != nullptr) {
                cout << "   - [" << R->toChild->info.kodeMK << "] "
                     << R->toChild->info.namaMK
                     << " | " << R->info.tahunAkademik << " " << R->info.semesterPengambilan
                     << " | Nilai: " << R->info.nilaiAkhir
                     << " | Status: " << R->info.statusMK << "\n";
            }
            R = R->next;
        }
        P = P->next;
    }
}

void showParentFromChild(ListMLL L, string kodeMK) {
    adrChild C = findChild(L, kodeMK);
    if (C == nullptr) {
        cout << "\nMata kuliah dengan kode " << kodeMK << " tidak ditemukan.\n";
        return;
    }
    cout << "\n=== MAHASISWA YANG MENGAMBIL: " << C->info.namaMK << " ===\n";
    bool ada = false;
    adrParent P = L.firstParent;
    while (P != nullptr) {
        adrRelasi R = P->firstRelasi;
        while (R != nullptr) {
            if (R->toChild == C) {
                cout << "- [" << P->info.nim << "] " << P->info.nama
                     << " | Semester: " << P->info.semester
                     << " | Nilai: " << R->info.nilaiAkhir << "\n";
                ada = true;
            }
            R = R->next;
        }
        P = P->next;
    }
    if (!ada) {
        cout << "Belum ada mahasiswa yang mengambil mata kuliah ini.\n";
    }
}

void countRelationEachParent(ListMLL L) {
    cout << "\n=== JUMLAH MATA KULIAH SETIAP MAHASISWA ===\n";
    if (L.firstParent == nullptr) {
        cout << "Kosong.\n";
        return;
    }
    adrParent P = L.firstParent;
    while (P != nullptr) {
        int jumlah = 0;
        int totalSKS = 0;
        adrRelasi R = P->firstRelasi;
        while (R != nullptr) {
            jumlah++;
            if (R->toChild != nullptr) {
                totalSKS += R->toChild->info.sks;
            }
            R = R->next;
        }
        cout << "[" << P->info.nim << "] " << P->info.nama
             << " : " << jumlah << " mata kuliah (" << totalSKS << " SKS)\n";
        P = P->next;
    }
}

void showAllChildWithParent(ListMLL L) {
    cout << "\n=== SETIAP MATA KULIAH BESERTA MAHASISWANYA ===\n";
    if (L.firstChild == nullptr) {
        cout << "Kosong.\n";
        return;
    }
    adrChild C = L.firstChild;
    while (C != nullptr) {
        cout << "[" << C->info.kodeMK << "] " << C->info.namaMK
             << " (" << C->info.sks << " SKS | Kapasitas: " << C->info.kapasitas << ")\n";
        bool ada = false;
        adrParent P = L.firstParent;
        while (P != nullptr) {
            adrRelasi R = P->firstRelasi;
            while (R != nullptr) {
                if (R->toChild == C) {
                    cout << "   - [" << P->info.nim << "] " << P->info.nama
                         << " | Semester: " << P->info.semester
                         << " | Nilai: " << R->info.nilaiAkhir
                         << " | Status: " << R->info.statusMK << "\n";
                    ada = true;
                }
                R = R->next;
            }
            P = P->next;
        }
        if (!ada) {
            cout << "   (belum ada mahasiswa yang mengambil)\n";
        }
        C = C->next;
    }
}

int countRelationOfChild(ListMLL L, string kodeMK) {
    adrChild C = findChild(L, kodeMK);
    if (C == nullptr) {
        return -1;
    }
    int jumlah = 0;
    adrParent P = L.firstParent;
    while (P != nullptr) {
        adrRelasi R = P->firstRelasi;
        while (R != nullptr) {
            if (R->toChild == C) {
                jumlah++;
            }
            R = R->next;
        }
        P = P->next;
    }
    return jumlah;
}

int countChildWithoutRelation(ListMLL L) {
    int jumlahKosong = 0;
    adrChild C = L.firstChild;
    while (C != nullptr) {
        bool adaRelasi = false;
        adrParent P = L.firstParent;
        while (P != nullptr && !adaRelasi) {
            adrRelasi R = P->firstRelasi;
            while (R != nullptr) {
                if (R->toChild == C) {
                    adaRelasi = true;
                    break;
                }
                R = R->next;
            }
            P = P->next;
        }
        if (!adaRelasi) {
            jumlahKosong++;
        }
        C = C->next;
    }
    return jumlahKosong;
}

bool editRelation(ListMLL &L, string nim, string kodeLama, string kodeBaru) {
    adrParent P = findParent(L, nim);
    if (P == nullptr) {
        return false;
    }
    adrRelasi R = findRelation(L, nim, kodeLama);
    adrChild childBaru = findChild(L, kodeBaru);
    if (R == nullptr || childBaru == nullptr) {
        return false;
    }
    if (findRelation(L, nim, kodeBaru) != nullptr) {
        return false;
    }
    R->toChild = childBaru;
    return true;
}

double konversiNilaiKeBobot(string nilai) {
    if (nilai == "A") return 4.0;
    if (nilai == "A-") return 3.7;
    if (nilai == "B+") return 3.3;
    if (nilai == "B") return 3.0;
    if (nilai == "B-") return 2.7;
    if (nilai == "C+") return 2.3;
    if (nilai == "C") return 2.0;
    if (nilai == "D") return 1.0;
    if (nilai == "E") return 0.0;
    return -1.0;
}

void hitungIPK(ListMLL &L, string nim) {
    adrParent P = findParent(L, nim);
    if (P == nullptr) {
        cout << "\nMahasiswa dengan NIM " << nim << " tidak ditemukan.\n";
        return;
    }
    double totalBobotSKS = 0.0;
    int totalSKS = 0;
    adrRelasi R = P->firstRelasi;
    while (R != nullptr) {
        if (R->toChild != nullptr) {
            double bobot = konversiNilaiKeBobot(R->info.nilaiAkhir);
            if (bobot >= 0.0) {
                totalBobotSKS += bobot * R->toChild->info.sks;
                totalSKS += R->toChild->info.sks;
            }
        }
        R = R->next;
    }
    if (totalSKS == 0) {
        cout << "\nBelum ada nilai akhir yang dapat dihitung untuk " << P->info.nama << ".\n";
        return;
    }
    P->info.ipk = totalBobotSKS / totalSKS;
    cout << "\nIPK terbaru " << P->info.nama << " (" << P->info.nim << ") adalah: "
         << fixed << setprecision(2) << P->info.ipk
         << " (dari " << totalSKS << " SKS yang sudah bernilai).\n";
}
```[cite: 16]

### 3. `main.cpp`
```cpp
#include "mll.h"

void seedData(ListMLL &kampus) {
    // Tidak ada mahasiswa awal; tambah lewat menu 1 ([a]).
    InfoMatakuliah mk1; mk1.kodeMK = "MK001"; mk1.namaMK = "Algoritma"; mk1.sks = 3; mk1.kapasitas = 40;
    InfoMatakuliah mk2; mk2.kodeMK = "MK002"; mk2.namaMK = "Basis Data"; mk2.sks = 3; mk2.kapasitas = 40;
    InfoMatakuliah mk3; mk3.kodeMK = "MK003"; mk3.namaMK = "Struktur Data"; mk3.sks = 4; mk3.kapasitas = 35;
    insertLastChild(kampus, mk1);
    insertLastChild(kampus, mk2);
    insertLastChild(kampus, mk3);
}

int main() {
    ListMLL kampus;
    createList(kampus);
    seedData(kampus);

    int pilihan;
    do {
        cout << "\n--- MENU PENGELOLAAN MAHASISWA DAN MATA KULIAH (PROGRESS 100%) ---\n";
        cout << "1.  [a] Tambah Mahasiswa (Parent)\n";
        cout << "2.  [b] Tambah Mata Kuliah (Child)\n";
        cout << "3.  [c] Hubungkan Mahasiswa ke Mata Kuliah (Relasi KRS)\n";
        cout << "4.  [j] Tampilkan Semua Mahasiswa\n";
        cout << "5.  [k] Tampilkan Semua Mata Kuliah\n";
        cout << "6.  [l] Tampilkan Mata Kuliah dari Mahasiswa Tertentu\n";
        cout << "7.  [g] Cari Mahasiswa berdasarkan NIM\n";
        cout << "8.  [h] Cari Mata Kuliah berdasarkan Kode\n";
        cout << "9.  [d] Hapus Mahasiswa\n";
        cout << "10. [e] Hapus Mata Kuliah\n";
        cout << "11. [f] Hapus Relasi KRS\n";
        cout << "12. [i] Cari Relasi KRS\n";
        cout << "13. [m] Tampilkan Setiap Mahasiswa beserta Mata Kuliahnya\n";
        cout << "14. [o] Tampilkan Mahasiswa dari Mata Kuliah Tertentu\n";
        cout << "15. [p] Hitung Jumlah Mata Kuliah Setiap Mahasiswa\n";
        cout << "16. [n] Tampilkan Setiap Mata Kuliah beserta Mahasiswanya\n";
        cout << "17. [q] Hitung Jumlah Mahasiswa pada Mata Kuliah Tertentu\n";
        cout << "18. [r] Hitung Jumlah Mata Kuliah Tanpa Relasi\n";
        cout << "19. [s] Edit Relasi KRS (Ganti Mata Kuliah)\n";
        cout << "20. [+] Hitung & Perbarui IPK Mahasiswa berdasarkan Nilai KRS\n";
        cout << "0.  Keluar\n";
        cout << "Pilih: ";
        cin >> pilihan;
        cin.ignore();

        if (pilihan == 1) {
            InfoMahasiswa m;
            cout << "NIM: "; getline(cin, m.nim);
            cout << "Nama: "; getline(cin, m.nama);
            cout << "Semester: "; cin >> m.semester;
            cout << "IPK: "; cin >> m.ipk;
            insertLastParent(kampus, m);
            cout << "Mahasiswa berhasil ditambahkan.\n";
        } else if (pilihan == 2) {
            InfoMatakuliah mk;
            cout << "Kode Mata Kuliah: "; getline(cin, mk.kodeMK);
            cout << "Nama Mata Kuliah: "; getline(cin, mk.namaMK);
            cout << "Jumlah SKS: "; cin >> mk.sks;
            cout << "Kapasitas Maksimal: "; cin >> mk.kapasitas;
            insertLastChild(kampus, mk);
            cout << "Mata kuliah berhasil ditambahkan.\n";
        } else if (pilihan == 3) {
            string nim, kode;
            InfoKRS krs;
            cout << "NIM Mahasiswa: "; getline(cin, nim);
            cout << "Kode Mata Kuliah: "; getline(cin, kode);
            cout << "Tahun Akademik (cth 2026/2027): "; getline(cin, krs.tahunAkademik);
            cout << "Semester Pengambilan (Ganjil/Genap): "; getline(cin, krs.semesterPengambilan);
            cout << "Nilai Akhir (isi - jika belum ada): "; getline(cin, krs.nilaiAkhir);
            cout << "Status (Sedang Diambil/Selesai): "; getline(cin, krs.statusMK);
            if (insertRelation(kampus, nim, kode, krs)) {
                cout << "Relasi KRS berhasil dibuat.\n";
            } else {
                cout << "Gagal! Pastikan NIM dan Kode Mata Kuliah valid.\n";
            }
        } else if (pilihan == 4) {
            showAllParent(kampus);
        } else if (pilihan == 5) {
            showAllChild(kampus);
        } else if (pilihan == 6) {
            string nim;
            cout << "Masukkan NIM Mahasiswa: "; getline(cin, nim);
            showChildFromParent(kampus, nim);
        } else if (pilihan == 7) {
            string nim;
            cout << "Masukkan NIM Mahasiswa: "; getline(cin, nim);
            adrParent P = findParent(kampus, nim);
            if (P != nullptr) {
                cout << "Ditemukan: [" << P->info.nim << "] " << P->info.nama
                     << " | Semester: " << P->info.semester
                     << " | IPK: " << fixed << setprecision(2) << P->info.ipk << "\n";
            } else {
                cout << "Mahasiswa tidak ditemukan.\n";
            }
        } else if (pilihan == 8) {
            string kode;
            cout << "Masukkan Kode Mata Kuliah: "; getline(cin, kode);
            adrChild C = findChild(kampus, kode);
            if (C != nullptr) {
                cout << "Ditemukan: [" << C->info.kodeMK << "] " << C->info.namaMK
                     << " | SKS: " << C->info.sks
                     << " | Kapasitas: " << C->info.kapasitas << "\n";
            } else {
                cout << "Mata kuliah tidak ditemukan.\n";
            }
        } else if (pilihan == 9) {
            string nim;
            cout << "NIM Mahasiswa yang dihapus: "; getline(cin, nim);
            if (deleteParent(kampus, nim)) {
                cout << "Mahasiswa dan seluruh relasi KRS-nya berhasil dihapus.\n";
            } else {
                cout << "Mahasiswa tidak ditemukan.\n";
            }
        } else if (pilihan == 10) {
            string kode;
            cout << "Kode Mata Kuliah yang dihapus: "; getline(cin, kode);
            if (deleteChild(kampus, kode)) {
                cout << "Mata kuliah dan semua relasinya berhasil dihapus.\n";
            } else {
                cout << "Mata kuliah tidak ditemukan.\n";
            }
        } else if (pilihan == 11) {
            string nim, kode;
            cout << "NIM Mahasiswa: "; getline(cin, nim);
            cout << "Kode Mata Kuliah: "; getline(cin, kode);
            if (deleteRelation(kampus, nim, kode)) {
                cout << "Relasi KRS berhasil dihapus.\n";
            } else {
                cout << "Relasi tidak ditemukan.\n";
            }
        } else if (pilihan == 12) {
            string nim, kode;
            cout << "NIM Mahasiswa: "; getline(cin, nim);
            cout << "Kode Mata Kuliah: "; getline(cin, kode);
            adrRelasi R = findRelation(kampus, nim, kode);
            if (R != nullptr) {
                cout << "Relasi ditemukan: " << R->info.tahunAkademik << " "
                     << R->info.semesterPengambilan
                     << " | Nilai: " << R->info.nilaiAkhir
                     << " | Status: " << R->info.statusMK << "\n";
            } else {
                cout << "Relasi tidak ditemukan.\n";
            }
        } else if (pilihan == 13) {
            showAllParentWithChild(kampus);
        } else if (pilihan == 14) {
            string kode;
            cout << "Masukkan Kode Mata Kuliah: "; getline(cin, kode);
            showParentFromChild(kampus, kode);
        } else if (pilihan == 15) {
            countRelationEachParent(kampus);
        } else if (pilihan == 16) {
            showAllChildWithParent(kampus);
        } else if (pilihan == 17) {
            string kode;
            cout << "Masukkan Kode Mata Kuliah: "; getline(cin, kode);
            int hasil = countRelationOfChild(kampus, kode);
            if (hasil == -1) {
                cout << "Mata kuliah tidak ditemukan.\n";
            } else {
                cout << "Jumlah mahasiswa yang mengambil " << kode << " : " << hasil << " mahasiswa.\n";
            }
        } else if (pilihan == 18) {
            int kosong = countChildWithoutRelation(kampus);
            cout << "Jumlah mata kuliah yang belum diambil mahasiswa mana pun: " << kosong << " mata kuliah.\n";
        } else if (pilihan == 19) {
            string nim, kodeLama, kodeBaru;
            cout << "NIM Mahasiswa: "; getline(cin, nim);
            cout << "Kode Mata Kuliah Lama: "; getline(cin, kodeLama);
            cout << "Kode Mata Kuliah Baru: "; getline(cin, kodeBaru);
            if (editRelation(kampus, nim, kodeLama, kodeBaru)) {
                cout << "Relasi KRS berhasil diperbarui ke " << kodeBaru << ".\n";
            } else {
                cout << "Gagal memperbarui relasi! Pastikan NIM, kode lama, dan kode baru valid serta belum terduplikasi.\n";
            }
        } else if (pilihan == 20) {
            string nim;
            cout << "Masukkan NIM Mahasiswa: "; getline(cin, nim);
            hitungIPK(kampus, nim);
        }
    } while (pilihan != 0);

    return 0;
}
```[cite: 15, 16, 17]
