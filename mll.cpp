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
    if (findRelation(L, nim, kodeMK) != nullptr) {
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
        while (prev != nullptr && prev->next != P) {
            prev = prev->next;
        }
        if (prev != nullptr) {
            prev->next = P->next;
        }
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
        while (prev != nullptr && prev->next != C) {
            prev = prev->next;
        }
        if (prev != nullptr) {
            prev->next = C->next;
        }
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
    if (kodeLama != kodeBaru && findRelation(L, nim, kodeBaru) != nullptr) {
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
