/*
=========================================================
Nekobots Arm Robot 4 DOF
Topik 5 - Kontrol Arm Robot 4 DOF dengan Joystick
=========================================================

Tujuan:
Mengendalikan seluruh servo pada Arm Robot 4 DOF
menggunakan Dual Joystick Controller.

Urutan Servo:

Z Axis = Base
Y Axis = Elbow
X Axis = Shoulder
Clamp  = Gripper

Saran Pembelajaran:

1. Aktifkan kontrol Base terlebih dahulu.
2. Setelah memahami cara kerjanya,
   aktifkan kontrol Shoulder.
3. Lanjutkan ke Elbow.
4. Terakhir aktifkan Gripper.

Dengan cara ini proses belajar akan
lebih mudah dipahami dibanding langsung
mengaktifkan seluruh servo sekaligus.

Author : Nekobots.id
=========================================================
*/

#include <Servo.h>

/*
=========================================================
DEKLARASI SERVO
=========================================================
*/

Servo servo_base;        // Base (Z)
Servo servo_elbow;       // Elbow (Y)
Servo servo_shoulder;    // Shoulder (X)
Servo servo_clamp;       // Gripper


/*
=========================================================
POSISI AWAL SERVO
=========================================================

[BISA DIUBAH]
Ubah angka derajat di bawah ini sesuai posisi awal
(standby) hasil kalibrasi Arm Robot masing-masing.
Rentang umum servo: 0 - 180 derajat.
*/

int base_degree     = 95;
int elbow_degree    = 115;
int shoulder_degree = 70;
int clamp_degree    = 75;


/*
=========================================================
PIN JOYSTICK
=========================================================

[BISA DIUBAH]
Sesuaikan pin analog jika kabel joystick dipasang
di pin selain A0 - A3.
*/

#define left_joystick_x   A0
#define left_joystick_y   A1
#define right_joystick_x  A2
#define right_joystick_y  A3


void setup()
{
    // Memulai komunikasi serial
    Serial.begin(9600);

    // [BISA DIUBAH] Sesuaikan angka pin dengan kabel sinyal servo di Arduino
    servo_base.attach(10);        // Base
    servo_elbow.attach(5);        // Elbow
    servo_shoulder.attach(11);    // Shoulder
    servo_clamp.attach(9);        // Gripper

    // Posisikan ke sudut awal kalibrasi sebelum masuk loop
    servo_base.write(base_degree);
    servo_elbow.write(elbow_degree);
    servo_shoulder.write(shoulder_degree);
    servo_clamp.write(clamp_degree);
}


void loop()
{
    /*
    =====================================================
    MEMBACA NILAI JOYSTICK
    =====================================================
    Nilai analog joystick berada di rentang 0 - 1023
    (posisi tengah normal sekitar ~512).
    */

    int left_joystick_x_value  = analogRead(left_joystick_x);
    int left_joystick_y_value  = analogRead(left_joystick_y);
    int right_joystick_x_value = analogRead(right_joystick_x);
    int right_joystick_y_value = analogRead(right_joystick_y);


    /*
    =====================================================
    BASE (Z AXIS)
    =====================================================

    [BISA DIUBAH]
    - Ambang joystick (340 & 680): Mengatur deadzone /
      sensitivitas tengah joystick.
    - Nilai += 5 / -= 5: Mengatur kecepatan gerak servo
      (angka lebih besar = lebih cepat, lebih kecil = lebih halus).
    - Tukar tanda (+) dan (-) jika arah putar terbalik.
    - Ganti right_joystick_y_value jika ingin memindahkan
      kendali ke stik/sumbu joystick lain.
    */

    if (right_joystick_y_value < 340)
    {
        base_degree += 5;
    }
    else if (right_joystick_y_value > 680)
    {
        base_degree -= 5;
    }


    /*
    =====================================================
    ELBOW (Y AXIS)
    =====================================================

    [BISA DIUBAH]
    - Nilai += 5 / -= 5 untuk kecepatan gerak Elbow.
    - Tukar tanda (+) dan (-) jika arah gerak terbalik.
    - Ganti right_joystick_x_value jika ingin pindah joystick.
    */

    if (right_joystick_x_value < 340)
    {
        elbow_degree += 5;
    }
    else if (right_joystick_x_value > 680)
    {
        elbow_degree -= 5;
    }


    /*
    =====================================================
    SHOULDER (X AXIS)
    =====================================================

    [BISA DIUBAH]
    - Nilai -= 5 / += 5 untuk kecepatan gerak Shoulder.
    - Tukar tanda (-) dan (+) jika arah gerak terbalik.
    - Ganti left_joystick_y_value jika ingin pindah joystick.
    */

    if (left_joystick_y_value < 340)
    {
        shoulder_degree -= 5;
    }
    else if (left_joystick_y_value > 680)
    {
        shoulder_degree += 5;
    }


    /*
    =====================================================
    GRIPPER / CLAMP
    =====================================================

    [BISA DIUBAH]
    - Nilai += 10 / -= 10 untuk kecepatan buka-tutup capit
      (dibuat lebih besar agar respons capit lebih cepat).
    - Tukar tanda (+) dan (-) jika arah buka-tutup terbalik.
    - Ganti left_joystick_x_value jika ingin pindah joystick.
    */

    if (left_joystick_x_value < 340)
    {
        clamp_degree += 10;
    }
    else if (left_joystick_x_value > 680)
    {
        clamp_degree -= 10;
    }


    /*
    =====================================================
    BATAS GERAK SERVO
    =====================================================

    [BISA DIUBAH]
    Format: min(batas_maksimal, max(batas_minimal, variabel))
    Ubah kedua angka tersebut sesuai batas aman mekanik
    robot masing-masing agar servo tidak menabrak atau macet.
    */

    base_degree     = min(180, max(0, base_degree));

    elbow_degree    = min(180, max(20, elbow_degree));

    shoulder_degree = min(140, max(25, shoulder_degree));

    clamp_degree    = min(130, max(30, clamp_degree));


    /*
    =====================================================
    MENAMPILKAN SUDUT KE SERIAL MONITOR
    =====================================================
    */

    Serial.print("Base (Z) : ");
    Serial.print(base_degree);

    Serial.print(" | Elbow (Y) : ");
    Serial.print(elbow_degree);

    Serial.print(" | Shoulder (X) : ");
    Serial.print(shoulder_degree);

    Serial.print(" | Gripper : ");
    Serial.println(clamp_degree);


    /*
    =====================================================
    MENGGERAKKAN SERVO
    =====================================================
    */

    servo_base.write(base_degree);
    servo_elbow.write(elbow_degree);
    servo_shoulder.write(shoulder_degree);
    servo_clamp.write(clamp_degree);

    // [BISA DIUBAH] Kecepatan pembaruan gerak (dalam milidetik).
    // Semakin besar angka delay, semakin lambat/pelan gerak semua servo.
    delay(20);
}
