# TubesSTD_Dufan-Ride-Queue-Management
Tubes_Semester3

Berikut format laporan keseluruhan yang sudah disesuaikan persis dengan gaya laporan kating (**kak Joanne**), simple, to the point, tanpa bagian 1.6 yang kurang srek, dan sudah disinkronkan dengan kode final lu.

---

# LAPORAN TUGAS BESAR
## Implementasi Struktur Data Multi Linked List pada Sistem Manajemen Antrean Wahana Dufan (Dufan Ride Queue Management)
Disusun untuk memenuhi Tugas Besar Mata Kuliah Struktur Data (STD)

*(Sisipkan Logo Telkom University di sini)*

[Nama Anggota 1] [NIM]  
[Nama Anggota 2] [NIM]  
Kelas: [Kelas]  
Dosen Pengampu: [Nama Dosen]  

**PROGRAM STUDI S1 REKAYASA PERANGKAT LUNAK / INFORMATIKA**  
**FAKULTAS INFORMATIKA**  
**UNIVERSITAS TELKOM**  
**DESEMBER 2025 / 2026**

---

### A. Tujuan Tugas
Tujuan dari tugas besar mata kuliah Struktur Data ini adalah untuk mempelajari dan mengimplementasikan konsep struktur data Multi Linked List (MLL) menggunakan bahasa pemrograman C++. Pada tugas ini, kami mengimplementasikan struktur MLL dengan dua child list per parent berdasarkan studi kasus nyata berupa sistem antrean wahana di Dufan. Pengerjaan tugas besar ini bertujuan untuk memahami cara merancang struktur data bertingkat, mengimplementasikan operasi dasar seperti penambahan node (insert), pencarian (search), pembaruan (update), penghapusan (delete), serta penerapan logika antrean FIFO dengan prioritas VIP dan dealokasi memori dinamis.

### B. Deskripsi Studi Kasus dan Diagram Multi Linked List
1. **Deskripsi Studi Kasus**
Studi kasus yang digunakan pada tugas besar ini adalah sistem manajemen antrean wahana Dufan. Struktur data disusun secara bertingkat (hierarki dua level), di mana:
- **Node Parent (`Wahana`)** merepresentasikan wahana yang ada di Dufan (seperti Halilintar, Kora-Kora, Hysteria) beserta status operasionalnya (`Operasional` atau `Maintenance`).
- **Node Child (`Pengunjung`)** merepresentasikan pengunjung yang mengantre. Setiap wahana memiliki **dua jalur child list terpisah**, yaitu antrean **Reguler** (`headReguler`) dan antrean **VIP** (`headVIP`).
- Setiap pengunjung memiliki nomor antrean unik yang terus bertambah secara global lintas wahana.

Struktur ini sesuai untuk direpresentasikan menggunakan Multi Linked List karena satu parent (wahana) dapat memiliki banyak child (pengunjung) yang terbagi ke dalam dua jalur antrean berbeda.

2. **Struktur Multi Linked List**
*(Sisipkan gambar diagram seperti berikut)*

```text
Parent List (Wahana)
│
├── [W01 | Halilintar | Operasional]
│   ├── headReguler ──> [P001 | Andi | No.1] ──> [P002 | Budi | No.2] ──> nullptr
│   └── headVIP     ──> [P003 | Citra | No.3] ──> nullptr
│   │
│   └── next ──┐
│              ▼
├── [W02 | Kora-Kora | Operasional]
│   ├── headReguler ──> [P004 | Doni | No.4] ──> nullptr
│   └── headVIP     ──> [P005 | Eka | No.5] ──> nullptr
│   │
│   └── next ──┐
│              ▼
└── [W03 | Hysteria | Operasional]
    ├── headReguler ──> [P006 | Fajar | No.6] ──> nullptr
    ├── headVIP     ──> nullptr
    └── next        ──> nullptr
```

### C. Implementasi Kode Program

#### 1. Struktur Data yang Digunakan
Struktur data yang digunakan adalah Multi Linked List (MLL) dengan dua child list pada setiap parent. Setiap node parent memiliki pointer ke child pertama untuk jalur Reguler, child pertama untuk jalur VIP, dan pointer `next` ke wahana berikutnya.

```cpp
struct Pengunjung {
    string idPengunjung;
    string namaPengunjung;
    int nomorAntrean;
    Pengunjung* next;
};

struct Wahana {
    string idWahana;
    string namaWahana;
    string status; // "Operasional" atau "Maintenance"
    Pengunjung* headReguler;
    Pengunjung* headVIP;
    Wahana* next;
};
```

