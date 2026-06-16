/*
=========================================================
Nekobots Arm Robot 4 DOF
Topik 3 - Persiapan dan Pengujian Komponen
Program 03 - Test Servo
=========================================================

Tujuan:
Menguji apakah servo dapat bergerak dengan normal.

Servo akan bergerak ke beberapa posisi:
0 derajat
90 derajat
180 derajat
90 derajat

Jika servo dapat bergerak dengan halus dan
mencapai setiap posisi dengan baik, maka
servo siap digunakan untuk proses perakitan.

Wiring:
Servo SG90 -> Arduino

Merah  -> 5V
Coklat -> GND
Oranye -> D11

Library:
Servo.h

Author : Nekobots.id
=========================================================
*/

// Menggunakan library Servo bawaan Arduino
#include <Servo.h>

// Membuat objek servo
Servo servoMotor;

// Menentukan pin sinyal servo
const int SERVO_PIN = 11;

/*
Fungsi setup()
Dijalankan satu kali saat Arduino menyala.
*/
void setup()
{
    // Menghubungkan objek servo ke pin D11
    servoMotor.attach(SERVO_PIN);
}

/*
Fungsi loop()
Dijalankan berulang-ulang selama Arduino menyala.
*/
void loop()
{
    // Menggerakkan servo ke posisi 0 derajat
    servoMotor.write(0);

    // Menunggu 1 detik
    delay(1000);

    // Menggerakkan servo ke posisi 90 derajat
    servoMotor.write(90);

    // Menunggu 1 detik
    delay(1000);

    // Menggerakkan servo ke posisi 180 derajat
    servoMotor.write(180);

    // Menunggu 1 detik
    delay(1000);

    // Kembali ke posisi tengah
    servoMotor.write(90);

    // Menunggu 1 detik
    delay(1000);
}
