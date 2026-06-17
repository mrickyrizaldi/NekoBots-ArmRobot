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
Y Axis = Shoulder
X Axis = Elbow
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

Servo servo_z_axis;      // Base (Z)
Servo servo_y_axis;      // Shoulder (Y)
Servo servo_x_axis;      // Elbow (X)
Servo servo_clamp;       // Gripper


/*
=========================================================
POSISI AWAL SERVO
=========================================================

Nilai di bawah merupakan hasil kalibrasi
Arm Robot milik saya.

Kalian dapat menyesuaikannya sesuai hasil
kalibrasi robot masing-masing.
*/

int z_axis_degree = 82;
int y_axis_degree = 75;
int x_axis_degree = 55;
int clamp_degree = 75;


/*
=========================================================
PIN JOYSTICK
=========================================================
*/

#define left_joystick_x   A0
#define left_joystick_y   A1
#define right_joystick_x  A2
#define right_joystick_y  A3


void setup()
{
    // Memulai komunikasi serial
    Serial.begin(9600);

    // Menghubungkan servo ke pin Arduino
    servo_z_axis.attach(11);     // Base
    servo_y_axis.attach(5);      // Shoulder
    servo_x_axis.attach(9);      // Elbow
    servo_clamp.attach(10);      // Gripper
}


void loop()
{
    /*
    =====================================================
    MEMBACA NILAI JOYSTICK
    =====================================================
    */

    int left_joystick_x_value  = analogRead(left_joystick_x);
    int left_joystick_y_value  = analogRead(left_joystick_y);
    int right_joystick_x_value = analogRead(right_joystick_x);
    int right_joystick_y_value = analogRead(right_joystick_y);


    /*
    =====================================================
    BASE (Z AXIS)
    =====================================================
    */

    if (right_joystick_y_value < 340)
    {
        z_axis_degree += 5;
    }
    else if (right_joystick_y_value > 680)
    {
        z_axis_degree -= 5;
    }


    /*
    =====================================================
    SHOULDER (Y AXIS)
    =====================================================

    Hapus komentar ini untuk mengaktifkan
    kontrol Shoulder.

    if (left_joystick_y_value < 340)
    {
        y_axis_degree -= 5;
    }
    else if (left_joystick_y_value > 680)
    {
        y_axis_degree += 5;
    }
    */


    /*
    =====================================================
    ELBOW (X AXIS)
    =====================================================

    Hapus komentar ini untuk mengaktifkan
    kontrol Elbow.

    if (right_joystick_x_value < 340)
    {
        x_axis_degree += 5;
    }
    else if (right_joystick_x_value > 680)
    {
        x_axis_degree -= 5;
    }
    */


    /*
    =====================================================
    GRIPPER / CLAMP
    =====================================================

    Hapus komentar ini untuk mengaktifkan
    kontrol Gripper.

    if (left_joystick_x_value < 340)
    {
        clamp_degree += 10;
    }
    else if (left_joystick_x_value > 680)
    {
        clamp_degree -= 10;
    }
    */


    /*
    =====================================================
    BATAS GERAK SERVO
    =====================================================

    Nilai minimum dan maksimum di bawah merupakan
    hasil kalibrasi Arm Robot milik saya.

    Kalian dapat mengubahnya sesuai hasil kalibrasi
    robot masing-masing apabila terdapat perbedaan
    posisi servo, pemasangan horn, atau toleransi
    proses perakitan.
    */

    z_axis_degree = min(180, max(0, z_axis_degree));

    y_axis_degree = min(130, max(25, y_axis_degree));

    x_axis_degree = min(135, max(20, x_axis_degree));

    clamp_degree = min(130, max(31, clamp_degree));


    /*
    =====================================================
    MENAMPILKAN SUDUT KE SERIAL MONITOR
    =====================================================
    */

    Serial.print("Base (Z) : ");
    Serial.print(z_axis_degree);

    Serial.print(" | Shoulder (Y) : ");
    Serial.print(y_axis_degree);

    Serial.print(" | Elbow (X) : ");
    Serial.print(x_axis_degree);

    Serial.print(" | Gripper : ");
    Serial.println(clamp_degree);


    /*
    =====================================================
    MENGGERAKKAN SERVO
    =====================================================
    */

    servo_z_axis.write(z_axis_degree);
    servo_y_axis.write(y_axis_degree);
    servo_x_axis.write(x_axis_degree);
    servo_clamp.write(clamp_degree);

    delay(20);
}
