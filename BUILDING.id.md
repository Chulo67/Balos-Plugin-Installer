# Mengembangkan Balos Plugin Installer 1.2

Di sini kamu bisa mengubah aplikasi untuk memasang plug-in After Effects. Hasil build berupa **BalosPluginInstaller.exe** untuk Windows x64. Kode aplikasi ditulis dalam C11 menggunakan Win32. Kamu tidak perlu membuka After Effects atau memasang SDK Adobe untuk mengedit installer ini.

Ekstrak atau clone repositori ke folder yang bisa kamu tulis, misalnya **D:\Balos\Installer**. Kerjakan perubahan di folder proyek. Panduan penggunaan aplikasi ada di [START.id.html](START.id.html).

## Cara termudah di VS Code

1. Pilih **File → Open Folder**. Buka folder yang berisi BUILDING.id.md dan file .sln agar VS Code juga membaca folder .vscode.
2. Buka **Source\window.h**. Gunakan Ctrl+F untuk mencari bagian yang ingin kamu ubah.
3. Setelah mengedit, tekan **Ctrl+S**. Jika mengedit beberapa file, pilih **File → Save All**.
4. Tutup jendela Balos Plugin Installer dari build sebelumnya jika masih terbuka. Tekan **Ctrl+Shift+B** atau klik dua kali **Source\Build.cmd** dari Explorer. Pilih satu cara saja.
5. Setelah muncul pesan berhasil, buka **Source\build\BalosPluginInstaller.exe**. Periksa waktu modifikasinya untuk memastikan kamu membuka hasil terbaru. Salinan EXE di lokasi lain tetap sama.

Satu kali persiapan di Windows memerlukan Visual Studio dengan **Desktop development with C++**, MSVC x64 dan Windows SDK. Ekstensi C/C++ untuk VS Code bersifat opsional. Jika pintasan build tidak muncul, cek apakah folder .vscode ikut diekstrak atau langsung gunakan Build.cmd.

## Mengedit terjemahan

Buka **Source/languages.h**. Cari teks yang ingin kamu ubah dengan Ctrl+F. Tiap baris terjemahan berurutan dari Inggris, Indonesia, Jepang hingga Mandarin Sederhana. Pertahankan spasi, tanda kutip dan karakter khusus yang sudah ada. Simpan sebagai UTF-8 dan build ulang. Pengaturan bahasa disimpan per pengguna Windows di nilai Language dalam Software\Balos\Plugin Installer. Dialog Windows mengikuti bahasa sistem.

## Latihan pertama | Ubah warna tombol

Cari baris berikut di bagian atas **Source\window.h**.

~~~c
#define PURPLE RGB(195,184,255)
~~~

Ganti baris itu dengan warna biru muda.

~~~c
#define PURPLE RGB(163,211,255)
~~~

Simpan dan build ulang. Buka hasilnya lalu cek warna aksen pada kotak pilih file dan tombol yang aktif. Tidak perlu menekan **Pasang**. Untuk mengembalikan warna ungu, kembalikan angka sebelumnya dan build lagi. Satu konstanta memengaruhi beberapa elemen sekaligus.

![Contoh tampilan awal aplikasi](Guide/home-id.png)

## Cara alternatif di Visual Studio

1. Buka **BalosPluginInstaller.sln** di folder utama.
2. Pilih **Release** dan **x64** pada toolbar. Di Solution Explorer, buka **Kode aplikasi** untuk mengedit kode.
3. Simpan semua perubahan. Pilih **Build → Build Solution** atau tekan **Ctrl+Shift+B**.
4. Buka **Source\build\BalosPluginInstaller.exe**. Gunakan konfigurasi **Debug | x64** untuk menelusuri kode dengan F5. Hasil Debug masuk ke **Source\build\Debug**.

