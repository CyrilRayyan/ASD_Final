# Virtual File System CLI (`vfs_cli`) — Studi Kasus File Explorer

Repositori ini berisi implementasi CLI *Virtual File System* (VFS) berbasis C++17 untuk tugas studi kasus *file explorer* mata kuliah Algoritma & Struktur Data (STI 25 A).

## Tautan & Dokumentasi
* **Video Demo (YouTube):** `[https://youtu.be/AmOET6JnAQo]`
* **AI Disclosure:** Lihat [AI_DISCLOSURE.md](./AI_DISCLOSURE.md) untuk tautan sesi AI dan catatan penggunaan.
* **Laporan PDF:** Tersedia pada berkas pengumpulan tugas 

## Kompilasi & Menjalankan
Prasyarat: compiler C++17 (`g++`) di Windows/PowerShell.

```powershell
g++ -std=c++17 -O2 -Wall -Wextra src/*.cpp -o vfs_cli.exe
.\vfs_cli.exee