/**
 =========================================================
 Nekobots Arm Robot 4 DOF
 Topik 3 - Persiapan dan Pengujian Komponen
 Program 02 - Test Joystick
 =========================================================
 
 Tujuan:
 Menguji apakah joystick dapat dibaca oleh Arduino.
 
 Program ini akan membaca nilai analog dari
 satu sumbu joystick (VRy) dan menampilkannya
 pada Serial Monitor.
 
 Nilai yang terbaca berada pada rentang:
 0 - 1023
 
 Saat joystick berada di tengah,
 nilainya biasanya mendekati 512.
 
 Wiring:
 Joystick  -> Arduino
 VCC       -> 5V
 GND       -> GND
 VRy       -> A0
 
 Author : Nekobots.id
 =========================================================
 */

// Menyimpan pin analog yang digunakan untuk membaca joystick
const int JOYSTICK_PIN = A0;

// Menyimpan nilai pembacaan joystick
int joystickValue = 0;

/**
 * Fungsi setup()
 * Dijalankan satu kali saat Arduino menyala.
 */
void setup()
{
    // Memulai komunikasi serial dengan kecepatan 9600 baud
    Serial.begin(9600);

    // Menampilkan judul pada Serial Monitor
    Serial.println("=== TEST JOYSTICK ===");
    Serial.println("Gerakkan joystick untuk melihat perubahan nilai.");
}

/**
 * Fungsi loop()
 * Dijalankan berulang-ulang selama Arduino menyala.
 */
void loop()
{
    // Membaca nilai analog dari joystick
    joystickValue = analogRead(JOYSTICK_PIN);

    // Menampilkan nilai joystick ke Serial Monitor
    Serial.print("Nilai Joystick : ");
    Serial.println(joystickValue);

    // Memberi jeda agar data lebih mudah dibaca
    delay(100);
}