Gunakan **Rebuild Solution** saat berpindah dari Build.cmd ke Visual Studio jika hasil lama masih tampil. Jika Visual Studio meminta toolset yang belum terpasang, cek komponen MSVC x64 di Visual Studio Installer. Build.cmd juga bisa digunakan langsung dengan toolset yang tersedia.

## Peta file yang bisa diedit

| Mau mengubah apa? | Lokasi di Source | Cari dengan Ctrl+F |
|---|---|---|
| Terjemahan empat bahasa | languages.h | translations |
| Warna latar, panel, teks dan aksen | window.h | #define BG, PAPER, INK, PURPLE |
| Label, ukuran dan posisi elemen | window.h | home(), choices(), review(), drawContent() |
| Aksi tombol atau pilihan Replace / Skip | window.h | act(), REP_ROW, SKIP_ROW |
| Judul aplikasi | desktop.h dan window.h | Balos Plugin Installer |
| Deteksi AE yang aktif atau merender | activity.h | scanActivity(), targetStatus() |
| Cari instalasi AE, tarik file, izin admin | desktop.h | scan(), inputPath(), elevate() |
| Tinjauan, file bernama sama dan pilihan awal | install.h | plan(), reviewLog(), willWrite() |
| Cadangan dan proses salin | install.h | backupPath(), installOne(), installPlan() |
| Titik masuk aplikasi | Balos.c | wWinMain(), startUI() |
| Nama produk dan versi Windows | Balos.rc, balos.manifest | FileVersion, ProductVersion, assemblyIdentity |
| Ikon jendela dan EXE | balos.ico, balos.svg | Balos.rc memakai balos.ico |
| Proses build Windows | Build.cmd | rc.exe, cl.exe |

Untuk mengubah logo di jendela, edit fungsi **logo()** di window.h. Untuk mengubah ikon, edit SVG lalu ekspor ulang sebagai balos.ico dengan ukuran 16, 32, 48 dan 256 piksel. Untuk mengganti nomor versi, perbarui juga label v1.2 di window.h. Folder build berisi hasil otomatis dan dapat dibuat ulang. File abi_x64.h hanya dipakai untuk kompilasi silang.

## Cek setelah mengubah logika

- Mulai dari file .aex mandiri tepercaya. Di layar tinjauan, pastikan versi AE yang aktif tidak terpilih. Kamu dapat membatalkan sebelum memasang.
- Untuk nama yang sama, periksa bahwa Skip adalah pilihan awal. Uji satu Replace dan satu Skip, lalu cocokkan jumlah dan jalur di tinjauan. Bila hanya mengecek UI, berhenti di sini.
- Bila melakukan instalasi uji, periksa salinan lama di **Support Files\Balos Plugin Backups** versi tujuan. Jangan membuka versi tujuan saat pemasangan berlangsung.
- Jika build gagal, baca pesan error pertama. Jika EXE terkunci, tutup installer hasil build sebelumnya. Jangan jalankan EXE lama untuk menilai hasil build yang gagal.

## Alat pengembangan tambahan

**Tools\Linux** berisi kode uji simulasi dan alat kompilasi silang yang dipakai saat menyiapkan rilis. Pengguna Windows dapat mengabaikan folder ini. Untuk pengembangan Linux x86-64, jalankan perintah berikut dari folder utama menggunakan Bash, GCC, ASan dan UBSan.

~~~sh
bash Tools/Linux/check.sh
~~~

Tambahkan opsi **--build** untuk membuat EXE Windows dan pratinjau SVG di Tools/Linux/out. Jalur tambahan ini memerlukan Python 3, libLLVM-19.so, Inkscape, file dan GNU ld dengan dukungan i386pep. Versi resource untuk kompilasi silang diatur di Tools/Linux/res.py. Ikon untuk jalur ini dibuat dari SVG. Build Windows memakai Balos.rc dan balos.ico.

Pengujian simulasi menggunakan folder sementara dan proses tiruan. Uji Windows asli tetap diperlukan untuk memastikan tampilan, dialog izin administrator, serta deteksi After Effects di komputer masing-masing.
