# Balos Plugin Installer

**Windows x64 · After Effects · v1.1**

Pasang satu atau beberapa plug-in `.aex` ke beberapa versi After Effects dalam satu proses. Misalnya, kamu bisa memasang efek ke AE 2023 dan 2025 sambil tetap bekerja di AE 2026. Balos memeriksa lokasi proses AE dan melewati versi yang sedang dipakai.

![Simulasi jendela utama dengan AE 2026 aktif dan AE 2025 serta 2023 dipilih](Panduan/Tampilan.png)

## Cara pakai

1. Di bagian **Releases**, cari paket Windows bernama `BalosPluginInstaller-1.1-Windows-x64.zip`. Jika belum tersedia, ikuti [panduan build](BUILDING.md).
2. Ekstrak ZIP, lalu jalankan `BalosPluginInstaller.exe` secara normal.
3. Tarik file `.aex` ke jendela. Centang versi AE tujuan yang sudah tertutup. Jika ada versi yang belum terdeteksi, gunakan **Tambah AE**.
4. Klik **Tinjau pemasangan**, cek lokasi file, lalu klik **Pasang**. Windows mungkin meminta izin administrator untuk menulis ke folder tujuan.
5. Setelah selesai, buka AE tujuan dan cari efeknya di **Effects & Presets**.

## Jika nama file sama

Balos membandingkan isi file dan menampilkan pilihan untuk setiap versi AE. **Skip** mempertahankan file yang terpasang dan menjadi pilihan awal. **Replace** membuat dan memeriksa cadangan sebelum mengganti file. Laporan pemasangan mencantumkan lokasi cadangan di `Support Files\Balos Plugin Backups`.

<details>
<summary>Lihat contoh pilihan Replace dan Skip</summary>

![Contoh mengganti satu plug-in di AE 2025 sambil mempertahankan versi lama di AE 2023](Panduan/Pilihan.png)

</details>

## Batas penggunaan

- Gunakan file `.aex` mandiri Windows x64 dari sumber tepercaya. Untuk paket dengan lisensi, DLL tambahan atau aset pendamping, gunakan petunjuk pengembang plug-in.
- Installer menulis ke folder `Support Files\Plug-ins` untuk setiap versi yang dipilih. Folder bersama MediaCore tetap utuh.
- Build v1.1 dibuat melalui kompilasi silang dan belum ditandatangani secara digital. Pengujian menggunakan file contoh dan simulasi proses AE. Pengujian langsung di Windows dengan After Effects masih diperlukan.

## Mengubah aplikasi

Kode ditulis dalam C11 dengan Win32. Buka [solusi Visual Studio](BalosPluginInstaller.sln) atau folder proyek di VS Code. Untuk membangun aplikasi di Windows, gunakan [Source/Build.cmd](Source/Build.cmd).

[Panduan pengembangan](BUILDING.md) mencakup persiapan lingkungan, latihan mengubah warna, peta file sumber, dan pengujian. Panduan penggunaan offline ada di [Panduan/MULAI.html](Panduan/MULAI.html) dan dapat dibuka di browser setelah diunduh.
