/* ==========================================================================
   SECTION 1 : HEADER / LIBRARY
   ========================================================================== */
#include <iostream>
#include <fstream>
#include <sstream>
#include <iomanip>
#include <string>
#include <cstdlib>
#include <cctype>
#include <ctime>

using namespace std;


/* ==========================================================================
   SECTION 2 : STRUKTUR DATA (STRUCT)
   ========================================================================== */
struct Barang {
    string kode;
    string nama;
    string kategori;
    int hargaBeli;
    int hargaJual;
    int stok;
    int stokMinimum;
    bool aktif;
};

struct Penjualan {
    string idTransaksi;
    string kodeBarang;
    int jumlah;
    int totalBayar;
    int laba;
    int waktu;
};


/* ==========================================================================
   SECTION 3 : VARIABEL GLOBAL & KONSTANTA
   ========================================================================== */
const int MAX_DATA = 100;
Barang daftarBarang[MAX_DATA];
int jumlahBarang = 0;

const int MAX_TRX = 500;
Penjualan riwayatJual[MAX_TRX];
int jumlahTransaksi = 0;


/* ==========================================================================
   SECTION 4 : DEKLARASI FUNGSI (PROTOTYPE)
   ========================================================================== */
void muatDataFile();
void simpanDataFile();
void tambahBarang();
void tampilkanBarang();
void ubahBarang();
void hapusBarang();
void transaksiKasir();
void restokBarang();
void cekStokMinimum();
void cariDanFilterBarang();
void urutkanBarang();
void laporanKeuangan();
int cariIndeksBarang(string pesanPrompt);
string buatKodeBarang();


/* ==========================================================================
   SECTION 5 : FUNGSI BANTU STRING
   (rapikan, huruf besar/kecil, pencocokan nama)
   ========================================================================== */
string rapikan(string s) {
    size_t awal = s.find_first_not_of(" \t\r\n");
    if (awal == string::npos) return "";
    size_t akhir = s.find_last_not_of(" \t\r\n");
    return s.substr(awal, akhir - awal + 1);
}

string huruf_besar(string s) {
    for (size_t i = 0; i < s.size(); i++) s[i] = (char)toupper((unsigned char)s[i]);
    return s;
}

string huruf_kecil(string s) {
    for (size_t i = 0; i < s.size(); i++) s[i] = (char)tolower((unsigned char)s[i]);
    return s;
}

bool namaCocok(const string& nama, const string& kata) {
    string n = huruf_kecil(nama);
    string k = huruf_kecil(kata);
    if (k.size() < 2) return false;
    size_t pos = n.find(k);
    while (pos != string::npos) {
        if (pos == 0 || n[pos - 1] == ' ') return true;
        pos = n.find(k, pos + 1);
    }
    return false;
}


/* ==========================================================================
   SECTION 6 : FUNGSI INPUT & VALIDASI
   (bacaBaris, ubahKeAngka, inputAngka, bacaTeks)
   ========================================================================== */
string bacaBaris(string pesan) {
    cout << pesan;
    string s;
    if (!getline(cin, s)) {
        cout << "\n[Info] Input berakhir. Menyimpan data...\n";
        simpanDataFile();
        exit(0);
    }
    return rapikan(s);
}

bool ubahKeAngka(const string& s, int& hasil) {
    if (s.empty() || s.size() > 10) return false;
    size_t mulai = 0;
    bool negatif = false;
    if (s[0] == '-') { negatif = true; mulai = 1; }
    if (mulai >= s.size() || s.size() - mulai > 9) return false;
    long long nilai = 0;
    for (size_t i = mulai; i < s.size(); i++) {
        if (!isdigit((unsigned char)s[i])) return false;
        nilai = nilai * 10 + (s[i] - '0');
    }
    hasil = (int)(negatif ? -nilai : nilai);
    return true;
}

