/*
=========================================================
Nekobots Arm Robot 4 DOF + Bluetooth
=========================================================

Author      : Nekobots.id
Version     : 1.0
Board       : Arduino Uno
Bluetooth   : JDY-31 / HC-05 Compatible
Baud Rate   : 9600

Fitur:
- Kontrol empat servo menggunakan dual joystick
- Kontrol melalui aplikasi Bluetooth
- Posisi HOME yang dapat disesuaikan
- Batas minimum dan maksimum tiap joint
- Pembacaan posisi dan konfigurasi robot
- Compact command protocol untuk mengurangi traffic serial
- Dukungan sebagian command versi lama

Urutan joint:
Z = Base
Y = Shoulder
X = Elbow
G = Gripper

Mapping joystick:
Right Joystick Y = Base
Right Joystick X = Shoulder
Left Joystick Y  = Elbow
Left Joystick X  = Gripper

Bluetooth:
Arduino D12 = RX  <- TX modul Bluetooth
Arduino D13 = TX  -> RX modul Bluetooth

Compact protocol:
K                -> PONG
Q                -> P,Z,Y,X,G
C                -> C,HOME...,MIN...,MAX...
H                -> HOME
S,Z,95           -> Set satu joint
A,95,115,70,75   -> Set semua joint
L,Z,0,180        -> Set joint limit saat runtime

Catatan daya:
Gunakan catu daya servo yang memadai. GND Arduino, modul Bluetooth,
dan catu daya servo harus terhubung menjadi common ground.
=========================================================
*/

#include <Servo.h>
#include <SoftwareSerial.h>
#include <ctype.h>
#include <string.h>
#include <stdlib.h>

//=========================================================
// SERVO OBJECTS
//=========================================================

Servo servo_base;
Servo servo_shoulder;
Servo servo_elbow;
Servo servo_clamp;

//=========================================================
// BLUETOOTH SERIAL
//=========================================================
//
// Format constructor:
// SoftwareSerial(RX, TX)
//
// Ubah pin berikut apabila wiring Bluetooth berbeda.
//

constexpr uint8_t bluetooth_rx_pin = 12;
constexpr uint8_t bluetooth_tx_pin = 13;
constexpr unsigned long bluetooth_baud = 9600;

SoftwareSerial bluetooth(
    bluetooth_rx_pin,
    bluetooth_tx_pin
);

//=========================================================
// SERVO PINS
//=========================================================
//
// Sesuaikan bagian ini apabila pin servo pada hardware berbeda.
//

constexpr uint8_t servo_base_pin = 10;
constexpr uint8_t servo_shoulder_pin = 5;
constexpr uint8_t servo_elbow_pin = 11;
constexpr uint8_t servo_clamp_pin = 9;

//=========================================================
// HOME POSITION
//=========================================================
//
// Posisi HOME merupakan posisi awal dan posisi referensi robot.
// Sesuaikan nilainya berdasarkan hasil kalibrasi mekanik.
//

int home_base_degree = 95;
int home_shoulder_degree = 115;
int home_elbow_degree = 70;
int home_clamp_degree = 75;

//=========================================================
// CURRENT JOINT POSITION
//=========================================================
//
// Nilai awal mengikuti HOME agar robot bergerak ke posisi referensi
// saat Arduino dinyalakan.
//

int base_degree = home_base_degree;
int shoulder_degree = home_shoulder_degree;
int elbow_degree = home_elbow_degree;
int clamp_degree = home_clamp_degree;

//=========================================================
// JOINT LIMITS
//=========================================================
//
// Batas berikut digunakan oleh:
// - joystick fisik
// - command Bluetooth
// - inverse kinematics pada aplikasi
// - konfigurasi yang dikirim melalui command C
//
// Sesuaikan berdasarkan konstruksi dan hasil kalibrasi setiap robot.
//

int base_min_degree = 0;
int base_max_degree = 180;

int shoulder_min_degree = 20;
int shoulder_max_degree = 180;

int elbow_min_degree = 25;
int elbow_max_degree = 140;

int clamp_min_degree = 30;
int clamp_max_degree = 130;

