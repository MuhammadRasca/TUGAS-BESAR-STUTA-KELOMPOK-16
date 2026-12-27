#include "mll.h"

void seedData(ListMLL &kampus) {
    // Data awal mahasiswa (parent) dikosongkan sesuai permintaan.
    // Tambahkan mahasiswa lewat menu 1 ([a] Tambah Mahasiswa).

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
```[cite: 17]

Kalau kamu mau **benar-benar kosong** (baik mahasiswa maupun mata kuliah), cukup hapus blok `InfoMatakuliah` dan `insertLastChild` di dalam `seedData`.
