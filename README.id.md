[English](README.md) · **Bahasa Indonesia** · [日本語](README.ja.md) · [简体中文](README.zh-CN.md)

# Balos Plugin Installer

**Windows x64 · v1.2**   ·   [Panduan build](BUILDING.id.md)   ·   [Panduan offline](START.id.html)

Pasang plug-in `.aex` mandiri ke beberapa versi Adobe After Effects sekaligus. Kamu bisa tetap bekerja di AE 2026 sambil memasang plug-in ke AE 2025 dan 2023 yang sedang tertutup.

![Mengganti bahasa](Guide/home-id.png)

## Mengganti bahasa

Klik **ikon globe** di bagian atas jendela utama, lalu pilih bahasa. Bahasa awalnya Inggris. Tampilan langsung berubah, daftar file dan pilihan AE tetap ada, dan Balos menyimpan bahasa untuk akun Windows kamu. Dialog sistem mengikuti bahasa Windows.

## Memasang plug-in

1. Ekstrak **BalosPluginInstaller-1.2-Windows-x64.zip** dari Releases dan buka **BalosPluginInstaller.exe** secara normal.
2. Tarik file .aex Windows x64 dari sumber tepercaya. Jika plug-in memerlukan file tambahan atau aktivasi, gunakan installer dari pengembang.
3. Centang versi tujuan. Klik **Tambah AE** untuk memilih `Support Files\AfterFX.exe` secara manual. Versi yang sedang digunakan atau merender akan dilewati.
4. Klik **Tinjau pemasangan**. Jika Windows meminta izin administrator, periksa nama aplikasi dan lanjutkan di jendela tinjauan yang baru.
5. Pilih **Replace** atau **Skip** untuk nama yang sama. Periksa lokasi, klik **Pasang**, lalu buka AE tujuan dan cari efek di **Effects & Presets**.

## Nama file sama

**Skip** mempertahankan file yang terpasang dan menjadi pilihan awal. **Replace** mencadangkan dan memverifikasi file lama sebelum menggantinya. Balos membandingkan isi file. Label berbeda tidak menunjukkan file mana yang lebih baru.

![Nama file sama](Guide/compare-id.png)

## Mengembalikan cadangan

Tutup AE tujuan. Buka subfolder bertanggal di `Support Files\Balos Plugin Backups` sesuai laporan. Salin file .aex.bak ke luar Plug-ins, hilangkan akhiran .bak pada salinannya lalu pasang kembali sebagai file .aex.

## Status pengujian

Build Windows ini dibuat melalui kompilasi silang dan belum ditandatangani secara digital. Pengujian menggunakan simulasi proses AE dan file contoh. Gambar menunjukkan simulasi antarmuka. Pengujian langsung di Windows dengan After Effects masih diperlukan.
