/**
 =========================================================
 Nekobots Arm Robot 4 DOF
 Topik 3 - Persiapan dan Pengujian Komponen
 Program 01 - Blink
 =========================================================
 Tujuan:
 Menguji apakah Arduino dapat menerima program
 dari komputer dengan benar.
 
 Program ini akan membuat LED bawaan Arduino
 berkedip setiap 1 detik.
 
 Cocok digunakan sebagai program pertama setelah:
 - Install Driver CH340
 - Install Arduino IDE
 - Memilih board dan port yang benar
 
 Author : Nekobots.id
 =========================================================
 */

// Fungsi setup() dijalankan satu kali saat Arduino menyala
void setup()
{
    // Mengatur LED bawaan Arduino sebagai OUTPUT
    pinMode(LED_BUILTIN, OUTPUT);
}

// Fungsi loop() dijalankan berulang-ulang tanpa henti
void loop()
{
    // Menyalakan LED bawaan Arduino
    digitalWrite(LED_BUILTIN, HIGH);

    // Menunggu selama 1000 milidetik (1 detik)
    delay(1000);

    // Mematikan LED bawaan Arduino
    digitalWrite(LED_BUILTIN, LOW);

    // Menunggu selama 1000 milidetik (1 detik)
    delay(1000);
}
