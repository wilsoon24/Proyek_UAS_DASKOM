=====================================================
HALAMAN 1: ALUR UTAMA SISTEM
=====================================================
ALGORITMA SistemKasir
MULAI
    keluar ← SALAH

    ULANGI
        TAMPILKAN menu utama
        BACA pilihan

        PILIH pilihan
            KASUS 1 : KelolaBarang()
            KASUS 2 : TransaksiKasir()
            KASUS 3 : TambahStokBarang()
            KASUS 4 : CariDanFilterBarang()
            KASUS 5 : UrutkanBarang()
            KASUS 6 : LaporanKeuangan()
            KASUS 7 : keluar ← BENAR
            LAINNYA : TAMPILKAN "Pilihan salah"
        AKHIR PILIH
    SAMPAI keluar = BENAR

    SIMPAN semua data ke file
SELESAI


=====================================================
HALAMAN 2: KELOLA BARANG
=====================================================
PROSEDUR KelolaBarang()
    ULANGI
        TAMPILKAN "1 Tambah, 2 Lihat, 3 Ubah, 4 Hapus, 0 Kembali"
        BACA pilihan

        PILIH pilihan
            KASUS 1 : TambahBarang()
            KASUS 2 : LihatBarang()
            KASUS 3 : UbahBarang()
            KASUS 4 : HapusBarang()
            KASUS 0 : (kembali ke Menu Utama)
            LAINNYA : TAMPILKAN "Pilihan salah"
        AKHIR PILIH
    SAMPAI pilihan = 0
AKHIR PROSEDUR


--- 1. Tambah Barang ---
PROSEDUR TambahBarang()
    BACA kode, nama, harga, stok

    JIKA penyimpanan penuh MAKA
        TAMPILKAN "Penyimpanan penuh"
    SELAIN ITU JIKA kode sudah dipakai barang lain MAKA
        TAMPILKAN "Kode sudah dipakai"
    SELAIN ITU
        SIMPAN barang baru ke daftar
        TAMPILKAN "Barang berhasil ditambah"
    AKHIR JIKA
AKHIR PROSEDUR


--- 2. Lihat Barang --- 
PROSEDUR LihatBarang()
    JIKA daftar barang kosong MAKA
        TAMPILKAN "Belum ada barang"
    SELAIN ITU
        UNTUK setiap barang DALAM daftar
            TAMPILKAN kode, nama, harga, stok
        AKHIR UNTUK
    AKHIR JIKA
AKHIR PROSEDUR


--- 3. Ubah Barang ---
PROSEDUR UbahBarang()
    ULANGI
        BACA kode
        JIKA kode tidak ada MAKA
            TAMPILKAN "Kode tidak ditemukan"
        AKHIR JIKA
    SAMPAI kode ada

    BACA nama, harga, stok baru

    JIKA harga < 0 ATAU stok < 0 MAKA
        TAMPILKAN "Isian tidak benar"
    SELAIN ITU
        PERBARUI data barang
        TAMPILKAN "Data berhasil diubah"
    AKHIR JIKA
AKHIR PROSEDUR


--- 4. Hapus Barang ---
PROSEDUR HapusBarang()
    ULANGI
        BACA kode
        JIKA kode tidak ada MAKA
            TAMPILKAN "Kode tidak ditemukan"
        AKHIR JIKA
    SAMPAI kode ada

    TAMPILKAN "Yakin ingin menghapus?"
    BACA konfirmasi

    JIKA konfirmasi = YA MAKA
        HAPUS barang dari daftar
        TAMPILKAN "Barang berhasil dihapus"
    SELAIN ITU
        TAMPILKAN "Penghapusan dibatalkan"
    AKHIR JIKA
AKHIR PROSEDUR