#### 2. Pembuatan Node
Fungsi `createParent` dan `createChild` digunakan untuk membuat node baru dengan mengalokasikan memori dinamis dan menginisialisasi seluruh pointer bernilai `nullptr`.

```cpp
Wahana* createParent(string id, string nama, string status) {
    Wahana* baru = new Wahana;
    baru->idWahana = id;
    baru->namaWahana = nama;
    baru->status = status;
    baru->headReguler = nullptr;
    baru->headVIP = nullptr;
    baru->next = nullptr;
    return baru;
}

Pengunjung* createChild(string id, string nama, int nomor) {
    Pengunjung* baru = new Pengunjung;
    baru->idPengunjung = id;
    baru->namaPengunjung = nama;
    baru->nomorAntrean = nomor;
    baru->next = nullptr;
    return baru;
}
```

#### 3. Inisialisasi Data Awal
Fungsi `isiDataAwal` membentuk 3 wahana awal dan 6 pengunjung secara langsung menggunakan `createParent` dan `createChild` agar tidak menampilkan pesan notifikasi saat program pertama kali dijalankan.

```cpp
void isiDataAwal() {
    Wahana* w1 = createParent("W01", "Halilintar", "Operasional");
    Wahana* w2 = createParent("W02", "Kora-Kora", "Operasional");
    Wahana* w3 = createParent("W03", "Hysteria", "Operasional");

    headParent = w1;
    w1->next = w2;
    w2->next = w3;

    w1->headReguler = createChild("P001", "Andi", nomorAntreanBerikutnya++);
    w1->headReguler->next = createChild("P002", "Budi", nomorAntreanBerikutnya++);
    w1->headVIP = createChild("P003", "Citra", nomorAntreanBerikutnya++);

    w2->headReguler = createChild("P004", "Doni", nomorAntreanBerikutnya++);
    w2->headVIP = createChild("P005", "Eka", nomorAntreanBerikutnya++);

    w3->headReguler = createChild("P006", "Fajar", nomorAntreanBerikutnya++);
}
```

#### 4. Penambahan Node (Insert Parent & Child)
Fungsi `insertParent` menambahkan wahana di akhir list setelah validasi input. Fungsi `insertChild` menambahkan pengunjung di ekor antrean (FIFO) pada jalur Reguler atau VIP sesuai input jenis.

```cpp
void insertParent(string id, string nama, string status) {
    // validasi input & ID unik
    Wahana* baru = createParent(id, nama, status);
    if (headParent == nullptr) {
        headParent = baru;
    } else {
        Wahana* bantu = headParent;
        while (bantu->next != nullptr) bantu = bantu->next;
        bantu->next = baru;
    }
}

void insertChild(string idWahana, string idPengunjung,
                 string namaPengunjung, int jenis) {
    Wahana* parent = findParent(idWahana);
    // validasi wahana, status Operasional, dan ID pengunjung unik
    Pengunjung* baru = createChild(idPengunjung, namaPengunjung,
                                   nomorAntreanBerikutnya++);
    Pengunjung*& head = (jenis == 1) ? parent->headReguler : parent->headVIP;
    if (head == nullptr) head = baru;
    else {
        Pengunjung* bantu = head;
        while (bantu->next != nullptr) bantu = bantu->next;
        bantu->next = baru;
    }
}
```

#### 5. Pencarian Node
Fungsi `findParent` mencari wahana berdasarkan ID, sedangkan `findChild` mencari pengunjung pada kedua jalur antrean (Reguler dan VIP) milik wahana tersebut. Fungsi `idPengunjungSudahAda` digunakan untuk memastikan ID pengunjung unik di seluruh wahana.

```cpp
Wahana* findParent(string id) {
    Wahana* bantu = headParent;
    while (bantu != nullptr) {
        if (bantu->idWahana == id) return bantu;
        bantu = bantu->next;
    }
    return nullptr;
}

Pengunjung* findChild(Wahana* parent, string idPengunjung) {
    if (parent == nullptr) return nullptr;
    Pengunjung* bantu = parent->headReguler;
    while (bantu != nullptr) {
        if (bantu->idPengunjung == idPengunjung) return bantu;
        bantu = bantu->next;
    }
    bantu = parent->headVIP;
    while (bantu != nullptr) {
        if (bantu->idPengunjung == idPengunjung) return bantu;
        bantu = bantu->next;
    }
    return nullptr;
}
```

#### 6. Penghapusan Node (Delete Parent & Child)
Fungsi `deleteChild` menghapus pengunjung dari antrean Reguler atau VIP pada wahana tertentu. Fungsi `deleteParent` menghapus node wahana beserta seluruh child list di dalamnya menggunakan `clearChildList`.