int inputAngka(string pesan, int minimum = 0, int maksimum = 1000000000) {
    while (true) {
        string s = bacaBaris(pesan);
        int nilai;
        if (!ubahKeAngka(s, nilai)) {
            cout << "[Error] Input harus berupa angka bulat! Silakan coba lagi.\n";
        } else if (nilai < minimum || nilai > maksimum) {
            cout << "[Error] Angka harus antara " << minimum << " dan " << maksimum << ".\n";
        } else {
            return nilai;
        }
    }
}

string bacaTeks(string pesan) {
    while (true) {
        string s = bacaBaris(pesan);
        if (s.empty()) {
            cout << "[Error] Isian tidak boleh kosong.\n";
        } else if (s.find(';') != string::npos) {
            cout << "[Error] Tanda ; tidak boleh dipakai.\n";
        } else {
            return s;
        }
    }
}


/* ==========================================================================
   SECTION 7 : FUNGSI UTILITAS TAMPILAN
   ========================================================================== */
void bersihLayar() {
#ifdef _WIN32
    system("cls");
#else
    system("clear");
#endif
}


/* ==========================================================================
   SECTION 8 : FUNGSI UTAMA (MAIN) & MENU PROGRAM
   ========================================================================== */
int main() {
    srand((unsigned int)time(NULL));
    muatDataFile();

    int pilihan;
    do {
        bersihLayar();

        /* ----- Tampilan Menu Utama ----- */
        cout << "===========================================\n";
        cout << "         TOKO KELONTONG ELEKTRO            \n";
        cout << "===========================================\n";
        cout << " 1. Kelola Barang                         \n";
        cout << " 2. Transaksi Kasir (Penjualan)           \n";
        cout << " 3. Cari & Filter Barang                  \n";
        cout << " 4. Urutkan Data Barang (Sorting Manual)  \n";
        cout << " 5. Laporan Keuangan & Statistik          \n";
        cout << " 6. Keluar & Simpan Data                  \n";
        cout << "===========================================\n";
        pilihan = inputAngka("Pilih Menu [1-6]: ", 0, 1000);

        /* ----- Pemilihan Menu Utama ----- */
        switch (pilihan) {

            /* --- Menu 1 : Kelola Barang (Sub-Menu) --- */
            case 1: {
                int subPilih;
                do {
                    cout << "\n--- KELOLA BARANG ---\n";
                    cout << "1. Tambah Barang Baru\n";
                    cout << "2. Tampilkan Daftar Barang\n";
                    cout << "3. Ubah Data Barang\n";
                    cout << "4. Hapus / Nonaktifkan Barang\n";
                    cout << "5. Restok Barang\n";
                    cout << "6. Cek Stok Minimum\n";
                    cout << "7. Kembali ke Menu Utama\n";
                    subPilih = inputAngka("Pilih sub-menu [1-7]: ", 0, 1000);
                    if (subPilih == 1) tambahBarang();
                    else if (subPilih == 2) tampilkanBarang();
                    else if (subPilih == 3) ubahBarang();
                    else if (subPilih == 4) hapusBarang();
                    else if (subPilih == 5) restokBarang();
                    else if (subPilih == 6) cekStokMinimum();
                    else if (subPilih != 7) cout << "[Error] Pilihan tidak valid! Masukkan angka 1 sampai 7.\n";
                } while (subPilih != 7);
                break;
            }

            /* --- Menu 2 : Transaksi Kasir --- */
            case 2:
                transaksiKasir();
                break;

            /* --- Menu 3 : Cari & Filter Barang --- */
            case 3:
                cariDanFilterBarang();
                break;

            /* --- Menu 4 : Urutkan Barang --- */
            case 4:
                urutkanBarang();
                break;

            /* --- Menu 5 : Laporan Keuangan --- */
            case 5:
                laporanKeuangan();
                break;

            /* --- Menu 6 : Keluar & Simpan --- */
            case 6:
                simpanDataFile();
                cout << "\nTerima kasih telah menggunakan Toko Kelontong Elektro! Data berhasil disimpan.\n";
                break;

            /* --- Pilihan Tidak Valid --- */
            default:
                cout << "\nPilihan tidak valid! Masukkan angka 1 sampai 6.\n";
        }
        if (pilihan != 6) {
            bacaBaris("\nTekan Enter untuk melanjutkan...");
        }
    } while (pilihan != 6);

    return 0;
}