//=========================================================
// JOYSTICK PINS
//=========================================================
//
// Sesuaikan apabila wiring joystick analog berbeda.
//

constexpr uint8_t left_joystick_x = A0;
constexpr uint8_t left_joystick_y = A1;
constexpr uint8_t right_joystick_x = A2;
constexpr uint8_t right_joystick_y = A3;

//=========================================================
// JOYSTICK SETTINGS
//=========================================================
//
// Nilai 340-680 dianggap sebagai area tengah atau deadzone.
//
// Deadzone lebih lebar:
// - mengurangi gerakan akibat noise
// - membutuhkan gerakan joystick yang lebih jauh
//
// joystick_interval_ms menentukan interval pembacaan joystick.
//

constexpr int joystick_low = 340;
constexpr int joystick_high = 680;

constexpr unsigned long joystick_interval_ms = 45;
unsigned long last_joystick_update = 0;

//=========================================================
// BLUETOOTH COMMAND BUFFER
//=========================================================
//
// Buffer menerima data satu karakter pada satu waktu.
//
// Command diproses ketika:
// - newline diterima
// - carriage return diterima
// - tidak ada karakter baru selama command_idle_timeout_ms
//

constexpr uint8_t command_buffer_size = 64;
constexpr unsigned long command_idle_timeout_ms = 35;

char command_buffer[command_buffer_size];
uint8_t command_length = 0;
unsigned long last_character_time = 0;

//=========================================================
// STRING UTILITIES
//=========================================================

/**
 * Menghapus spasi dan karakter whitespace di awal/akhir command.
 */
void trim_command(char* text)
{
    while (
        *text != '\0' &&
        isspace((unsigned char)*text)
    )
    {
        memmove(
            text,
            text + 1,
            strlen(text)
        );
    }

    int length = strlen(text);

    while (
        length > 0 &&
        isspace(
            (unsigned char)text[length - 1]
        )
    )
    {
        text[length - 1] = '\0';
        length--;
    }
}

/**
 * Mengubah command menjadi huruf kapital.
 *
 * Dengan demikian PING, Ping, dan ping diproses sebagai command
 * yang sama.
 */
void uppercase_command(char* text)
{
    while (*text != '\0')
    {
        *text = (char)toupper(
            (unsigned char)*text
        );

        text++;
    }
}

/**
 * Memeriksa apakah string dimulai dengan prefix tertentu.
 */
bool starts_with(
    const char* text,
    const char* prefix
)
{
    return strncmp(
        text,
        prefix,
        strlen(prefix)
    ) == 0;
}

//=========================================================
// JOINT VALIDATION
//=========================================================

/**
 * Memeriksa apakah nilai joint masih berada dalam batas aman.
 *
 * Joint code:
 * Z = Base
 * Y = Shoulder
 * X = Elbow
 * G = Gripper
 */
bool joint_value_is_safe(
    char joint,
    int value
)
{
    switch (joint)
    {
        case 'Z':
            return
                value >= base_min_degree &&
                value <= base_max_degree;

        case 'Y':
            return
                value >= shoulder_min_degree &&
                value <= shoulder_max_degree;

        case 'X':
            return
                value >= elbow_min_degree &&
                value <= elbow_max_degree;

        case 'G':
            return
                value >= clamp_min_degree &&
                value <= clamp_max_degree;
    }

    return false;
}

//=========================================================
// SERVO OUTPUT
//=========================================================

/**
 * Mengirim posisi terbaru ke seluruh servo.
 *
 * Seluruh nilai sebaiknya sudah divalidasi sebelum fungsi ini
 * dipanggil.
 */
void write_all_servos()
{
    servo_base.write(base_degree);
    servo_shoulder.write(shoulder_degree);
    servo_elbow.write(elbow_degree);
    servo_clamp.write(clamp_degree);
}

//=========================================================
// BLUETOOTH RESPONSE
//=========================================================

/**
 * Mengirim posisi joint saat ini.
 *
 * Format:
 * P,Base,Shoulder,Elbow,Gripper
 *
 * Contoh:
 * P,95,115,70,75
 */
