# Topik 3 - Persiapan dan Pengujian Komponen

Pada topik ini kita akan mempersiapkan seluruh komponen sebelum proses perakitan Arm Robot 4 DOF dimulai.

Sebelum merakit robot, sangat penting untuk memastikan bahwa setiap komponen dapat bekerja dengan baik. Dengan melakukan pengujian lebih awal, kita dapat menemukan masalah pada joystick, servo, atau Arduino sebelum seluruh rangka robot terpasang.

Pada latihan ini kita akan belajar:

* Menginstall driver CH34x
* Menginstall Arduino IDE
* Memilih board dan port yang benar
* Melakukan verifikasi dan upload program
* Menggunakan Serial Monitor
* Menguji joystick
* Menguji servo
* Memahami hubungan joystick dan servo
* Mengkalibrasi servo ke posisi yang sesuai sebelum perakitan

---

# Struktur Folder

```text
Latihan Topik 3 - Persiapan dan Pengujian Komponen/
│
├── Driver Arduino/
│   └── CH34x Driver/
│
├── Kode Program/
│   ├── 01_Blink/
│   ├── 02_Test_Joystick/
│   ├── 03_Test_Servo/
│   ├── 04_Joystick_dan_Servo/
│   └── 05_Kalibrasi_Servo_Derajat/
│
└── README.md
```

---

# Instalasi Driver CH34x

Arduino Uno Clone yang digunakan pada kit ini menggunakan chip USB to Serial CH340/CH34x.

Driver ini diperlukan agar Arduino dapat dikenali oleh sistem operasi dan dapat berkomunikasi dengan Arduino IDE.

## Langkah Instalasi

1. Buka folder:

```text
Driver Arduino/CH34x Driver
```

2. Jalankan installer sesuai sistem operasi yang digunakan.

3. Ikuti proses instalasi hingga selesai.

4. Hubungkan Arduino ke komputer menggunakan kabel USB.

5. Setelah berhasil, Arduino akan muncul sebagai port baru pada komputer.

Contoh:

```text
COM3
COM5
COM7
```
<img style="width: 50%;" alt="image" src="https://github.com/user-attachments/assets/4338763a-2375-45b3-bc29-a5542239553d" />

---

# Instalasi Arduino IDE
<img style="width: 10%;" src="https://github.com/user-attachments/assets/7aaab772-0408-4564-97f6-bb6ab869c28a" />

Arduino IDE adalah software yang digunakan untuk:

* Menulis program
* Memeriksa kode
* Mengupload program ke Arduino
* Membaca data dari Arduino melalui Serial Monitor

