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

        if (!(cin >> pilih)) {
            cout << "Input harus berupa angka. Program dihentikan.\n";
            break;
        }
        cin.ignore(10000, '\n');

        switch (pilih) {
            case 1:
                menuParent();
                break;
            case 2:
                menuChild();
                break;
            case 3:
                cout << "Masukkan ID Wahana: ";
                getline(cin, idWahana);
                callNextQueue(idWahana);
                break;
            case 4:
                printAll();
                break;
            case 5:
                printQueueSummary();
                break;
            case 0:
                cout << "Terima kasih telah menggunakan sistem.\n";
                break;
            default:
                cout << "Pilihan tidak valid.\n";
        }
    } while (pilih != 0);

    clearAll();
    return 0;
}