```cpp
void deleteChild(string idWahana, string idPengunjung) {
    Wahana* parent = findParent(idWahana);
    if (parent == nullptr) return;

    for (int jenis = 1; jenis <= 2; ++jenis) {
        Pengunjung*& head = (jenis == 1) ? parent->headReguler : parent->headVIP;
        Pengunjung* bantu = head;
        Pengunjung* sebelum = nullptr;
        while (bantu != nullptr && bantu->idPengunjung != idPengunjung) {
            sebelum = bantu;
            bantu = bantu->next;
        }
        if (bantu != nullptr) {
            if (sebelum == nullptr) head = bantu->next;
            else sebelum->next = bantu->next;
            delete bantu;
            return;
        }
    }
}

void deleteParent(string id) {
    Wahana* bantu = headParent;
    Wahana* sebelum = nullptr;
    // cari node wahana...
    clearChildList(bantu->headReguler);
    clearChildList(bantu->headVIP);
    delete bantu;
}
```

#### 7. Pemanggilan Antrean dengan Prioritas VIP (`callNextQueue`)
Fitur utama program ini memanggil pengunjung paling depan untuk naik wahana. Jika antrean VIP masih memiliki pengunjung, maka pengunjung VIP yang dipanggil terlebih dahulu. Jika VIP kosong, maka pengunjung Reguler yang dipanggil. Node yang dipanggil langsung dihapus dari memori.

```cpp
void callNextQueue(string idWahana) {
    Wahana* parent = findParent(idWahana);
    if (parent == nullptr) return;
    if (parent->status != "Operasional") {
        cout << "Wahana sedang Maintenance. Pemanggilan dihentikan.\n";
        return;
    }

    bool dariVIP = (parent->headVIP != nullptr);
    Pengunjung*& head = dariVIP ? parent->headVIP : parent->headReguler;

    if (head == nullptr) {
        cout << "Tidak ada pengunjung dalam antrean wahana ini.\n";
        return;
    }

    Pengunjung* dipanggil = head;
    head = head->next;

    cout << "\nPENGUNJUNG DIPANGGIL\n";
    cout << "Wahana        : " << parent->namaWahana << '\n';
    cout << "ID Pengunjung : " << dipanggil->idPengunjung << '\n';
    cout << "Nama          : " << dipanggil->namaPengunjung << '\n';
    cout << "Nomor Antrean : " << dipanggil->nomorAntrean << '\n';
    cout << "Jenis         : " << (dariVIP ? "VIP" : "Reguler") << '\n';

    delete dipanggil;
}
```

#### 8. Update, Status Wahana, dan Dealokasi Memori
- `updateChild`: mengubah nama pengunjung berdasarkan ID pada wahana tertentu.
- `changeRideStatus`: mengubah status wahana antara `Operasional` dan `Maintenance`.
- `printQueueSummary`: menampilkan ringkasan jumlah antrean Reguler, VIP, dan total tiap wahana.
- `clearAll`: membebaskan seluruh child list dan parent list agar tidak terjadi *memory leak*.

#### 9. Program Utama (Main Program)
Pada fungsi `main`, program memanggil data awal, menampilkan menu utama untuk mengelola wahana, antrean, pemanggilan VIP, tampilan seluruh data, dan ringkasan antrean, lalu membersihkan memori di akhir program.

```cpp
#include "DufanQueue.h"
#include <iostream>
using namespace std;

int main() {
    isiDataAwal();

    int pilih;
    string idWahana;

    do {
        cout << "\n============================================\n";
        cout << "       DUFAN RIDE QUEUE MANAGEMENT\n";
        cout << "============================================\n";
        cout << "1. Kelola Data Wahana (Parent)\n";
        cout << "2. Kelola Antrean Pengunjung (Child)\n";
        cout << "3. Panggil Antrean (VIP diprioritaskan)\n";
        cout << "4. Tampilkan Seluruh Data\n";
        cout << "5. Lihat Jumlah Antrean\n";
        cout << "0. Keluar\n";
        cout << "Pilih menu: ";

        if (!(cin >> pilih)) break;
        cin.ignore(10000, '\n');

        switch (pilih) {
            case 1: menuParent(); break;
            case 2: menuChild(); break;
            case 3:
                cout << "Masukkan ID Wahana: ";
                getline(cin, idWahana);
                callNextQueue(idWahana);
                break;
            case 4: printAll(); break;
            case 5: printQueueSummary(); break;
            case 0: cout << "Terima kasih telah menggunakan sistem.\n"; break;
            default: cout << "Pilihan tidak valid.\n";
        }
    } while (pilih != 0);

    clearAll();
    return 0;
}
```

