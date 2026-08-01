# Nekobots Arm Robot 4 DOF + Bluetooth

Kode Arduino untuk mengendalikan Arm Robot 4 DOF menggunakan dual joystick dan aplikasi Bluetooth.

## Fitur

- Kontrol Base, Shoulder, Elbow, dan Gripper
- Dual joystick fisik
- Kontrol dari aplikasi Nekobots
- Posisi HOME
- Batas minimum dan maksimum tiap joint
- Pembacaan posisi robot
- Pembacaan konfigurasi HOME, MIN, dan MAX
- Compact Bluetooth protocol
- Dukungan sebagian command versi lama
- Mekanisme komunikasi yang disederhanakan untuk mengurangi jitter

## Hardware

- Arduino Uno
- Empat servo
- Dua joystick analog
- Modul Bluetooth JDY-31, HC-05, atau modul serial sejenis
- Catu daya servo eksternal yang memadai

## Wiring default

### Servo

| Joint | Axis | Pin |
|---|---:|---:|
| Base | Z | D10 |
| Shoulder | Y | D5 |
| Elbow | X | D11 |
| Gripper | G | D9 |

### Joystick

| Input | Pin |
|---|---:|
| Left Joystick X | A0 |
| Left Joystick Y | A1 |
| Right Joystick X | A2 |
| Right Joystick Y | A3 |

### Bluetooth

| Jalur | Pin Arduino |
|---|---:|
| RX Arduino | D12 |
| TX Arduino | D13 |
| Baud rate | 9600 |

Constructor yang digunakan:

```cpp
SoftwareSerial bluetooth(12, 13); // RX, TX
```

Pastikan TX modul Bluetooth terhubung ke RX Arduino dan RX modul Bluetooth terhubung ke TX Arduino.

## Common ground dan catu daya

GND berikut harus terhubung:

- GND Arduino
- GND modul Bluetooth
- GND catu daya servo

Empat servo dapat membutuhkan arus yang lebih besar daripada kemampuan regulator Arduino. Gunakan catu daya eksternal yang sesuai untuk servo.

## Bagian konfigurasi yang umum disesuaikan

### 1. Pin Bluetooth

```cpp
constexpr uint8_t bluetooth_rx_pin = 12;
constexpr uint8_t bluetooth_tx_pin = 13;
```

Sesuaikan apabila jalur Bluetooth berada pada pin berbeda.

### 2. Pin servo

```cpp
constexpr uint8_t servo_base_pin = 10;
constexpr uint8_t servo_shoulder_pin = 5;
constexpr uint8_t servo_elbow_pin = 11;
constexpr uint8_t servo_clamp_pin = 9;
```

### 3. Posisi HOME

```cpp
int home_base_degree = 95;
int home_shoulder_degree = 115;
int home_elbow_degree = 70;
int home_clamp_degree = 75;
```

HOME harus ditentukan dari hasil kalibrasi robot yang digunakan.

### 4. Joint limits

```cpp
int base_min_degree = 0;
int base_max_degree = 180;

int shoulder_min_degree = 20;
int shoulder_max_degree = 180;

int elbow_min_degree = 25;
int elbow_max_degree = 140;

int clamp_min_degree = 30;
int clamp_max_degree = 130;
```

Nilai limit digunakan oleh joystick, command Bluetooth, dan inverse kinematics pada aplikasi.

### 5. Deadzone joystick

```cpp
constexpr int joystick_low = 340;
constexpr int joystick_high = 680;
```

Deadzone lebih lebar mengurangi gerakan akibat noise, tetapi membuat joystick membutuhkan gerakan lebih jauh.

### 6. Interval pembacaan joystick

```cpp
constexpr unsigned long joystick_interval_ms = 45;
```

Nilai lebih kecil memberi respons lebih cepat, tetapi meningkatkan frekuensi update.

### 7. Arah dan langkah gerak

Bagian ini berada di fungsi:

```cpp
update_physical_joystick()
```

Contoh Base:

```cpp
if (right_y < joystick_low)
{
    next_base += 5;
}
else if (right_y > joystick_high)
{
    next_base -= 5;
}
```

Untuk membalik arah, tukar `+=` dan `-=`.

Untuk mengubah sensitivitas, sesuaikan nilai langkah `5` atau `10`.

## Mapping joystick

| Joystick | Axis | Joint |
|---|---|---|
| Right | Y | Base |
| Right | X | Shoulder |
| Left | Y | Elbow |
| Left | X | Gripper |

## Compact protocol

### Connection test

Request:

```text
K
```

Response:

```text
PONG
```

### Read position

Request:

```text
Q
```

Response:

```text
P,95,115,70,75
```

Urutan data:

```text
P,Base,Shoulder,Elbow,Gripper
```

### Read configuration

Request:

```text
C
```

Response:

```text
C,95,115,70,75,0,20,25,30,180,180,140,130
```

Urutan data:

```text
C,
HOME Base,Shoulder,Elbow,Gripper,
MIN Base,Shoulder,Elbow,Gripper,
MAX Base,Shoulder,Elbow,Gripper
```

### Move to HOME

```text
H
```

Response:

```text
OK
```

### Set one joint

```text
S,Z,95
```

Joint code:

| Code | Joint |
|---|---|
| Z | Base |
| Y | Shoulder |
| X | Elbow |
| G | Gripper |

### Set all joints

```text
A,95,115,70,75
```

Urutan:

```text
A,Base,Shoulder,Elbow,Gripper
```

### Update runtime limit

```text
L,Z,0,180
```

Urutan:

```text
L,Joint,Min,Max
```

Perubahan runtime limit disimpan di RAM dan kembali ke nilai awal setelah Arduino reset.

## Legacy protocol

Command berikut tetap didukung:

```text
PING
GET:POS
GET:CONFIG
HOME
SET:ALL=95,115,70,75
SET:Z=95
```

Response posisi dan konfigurasi tetap menggunakan compact format.

## Mekanisme low-jitter

Beberapa langkah yang digunakan:

- command Bluetooth dibuat pendek
- tidak ada telemetry otomatis pada Arduino
- tidak ada pesan Bluetooth otomatis saat boot
- joystick menggunakan `millis()` dan bukan delay panjang
- posisi empat servo dikirim dalam satu command
- joystick tidak menulis ulang servo ketika berada dalam deadzone
- command diproses dengan buffer non-blocking

Kombinasi `SoftwareSerial` dan library `Servo` pada Arduino Uno tetap dapat menghasilkan sedikit jitter karena keduanya bergantung pada timing interrupt. Kode ini mengurangi traffic dan durasi pemrosesan, tetapi tidak menghilangkan seluruh keterbatasan hardware.

## Urutan pengujian

1. Upload sketch.
2. Pastikan posisi HOME aman.
3. Uji command `K`.
4. Uji command `Q`.
5. Uji command `C`.
6. Uji satu joint menggunakan `S`.
7. Uji seluruh joint menggunakan `A`.
8. Uji joystick fisik.
9. Uji aplikasi dan joystick secara bergantian.
10. Sesuaikan HOME, limit, deadzone, arah, dan langkah gerak jika diperlukan.

## File

```text
Nekobots_Arm_Robot_BT/
├── Nekobots_Arm_Robot_BT.ino
└── README.md
```