=====================================================
HALAMAN 3: TRANSAKSI KASIR
=====================================================
PROSEDUR TransaksiKasir()
    ULANGI
        BACA kode
        JIKA kode tidak ada MAKA
            TAMPILKAN "Kode barang tidak ditemukan"
        AKHIR JIKA
    SAMPAI kode ada

    BACA jumlah

    JIKA stok < jumlah MAKA
        TAMPILKAN "Stok tidak cukup"
        RETURN                      // kembali ke Menu Utama
    AKHIR JIKA

    belanja ← harga * jumlah

    JIKA belanja >= 500000 MAKA
        diskon ← 10% * belanja
    SELAIN ITU JIKA belanja >= 200000 MAKA
        diskon ← 5% * belanja
    SELAIN ITU
        diskon ← 0
    AKHIR JIKA

    totalBayar ← belanja - diskon
    stok barang ← stok barang - jumlah
    CATAT transaksi ke riwayat penjualan
    TAMPILKAN struk (barang, jumlah, diskon, totalBayar)
AKHIR PROSEDUR


=====================================================
HALAMAN 4: TAMBAH STOK BARANG
=====================================================
PROSEDUR TambahStokBarang()
    TAMPILKAN daftar barang dan stok saat ini

    ULANGI
        BACA kode
        JIKA kode tidak ada MAKA
            TAMPILKAN "Kode tidak ditemukan"
        AKHIR JIKA
    SAMPAI kode ada

    ULANGI
        BACA jumlahTambah
        JIKA jumlahTambah <= 0 MAKA
            TAMPILKAN "Jumlah harus lebih dari 0"
        AKHIR JIKA
    SAMPAI jumlahTambah > 0

    stokLama ← stok barang
    stok barang ← stokLama + jumlahTambah
    TAMPILKAN stokLama dan stok baru
AKHIR PROSEDUR


=====================================================
HALAMAN 5: CARI & FILTER BARANG
=====================================================
PROSEDUR CariDanFilterBarang()
    ULANGI
        TAMPILKAN "1 Kode, 2 Nama, 3 Stok menipis, 4 Rentang harga, 0 Kembali"
        BACA pilihan

        PILIH pilihan
            KASUS 1 : CariByKode()
            KASUS 2 : CariByNama()
            KASUS 3 : CariStokMenipis()
            KASUS 4 : CariByRentangHarga()
            KASUS 0 : (kembali ke Menu Utama)
            LAINNYA : TAMPILKAN "Pilihan salah"
        AKHIR PILIH
    SAMPAI pilihan = 0
AKHIR PROSEDUR


--- 1. Cari berdasarkan Kode ---
PROSEDUR CariByKode()
    ULANGI
        BACA kode
        CARI barang dengan kode tersebut
        JIKA tidak ditemukan MAKA
            TAMPILKAN "Kode tidak ditemukan"
        AKHIR JIKA
    SAMPAI barang ditemukan

    TAMPILKAN detail barang
AKHIR PROSEDUR


--- 2. Cari berdasarkan Nama ---
PROSEDUR CariByNama()
    BACA kataKunci
    hasil ← barang yang namanya cocok dengan kataKunci

    JIKA hasil kosong MAKA
        TAMPILKAN "Tidak ada hasil"
    SELAIN ITU
        TAMPILKAN semua barang dalam hasil
    AKHIR JIKA
AKHIR PROSEDUR


--- 3. Barang Stok Menipis ---
PROSEDUR CariStokMenipis()
    BACA batasMinimum
    hasil ← barang yang stok <= batasMinimum

    JIKA hasil kosong MAKA
        TAMPILKAN "Tidak ada stok menipis"
    SELAIN ITU
        TAMPILKAN daftar barang dalam hasil
    AKHIR JIKA
AKHIR PROSEDUR


--- 4. Berdasarkan Rentang Harga ---
PROSEDUR CariByRentangHarga()
    BACA hargaMin, hargaMax

    JIKA rentang harga tidak benar MAKA     // mis. hargaMin > hargaMax
        TAMPILKAN "Rentang harga tidak benar"
    SELAIN ITU
        hasil ← barang dengan hargaMin <= harga <= hargaMax
        JIKA hasil kosong MAKA
            TAMPILKAN "Tidak ada hasil"
        SELAIN ITU
            TAMPILKAN barang dalam hasil
        AKHIR JIKA
    AKHIR JIKA