/* ==========================================================================
   SECTION 9 : FILE HANDLING - MUAT DATA (BACA FILE)
   ========================================================================== */
void muatDataFile() {
    int barisRusak = 0;

    /* ----- 9.1 Membaca data barang dari folder "data" ----- */
    ifstream fileBarang("data/data_barang.txt");
    if (fileBarang.is_open()) {
        string baris;
        jumlahBarang = 0;
        while (getline(fileBarang, baris) && jumlahBarang < MAX_DATA) {
            baris = rapikan(baris);
            if (baris.empty()) continue;

            stringstream ss(baris);
            Barang b;
            string hb, hj, st, sm, status;
            getline(ss, b.kode, ';');
            getline(ss, b.nama, ';');
            getline(ss, b.kategori, ';');
            getline(ss, hb, ';');
            getline(ss, hj, ';');
            getline(ss, st, ';');
            getline(ss, sm, ';');
            getline(ss, status, ';');

            if (b.kode.empty() || !ubahKeAngka(rapikan(hb), b.hargaBeli) ||
                !ubahKeAngka(rapikan(hj), b.hargaJual) || !ubahKeAngka(rapikan(st), b.stok) ||
                !ubahKeAngka(rapikan(sm), b.stokMinimum)) {
                barisRusak++;
                continue;
            }
            b.kode = huruf_besar(rapikan(b.kode));
            b.aktif = (rapikan(status) == "1");
            daftarBarang[jumlahBarang] = b;
            jumlahBarang++;
        }
        fileBarang.close();
    }

    /* ----- 9.2 Membaca riwayat penjualan dari folder "data" ----- */
    ifstream fileTrx("data/riwayat_penjualan.txt");
    if (fileTrx.is_open()) {
        string baris;
        jumlahTransaksi = 0;
        while (getline(fileTrx, baris) && jumlahTransaksi < MAX_TRX) {
            baris = rapikan(baris);
            if (baris.empty()) continue;

            stringstream ss(baris);
            Penjualan p;
            string jml, tot, lb, wk;
            getline(ss, p.idTransaksi, ';');
            getline(ss, p.kodeBarang, ';');
            getline(ss, jml, ';');
            getline(ss, tot, ';');
            getline(ss, lb, ';');
            getline(ss, wk, ';');

            if (p.idTransaksi.empty() || !ubahKeAngka(rapikan(jml), p.jumlah) ||
                !ubahKeAngka(rapikan(tot), p.totalBayar) || !ubahKeAngka(rapikan(lb), p.laba) ||
                !ubahKeAngka(rapikan(wk), p.waktu)) {
                barisRusak++;
                continue;
            }
            riwayatJual[jumlahTransaksi] = p;
            jumlahTransaksi++;
        }
        fileTrx.close();
    }

    /* ----- 9.3 Peringatan jika ada baris data rusak ----- */
    if (barisRusak > 0) {
        cout << "[Peringatan] " << barisRusak << " baris data rusak dan dilewati.\n";
    }
}


/* ==========================================================================
   SECTION 10 : FILE HANDLING - SIMPAN DATA (TULIS FILE)
   ========================================================================== */
void simpanDataFile() {
    /* ----- 10.1 Menyimpan data barang ke folder "data" ----- */
    ofstream fileBarang("data/data_barang.txt");
    for (int i = 0; i < jumlahBarang; i++) {
        fileBarang << daftarBarang[i].kode << ";"
                   << daftarBarang[i].nama << ";"
                   << daftarBarang[i].kategori << ";"
                   << daftarBarang[i].hargaBeli << ";"
                   << daftarBarang[i].hargaJual << ";"
                   << daftarBarang[i].stok << ";"
                   << daftarBarang[i].stokMinimum << ";"
                   << (daftarBarang[i].aktif ? "1" : "0") << "\n";
    }
    fileBarang.close();

    /* ----- 10.2 Menyimpan riwayat penjualan ke folder "data" ----- */
    ofstream fileTrx("data/riwayat_penjualan.txt");
    for (int i = 0; i < jumlahTransaksi; i++) {
        fileTrx << riwayatJual[i].idTransaksi << ";"
                << riwayatJual[i].kodeBarang << ";"
                << riwayatJual[i].jumlah << ";"
                << riwayatJual[i].totalBayar << ";"
                << riwayatJual[i].laba << ";"
                << riwayatJual[i].waktu << "\n";
    }
    fileTrx.close();
}


