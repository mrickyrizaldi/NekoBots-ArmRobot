/*
=========================================================
Nekobots Arm Robot 4 DOF
Topik 3 - Persiapan dan Pengujian Komponen
Program 04 - Joystick dan Servo
=========================================================

Tujuan:
Memahami hubungan antara joystick dan servo.

Pada program ini joystick digunakan untuk
menggerakkan servo secara bertahap.

Joystick ke atas   -> Servo bertambah sudut
Joystick ke bawah  -> Servo berkurang sudut

Saat joystick dilepas, servo akan tetap berada
pada posisi terakhirnya.

Metode ini mirip dengan cara kontrol yang akan
digunakan pada robot arm nanti.

Wiring:

Joystick -> Arduino
VCC      -> 5V
GND      -> GND
VRy      -> A0

Servo SG90 -> Arduino
Merah      -> 5V
Coklat     -> GND
Oranye     -> D11

Library:
Servo.h

Author : Nekobots.id
=========================================================
*/

#include <Servo.h>

// Membuat objek servo
Servo servoMotor;

// Pin joystick yang digunakan
const int JOYSTICK_PIN = A0;

// Pin sinyal servo
const int SERVO_PIN = 11;

// Menyimpan nilai joystick
int joystickValue = 0;

// Posisi awal servo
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

    // Mengarahkan servo ke posisi awal
    servoMotor.write(servoAngle);

    // Menampilkan judul pada Serial Monitor
    Serial.println("=== JOYSTICK DAN SERVO ===");
}

/*
Fungsi loop()
Dijalankan berulang-ulang selama Arduino menyala.
*/
void loop()
{
    // Membaca nilai analog dari joystick
    joystickValue = analogRead(JOYSTICK_PIN);

    // Jika joystick didorong ke bawah
    if (joystickValue < 340)
    {
        // Mengurangi sudut servo
        servoAngle--;
    }

    // Jika joystick didorong ke atas
    else if (joystickValue > 680)
    {
        // Menambah sudut servo
        servoAngle++;
    }

    // Membatasi sudut servo antara 0° sampai 180°
    servoAngle = min(180, max(0, servoAngle));

    // Menggerakkan servo ke sudut terbaru
    servoMotor.write(servoAngle);

    // Menampilkan data ke Serial Monitor
    Serial.print("Joystick : ");
    Serial.print(joystickValue);

    Serial.print(" | Sudut Servo : ");
    Serial.println(servoAngle);

    // Delay kecil untuk mengatur kecepatan gerakan
    delay(20);
}
