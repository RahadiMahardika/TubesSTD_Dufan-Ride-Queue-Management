#include "DufanQueue.h"
#include <iostream>
using namespace std;

Wahana* headParent = nullptr;
int nomorAntreanBerikutnya = 1;

// Membuat node Parent.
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

// Membuat node Child.
Pengunjung* createChild(string id, string nama, int nomor) {
    Pengunjung* baru = new Pengunjung;
    baru->idPengunjung = id;
    baru->namaPengunjung = nama;
    baru->nomorAntrean = nomor;
    baru->next = nullptr;
    return baru;
}

// Mencari Parent berdasarkan ID.
Wahana* findParent(string id) {
    Wahana* bantu = headParent;
    while (bantu != nullptr) {
        if (bantu->idWahana == id) return bantu;
        bantu = bantu->next;
    }
    return nullptr;
}

// Mencari Child pada kedua antrean milik Parent tertentu.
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

// Memastikan ID pengunjung unik di seluruh wahana.
bool idPengunjungSudahAda(string id) {
    Wahana* p = headParent;
    while (p != nullptr) {
        if (findChild(p, id) != nullptr) return true;
        p = p->next;
    }
    return false;
}

// INSERT PARENT
void insertParent(string id, string nama, string status) {
    if (id.empty() || nama.empty()) {
        cout << "ID dan nama wahana tidak boleh kosong.\n";
        return;
    }
    if (status != "Operasional" && status != "Maintenance") {
        cout << "Status harus Operasional atau Maintenance.\n";
        return;
    }
    if (findParent(id) != nullptr) {
        cout << "ID wahana sudah digunakan.\n";
        return;
    }

    Wahana* baru = createParent(id, nama, status);
    if (headParent == nullptr) {
        headParent = baru;
    } else {
        Wahana* bantu = headParent;
        while (bantu->next != nullptr) bantu = bantu->next;
        bantu->next = baru;
    }
    cout << "Wahana berhasil ditambahkan.\n";
}

// DELETE PARENT
void deleteParent(string id) {
    Wahana* bantu = headParent;
    Wahana* sebelum = nullptr;

    while (bantu != nullptr && bantu->idWahana != id) {
        sebelum = bantu;
        bantu = bantu->next;
    }
    if (bantu == nullptr) {
        cout << "Wahana tidak ditemukan.\n";
        return;
    }

    if (sebelum == nullptr) headParent = bantu->next;
    else sebelum->next = bantu->next;

    clearChildList(bantu->headReguler);
    clearChildList(bantu->headVIP);
    delete bantu;
    cout << "Wahana dan seluruh antreannya berhasil dihapus.\n";
}

// PRINT PARENT
void printParent() {
    if (headParent == nullptr) {
        cout << "Belum ada data wahana.\n";
        return;
    }

    cout << "\n========== DAFTAR WAHANA ==========\n";
    Wahana* bantu = headParent;
    while (bantu != nullptr) {
        cout << "ID: " << bantu->idWahana
             << " | Nama: " << bantu->namaWahana
             << " | Status: " << bantu->status << '\n';
        bantu = bantu->next;
    }
}

// INSERT CHILD
void insertChild(string idWahana, string idPengunjung,
                 string namaPengunjung, int jenis) {
    Wahana* parent = findParent(idWahana);

    if (parent == nullptr) {
        cout << "Wahana tidak ditemukan.\n";
        return;
    }
    if (parent->status != "Operasional") {
        cout << "Wahana sedang Maintenance. Antrean tidak dapat ditambahkan.\n";
        return;
    }
    if (idPengunjung.empty() || namaPengunjung.empty()) {
        cout << "ID dan nama pengunjung tidak boleh kosong.\n";
        return;
    }
    if (idPengunjungSudahAda(idPengunjung)) {
        cout << "ID pengunjung sudah digunakan.\n";
        return;
    }
    if (jenis != 1 && jenis != 2) {
        cout << "Jenis antrean tidak valid. Pilih 1 atau 2.\n";
        return;
    }

    Pengunjung* baru = createChild(idPengunjung, namaPengunjung,
                                   nomorAntreanBerikutnya++);
    Pengunjung*& head = (jenis == 1) ? parent->headReguler : parent->headVIP;

    if (head == nullptr) head = baru;
    else {
        Pengunjung* bantu = head;
        while (bantu->next != nullptr) bantu = bantu->next;
        bantu->next = baru;
    }

    cout << "Pengunjung berhasil masuk antrean "
         << (jenis == 1 ? "Reguler" : "VIP")
         << ". Nomor antrean: " << baru->nomorAntrean << '\n';
}

