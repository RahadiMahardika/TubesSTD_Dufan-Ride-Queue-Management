# TubesSTD_Dufan-Ride-Queue-Management
Tubes_Semester3

LAPORAN TUGAS BESAR  

Implementasi Struktur Data Multi Linked List pada Sistem Manajemen Antrean Wahana Dufan (Dufan Ride Queue Management) 

Disusun untuk memenuhi Tugas Besar Mata Kuliah Struktur Data (STD) 

 

 

 

Rahadi Mahardika Wiranggana – 103022530014 

Achmad Fasha Hidayat – 103022500002 

Kelas: SE-49-03 

Dosen Pengampu: I Gede Manggala Putra 

 

PROGRAM STUDI S1 REKAYASA PERANGKAT LUNAK  

FAKULTAS INFORMATIKA  

UNIVERSITAS TELKOM  

DESEMBER 2026 

 

Tujuan Tugas 

	Tujuan dari tugas besar mata Kuliah Struktur Data ini adalah mempelajari dan mengimplementasikan konsep struktur data Multi Linked List (MLL) menggunakan bahasa pemrograman C++. Pada tugas ini, kami mengimplementasikan struktur MLL dengan dua child list per parent berdasarkan studi kasus nyata berupa sistem antrean wahana di Dufan. Pengerjaan tugas besar ini bertujuan untuk memahami cara merancang struktur data bertingkat, mengimplementasikan operasi dasar seperti penambahan node (insert), pencarian (search), pembaruan (update), penghapusan (delete), serta penerapan logika  FIFO (First in First Out) dengan prioritas VIP dan dealokasi memori dinamis.  

 

Deskripsi Studi Kasus dan Diagram Multi Linked List 

Deskripsi Studi Kasus  

Studi kasus yang digunakan pada tugas besar ini adalah sistem manajemen antrean wahana Dufan. Struktur data disusun secara bertingkat (hierarki dua level) di mana: 

 

Node Parent (Wahana) merepresentasikan wahana yang ada di Dufan (seperti Halilintar, Kora-Kora, Hysteria) beserta status operasionalnya (Operasional atau Maintenance). 

Node Child (Pengunjung) merepresentasikan pengunjung yang mengantre. Setiap wahana memiliki dua jalur child list terpisah, yaitu antrean Reguler (headReguler) dan antrean VIP (headVIP). 

Setiap pengunjung memiliki nomor antrean unik yang terus bertambah secara global lintas wahana. 

Struktur ini sesuai untuk direpresentasikan menggunakan Multi Linked List karena satu parent (wahana) dapat memiliki banyak child (pengunjung) yang terbagi ke dalam dua jalur antrean berbeda. 

 

Struktur Multi Linked List 

 

 

 

 

 

 

 

 

 

Implementasi Kode Program 

Struktur Data yang Digunakan 

Struktur data yang digunakan adalah Multi Linked List (MLL) dengan dua child list pada setiap parent. Setiap node parent memiliki pointer ke child pertama untuk jalur Reguler, child pertama untuk jalur VIP, dan pointer next ke wahana berikutnya. 

 

 

 

Pembuatan Node 

Fungsi createParent dan createChild digunakan untuk membuat node baru dengan mengalokasikan memori dinamis dan menginisialisasi seluruh pointer bernilai nullptr. 

 

 

 

 

 

 

 

 

Inisialisasi Data Awal 

Fungsi isiDataAwal membentuk 3 wahana awal dan 6 pengunjung secara langsung menggunakan creatParent dan createChild. 

 

 

 

Penambahan Node (Insert Parent & Child) 

Fungsi insertParent menambahkan wahana di akhir list setelah validasi input. Fungsi insertChild menambahkan pengunjung di ekor antrean (FIFO) pada jalur Reguler atau VIP sesuai input jenis. 

 

 

 

 

 

Pencarian Node 

Fungsi findParent mencari wahana berdasarkan ID, sedangkan findChild mencari pengunjung pada kedua jalur antrean (Reguler dan VIP) milik wahana tersebut. idPengunjung digunakan untuk memastikan ID pengunjung unik di sekuruh wahana. 

 

 

 

 

 

Penghapusan Node (Delete Parent & Child) 

Fungsi deleteChild menghapus pengunjung dari antrean Reguler atau VIP pada wahana tertentu. Fungsi deleteParent menghapus node wahana beserta seluruh child list di dalamnya menggunakan clearChildList. 

 

 

 

 

 

 

 

 

 

 

 

 

 

Pemanggilan Antrean dengan Prioritas VIP (callNextQueue) 

