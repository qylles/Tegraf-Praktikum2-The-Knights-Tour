# Praktikum 2 - The Knight's Tour

## Kelompok 6
| NRP | Nama |
|---|---|
| 5053251002 | Selly Aisyah |
| 5053251003 | Aurelia Pradnyaswari Sanjaya Erawan |
| 5053251027 | Deara Briliana Putri |

## Deskripsi Program
Program Knight's Tour merupakan program yang mencari jalur pergerakan bidak kuda pada papan catur berukuran 8 × 8. Bidak kuda harus mengunjungi seluruh 64 kotak papan tepat satu kali dengan mengikuti aturan pergerakan kuda dalam permainan catur.

Program menyediakan dua jenis penyelesaian, yaitu Open Tour dan Closed Tour. Open Tour memungkinkan bidak kuda berhenti pada kotak terakhir setelah seluruh papan dikunjungi, sedangkan Closed Tour mengharuskan posisi terakhir dapat terhubung kembali ke posisi awal melalui satu langkah kuda.

## Algoritma yang Digunakan
Program menggunakan kombinasi algoritma Warnsdorff's Rule dan Backtracking.

- **Warnsdorff's Rule:** Memprioritaskan kotak tujuan yang memiliki jumlah pilihan langkah lanjutan paling sedikit. Strategi ini bertujuan untuk mengunjungi kotak yang lebih sulit dijangkau lebih awal.
- **Backtracking:** Apabila suatu langkah menyebabkan jalan buntu atau tidak menghasilkan solusi, program akan kembali ke posisi sebelumnya dan mencoba alternatif langkah lainnya.

Kombinasi kedua algoritma tersebut digunakan untuk mencari jalur yang memenuhi aturan Knight's Tour.

## Fitur dan Implementasi
- Papan catur berukuran 8 × 8.
- Pemilihan mode Open Tour dan Closed Tour.
- Input posisi awal bidak kuda menggunakan notasi koordinat catur.
- Validasi posisi awal agar berada di dalam papan.
- Penentuan langkah menggunakan Warnsdorff's Rule.
- Pencarian solusi menggunakan Backtracking.
- Penampilan urutan kunjungan pada papan catur.
- Penyimpanan visualisasi jalur pergerakan dalam format SVG.

## Alur Pemrograman
1. Program meminta pengguna memilih mode Open Tour atau Closed Tour.
2. Pengguna memasukkan koordinat awal bidak kuda.
3. Program memvalidasi koordinat yang dimasukkan.
4. Program menentukan posisi awal sesuai mode yang dipilih.
5. Fungsi `solve()` menandai kotak yang sedang dikunjungi dengan nomor urutan langkah.
6. Program mencari seluruh kemungkinan langkah kuda yang masih valid.
7. Setiap langkah diberi nilai berdasarkan jumlah pilihan langkah lanjutan menggunakan fungsi `countOptions()`.
8. Kandidat langkah diurutkan dari jumlah pilihan terkecil ke terbesar menggunakan Warnsdorff's Rule.
9. Program mencoba setiap kandidat secara rekursif.
10. Jika ditemukan jalan buntu, program melakukan Backtracking dengan mengosongkan kembali kotak yang telah ditandai dan mencoba kandidat lainnya.
11. Jika seluruh 64 kotak berhasil dikunjungi, program memeriksa apakah solusi memenuhi ketentuan mode yang dipilih.
12. Program menampilkan hasil jalur pada papan catur dan menyimpan visualisasi ke file `route.svg`.

## Contoh Input
```text
1 = Open tour, 2 = Closed tour: 1
Start square (example: a 8): a 8
```

## Output Program
Program menghasilkan dua bentuk output:

1. **Output Terminal:** Menampilkan papan catur dengan angka yang menunjukkan urutan kunjungan bidak kuda pada setiap kotak.
2. **Output SVG:** Menyimpan visualisasi jalur pergerakan bidak kuda ke file `route.svg`, termasuk garis jalur dan penanda posisi awal serta akhir.