// DELETE CHILD
void deleteChild(string idWahana, string idPengunjung) {
    Wahana* parent = findParent(idWahana);
    if (parent == nullptr) {
        cout << "Wahana tidak ditemukan.\n";
        return;
    }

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
            cout << "Pengunjung berhasil dihapus dari antrean "
                 << (jenis == 1 ? "Reguler" : "VIP") << ".\n";
            return;
        }
    }
    cout << "Pengunjung tidak ditemukan pada wahana tersebut.\n";
}

// UPDATE CHILD
void updateChild(string idWahana, string idPengunjung, string namaBaru) {
    Wahana* parent = findParent(idWahana);
    if (parent == nullptr) {
        cout << "Wahana tidak ditemukan.\n";
        return;
    }
    Pengunjung* child = findChild(parent, idPengunjung);
    if (child == nullptr) {
        cout << "Pengunjung tidak ditemukan.\n";
        return;
    }
    if (namaBaru.empty()) {
        cout << "Nama baru tidak boleh kosong.\n";
        return;
    }

    child->namaPengunjung = namaBaru;
    cout << "Nama pengunjung berhasil diperbarui.\n";
}

// PRINT CHILD per Parent
void printChildByParent(Wahana* parent) {
    if (parent == nullptr) {
        cout << "Wahana tidak ditemukan.\n";
        return;
    }

    cout << "\nWahana: " << parent->namaWahana
         << " (" << parent->idWahana << ")"
         << " | Status: " << parent->status << '\n';

    cout << "\n--- ANTREAN REGULER ---\n";
    Pengunjung* bantu = parent->headReguler;
    if (bantu == nullptr) cout << "Belum ada antrean Reguler.\n";
    while (bantu != nullptr) {
        cout << "No. " << bantu->nomorAntrean << " | "
             << bantu->idPengunjung << " | "
             << bantu->namaPengunjung << '\n';
        bantu = bantu->next;
    }

    cout << "\n--- ANTREAN VIP ---\n";
    bantu = parent->headVIP;
    if (bantu == nullptr) cout << "Belum ada antrean VIP.\n";
    while (bantu != nullptr) {
        cout << "No. " << bantu->nomorAntrean << " | "
             << bantu->idPengunjung << " | "
             << bantu->namaPengunjung << '\n';
        bantu = bantu->next;
    }
}

// PRINT ALL
void printAll() {
    if (headParent == nullptr) {
        cout << "Belum ada data.\n";
        return;
    }

    cout << "\n========== SELURUH DATA MULTI LINKED LIST ==========\n";
    Wahana* bantu = headParent;
    while (bantu != nullptr) {
        printChildByParent(bantu);
        cout << "----------------------------------------------------\n";
        bantu = bantu->next;
    }
}