### D. Hasil Output dan Analisis

#### 1. Hasil Output Program
Setelah program dijalankan, sistem langsung masuk ke menu utama tanpa menampilkan notifikasi insert data awal. Berikut contoh pengujian fitur:

*(Sisipkan screenshot terminal program di sini)*

Contoh output saat menampilkan seluruh data awal (Menu 4):
```text
========== SELURUH DATA MULTI LINKED LIST ==========

Wahana: Halilintar (W01) | Status: Operasional

--- ANTREAN REGULER ---
No. 1 | P001 | Andi
No. 2 | P002 | Budi

--- ANTREAN VIP ---
No. 3 | P003 | Citra
----------------------------------------------------
Wahana: Kora-Kora (W02) | Status: Operasional

--- ANTREAN REGULER ---
No. 4 | P004 | Doni

--- ANTREAN VIP ---
No. 5 | P005 | Eka
----------------------------------------------------
Wahana: Hysteria (W03) | Status: Operasional

--- ANTREAN REGULER ---
No. 6 | P006 | Fajar

--- ANTREAN VIP ---
Belum ada antrean VIP.
```

Contoh output saat memanggil antrean pada `W01` (Menu 3):
```text
PENGUNJUNG DIPANGGIL
Wahana        : Halilintar
ID Pengunjung : P003
Nama          : Citra
Nomor Antrean : 3
Jenis         : VIP
```

#### 2. Analisis Hasil
a. **Tampilan Data Multi Linked List (Menu 4)**
Program berhasil menampilkan seluruh parent (`Wahana`) beserta kedua child list-nya (`Reguler` dan `VIP`) secara berurutan. Data awal terdiri dari 3 wahana dan 6 pengunjung yang tersebar sesuai jalurnya masing-masing.

b. **Pemanggilan Antrean dengan Prioritas VIP (Menu 3)**
Saat `W01` dipanggil, pengunjung pertama yang keluar adalah `Citra` (VIP, nomor 3), bukan `Andi` (Reguler, nomor 1). Ini membuktikan bahwa antrean VIP diprioritaskan terlebih dahulu. Setelah VIP kosong, pemanggilan berikutnya baru mengambil dari antrean Reguler (`Andi`).

c. **Validasi Maintenance dan ID Unik**
Jika status wahana diubah menjadi `Maintenance` melalui menu Kelola Wahana, maka penambahan pengunjung ke wahana tersebut dan pemanggilan antreannya akan ditolak oleh sistem. Selain itu, ID pengunjung dicek secara global ke seluruh wahana sehingga tidak bisa terjadi duplikasi ID.

d. **Ringkasan Antrean (Menu 5)**
Fitur ringkasan menampilkan jumlah pengunjung Reguler, VIP, dan total per wahana dengan akurat sesuai jumlah node aktual pada masing-masing child list.

e. **Pembersihan Memori**
Saat program keluar (Menu 0), fungsi `clearAll()` menghapus seluruh child list Reguler, child list VIP, dan parent list. Program berakhir normal tanpa *memory leak*.

### E. Kesimpulan
Berdasarkan hasil perancangan, implementasi, dan pengujian program yang telah dilakukan, dapat diambil beberapa kesimpulan sebagai berikut:
1. Struktur data Multi Linked List (MLL) dapat diimplementasikan untuk merepresentasikan hubungan satu-ke-banyak bertingkat dua, yaitu satu Wahana (parent) memiliki dua daftar Pengunjung (child Reguler dan child VIP).
2. Operasi dasar CRUD (Create, Read, Update, Delete) pada parent maupun child dapat diimplementasikan dengan baik, dilengkapi validasi status wahana dan keunikan ID pengunjung lintas wahana.
3. Penerapan konsep antrean FIFO digabungkan dengan prioritas VIP pada fungsi `callNextQueue`, sehingga jalur VIP selalu dilayani lebih dahulu sebelum jalur Reguler.
4. Fitur pendukung seperti pencarian pengunjung lintas wahana, pengubahan status Operasional/Maintenance, dan ringkasan jumlah antrean berjalan sesuai logika bisnis yang dirancang.
5. Dealokasi memori menggunakan `clearChildList` dan `clearAll` memastikan seluruh node dinamis terhapus dengan benar saat program berakhir.

Link Git: [Sisipkan link repository GitHub kelompok]