/* ==========================================================================
   SECTION 11 : FUNGSI PENCARIAN INDEKS & PEMBUATAN KODE BARANG
   ========================================================================== */
int cariIndeksBarang(string pesanPrompt) {
    string keyword = bacaBaris(pesanPrompt);
    if (keyword.empty()) return -1;
    string kataBesar = huruf_besar(keyword);
    string kataKecil = huruf_kecil(keyword);

    int ditemukanIdx = -1;
    int jumlahCocok = 0;

    /* ----- Tahap 1: cocok persis (kode / nama lengkap) ----- */
    for (int i = 0; i < jumlahBarang; i++) {
        if (daftarBarang[i].aktif &&
            (huruf_besar(daftarBarang[i].kode) == kataBesar || huruf_kecil(daftarBarang[i].nama) == kataKecil)) {
            ditemukanIdx = i;
            jumlahCocok = 1;
            break;
        }
    }

    /* ----- Tahap 2: cocok sebagian pada kata di nama barang ----- */
    if (ditemukanIdx == -1) {
        for (int i = 0; i < jumlahBarang; i++) {
            if (daftarBarang[i].aktif && namaCocok(daftarBarang[i].nama, keyword)) {
                ditemukanIdx = i;
                jumlahCocok++;
            }
        }
    }

    /* ----- Hasil: tidak ada / ganda / tunggal ----- */
    if (jumlahCocok == 0) {
        return -1;
    } else if (jumlahCocok > 1) {
        cout << "[Info] Ditemukan beberapa barang dengan kata kunci tersebut. Mohon lebih spesifik atau gunakan Kode Unik.\n";
        return -1;
    }

    return ditemukanIdx;
}

string buatKodeBarang() {
    // Kode selalu diawali BRG, diikuti 3 angka acak (001-999) yang belum dipakai
    while (true) {
        int angka = rand() % 999 + 1;
        stringstream ss;
        ss << "BRG" << setw(3) << setfill('0') << angka;
        string kode = ss.str();

        bool dipakai = false;
        for (int i = 0; i < jumlahBarang; i++) {
            if (huruf_besar(daftarBarang[i].kode) == kode) {
                dipakai = true;
                break;
            }
        }
        if (!dipakai) return kode;
    }
}


/* ==========================================================================
   SECTION 12 : KELOLA BARANG - TAMBAH BARANG BARU
   ========================================================================== */
void tambahBarang() {
    if (jumlahBarang >= MAX_DATA) {
        cout << "[Error] Kapasitas penyimpanan barang penuh!\n";
        return;
    }

    Barang b;
    cout << "\n--- TAMBAH BARANG BARU ---\n";
    b.nama = bacaTeks("Nama Barang: ");
    b.kategori = bacaTeks("Kategori (Misal: Sembako/Makanan): ");

    b.kode = buatKodeBarang();
    cout << "Kode Barang (otomatis): " << b.kode << "\n";

    b.hargaBeli = inputAngka("Harga Beli (Rp): ", 0, 100000000);
    b.hargaJual = inputAngka("Harga Jual (Rp): ", 0, 100000000);
    b.stok = inputAngka("Jumlah Stok Awal: ", 0, 1000000);
    b.stokMinimum = inputAngka("Batas Stok Minimum: ", 0, 1000000);
    b.aktif = true;

    daftarBarang[jumlahBarang] = b;
    jumlahBarang++;
    cout << "[Sukses] Barang berhasil ditambahkan dengan kode " << b.kode << "!\n";
}