void send_position_compact()
{
    bluetooth.print(F("P,"));

    bluetooth.print(base_degree);
    bluetooth.print(',');

    bluetooth.print(shoulder_degree);
    bluetooth.print(',');

    bluetooth.print(elbow_degree);
    bluetooth.print(',');

    bluetooth.println(clamp_degree);
}

/**
 * Mengirim HOME, MIN, dan MAX seluruh joint.
 *
 * Format:
 * C,
 * HOME Base,Shoulder,Elbow,Gripper,
 * MIN  Base,Shoulder,Elbow,Gripper,
 * MAX  Base,Shoulder,Elbow,Gripper
 *
 * Contoh:
 * C,95,115,70,75,0,20,25,30,180,180,140,130
 */
void send_config_compact()
{
    bluetooth.print(F("C,"));

    // HOME
    bluetooth.print(home_base_degree);
    bluetooth.print(',');

    bluetooth.print(home_shoulder_degree);
    bluetooth.print(',');

    bluetooth.print(home_elbow_degree);
    bluetooth.print(',');

    bluetooth.print(home_clamp_degree);
    bluetooth.print(',');

    // MIN
    bluetooth.print(base_min_degree);
    bluetooth.print(',');

    bluetooth.print(shoulder_min_degree);
    bluetooth.print(',');

    bluetooth.print(elbow_min_degree);
    bluetooth.print(',');

    bluetooth.print(clamp_min_degree);
    bluetooth.print(',');

    // MAX
    bluetooth.print(base_max_degree);
    bluetooth.print(',');

    bluetooth.print(shoulder_max_degree);
    bluetooth.print(',');

    bluetooth.print(elbow_max_degree);
    bluetooth.print(',');

    bluetooth.println(clamp_max_degree);
}

//=========================================================
// JOINT CONTROL
//=========================================================

/**
 * Mengubah satu joint.
 *
 * Return:
 * true  = command valid dan servo diperbarui
 * false = joint tidak dikenal atau nilai melewati limit
 */
bool set_joint(
    char joint,
    int value
)
{
    if (!joint_value_is_safe(
        joint,
        value
    ))
    {
        return false;
    }

    switch (joint)
    {
        case 'Z':
            base_degree = value;
            break;

        case 'Y':
            shoulder_degree = value;
            break;

        case 'X':
            elbow_degree = value;
            break;

        case 'G':
            clamp_degree = value;
            break;

        default:
            return false;
    }

    write_all_servos();

    return true;
}

/**
 * Mengubah seluruh joint dalam satu operasi.
 *
 * Seluruh nilai diperiksa terlebih dahulu. Servo hanya diperbarui
 * apabila semua nilai valid.
 *
 * Pendekatan ini mengurangi traffic Bluetooth dibanding mengirim
 * empat command terpisah.
 */
bool set_all_values(
    int z,
    int y,
    int x,
    int g
)
{
    if (
        !joint_value_is_safe('Z', z) ||
        !joint_value_is_safe('Y', y) ||
        !joint_value_is_safe('X', x) ||
        !joint_value_is_safe('G', g)
    )
    {
        return false;
    }

    base_degree = z;
    shoulder_degree = y;
    elbow_degree = x;
    clamp_degree = g;

    write_all_servos();

    return true;
}

/**
 * Mengubah batas minimum dan maksimum satu joint saat runtime.
 *
 * Perubahan tersimpan di RAM. Nilainya kembali ke konfigurasi awal
 * setelah Arduino reset atau dimatikan.
 */
bool set_limit(
    char joint,
    int min_value,
    int max_value
)
{
    min_value = constrain(
        min_value,
        0,
        179
    );

    max_value = constrain(
        max_value,
        1,
        180
    );

    if (min_value >= max_value)
    {
        return false;
    }

    switch (joint)
    {
        case 'Z':
            base_min_degree = min_value;
            base_max_degree = max_value;
            break;

        case 'Y':
            shoulder_min_degree = min_value;
            shoulder_max_degree = max_value;
            break;

        case 'X':
            elbow_min_degree = min_value;
            elbow_max_degree = max_value;
            break;

        case 'G':
            clamp_min_degree = min_value;
            clamp_max_degree = max_value;
            break;

        default:
            return false;
    }

    return true;
}

