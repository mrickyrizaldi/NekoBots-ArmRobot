/*
=========================================================
Nekobots Arm Robot 4 DOF
Topik 3 - Persiapan dan Pengujian Komponen
Program 05 - Kalibrasi Servo Derajat
=========================================================

Tujuan:
Mengkalibrasi posisi servo sebelum perakitan.

Saat program dijalankan, servo akan berada pada
posisi tengah (90 derajat).

Pengguna dapat memasukkan sudut lain melalui
Serial Monitor untuk melihat perubahan posisi
servo secara langsung.

Rentang sudut:
0 - 180 derajat

Wiring:

Servo SG90 -> Arduino
Merah      -> 5V
Coklat     -> GND
Oranye     -> D9

Library:
Servo.h

Author : Nekobots.id
=========================================================
*/

#include <Servo.h>

// Membuat objek servo
Servo servoMotor;

// Pin sinyal servo
const int SERVO_PIN = 11;

// Posisi awal servo (tengah)
int servoAngle = 90;

/*
Fungsi setup()
Dijalankan satu kali saat Arduino menyala.
*/
void setup()
{
    // Memulai komunikasi serial
    Serial.begin(9600);

    // Menghubungkan servo ke pin D11
    servoMotor.attach(SERVO_PIN);

    // Menggerakkan servo ke posisi tengah
    servoMotor.write(servoAngle);

    Serial.println("=== KALIBRASI SERVO ===");
    Serial.println("Servo berada pada posisi 90 derajat.");
    Serial.println("Masukkan sudut 0 - 180 pada Serial Monitor.");
    Serial.println();
}

/*
Fungsi loop()
Dijalankan berulang-ulang selama Arduino menyala.
*/
void loop()
{
    // Memeriksa apakah ada data yang masuk
    if (Serial.available() > 0)
    {
        // Membaca angka dari Serial Monitor
        int inputAngle = Serial.parseInt();

        // Memastikan sudut berada dalam rentang yang valid
        if (inputAngle >= 0 && inputAngle <= 180)
        {
            // Menyimpan sudut baru
            servoAngle = inputAngle;

            // Menggerakkan servo
            servoMotor.write(servoAngle);

            // Menampilkan informasi
            Serial.print("Servo dipindahkan ke: ");
            Serial.print(servoAngle);
            Serial.println(" derajat");
        }
        else
        {
            Serial.println("Masukkan sudut antara 0 sampai 180.");
        }
    }
}