/* ==========================================================================
   SECTION 13 : KELOLA BARANG - TAMPILKAN DAFTAR BARANG
   ========================================================================== */
void tampilkanBarang() {
    cout << "\n====================================================================================\n";
    cout << setw(9) << "KODE" << setw(20) << "NAMA BARANG" << setw(15) << "KATEGORI"
         << setw(10) << "JUAL" << setw(8) << "STOK" << setw(10) << "MIN STOK" << setw(12) << "STATUS" << endl;
    cout << "====================================================================================\n";

    for (int i = 0; i < jumlahBarang; i++) {
        cout << setw(9) << daftarBarang[i].kode
             << setw(20) << daftarBarang[i].nama
             << setw(15) << daftarBarang[i].kategori
             << setw(10) << daftarBarang[i].hargaJual
             << setw(8) << daftarBarang[i].stok
             << setw(10) << daftarBarang[i].stokMinimum
             << setw(12) << (daftarBarang[i].aktif ? "Aktif" : "Nonaktif") << endl;
    }
    cout << "====================================================================================\n";
}


/* ==========================================================================
   SECTION 14 : KELOLA BARANG - UBAH DATA BARANG
   ========================================================================== */
void ubahBarang() {
    cout << "\n--- UBAH DATA BARANG ---\n";
    tampilkanBarang();

    int idx = cariIndeksBarang("Masukkan Kode atau Nama Barang yang ingin diubah: ");
    if (idx == -1) {
        cout << "[Error] Barang tidak ditemukan atau hasil pencarian ganda!\n";
        return;
    }

    cout << "\nBarang ditemukan: " << daftarBarang[idx].nama << " (" << daftarBarang[idx].kode << ")\n";
    cout << "Pilih bagian yang ingin diubah:\n";
    cout << "1. Nama Barang\n";
    cout << "2. Kategori\n";
    cout << "3. Harga Beli\n";
    cout << "4. Harga Jual\n";
    cout << "5. Jumlah Stok\n";
    cout << "6. Batas Stok Minimum\n";
    cout << "7. Ubah Semua Data\n";

    int pilihUbah = inputAngka("Pilih opsi [1-7]: ", 0, 1000);

    switch (pilihUbah) {
        case 1:
            daftarBarang[idx].nama = bacaTeks("Nama Baru: ");
            break;
        case 2:
            daftarBarang[idx].kategori = bacaTeks("Kategori Baru: ");
            break;
        case 3:
            daftarBarang[idx].hargaBeli = inputAngka("Harga Beli Baru (Rp): ", 0, 100000000);
            break;
        case 4:
            daftarBarang[idx].hargaJual = inputAngka("Harga Jual Baru (Rp): ", 0, 100000000);
            break;
        case 5:
            daftarBarang[idx].stok = inputAngka("Jumlah Stok Terbaru: ", 0, 1000000);
            break;
        case 6:
            daftarBarang[idx].stokMinimum = inputAngka("Batas Minimum Terbaru: ", 0, 1000000);
            break;
        case 7:
            daftarBarang[idx].nama = bacaTeks("Nama Baru: ");
            daftarBarang[idx].kategori = bacaTeks("Kategori Baru: ");
            daftarBarang[idx].hargaBeli = inputAngka("Harga Beli Baru (Rp): ", 0, 100000000);
            daftarBarang[idx].hargaJual = inputAngka("Harga Jual Baru (Rp): ", 0, 100000000);
            daftarBarang[idx].stok = inputAngka("Jumlah Stok Terbaru: ", 0, 1000000);
            daftarBarang[idx].stokMinimum = inputAngka("Batas Minimum Terbaru: ", 0, 1000000);
            break;
        default:
            cout << "[Error] Pilihan tidak valid!\n";
            return;
    }
    cout << "[Sukses] Data barang berhasil diperbarui!\n";
}


/* ==========================================================================
   SECTION 15 : KELOLA BARANG - HAPUS / NONAKTIFKAN BARANG
   ========================================================================== */
