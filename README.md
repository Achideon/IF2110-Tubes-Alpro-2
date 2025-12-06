# Groddit (IF2110 Algoritma dan Pemrograman 2 Tubes)
Tugas Besar ini menghadirkan Groddit, aplikasi percakapan berbasis terminal ala platform diskusi seperti Reddit. Aplikasi menyelesaikan tantangan merancang modular ADT untuk pengguna, login, posting, komentar, voting, hubungan sosial, serta mekanisme load/save data yang konsisten.

Laporan ini menjelaskan struktur fitur utama, detail ADT yang digunakan di setiap modul, dan alur fungsi-fungsi penting agar pembaca memahami bagaimana Groddit menangani interaksi berbasis teks dari awal hingga akhir.

Groddit sudah dapat digunakan sebagai simulasi jejaring sosial: struktur data dikelola secara modular agar mudah dikembangkan ke muka lain (mis. GUI), dan interaksi pengguna diproses secara konsisten dengan spesifikasi Tugas Besar.


## Fitur Utama

- **Manajemen pengguna lewat command** (`REGISTER`, `LOGIN`, `LOGOUT`, `PROFILE`): ADT user menyimpan data akun, sementara main loop menerima perintah register/login/logout, menampilkan profil, dan menjaga sesi login dengan `loginID`.
- **Hubungan sosial** (`FOLLOW`, `UNFOLLOW`, `FOLLOWER`, `FOLLOWING`, `FRIEND_RECOMMENDATION`): Perintah ini mencerminkan ADT social untuk mengikuti, mencabut follow, melihat follower/following, serta fitur bonus rekomendasi friend-of-friend berdasar mutual connection.
- **Posting dan komentar** (`POST`, `VIEW_POST`, `COMMENT`, `DELETE_POST`, `DELETE_COMMENT`): Pengguna membuat posting, melihat detail, serta menambahkan atau menghapus komentar yang disimpan sebagai tree komentar melalui ADT `Comment`.
- **Voting** (`UPVOTE_POST`, `DOWNVOTE_POST`, `UNDO_VOTE_POST`, `UPVOTE_COMMENT`, `DOWNVOTE_COMMENT`, `UNDO_VOTE_COMMENT`): Vote list mencatat pilihan pengguna terhadap post/komentar, lalu command voting memodifikasi ADT vote yang menjaga target type dan arah suara.
- **Subgroddit** (`CREATE_SUBGRODDIT`, `VIEW_SUBGRODDIT`): Pengguna dapat membuat kategori baru dan melihat daftar subgroddit dengan ADT `SubGrodditList`.
- **Load & save** (`LOAD`, `SAVE`, `QUIT`): Struktur folder `data/<folder>` disiapkan oleh `load/save`, sementara command `QUIT` mengakhiri program setelah memastikan state data dapat disimpan.

## Persiapan & Run

1. Pastikan compiler `gcc` (MinGW di Windows) tersedia di PATH.
2. Jalankan `make` lalu `make run` dari root repository untuk membangun lalu mengeksekusi `main.c`.
3. Saat diminta, masukkan nama folder data (misalnya `sample`) — program akan membaca CSV dari `data/sample/`.
4. Setelah interaksi selesai, data dapat disimpan kembali ke folder yang sama dengan opsi save.

## Struktur Direktori Penting

```
├── data/                 # Folder data input (tidak dikomit)
│   ├── sample/           # Contoh file CSV (user, post, comment, dll.)
├── build/                # File hasil kompilasi (.o) dan executable
├── bin/                  # Executable final
├── src/
│   ├── adt/              # Implementasi struktur data (user, post, comment, voting, mesin kata, sosial)
│   ├── core/             # Logika load/save/auth/recommendation/fitur
│   └── utils/            # Helper string dan utilitas lainnya
├── Makefile              # Skrip build
└── README.md             # Dokumentasi ini
```

## Catatan Implementasi

- **Mesin kata** (`mesinkata.c/h`) menjadi komponen utama untuk membaca input pengguna secara terstruktur. Mesin kata memisahkan perintah berbasis teks menjadi token yang dapat diproses program, sekaligus menjaga agar field CSV tetap utuh walau berisi kutip atau koma.
- **User** (`user.c/h`) menyimpan ADT pengguna lengkap dengan `user_id` (format `USERXXX`), username, password, karma, dan timestamp pembuatan akun, sehingga semua operasi autentikasi dan pelacakan user berjalan terpusat.
- **Post** (`post.c/h`) mengelola satu unit konten dengan judul, isi, pengarang, waktu, dan integrasi ke sistem voting serta komentar, menjadikan setiap post sebagai objek penuh dan siap ditampilkan maupun disimpan.
- **Comment** (`comment.c/h`) menyediakan struktur tree agar komentar dapat bersarang secara bertingkat, memungkinkan balasan dan traversal komentar yang konsisten.
- **Voting** (`voting.c/h`) menghadirkan mekanisme upvote/downvote untuk post dan komentar dengan ADT yang mencatat user, tipe target (post/komentar), dan arah suara.
- **Subgroddit** (`subgroddit.c/h`) mengelompokkan posting berdasarkan tema, mempersempit navigasi pengguna ke topik yang relevan.
- **Social** (`social.c/h`) menjaga koneksi sosial: setiap user memiliki daftar follower dan following, sehingga fungsi rekomendasi, follow/unfollow, dan pencarian mutual connection dapat berjalan di atas linked list yang rapih.

## Testing & Validasi

- Jalankan `make run` dengan folder `sample` (atau folder lain) untuk memastikan data termuat tanpa peringatan dan rekomendasi bekerja.
- Periksa output `data/<folder>/comment.csv` setelah save untuk memastikan komentar berformat CSV dengan kutipan ganda di field konten.

## Contributor

<p align="center"><strong>Kelompok A - K1</strong></p>

| NIM | Nama |
| --- | ---- |
| 13524022 | Ishak Palentino Napitupulu |
| 13524039 | Rhenaldy Cahyadi Putra |
| 13524048 | Josh Reinhart Zidik |
| 13524049 | Arina Azka |
| 13524055 | Junior Natra Situmorang |



## Catatan Tambahan
Karena semua ADT ditulis manual, pemahaman struktur data seperti linked list, tree, dan graf sangat krusial.