/**
 * Mengembalikan seluruh joint ke posisi HOME.
 */
void move_home()
{
    set_all_values(
        home_base_degree,
        home_shoulder_degree,
        home_elbow_degree,
        home_clamp_degree
    );
}

//=========================================================
// PHYSICAL JOYSTICK CONTROL
//=========================================================

/**
 * Membaca joystick fisik secara non-blocking.
 *
 * Mapping:
 * Right Y = Base
 * Right X = Shoulder
 * Left Y  = Elbow
 * Left X  = Gripper
 *
 * Bagian yang umum disesuaikan:
 * - arah penambahan/pengurangan sudut
 * - besar langkah gerak
 * - deadzone
 * - interval pembacaan
 */
void update_physical_joystick()
{
    if (
        millis() - last_joystick_update <
        joystick_interval_ms
    )
    {
        return;
    }

    last_joystick_update = millis();

    const int left_x =
        analogRead(left_joystick_x);

    const int left_y =
        analogRead(left_joystick_y);

    const int right_x =
        analogRead(right_joystick_x);

    const int right_y =
        analogRead(right_joystick_y);

    /*
    Posisi dihitung pada variabel sementara. Servo belum diperbarui
    sampai seluruh joint selesai dihitung dan dibatasi.
    */

    int next_base = base_degree;
    int next_shoulder = shoulder_degree;
    int next_elbow = elbow_degree;
    int next_clamp = clamp_degree;

    bool changed = false;

    //-----------------------------------------------------
    // BASE
    //-----------------------------------------------------
    //
    // Ubah tanda += dan -= apabila arah gerak terbalik.
    // Ubah nilai 5 untuk menyesuaikan besar langkah.
    //

    if (right_y < joystick_low)
    {
        next_base += 5;
        changed = true;
    }
    else if (right_y > joystick_high)
    {
        next_base -= 5;
        changed = true;
    }

    //-----------------------------------------------------
    // SHOULDER
    //-----------------------------------------------------
    //
    // Ubah tanda += dan -= apabila arah gerak terbalik.
    // Ubah nilai 5 untuk menyesuaikan besar langkah.
    //

    if (right_x < joystick_low)
    {
        next_shoulder += 5;
        changed = true;
    }
    else if (right_x > joystick_high)
    {
        next_shoulder -= 5;
        changed = true;
    }

    //-----------------------------------------------------
    // ELBOW
    //-----------------------------------------------------
    //
    // Ubah tanda += dan -= apabila arah gerak terbalik.
    // Ubah nilai 5 untuk menyesuaikan besar langkah.
    //

    if (left_y < joystick_low)
    {
        next_elbow -= 5;
        changed = true;
    }
    else if (left_y > joystick_high)
    {
        next_elbow += 5;
        changed = true;
    }

    //-----------------------------------------------------
    // GRIPPER
    //-----------------------------------------------------
    //
    // Ubah tanda += dan -= apabila arah gerak terbalik.
    // Ubah nilai 10 untuk menyesuaikan besar langkah.
    //

    if (left_x < joystick_low)
    {
        next_clamp += 10;
        changed = true;
    }
    else if (left_x > joystick_high)
    {
        next_clamp -= 10;
        changed = true;
    }

    /*
    Ketika seluruh joystick berada dalam deadzone, posisi servo tidak
    ditulis ulang. Hal ini mencegah joystick fisik menimpa posisi yang
    baru dikirim aplikasi.
    */

    if (!changed)
    {
        return;
    }

    next_base = constrain(
        next_base,
        base_min_degree,
        base_max_degree
    );

    next_shoulder = constrain(
        next_shoulder,
        shoulder_min_degree,
        shoulder_max_degree
    );

    next_elbow = constrain(
        next_elbow,
        elbow_min_degree,
        elbow_max_degree
    );

    next_clamp = constrain(
        next_clamp,
        clamp_min_degree,
        clamp_max_degree
    );

    set_all_values(
        next_base,
        next_shoulder,
        next_elbow,
        next_clamp
    );
}

