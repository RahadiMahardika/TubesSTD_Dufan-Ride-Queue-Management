#ifndef DUFAN_QUEUE_H
#define DUFAN_QUEUE_H

#include <string>
using namespace std;

// CHILD
struct Pengunjung {
    string idPengunjung;
    string namaPengunjung;
    int nomorAntrean;
    Pengunjung* next;
};

// PARENT
struct Wahana {
    string idWahana;
    string namaWahana;
    string status;
    Pengunjung* headReguler;
    Pengunjung* headVIP;
    Wahana* next;
};

// ADT Parent
Wahana* createParent(string id, string nama, string status);
void insertParent(string id, string nama, string status);
void deleteParent(string id);
Wahana* findParent(string id);
void printParent();

// ADT Child
Pengunjung* createChild(string id, string nama, int nomor);
Pengunjung* findChild(Wahana* parent, string idPengunjung);
void insertChild(string idWahana, string idPengunjung, string namaPengunjung, int jenis);
void deleteChild(string idWahana, string idPengunjung);
void updateChild(string idWahana, string idPengunjung, string namaBaru);
void printChildByParent(Wahana* parent);
void printAll();

// Fitur tambahan
void callNextQueue(string idWahana);
void changeRideStatus(string idWahana, string statusBaru);
void printQueueSummary();

// Helper
bool idPengunjungSudahAda(string id);

// Inisialisasi, menu, dealokasi
void isiDataAwal();
void menuParent();
void menuChild();
void clearChildList(Pengunjung*& head);
void clearAll();

#endif
