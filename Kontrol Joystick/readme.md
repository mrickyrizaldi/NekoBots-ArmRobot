# Topik 5 - Kontrol Arm Robot 4 DOF dengan Joystick

Pada topik ini kita akan mulai mengendalikan Arm Robot 4 DOF menggunakan Dual Joystick Controller.

Sebelumnya pada Topik 3 kita telah mempelajari cara membaca joystick, menggerakkan servo, dan melakukan kalibrasi servo sebelum perakitan.

Sekarang seluruh konsep tersebut akan digabungkan menjadi satu program yang dapat mengendalikan robot arm secara langsung.

---

# Tujuan Pembelajaran

Setelah menyelesaikan topik ini, kalian diharapkan mampu:

* Memahami hubungan joystick dan servo pada robot arm
* Mengendalikan Base, Shoulder, Elbow, dan Gripper
* Membaca sudut servo melalui Serial Monitor
* Memahami konsep kontrol incremental
* Memodifikasi batas gerak servo sesuai hasil kalibrasi robot masing-masing

---

# Struktur Robot

Arm Robot 4 DOF pada kit ini menggunakan empat servo utama.

| Servo        | Fungsi                                     |
| ------------ | ------------------------------------------ |
| Base (Z)     | Memutar robot ke kiri dan kanan            |
| Shoulder (Y) | Mengangkat dan menurunkan lengan utama     |
| Elbow (X)    | Menjangkau lengan ke depan dan ke belakang |
| Gripper      | Membuka dan menutup penjepit               |

---

# Wiring Servo

| Servo        | Pin Arduino Uno |
| ------------ | --------------- |
| Base (Z)     | D11             |
| Shoulder (Y) | D5              |
| Elbow (X)    | D9              |
| Gripper      | D10             |

---

# Wiring Joystick

Dual Joystick Controller terhubung ke pin berikut:

| Joystick | Pin Arduino Uno |
| -------- | --------------- |
| Left X   | A0              |
| Left Y   | A1              |
| Right X  | A2              |
| Right Y  | A3              |

---

# Cara Kerja Program

Program menggunakan metode kontrol incremental.

Artinya posisi joystick tidak langsung menentukan posisi servo.

Sebaliknya joystick digunakan untuk memberi perintah:

```text
Joystick ke satu arah
↓
Sudut servo bertambah

Joystick ke arah sebaliknya
↓
Sudut servo berkurang
```

Saat joystick dilepas:

```text
Servo tetap berada pada posisi terakhir
```

Metode ini lebih nyaman digunakan pada robot arm dibanding metode yang menghubungkan posisi joystick langsung ke posisi servo.

---

# Urutan Belajar yang Disarankan

Program ini sengaja dibuat agar dapat dipelajari secara bertahap.

Jangan langsung mengaktifkan seluruh servo.

Pelajari satu servo terlebih dahulu, kemudian lanjut ke servo berikutnya.

---

## Langkah 1 - Base (Z)

Saat pertama kali membuka program, hanya kontrol Base yang aktif.

Upload program ke Arduino.

Gunakan joystick kanan atas dan bawah untuk menggerakkan Base.

Fokus pada:

* Cara membaca joystick
* Perubahan sudut servo
* Tampilan data pada Serial Monitor

---

## Langkah 2 - Shoulder (Y)

Cari bagian berikut pada program:

```cpp
/*
=====================================================
SHOULDER (Y AXIS)
=====================================================
...
*/
```

Hapus komentar tersebut.

Upload ulang program.

Sekarang kalian dapat mengendalikan:

* Base
* Shoulder

Perhatikan bagaimana Shoulder mengangkat dan menurunkan lengan robot.

---

## Langkah 3 - Elbow (X)

Cari bagian:

```cpp
/*
=====================================================
ELBOW (X AXIS)
=====================================================
...
*/
```

Hapus komentar tersebut.

Upload ulang program.

Sekarang kalian dapat mengendalikan:

* Base
* Shoulder
* Elbow

Perhatikan bagaimana Elbow mempengaruhi jangkauan robot.

---

## Langkah 4 - Gripper

Cari bagian:

```cpp
/*
=====================================================
GRIPPER / CLAMP
=====================================================
...
*/
```

Hapus komentar tersebut.

Upload ulang program.

Sekarang seluruh servo telah aktif.

Robot arm dapat dikendalikan sepenuhnya menggunakan joystick.

---

# Menggunakan Serial Monitor

Program akan menampilkan sudut seluruh servo secara real-time.

Contoh:

```text
Base (Z) : 82 | Shoulder (Y) : 75 | Elbow (X) : 55 | Gripper : 75
```

Informasi ini berguna untuk:

* Memantau posisi servo
* Membantu proses kalibrasi
* Mempermudah debugging

Gunakan baud rate:

```text
9600
```

---

# Posisi Awal Servo

Pada program terdapat nilai awal seperti berikut:

```cpp
int z_axis_degree = 82;
int y_axis_degree = 75;
int x_axis_degree = 55;
int clamp_degree = 75;
```

Nilai tersebut merupakan hasil kalibrasi Arm Robot milik saya.

Robot yang kalian rakit mungkin memiliki nilai yang berbeda.

Hal ini dapat dipengaruhi oleh:

* Posisi pemasangan horn servo
* Toleransi cetakan 3D
* Proses perakitan
* Hasil kalibrasi masing-masing pengguna

Silakan sesuaikan apabila diperlukan.

---

# Batas Gerak Servo

Program juga memiliki batas minimum dan maksimum untuk mencegah servo bergerak terlalu jauh.

Contoh:

```cpp
x_axis_degree = min(135, max(20, x_axis_degree));
```

Tujuannya:

* Mencegah servo menabrak rangka
* Mencegah gerakan yang berpotensi merusak mekanik
* Membuat kontrol lebih aman

Nilai tersebut merupakan hasil kalibrasi robot saya dan dapat diubah sesuai kebutuhan.

---

# Troubleshooting

## Servo Bergerak Terbalik

Jika arah gerakan tidak sesuai harapan, ubah operator berikut:

Dari:

```cpp
x_axis_degree += 5;
```

Menjadi:

```cpp
x_axis_degree -= 5;
```

atau sebaliknya.

---

## Servo Menabrak Rangka

Sesuaikan batas minimum atau maksimum pada bagian batas gerak servo.

---

## Gerakan Terlalu Cepat

Kurangi nilai perubahan sudut.

Contoh:

Dari:

```cpp
+= 5
```

Menjadi:

```cpp
+= 1
```

atau

```cpp
+= 2
```

---

## Servo Bergetar

Periksa:

* Kabel servo
* Koneksi GND
* Tegangan catu daya
* Posisi servo yang mungkin menekan rangka

---

## Servo Tidak Berputar
Jika servo terasa panas atau tercium bau seperti gosong, segera matikan kontroller!
Periksa:
* Apakah ada yang mengganjal gerakan?
* Apakah baut horn servo terlalu kencang dan menekan?
* Apakah baut antar part terlalu keras?

Jika iya, longgarkan sedikit bautnya agar tidak terganjal dan membatasi gerak servo.

---

# Tantangan

Setelah seluruh servo berhasil dikendalikan, coba lakukan latihan berikut:

1. Memutar Base ke sudut tertentu secara presisi.
2. Menggerakkan Shoulder dan Elbow untuk menjangkau objek.
3. Mengambil benda menggunakan Gripper.
4. Memindahkan benda dari satu posisi ke posisi lain.
5. Menyesuaikan batas sudut servo sesuai hasil kalibrasi robot kalian.

---

# Langkah Berikutnya

Pada topik berikutnya kita akan menyempurnakan program ini menjadi sistem kontrol Arm Robot 4 DOF yang lebih lengkap dan lebih mudah digunakan.

Kalian juga akan mempelajari bagaimana menggabungkan seluruh kontrol menjadi satu program yang siap digunakan untuk berbagai percobaan robotika.

---

Selamat belajar dan bereksperimen.

<img style="width: 10%;" alt="NekoBots id" src="https://github.com/user-attachments/assets/1856b190-1539-4331-86d7-e788b64d5338" />

Nekobots.id
