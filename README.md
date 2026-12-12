# 🤖 Dasai Mochi (Zann Mochi)

![image alt](https://github.com/zannyukaaa02/Zann-Mochi/blob/main/dasai-1.jpg)

**A Mini Interactive Desktop Robot Powered by Arduino Nano.**

Dasai Mochi adalah project robot mini berbasis Arduino Nano yang terinspirasi dari robot interaktif seperti **DASAI MOCHI** dan Vector Robot.

Project ini menggabungkan animasi OLED, interaksi sederhana, mini games, stopwatch, dan berbagai fitur menarik dalam sebuah perangkat berukuran kecil.

Dibuat sebagai project eksplorasi teknologi embedded systems, Arduino, dan human-computer interaction.

---

## ✨ Features

### 🎮 Mini Games
Dasai Mochi memiliki beberapa permainan interaktif:

- **Game Dino** — Permainan sederhana yang terinspirasi dari Chrome Dino.
- **Game Memory** — Mengingat dan mengikuti urutan tombol.
- **Game Dadu** — Simulasi lemparan dadu dengan animasi.
- **Code Morse** — Fitur interaktif untuk mengenal kode Morse.

### ⏱️ Utilities
- Stopwatch.
- Pengaturan kecerahan OLED.
- Informasi versi perangkat.
- Menu navigasi interaktif.
- Fitur shutdown.

### 🎨 Animations
- Opening animation.
- Flying Balls Animation.
- Interactive OLED animations.
- Menu transition animation.
- Shutdown animation.
- Screen shrink and opening effects.

### ⚙️ Menu System

Menu utama Dasai Mochi:

1. Kembali ke Mochi
2. Game
3. Stopwatch
4. Pengaturan

---

## 🔧 Hardware

Komponen utama project:

| Component | Description |
|---|---|
| Arduino Nano | Main microcontroller |
| OLED SSD1306 | Display 128×64 pixels |
| Push Buttons | User interaction |
| USB Power | Power supply |

---

## 🛠️ Technology

- Arduino C/C++
- Arduino IDE
- I2C Communication
- EEPROM
- OLED SSD1306
- Embedded Systems

---

## 💾 Memory Optimization

Dasai Mochi dikembangkan dengan memperhatikan keterbatasan memori Arduino Nano.

Beberapa optimasi yang diterapkan:

- Lightweight OLED rendering.
- Minimal memory allocation.
- Menghindari penggunaan library grafis yang terlalu besar.
- Optimasi penggunaan SRAM dan Flash.
- Animasi sederhana untuk menghemat resource.

Versi Ultra Lite menggunakan custom OLED driver untuk mengurangi penggunaan memori program.

---

## 🚀 Getting Started

1. Download atau clone repository:

   ```bash
   git clone https://github.com/USERNAME/REPOSITORY.git
   ```

2. Buka project menggunakan Arduino IDE.

3. Hubungkan Arduino Nano ke komputer.

4. Pilih board:

   `Arduino Nano`

5. Pilih processor sesuai board yang digunakan.

6. Pilih port Arduino.

7. Upload sketch ke Arduino Nano.

---

## 📌 Project Information

| Information | Details |
|---|---|
| Project Name | Dasai Mochi / Zann Mochi |
| Developer | Farzan Rafa Naufaldi |
| Platform | Arduino Nano |
| Display | OLED SSD1306 128×64 |
| Programming Language | C/C++ |
| Version | 3.2 |
| Project Type | Embedded Systems & Robotics |

---

## 🎯 Project Goals

Dasai Mochi dibuat untuk:

- Mempelajari pemrograman mikrokontroler.
- Mengembangkan interaksi manusia dengan perangkat elektronik.
- Mengeksplorasi animasi menggunakan OLED.
- Memahami optimasi memori pada Arduino Nano.
- Menggabungkan hiburan dan teknologi embedded systems.

---

## 👨‍💻 Developer

**Farzan Rafa Naufaldi**

Full Stack Developer | IoT Enthusiast

🌐 Portfolio: https://farzanrafanaufaldi.vercel.app/

---

<p align="center">
  <b>Dasai Mochi v3.2</b>
  <br>
  Small Robot, Big Personality.
  <br><br>
  Made with ❤️ and Arduino.
</p>