// Panggil antrean (VIP diprioritaskan)
void callNextQueue(string idWahana) {
    Wahana* parent = findParent(idWahana);
    if (parent == nullptr) {
        cout << "Wahana tidak ditemukan.\n";
        return;
    }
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

// Ubah status wahana
void changeRideStatus(string idWahana, string statusBaru) {
    Wahana* parent = findParent(idWahana);
    if (parent == nullptr) {
        cout << "Wahana tidak ditemukan.\n";
        return;
    }
    if (statusBaru != "Operasional" && statusBaru != "Maintenance") {
        cout << "Status harus Operasional atau Maintenance.\n";
        return;
    }
    parent->status = statusBaru;
    cout << "Status wahana berhasil diubah menjadi " << statusBaru << ".\n";
}

// Ringkasan antrean
void printQueueSummary() {
    if (headParent == nullptr) {
        cout << "Belum ada data wahana.\n";
        return;
    }

    cout << "\n========== RINGKASAN ANTREAN ==========\n";
    Wahana* p = headParent;
    while (p != nullptr) {
        int jumlahReguler = 0;
        int jumlahVIP = 0;

        Pengunjung* c = p->headReguler;
        while (c != nullptr) {
            ++jumlahReguler;
            c = c->next;
        }

        c = p->headVIP;
        while (c != nullptr) {
            ++jumlahVIP;
            c = c->next;
        }

        cout << p->namaWahana
             << " | Reguler: " << jumlahReguler
             << " | VIP: " << jumlahVIP
             << " | Total: " << jumlahReguler + jumlahVIP << '\n';
        p = p->next;
    }
}

// Bebaskan satu list Child
void clearChildList(Pengunjung*& head) {
    while (head != nullptr) {
        Pengunjung* hapus = head;
        head = head->next;
        delete hapus;
    }
}

// Bebaskan semua
void clearAll() {
    while (headParent != nullptr) {
        Wahana* hapus = headParent;
        headParent = headParent->next;
        clearChildList(hapus->headReguler);
        clearChildList(hapus->headVIP);
        delete hapus;
    }
}

// Data awal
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

// Menu Parent
void menuParent() {
    int pilih;
    string id, nama, status;

    do {
        cout << "\n===== KELOLA PARENT / WAHANA =====\n";
        cout << "1. Tambah Wahana\n";
        cout << "2. Hapus Wahana\n";
        cout << "3. Cari Wahana\n";
        cout << "4. Tampilkan Semua Wahana\n";
        cout << "5. Ubah Status Wahana\n";
        cout << "0. Kembali\n";
        cout << "Pilih: ";
        cin >> pilih;
        cin.ignore(10000, '\n');

        switch (pilih) {
            case 1:
                cout << "ID Wahana: ";
                getline(cin, id);
                cout << "Nama Wahana: ";
                getline(cin, nama);
                cout << "Status (Operasional/Maintenance): ";
                getline(cin, status);
                insertParent(id, nama, status);
                break;
            case 2:
                cout << "ID Wahana yang dihapus: ";
                getline(cin, id);
                deleteParent(id);
                break;
            case 3: {
                cout << "ID Wahana yang dicari: ";
                getline(cin, id);
                Wahana* p = findParent(id);
                if (p != nullptr)
                    cout << "Ditemukan: " << p->namaWahana
                         << " | Status: " << p->status << '\n';
                else
                    cout << "Wahana tidak ditemukan.\n";
                break;
            }
            case 4:
                printParent();
                break;
            case 5:
                cout << "ID Wahana: ";
                getline(cin, id);
                cout << "Status baru: ";
                getline(cin, status);
                changeRideStatus(id, status);
                break;
            case 0:
                break;
            default:
                cout << "Pilihan tidak valid.\n";
        }
    } while (pilih != 0);
}

// Menu Child
void menuChild() {
    int pilih, jenis;
    string idWahana, idPengunjung, nama;

    do {
        cout << "\n===== KELOLA CHILD / ANTREAN =====\n";
        cout << "1. Tambah Pengunjung\n";
        cout << "2. Hapus Pengunjung\n";
        cout << "3. Cari Pengunjung\n";
        cout << "4. Ubah Nama Pengunjung\n";
        cout << "5. Tampilkan Antrean per Wahana\n";
        cout << "0. Kembali\n";
        cout << "Pilih: ";
        cin >> pilih;
        cin.ignore(10000, '\n');

        switch (pilih) {
            case 1:
                cout << "ID Wahana: ";
                getline(cin, idWahana);
                cout << "ID Pengunjung: ";
                getline(cin, idPengunjung);
                cout << "Nama Pengunjung: ";
                getline(cin, nama);
                cout << "Jenis (1=Reguler, 2=VIP): ";
                cin >> jenis;
                cin.ignore(10000, '\n');
                insertChild(idWahana, idPengunjung, nama, jenis);
                break;
            case 2:
                cout << "ID Wahana: ";
                getline(cin, idWahana);
                cout << "ID Pengunjung: ";
                getline(cin, idPengunjung);
                deleteChild(idWahana, idPengunjung);
                break;
            case 3: {
                cout << "ID Pengunjung: ";
                getline(cin, idPengunjung);

                Wahana* p = headParent;
                Pengunjung* c = nullptr;
                string jenisAntrean;

                while (p != nullptr && c == nullptr) {
                    c = p->headReguler;

                    while (c != nullptr && c->idPengunjung != idPengunjung) {
                        c = c->next;
                    }

                    if (c != nullptr) {
                        jenisAntrean = "Reguler";
                        break;
                    }

                    c = p->headVIP;

                    while (c != nullptr && c->idPengunjung != idPengunjung) {
                        c = c->next;
                    }

                    if (c != nullptr) {
                        jenisAntrean = "VIP";
                        break;
                    }

                    p = p->next;
                }

                if (c != nullptr) {
                    cout << "\n===== DATA PENGUNJUNG =====\n";
                    cout << "ID Pengunjung  : " << c->idPengunjung << '\n';
                    cout << "Nama           : " << c->namaPengunjung << '\n';
                    cout << "Nomor Antrean  : " << c->nomorAntrean << '\n';
                    cout << "Jenis Antrean  : " << jenisAntrean << '\n';
                    cout << "ID Wahana      : " << p->idWahana << '\n';
                    cout << "Nama Wahana    : " << p->namaWahana << '\n';
                } else {
                    cout << "Pengunjung tidak ditemukan.\n";
                }

                break;
            }
            case 4:
                cout << "ID Wahana: ";
                getline(cin, idWahana);
                cout << "ID Pengunjung: ";
                getline(cin, idPengunjung);
                cout << "Nama baru: ";
                getline(cin, nama);
                updateChild(idWahana, idPengunjung, nama);
                break;
            case 5:
                cout << "ID Wahana: ";
                getline(cin, idWahana);
                printChildByParent(findParent(idWahana));
                break;
            case 0:
                break;
            default:
                cout << "Pilihan tidak valid.\n";
        }
    } while (pilih != 0);
}