Silakan download [Arduino IDE](https://www.arduino.cc/en/software/) dari website resmi Arduino kemudian lakukan instalasi seperti software pada umumnya.

---

# Konfigurasi Arduino IDE

Sebelum mengupload program, lakukan pengaturan berikut.

## Pilih Board

Buka menu:

```text
Tools → Board → Arduino AVR Boards → Arduino Uno
```

## Pilih Port

Hubungkan Arduino ke komputer menggunakan kabel USB.

Kemudian buka:

```text
Tools → Port
```

Pilih port yang muncul setelah Arduino terhubung.

Contoh:

```text
COM5
```

---
# Tools Utama
<img width="525" height="220" alt="image" src="https://github.com/user-attachments/assets/93fb1ffc-0936-46a4-a2f8-6ff99037df3d" />

# Verifikasi Program

Sebelum program diupload, Arduino IDE dapat memeriksa apakah kode memiliki kesalahan.

Langkah:

1. Buka file program.
2. Klik tombol Verify (✓).

Jika tidak ada error maka kode siap diupload.

---

# Upload Program

Upload digunakan untuk mengirim program ke Arduino.

Langkah:

1. Pastikan Board sudah dipilih dengan benar.
2. Pastikan Port sudah dipilih dengan benar.
3. Klik tombol Upload (→).

Tunggu hingga muncul pesan:

```text
Done Uploading
```

Jika pesan tersebut muncul maka program berhasil dikirim ke Arduino.

---

# Menggunakan Serial Monitor
<img width="500" height="179" alt="image" src="https://github.com/user-attachments/assets/c836f5ce-0bd6-49fc-8621-df125d34ad44" />

Serial Monitor digunakan untuk melihat data yang dikirim Arduino secara langsung.

Contohnya:

* Nilai joystick
* Sudut servo
* Informasi debugging

Untuk membuka Serial Monitor:

```text
Tools → Serial Monitor
```

atau klik ikon kaca pembesar pada Arduino IDE.

Untuk seluruh program pada topik ini gunakan baud rate:

```text
9600
```

---

# Program yang Digunakan

## 01_Blink
<img style="width: 30%;" alt="image" src="https://github.com/user-attachments/assets/ed6aa4ff-78de-483f-9742-43fc10cb422a" />

Tujuan:

Memastikan Arduino dapat menerima program dari komputer.

Hasil yang diharapkan:

LED bawaan Arduino berkedip setiap satu detik.

Jika program ini berhasil dijalankan maka komunikasi antara komputer dan Arduino sudah berjalan dengan baik.

---

## 02_Test_Joystick
<img width="275" height="183" alt="image" src="https://github.com/user-attachments/assets/64c92274-3b9f-4dcd-9147-79998e552488" />

Tujuan:

Memastikan joystick dapat dibaca oleh Arduino.

Program akan membaca nilai analog dari joystick dan menampilkannya pada Serial Monitor.

Contoh hasil:

```text
Nilai Joystick : 512
Nilai Joystick : 734
Nilai Joystick : 218
```

Saat joystick digerakkan, nilainya akan berubah.

---

## 03_Test_Servo
<img style="width: 30%;" alt="image" src="https://github.com/user-attachments/assets/dd329f54-2843-406a-9bd1-e0544033d64d" />

Tujuan:

Memastikan servo dapat bergerak dengan normal.

Program akan menggerakkan servo ke beberapa posisi:

```text
0°
90°
180°
90°
```

Jika servo mampu bergerak dengan halus dan mencapai setiap posisi tanpa masalah, maka servo siap digunakan untuk proses perakitan.

---

## 04_Joystick_dan_Servo

Tujuan:

Memahami hubungan antara joystick dan servo.

Pada program ini joystick digunakan untuk mengendalikan servo secara bertahap.

Kontrol:

```text
Joystick ke atas
→ Servo bertambah sudut

Joystick ke bawah
→ Servo berkurang sudut
```

Saat joystick dilepas, servo akan tetap berada pada posisi terakhirnya.

Konsep ini mirip dengan sistem kontrol yang akan digunakan pada Arm Robot 4 DOF pada topik berikutnya.

---

## 05_Kalibrasi_Servo_Derajat
<img style="width: 30%;" alt="image" src="https://github.com/user-attachments/assets/1e13b395-2077-4f43-a3b3-669b7bef887b" />

Tujuan:

Menentukan posisi servo sebelum dipasang pada rangka robot.

Saat program dijalankan, servo akan bergerak ke posisi tengah:

```text
90°
```

Kalian dapat memasukkan sudut lain melalui Serial Monitor.

Contoh:

```text
45
90
135
180
```

Servo akan bergerak ke sudut yang dimasukkan.

Program ini membantu memastikan horn servo dipasang pada posisi yang tepat sebelum proses perakitan dilakukan.

---

# Troubleshooting

## Arduino Tidak Terdeteksi

Periksa beberapa hal berikut:

* Driver CH34x sudah terinstall
* Kabel USB mendukung transfer data
* Port USB komputer berfungsi dengan baik
* Arduino IDE sudah direstart setelah instalasi driver

---

## Upload Gagal

Periksa:

* Board sudah dipilih sebagai Arduino Uno
* Port yang dipilih sudah benar
* Kabel USB terhubung dengan baik

---

## Servo Tidak Bergerak

Periksa:

* Wiring servo sudah benar
* Kabel sinyal terhubung ke pin yang sesuai
* Catu daya mencukupi
* Program berhasil diupload

---

# Checklist Sebelum Perakitan

Pastikan seluruh poin berikut sudah selesai:

* Driver CH34x berhasil diinstall
* Arduino Uno terdeteksi oleh komputer
* Arduino IDE berhasil dijalankan
* Program berhasil diupload
* Joystick berhasil dibaca
* Servo bergerak normal
* Posisi servo berhasil dikalibrasi

Jika seluruh checklist sudah terpenuhi, maka kalian siap melanjutkan ke Topik 4 dan mulai merakit Arm Robot 4 DOF.

---

Selamat belajar dan bereksperimen.

<img style="width: 10%;" alt="NekoBots id" src="https://github.com/user-attachments/assets/1856b190-1539-4331-86d7-e788b64d5338" />

**Nekobots.id**