void hapusBarang() {
    cout << "\n--- NONAKTIFKAN BARANG ---\n";
    int idx = cariIndeksBarang("Masukkan Kode atau Nama Barang yang ingin dinonaktifkan: ");
    if (idx == -1) {
        cout << "[Error] Barang tidak ditemukan!\n";
        return;
    }

    daftarBarang[idx].aktif = false;
    cout << "[Sukses] Barang \"" << daftarBarang[idx].nama << "\" berhasil dinonaktifkan.\n";
}


/* ==========================================================================
   SECTION 16 : TRANSAKSI KASIR (PENJUALAN)
   ========================================================================== */
void transaksiKasir() {
    if (jumlahTransaksi >= MAX_TRX) {
        cout << "[Error] Kapasitas riwayat transaksi penuh!\n";
        return;
    }

    cout << "\n--- TRANSAKSI KASIR PENJUALAN ---\n";
    tampilkanBarang();

    /* ----- 16.1 Pilih barang & validasi stok ----- */
    int idx = cariIndeksBarang("Masukkan Kode atau Nama Barang yang dibeli: ");
    if (idx == -1 || !daftarBarang[idx].aktif) {
        cout << "[Error] Barang tidak ditemukan atau berstatus nonaktif!\n";
        return;
    }

    int jumlahBeli = inputAngka("Masukkan Jumlah Beli: ", 1, 1000000);
    if (jumlahBeli > daftarBarang[idx].stok) {
        cout << "[Error] Stok tidak mencukupi! Sisa stok saat ini: " << daftarBarang[idx].stok << "\n";
        return;
    }

    /* ----- 16.2 Hitung subtotal ----- */
    long long subtotalBesar = (long long)daftarBarang[idx].hargaJual * jumlahBeli;
    if (subtotalBesar > 2000000000LL) {
        cout << "[Error] Total belanja terlalu besar untuk diproses.\n";
        return;
    }
    int subtotal = (int)subtotalBesar;

    /* ----- 16.3 Hitung diskon, total bayar & laba ----- */
    int persenDiskon = 0;
    if (subtotal >= 100000) {
        persenDiskon = 10;
    } else if (subtotal >= 50000) {
        persenDiskon = 5;
    }

    int totalBayar = subtotal - (subtotal * persenDiskon / 100);
    int labaSatuan = daftarBarang[idx].hargaJual - daftarBarang[idx].hargaBeli;
    int totalLaba = labaSatuan * jumlahBeli - (subtotal - totalBayar);

    /* ----- 16.4 Kurangi stok & catat riwayat transaksi ----- */
    daftarBarang[idx].stok -= jumlahBeli;

    Penjualan p;
    stringstream ssId;
    ssId << "TRX" << setw(3) << setfill('0') << (jumlahTransaksi + 1);
    p.idTransaksi = ssId.str();
    p.kodeBarang = daftarBarang[idx].kode;
    p.jumlah = jumlahBeli;
    p.totalBayar = totalBayar;
    p.laba = totalLaba;
    p.waktu = 101;

    riwayatJual[jumlahTransaksi] = p;
    jumlahTransaksi++;

    /* ----- 16.5 Cetak struk belanja ----- */
    cout << "\n===================================\n";
    cout << "           STRUK BELANJA           \n";
    cout << "===================================\n";
    cout << "ID Transaksi : " << p.idTransaksi << "\n";
    cout << "Barang       : " << daftarBarang[idx].nama << " (x" << jumlahBeli << ")\n";
    cout << "Subtotal     : Rp " << subtotal << "\n";
    if (persenDiskon > 0) {
        cout << "Diskon       : " << persenDiskon << "%\n";
    }
    cout << "Total Bayar  : Rp " << totalBayar << "\n";
    cout << "===================================\n";
    cout << "[Sukses] Transaksi berhasil dicatat!\n";
}


/* ==========================================================================
   SECTION 17 : KELOLA BARANG - RESTOK BARANG
   ========================================================================== */