//=========================================================
// COMPACT COMMAND PROTOCOL
//=========================================================

/**
 * Memproses protocol ringkas yang digunakan aplikasi.
 *
 * Protocol ini menggunakan command pendek untuk mengurangi durasi
 * penerimaan SoftwareSerial dan membantu mengurangi jitter servo.
 */
void process_compact_command(
    char* command
)
{
    //-----------------------------------------------------
    // K — CONNECTION TEST
    //-----------------------------------------------------

    if (strcmp(command, "K") == 0)
    {
        bluetooth.println(F("PONG"));
        return;
    }

    //-----------------------------------------------------
    // Q — READ CURRENT POSITION
    //-----------------------------------------------------

    if (strcmp(command, "Q") == 0)
    {
        send_position_compact();
        return;
    }

    //-----------------------------------------------------
    // C — READ ROBOT CONFIGURATION
    //-----------------------------------------------------

    if (strcmp(command, "C") == 0)
    {
        send_config_compact();
        return;
    }

    //-----------------------------------------------------
    // H — MOVE TO HOME
    //-----------------------------------------------------

    if (strcmp(command, "H") == 0)
    {
        move_home();
        bluetooth.println(F("OK"));
        return;
    }

    //-----------------------------------------------------
    // S — SET ONE JOINT
    //-----------------------------------------------------
    //
    // Format:
    // S,Joint,Value
    //
    // Example:
    // S,Z,95
    //

    if (starts_with(command, "S,"))
    {
        char joint;
        int value;

        if (
            sscanf(
                command,
                "S,%c,%d",
                &joint,
                &value
            ) != 2
        )
        {
            bluetooth.println(
                F("ERROR:FORMAT")
            );

            return;
        }

        if (!set_joint(joint, value))
        {
            bluetooth.println(
                F("ERROR:LIMIT")
            );

            return;
        }

        bluetooth.println(F("OK"));
        return;
    }

    //-----------------------------------------------------
    // A — SET ALL JOINTS
    //-----------------------------------------------------
    //
    // Format:
    // A,Base,Shoulder,Elbow,Gripper
    //
    // Example:
    // A,95,115,70,75
    //

    if (starts_with(command, "A,"))
    {
        int z;
        int y;
        int x;
        int g;

        if (
            sscanf(
                command,
                "A,%d,%d,%d,%d",
                &z,
                &y,
                &x,
                &g
            ) != 4
        )
        {
            bluetooth.println(
                F("ERROR:FORMAT")
            );

            return;
        }

        if (!set_all_values(
            z,
            y,
            x,
            g
        ))
        {
            bluetooth.println(
                F("ERROR:LIMIT")
            );

            return;
        }

        bluetooth.println(F("OK"));
        return;
    }

    //-----------------------------------------------------
    // L — UPDATE JOINT LIMIT
    //-----------------------------------------------------
    //
    // Format:
    // L,Joint,Min,Max
    //
    // Example:
    // L,Z,0,180
    //

    if (starts_with(command, "L,"))
    {
        char joint;
        int min_value;
        int max_value;

        if (
            sscanf(
                command,
                "L,%c,%d,%d",
                &joint,
                &min_value,
                &max_value
            ) != 3
        )
        {
            bluetooth.println(
                F("ERROR:FORMAT")
            );

            return;
        }

        if (!set_limit(
            joint,
            min_value,
            max_value
        ))
        {
            bluetooth.println(
                F("ERROR:LIMIT")
            );

            return;
        }

        bluetooth.println(F("OK"));
        return;
    }

    bluetooth.println(
        F("ERROR:UNKNOWN")
    );
}

//=========================================================
// LEGACY COMMAND PROTOCOL
//=========================================================

/**
 * Mendukung sebagian command dari versi sebelumnya.
 *
 * Response tetap menggunakan format ringkas agar parser aplikasi tetap
 * sederhana.
 */