AKHIR PROSEDUR


=====================================================
HALAMAN 6: URUTKAN BARANG
=====================================================
PROSEDUR UrutkanBarang()
    ULANGI
        TAMPILKAN "1 Kode, 2 Nama, 3 Harga, 4 Stok, 0 Kembali"
        BACA pilihan

        PILIH pilihan
            KASUS 1 : UrutBerdasarkan("kode")
            KASUS 2 : UrutBerdasarkan("nama")     // A–Z
            KASUS 3 : UrutBerdasarkan("harga")
            KASUS 4 : UrutBerdasarkan("stok")
            KASUS 0 : (kembali ke Menu Utama)
            LAINNYA : TAMPILKAN "Pilihan salah"
        AKHIR PILIH
    SAMPAI pilihan = 0
AKHIR PROSEDUR


PROSEDUR UrutBerdasarkan(kolom)
    JIKA jumlah barang < 2 MAKA
        TAMPILKAN "Barang terlalu sedikit untuk diurutkan"
    SELAIN ITU
        BACA urutan                       // naik atau turun
        SUSUN daftar barang berdasarkan kolom dan urutan
        TAMPILKAN daftar barang yang sudah terurut
    AKHIR JIKA
AKHIR PROSEDUR


=====================================================
HALAMAN 7: LAPORAN KEUANGAN
=====================================================
PROSEDUR LaporanKeuangan()
    ULANGI
        TAMPILKAN "1 Riwayat, 2 Pendapatan, 3 Terlaris, 4 Nilai stok, 0 Kembali"
        BACA pilihan

        PILIH pilihan
            KASUS 1 : RiwayatPenjualan()
            KASUS 2 : TotalPendapatan()
            KASUS 3 : BarangTerlaris()
            KASUS 4 : NilaiStok()
            KASUS 0 : (kembali ke Menu Utama)
        AKHIR PILIH
    SAMPAI pilihan = 0
AKHIR PROSEDUR


--- 1. Riwayat Penjualan ---
PROSEDUR RiwayatPenjualan()
    JIKA belum ada transaksi MAKA
        TAMPILKAN "Belum ada transaksi"
    SELAIN ITU
        UNTUK setiap transaksi
            TAMPILKAN tanggal, barang, jumlah, total
        AKHIR UNTUK
    AKHIR JIKA
AKHIR PROSEDUR


--- 2. Total Pendapatan ---
PROSEDUR TotalPendapatan()
    JIKA belum ada transaksi MAKA
        TAMPILKAN "Belum ada transaksi"
    SELAIN ITU
        totalPendapatan ← 0
        UNTUK setiap transaksi
            totalPendapatan ← totalPendapatan + total transaksi
        AKHIR UNTUK
        TAMPILKAN totalPendapatan dan jumlah transaksi
    AKHIR JIKA
AKHIR PROSEDUR


--- 3. Barang Terlaris ---
PROSEDUR BarangTerlaris()
    JIKA belum ada transaksi MAKA
        TAMPILKAN "Belum ada transaksi"
    SELAIN ITU
        HITUNG jumlah terjual untuk tiap barang
        terlaris ← barang dengan jumlah terjual terbanyak
        TAMPILKAN terlaris
    AKHIR JIKA
AKHIR PROSEDUR


--- 4. Nilai Stok ---
PROSEDUR NilaiStok()
    JIKA daftar barang kosong MAKA
        TAMPILKAN "Belum ada barang"
    SELAIN ITU
        totalNilai ← 0
        UNTUK setiap barang
            totalNilai ← totalNilai + (harga * stok)
        AKHIR UNTUK
        TAMPILKAN totalNilai
    AKHIR JIKA
AKHIR PROSEDUR