void restokBarang() {
    cout << "\n--- RESTOK BARANG ---\n";
    tampilkanBarang();

    int idx = cariIndeksBarang("Masukkan Kode atau Nama Barang yang akan direstok: ");
    if (idx == -1) {
        cout << "[Error] Barang tidak ditemukan atau hasil pencarian ganda!\n";
        return;
    }

    cout << "Barang: " << daftarBarang[idx].nama << " (" << daftarBarang[idx].kode
         << ") | Stok saat ini: " << daftarBarang[idx].stok << "\n";
    int tambahan = inputAngka("Masukkan jumlah stok tambahan: ", 1, 1000000);
    if ((long long)daftarBarang[idx].stok + tambahan > 1000000000LL) {
        cout << "[Error] Total stok terlalu besar.\n";
        return;
    }
    daftarBarang[idx].stok += tambahan;
    cout << "[Sukses] Stok berhasil ditambah! Stok sekarang: " << daftarBarang[idx].stok << "\n";
}


/* ==========================================================================
   SECTION 18 : KELOLA BARANG - CEK STOK MINIMUM
   ========================================================================== */
void cekStokMinimum() {
    cout << "\n--- CEK STOK MINIMUM ---\n";
    bool adaPeringatan = false;

    cout << setw(9) << "KODE" << setw(20) << "NAMA BARANG" << setw(10) << "STOK"
         << setw(12) << "MIN STOK" << setw(16) << "STATUS" << endl;
    cout << "-------------------------------------------------------------------\n";
    for (int i = 0; i < jumlahBarang; i++) {
        if (daftarBarang[i].aktif && daftarBarang[i].stok <= daftarBarang[i].stokMinimum) {
            adaPeringatan = true;
            cout << setw(9) << daftarBarang[i].kode
                 << setw(20) << daftarBarang[i].nama
                 << setw(10) << daftarBarang[i].stok
                 << setw(12) << daftarBarang[i].stokMinimum
                 << setw(16) << "PERLU RESTOK!" << endl;
        }
    }
    if (!adaPeringatan) {
        cout << "Semua stok barang aman di atas batas minimum.\n";
        return;
    }

    string jawab = huruf_kecil(bacaBaris("\nApakah ingin melakukan restok sekarang? (y/n): "));
    if (jawab == "y" || jawab == "ya") {
        restokBarang();
    }
}


/* ==========================================================================
   SECTION 19 : CARI & FILTER BARANG
   ========================================================================== */
void cariDanFilterBarang() {
    cout << "\n1. Cari Barang (Berdasarkan Kode atau Nama)\n";
    cout << "2. Filter Barang (Berdasarkan Kategori)\n";
    int pilihan = inputAngka("Pilih metode [1-2]: ", 0, 1000);

    /* ----- 19.1 Cari berdasarkan kode / nama ----- */
    if (pilihan == 1) {
        string keyword = bacaBaris("Masukkan kata kunci (Kode atau Nama Barang): ");
        string kataBesar = huruf_besar(keyword);

        bool ketemu = false;
        cout << "\n--- HASIL PENCARIAN ---\n";
        for (int i = 0; i < jumlahBarang && !keyword.empty(); i++) {
            if (huruf_besar(daftarBarang[i].kode) == kataBesar ||
                namaCocok(daftarBarang[i].nama, keyword)) {
                cout << "Kode     : " << daftarBarang[i].kode << "\n"
                     << "Nama     : " << daftarBarang[i].nama << "\n"
                     << "Kategori : " << daftarBarang[i].kategori << "\n"
                     << "Harga    : Rp " << daftarBarang[i].hargaJual << "\n"
                     << "Stok     : " << daftarBarang[i].stok << "\n"
                     << "-----------------------------------\n";
                ketemu = true;
            }
        }
        if (!ketemu) {
            cout << "[Info] Barang dengan kata kunci \"" << keyword << "\" tidak ditemukan.\n";
            if (keyword.size() < 2) cout << "       (Pencarian nama minimal 2 huruf, atau ketik kode barang lengkap)\n";
        }

    /* ----- 19.2 Filter berdasarkan kategori ----- */
    } else if (pilihan == 2) {
        string kat = huruf_kecil(bacaBaris("Masukkan Kategori yang dicari: "));
        bool ketemu = false;
        cout << "\n--- HASIL FILTER KATEGORI ---\n";
        for (int i = 0; i < jumlahBarang; i++) {
            if (huruf_kecil(daftarBarang[i].kategori) == kat) {
                cout << "Kode     : " << daftarBarang[i].kode << "\n"
                     << "Nama     : " << daftarBarang[i].nama << "\n"
                     << "Harga    : Rp " << daftarBarang[i].hargaJual << "\n"
                     << "Stok     : " << daftarBarang[i].stok << "\n"
                     << "-----------------------------------\n";
                ketemu = true;
            }
        }
        if (!ketemu) {
            cout << "[Info] Tidak ada barang dalam kategori tersebut.\n";
        }

    /* ----- 19.3 Pilihan tidak valid ----- */
    } else {
        cout << "[Error] Pilihan tidak valid!\n";
    }
}