void process_legacy_command(
    char* command
)
{
    if (strcmp(command, "PING") == 0)
    {
        bluetooth.println(F("PONG"));
        return;
    }

    if (
        strcmp(command, "GET:POS") == 0
    )
    {
        send_position_compact();
        return;
    }

    if (
        strcmp(command, "GET:CONFIG") == 0
    )
    {
        send_config_compact();
        return;
    }

    if (strcmp(command, "HOME") == 0)
    {
        move_home();
        bluetooth.println(F("OK"));
        return;
    }

    if (
        starts_with(
            command,
            "SET:ALL="
        )
    )
    {
        int z;
        int y;
        int x;
        int g;

        if (
            sscanf(
                command + 8,
                "%d,%d,%d,%d",
                &z,
                &y,
                &x,
                &g
            ) != 4
        )
        {
            bluetooth.println(
                F("ERROR:FORMAT")
            );

            return;
        }

        if (!set_all_values(
            z,
            y,
            x,
            g
        ))
        {
            bluetooth.println(
                F("ERROR:LIMIT")
            );

            return;
        }

        bluetooth.println(F("OK"));
        return;
    }

    if (
        starts_with(command, "SET:") &&
        strlen(command) >= 7
    )
    {
        const char joint = command[4];
        const int value =
            atoi(command + 6);

        if (!set_joint(joint, value))
        {
            bluetooth.println(
                F("ERROR:LIMIT")
            );

            return;
        }

        bluetooth.println(F("OK"));
        return;
    }

    bluetooth.println(
        F("ERROR:UNKNOWN")
    );
}

//=========================================================
// COMMAND DISPATCH
//=========================================================

/**
 * Membersihkan command dan memilih parser compact atau legacy.
 */
void process_command(char* command)
{
    trim_command(command);
    uppercase_command(command);

    if (strlen(command) == 0)
    {
        return;
    }

    /*
    Compact command:
    - panjang satu karakter, seperti K, Q, C, dan H
    - atau karakter kedua berupa koma, seperti S,Z,95
    */

    if (
        strlen(command) == 1 ||
        command[1] == ','
    )
    {
        process_compact_command(command);
        return;
    }

    process_legacy_command(command);
}

/**
 * Menutup command buffer dengan null terminator lalu menjalankannya.
 */
void execute_buffered_command()
{
    if (command_length == 0)
    {
        return;
    }

    command_buffer[
        command_length
    ] = '\0';

    process_command(command_buffer);

    command_length = 0;
}

//=========================================================
// BLUETOOTH INPUT
//=========================================================

/**
 * Membaca data Bluetooth secara non-blocking.
 *
 * Command dapat dikirim dengan atau tanpa newline.
 */
void update_bluetooth()
{
    while (bluetooth.available() > 0)
    {
        const char character =
            (char)bluetooth.read();

        last_character_time = millis();

        if (
            character == '\n' ||
            character == '\r'
        )
        {
            execute_buffered_command();
            continue;
        }

        if (
            command_length <
            command_buffer_size - 1
        )
        {
            command_buffer[
                command_length++
            ] = character;
        }
        else
        {
            /*
            Buffer penuh. Command dibuang untuk mencegah penulisan
            melewati batas array.
            */

            command_length = 0;
        }
    }

    /*
    Memproses command ketika pengirim tidak menyertakan newline.
    */

    if (
        command_length > 0 &&
        millis() - last_character_time >=
            command_idle_timeout_ms
    )
    {
        execute_buffered_command();
    }
}

//=========================================================
// SETUP
//=========================================================

void setup()
{
    Serial.begin(9600);
    bluetooth.begin(bluetooth_baud);

    servo_base.attach(
        servo_base_pin
    );

    servo_shoulder.attach(
        servo_shoulder_pin
    );

    servo_elbow.attach(
        servo_elbow_pin
    );

    servo_clamp.attach(
        servo_clamp_pin
    );

    /*
    Posisi awal ditulis satu kali.

    Tidak ada output Bluetooth otomatis saat boot untuk mencegah data
    lama masuk ke buffer aplikasi dan mengurangi traffic serial.
    */

    write_all_servos();

    Serial.println(
        F("Nekobots Arm Robot ready.")
    );
}

//=========================================================
// MAIN LOOP
//=========================================================

void loop()
{
    update_bluetooth();
    update_physical_joystick();

    delay(1);
}