Fitur utama program ini memanggil pengunjung paling depan untuk naik wahana. Jika antrean VIP masih memiliki pengunjung, maka pengunjung VIP yang dipanggil terlebih dahulu. Jika VIP kosong, maka pengunjung Reguler yang dipanggil. Node yang dipanggil langsung dihapus dari memori. 

 

 

 

Update, Status Wahana, dan Dealokasi Memori 

updateChild : mengubah nama pengunjung berdasarkan ID pada wahana tertentu. 

changeRideStatus : mengubah status wahana antara Operasional dan Maintenance. 

printQueueSummary :  menampilkan ringkasan jumlah antrean Reguler, VIP, dan total tiap wahana. 

ClearAll : membebaskan seluruh child list dan parent list agar tidak terjadi memory leak. 

 

 

 

 

 

 

 

 

 

 

 

 

 

 

 

 

 

Program Utama (Main Program) 

Pada main, program memanggil data awal, menampilkan menu utama untuk mengelola wahana, antrean, pemanggilan VIP, tampilan seluruh data, dan ringkasan antrean, lalu membersihkan memori di akhir program. 

 

 

 

Hasil Output dan Analisis 

 
1. Hasil Output Program  
 Setelah program dijalankan, sistem langsung masuk ke menu utama tanpa menampilkan notifikasi insert data awal. Berikut contoh pengujian fitur: 
 
 
 
Contoh Output Saat menampilkan seluruh data awal (Menu 4): 

 

Contoh output saat memanggil antrean pada W01 (Menu 3): 
 

 

 
2.  Analisis Hasil  
 
a. Tampilan Data Multi Linked List (Menu 4) 
Program berhasil menampilkan seluruh parent (Wahana) beserta kedua child list-nya (Reguler dan VIP) secara berurutan. Data awal terdiri dari 3 wahana dan 6 pengunjung yang tersebar sesuai jalurnya masing-masing. 

b. Pemanggilan Antrean dengan Prioritas VIP (Menu 3) 
Saat W01 dipanggil, pengunjung pertama yang keluar adalah Citra (VIP, nomor 3), bukan Andi (Reguler, nomor 1). Ini membuktikan bahwa antrean VIP diprioritaskan terlebih dahulu. Setelah VIP kosong, pemanggilan berikutnya baru mengambil dari antrean Reguler (Andi). 

c. Validasi Maintenance dengan ID Unik 
Jika status wahana diubah menjadi Maintenance melalui menu Kelola Wahana, maka penambahan pengunjung ke wahana tersebut dan pemanggilan antreannya akan ditolak oleh sistem. Selain itu, ID pengunjung dicek secara global ke seluruh wahana sehingga tidak bisa terjadi duplikasi ID. 

d. Ringkasan Antrean (Menu 5) 
Fitur ringkasan menampilkan jumlah pengunjung Reguler, VIP, dan total per wahana dengan akurat sesuai jumlah node aktual pada masing-masing child list. 

e. Pembersihan Memori 
Saat program keluar (Menu 0), fungsi clearAll() menghapus seluruh child list Reguler, child list VIP, dan parent list. Program berakhir normal tanpa memory leak. 

 

Kesimpulan 
Berdasarkan hasil perancangan, implementasi, dan pengujian program yang telah dilakukan, dapat diambil beberapa kesimpulan sebagai berikut: 

 

Struktur data Multi Linked List (MLL) dapat diimplementasikan untuk merepresentasikan hubungan satu-ke-banyak bertingkat dua, yaitu satu Wahana (parent) memiliki dua daftar Pengunjung (child Reguler dan child VIP). 

Operasi dasar CRUD (Create, Read, Update, Delete) pada parent maupun child dapat diimplementasikan dengan baik, dilengkapi validasi status wahana dan keunikan ID pengunjung lintas wahana. 

Penerapan konsep antrean FIFO digabungkan dengan prioritas VIP pada fungsi callNextQueue, sehingga jalur VIP selalu dilayani lebih dahulu sebelum jalur Reguler. 

Fitur pendukung seperti pencarian pengunjung lintas wahana, pengubahan status Operasional/Maintenance, dan ringkasan jumlah antrean berjalan sesuai logika bisnis yang dirancang. 

Dealokasi memori menggunakan clearChildList dan clearAll memastikan seluruh node dinamis terhapus dengan benar saat program berakhir. 

 

Link Git: https://github.com/RahadiMahardika/TubesSTD_Dufan-Ride-Queue Management/tree/main 

 

 

 

 

 

 

 

 

 

 

 

 

 

 