/* ==========================================================================
   SECTION 20 : PENGURUTAN DATA BARANG (BUBBLE SORT MANUAL)
   ========================================================================== */
void urutkanBarang() {
    cout << "\n--- PENGURUTAN DATA BARANG (BUBBLE SORT MANUAL) ---\n";
    cout << "1. Urutkan berdasarkan Harga Termurah ke Termahal\n";
    cout << "2. Urutkan berdasarkan Stok Tersedikit ke Terbanyak\n";
    int pil = inputAngka("Pilih opsi [1-2]: ", 0, 1000);

    if (pil != 1 && pil != 2) {
        cout << "[Error] Pilihan tidak valid!\n";
        return;
    }

    /* ----- Proses Bubble Sort ----- */
    for (int i = 0; i < jumlahBarang - 1; i++) {
        for (int j = 0; j < jumlahBarang - i - 1; j++) {
            bool tukar = false;
            if (pil == 1 && daftarBarang[j].hargaJual > daftarBarang[j + 1].hargaJual) {
                tukar = true;
            } else if (pil == 2 && daftarBarang[j].stok > daftarBarang[j + 1].stok) {
                tukar = true;
            }

            if (tukar) {
                Barang temp = daftarBarang[j];
                daftarBarang[j] = daftarBarang[j + 1];
                daftarBarang[j + 1] = temp;
            }
        }
    }
    cout << "[Sukses] Data berhasil diurutkan!\n";

    tampilkanBarang();
}


/* ==========================================================================
   SECTION 21 : LAPORAN KEUANGAN & STATISTIK
   ========================================================================== */
void laporanKeuangan() {
    cout << "\n--- LAPORAN KEUANGAN & STATISTIK UMKM ---\n";
    long long totalOmzet = 0;
    long long totalLabaBersih = 0;

    /* ----- Hitung total omzet & laba ----- */
    for (int i = 0; i < jumlahTransaksi; i++) {
        totalOmzet += riwayatJual[i].totalBayar;
        totalLabaBersih += riwayatJual[i].laba;
    }

    /* ----- Tampilkan ringkasan ----- */
    cout << "Total Transaksi Tercatat : " << jumlahTransaksi << "\n";
    cout << "Total Omzet Penjualan    : Rp " << totalOmzet << "\n";
    cout << "Total Perkiraan Laba     : Rp " << totalLabaBersih << "\n";
    cout << "-------------------------------------------\n";

    /* ----- Tampilkan daftar riwayat transaksi ----- */
    cout << "Daftar Riwayat Transaksi:\n";
    for (int i = 0; i < jumlahTransaksi; i++) {
        cout << "- ID: " << riwayatJual[i].idTransaksi
             << " | Barang: " << riwayatJual[i].kodeBarang
             << " | Qty: " << riwayatJual[i].jumlah
             << " | Total: Rp" << riwayatJual[i].totalBayar
             << " | Laba: Rp" << riwayatJual[i].laba << endl;
    }
}
