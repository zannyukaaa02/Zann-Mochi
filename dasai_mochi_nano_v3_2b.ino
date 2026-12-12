/*
  ============================================================
   DASAI MOCHI v3.2 - Arduino Nano + OLED SSD1306 128x64
   (versi hemat: tanpa float / Serial / sprintf agar muat di Nano)
  ============================================================
  Alur:
  - Saat baru nyala: animasi intro sinematik ~6 detik
    (bola-bola terbang berputar, huruf "Zann Mochi" jatuh memantul + percikan,
     kilau diagonal, subjudul, lalu efek TV CRT menyala).
    Klik tombol = lewati intro.
  - Default: layar Dasai Mochi (mata gerak, kedip, tidur/bangun acak).
  - TAHAN tombol dari layar Dasai -> masuk MENU.
  - Di MENU, pilihan berpindah otomatis tiap ~0.9 detik.
    Klik SEKALI = PILIH item yang sedang tampil.
  - TAHAN tombol kapan saja = KEMBALI ke layar Dasai.

  STRUKTUR MENU:
  MENU UTAMA
   |- Kembali ke Mochi
   |- Game
   |    |- Game Dino
   |    |- Game Memory
   |    |- Dadu
   |    |- Kembali
   |- Stopwatch       (TETAP JALAN walau keluar dari menu ini)
   |- Jam             (diatur lewat menu Pengaturan > Atur Jam)
   |- Kode Morse      (klik cepat = titik, klik agak lama = garis)
   |- Pengaturan
        |- Atur Kecerahan (klik = naik level, tersimpan di EEPROM)
        |- Atur Jam     (atur jam & menit langsung dari tombol)
        |- Versi
        |- Kembali
   |- Matikan         (OLED & buzzer mati, Arduino tetap jalan)

  KONTROL (semua cuma 1 tombol):
  - Game Dino   : klik = mulai / lompat.
  - Game Memory : klik sebanyak angka pada pola, jeda = angka selesai.
  - Dadu        : klik = lempar dadu (dadu memantul saat mengocok).
  - Stopwatch   : klik = start/stop, klik 2x cepat = reset.
                  Saat berjalan, tulisan "SW" berkedip di layar Mochi.
  - Jam         : tampil HH:MM + detik. Tetap berjalan di latar belakang.
  - Kode Morse  : tekan CEPAT (<0.25 dtk) = titik (.), tekan AGAK LAMA
                  (0.25-0.6 dtk) = garis (-). Berhenti sebentar = huruf
                  selesai & diterjemahkan; berhenti lebih lama = spasi.
                  Tahan lama (>0.6 dtk) = keluar ke layar Mochi.
  - Matikan     : TAHAN tombol >= 2 detik dari layar mana pun (atau pilih
                  "Matikan" di menu utama) -> OLED & buzzer mati,
                  hanya Arduino yang jalan (jam & stopwatch tetap jalan).
                  NYALAKAN lagi: TAHAN tombol ~0.6 dtk (seperti tombol
                  power HP). Layar langsung hidup & masuk ke Mochi.

  ATUR JAM:
  Menu: Pengaturan > Atur Jam (atau di layar Jam, tekan AGAK LAMA).
  Ada 4 angka (HH:MM); angka yang aktif tampil di kotak hitam:
    tekan CEPAT (<0.25 dtk)    = angka +1
    tekan AGAK LAMA (0.25-0.6) = lanjut ke angka berikutnya
    di angka terakhir, tekan agak lama = SIMPAN (detik mulai dari 00)
    tahan lama (>0.6 dtk)      = batal, kembali ke layar Mochi
  Nilai awal saat nyala: otomatis jam komputer saat compile (atau isi
  manual di bagian "ATUR JAM" dekat deklarasi variabel).
  Catatan: Nano tidak punya RTC, jadi saat daya mati/reset jam kembali ke
  nilai awal itu, dan bisa melenceng beberapa detik per hari.

  ANIMASI:
  Boot (bola-bola terbang berputar), Dino (kaki lari, kaktus, tanah
  bergulir, layar berkedip saat tabrakan), Memory (angka membesar, pop,
  kedip benar/salah), Dadu (memantul), Kode Morse (titik/garis berbentuk,
  bar tahan), dan animasi MATIKAN (Mochi mengantuk lalu layar menyusut
  seperti TV mati).
  Kalau sketch kebesaran di Nano, ubah ANIMASI_LENGKAP jadi 0 di bagian
  atas (animasi disederhanakan, file ~1 KB lebih kecil).

  CATATAN BUZZER:
  Buzzer HANYA bunyi di dalam game (Dino, Memory, Dadu). Di menu, Jam,
  Kecerahan, Stopwatch, Morse, intro, dll buzzer diam.
  Buzzer ACTIVE (cuma ON/OFF) -> "musik" berupa pola bunyi pendek-panjang.

  CATATAN UKURAN (supaya muat di Nano):
  Sketch ini sengaja TANPA float, Serial, dan sprintf (masing-masing
  memakan 1-2 KB Flash). Semua teks pakai F("..."). Kalau nambah fitur,
  pakai integer dan display.print() langsung.

  Library: "Adafruit SSD1306" + "Adafruit GFX Library"

  Wiring:
  - OLED SDA -> A4, OLED SCL -> A5, OLED VCC -> 5V, OLED GND -> GND
  - Tombol   -> satu kaki ke D2, kaki lain ke GND (INPUT_PULLUP)
  - Buzzer active -> (+) ke D3, (-) ke GND (arus besar: pakai transistor NPN)
  - Baterai -> 2 resistor sama besar (10k & 10k): BAT+ -> R1 -> A1 -> R2 -> GND
  ============================================================
*/

// TIPS: untuk membuang logo bawaan Adafruit (hemat ~1.2 KB Flash), buka file
// Adafruit_SSD1306.h di folder library lalu aktifkan baris "#define SSD1306_NO_SPLASH".
// (Define di sketch ini TIDAK berpengaruh ke library.)
#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>
#include <avr/pgmspace.h>
#include <avr/sleep.h>
#include <EEPROM.h>

#define APP_VERSION "3.2"

// 1 = semua animasi (kaki Dino, kaktus, tanah, dadu memantul, bentuk Morse, dll)
// 0 = animasi sederhana -> file ~0.8 KB lebih kecil (pakai kalau sketch kebesaran di Nano)
#define ANIMASI_LENGKAP 1

#define SCREEN_WIDTH   128
#define SCREEN_HEIGHT  64
#define OLED_RESET     -1
#define SCREEN_ADDRESS 0x3C

Adafruit_SSD1306 display(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, OLED_RESET);

#define BUTTON_PIN 2
#define BUZZER_PIN 3

// helper: hitung panjang string yang disimpan di Flash (F())
int flashLen(const __FlashStringHelper* f) {
  return strlen_P((PGM_P)f);
}

// drawBoldText2: 2 versi (overload) - teks di Flash (F()) & buffer RAM biasa
void drawBoldText2(int x, int y, const __FlashStringHelper* text) {
  display.setCursor(x, y);     display.print(text);
  display.setCursor(x + 1, y); display.print(text);
}
void drawBoldText2(int x, int y, const char* text) {
  display.setCursor(x, y);     display.print(text);
  display.setCursor(x + 1, y); display.print(text);
}

// teks rata tengah (Flash). size = ukuran teks, bold = tebal
void drawCenterF(const __FlashStringHelper* t, int y, int size, bool bold) {
  display.setTextSize(size);
  int x = (SCREEN_WIDTH - flashLen(t) * 6 * size) / 2;
  if (bold) {
    drawBoldText2(x, y, t);
  } else {
    display.setCursor(x, y);
    display.print(t);
  }
}

// ================= BUZZER (non-blocking pattern player) =================
// pattern = durasi ON, OFF, ON, OFF, ... berganti-ganti (mulai dari ON)
const unsigned int PAT_TICK[]     = {20};
const unsigned int PAT_DINO_START[]  = {70, 50, 70, 50, 120};
const unsigned int PAT_JUMP[]        = {40};
const unsigned int PAT_SCORE[]    = {15};
const unsigned int PAT_GAMEOVER[] = {120, 80, 120, 80, 300};
const unsigned int PAT_BOOT_FINALE[] = {70, 45, 70, 45, 110, 50, 220};
const char S_LAGI[] PROGMEM = "Klik = main lagi";
#define F_LAGI ((const __FlashStringHelper*)S_LAGI)


const unsigned int* buzzPattern = nullptr;
int buzzPatternLen = 0;
int buzzIndex = 0;
unsigned long buzzNextChangeAt = 0;
bool buzzActive = false;

bool inGame();   // didefinisikan setelah AppState

void playPattern(const unsigned int* pattern, int len) {
  if (!inGame()) return;
  buzzPattern = pattern;
  buzzPatternLen = len;
  buzzIndex = 0;
  buzzActive = true;
  digitalWrite(BUZZER_PIN, HIGH); // segmen pertama selalu ON
  buzzNextChangeAt = millis() + pattern[0];
}

void updateBuzzer(unsigned long now) {
  if (buzzActive && !inGame()) {                 // keluar dari game -> bunyi langsung berhenti
    digitalWrite(BUZZER_PIN, LOW);
    buzzActive = false;
  }
  if (!buzzActive) return;
  if (now >= buzzNextChangeAt) {
    buzzIndex++;
    if (buzzIndex >= buzzPatternLen) {
      digitalWrite(BUZZER_PIN, LOW);
      buzzActive = false;
      return;
    }
    bool isOn = (buzzIndex % 2 == 0);
    digitalWrite(BUZZER_PIN, isOn ? HIGH : LOW);
    buzzNextChangeAt = now + buzzPattern[buzzIndex];
  }
}

// ================= APP STATE =================
enum AppState { BOOT_SPLASH, DASAI, MENU, GAME_DINO, GAME_MEMORY, GAME_DICE, STOPWATCH,
                CLOCK, MORSE, SLEEP, SHUTDOWN, BRIGHTNESS, SHOW_VERSION };
AppState appState = BOOT_SPLASH;

// Buzzer HANYA boleh bunyi saat di dalam game (Dino / Memory / Dadu)
bool inGame() {
  return appState == GAME_DINO || appState == GAME_MEMORY || appState == GAME_DICE;
}

// ================= MENU (bertingkat) =================
enum MenuId { MENU_MAIN, MENU_GAME, MENU_SETTINGS };
MenuId menuId = MENU_MAIN;
int menuIndex = 0;
unsigned long menuLastTick = 0;
const unsigned long MENU_CYCLE_INTERVAL = 900;

// ================= BOOT SPLASH =================
const char BOOT_TEXT[] PROGMEM = "Zann Mochi";
const int BOOT_TEXT_LEN = 10;
const unsigned int BOOT_DURATION = 5800;
const unsigned int LET_START = 1700;   // huruf pertama mulai jatuh
const unsigned int LET_GAP   = 130;    // jeda antar huruf
const unsigned int LET_FALL  = 300;    // lama jatuh
const unsigned int LET_BOUNCE = 260;   // lama memantul
const int BOOT_STARS = 28;
unsigned long bootStart = 0;

// tabel sinus 128 langkah (1 putaran), skala -127..127 -> pengganti float
const int8_t SIN128[128] PROGMEM = {0,6,12,19,25,31,37,43,49,54,60,65,71,76,81,85,90,94,98,102,106,109,112,115,117,120,122,123,125,126,126,127,127,127,126,126,125,123,122,120,117,115,112,109,106,102,98,94,90,85,81,76,71,65,60,54,49,43,37,31,25,19,12,6,0,-6,-12,-19,-25,-31,-37,-43,-49,-54,-60,-65,-71,-76,-81,-85,-90,-94,-98,-102,-106,-109,-112,-115,-117,-120,-122,-123,-125,-126,-126,-127,-127,-127,-126,-126,-125,-123,-122,-120,-117,-115,-112,-109,-106,-102,-98,-94,-90,-85,-81,-76,-71,-65,-60,-54,-49,-43,-37,-31,-25,-19,-12,-6};
int sin128(int k) { return (int8_t)pgm_read_byte(&SIN128[k & 127]); }
int cos128(int k) { return sin128(k + 32); }

// ================= BATERAI =================
#define BATTERY_PIN A1
int batteryPercent = 100;
unsigned long nextBatterySampleAt = 0;
const unsigned long BATTERY_SAMPLE_INTERVAL = 3000;

// ================= KECERAHAN =================
#define BRIGHT_EEPROM_ADDR 0
const int BRIGHT_LEVEL_COUNT = 5;
const int BRIGHT_DEFAULT_LEVEL = 3; // 207 = nilai bawaan library
const uint8_t BRIGHT_VALUES[BRIGHT_LEVEL_COUNT] PROGMEM = {10, 50, 110, 207, 255};
int brightLevel = BRIGHT_DEFAULT_LEVEL;

// ================= TOMBOL (short click vs hold) =================
bool lastReading   = HIGH;
bool stableState   = HIGH;
unsigned long lastDebounceTime = 0;
const unsigned long DEBOUNCE_DELAY = 30;

bool buttonDown = false;
unsigned long pressStartTime = 0;
const unsigned long LONG_PRESS_THRESHOLD = 600;
const unsigned long SHUTDOWN_HOLD_MS = 2000;   // tahan >= 2 dtk = matikan OLED

// ================= MOCHI (Dasai) =================
enum MochiState { M_AWAKE, M_SLEEPING, M_WAKING };
MochiState mochiState = M_AWAKE;

unsigned long mochiSubStateStart = 0;
unsigned long nextSleepAt = 0;
unsigned long sleepDurationTarget = 0;
const unsigned long WAKING_DURATION = 1400;

const int eyeBaseHeight = 34;
const int eyeWidth      = 26;
const int eyeY          = 8;
const int leftEyeX      = 18;
const int rightEyeX     = 84;
int eyeHeight = eyeBaseHeight;

bool blinking = false;
unsigned long blinkStart = 0;
unsigned long nextBlinkAt = 0;
const unsigned long BLINK_DURATION = 180;

int lookOffsetX16 = 0;   // posisi mata x16 (biar halus tanpa float)
int lookTargetX = 0;     // target dalam piksel
unsigned long nextLookChangeAt = 0;

int mouthCurve  = 50;    // 0..100
int mouthTarget = 50;
unsigned long nextExpressionChangeAt = 0;

unsigned long zzzStart = 0;

bool poking = false;
unsigned long pokeStart = 0;
const unsigned long POKE_DURATION = 300;

// ================= GAME DINO =================
const int groundY     = 54;
const int dinoX       = 14;
const int dinoWidth   = 12;
const int dinoHeight  = 14;
int dinoY;
int dinoVelY;
const int GRAVITY       = 1;
const int JUMP_VELOCITY = -9;

int obstacleX10;                 // posisi rintangan x10 (tanpa float)
const int obstacleWidth  = 8;
int obstacleHeight = 16;
int obstacleSpeed10 = 45;        // kecepatan x10 (45 = 4.5)

int score = 0;
int groundScroll = 0;            // penggeser tanah/awan (animasi Dino)
bool gameOver = false;

bool gameStarted = false;
unsigned long gameIdleStart = 0;

bool crashing = false;
unsigned long crashStart = 0;
const unsigned long CRASH_DURATION = 450;

// ================= GAME MEMORY =================
enum MemState { MEM_READY, MEM_PREP, MEM_SHOW, MEM_INPUT, MEM_CORRECT, MEM_OVER, MEM_WIN };
MemState memState = MEM_READY;

const int MEM_MAX_LEN   = 10;   // panjang pola maksimum
const int MEM_START_LEN = 2;    // panjang pola ronde pertama
const unsigned long MEM_PREP_DURATION    = 1200;
const unsigned long MEM_SHOW_DURATION    = 1000; // tiap angka tampil
const unsigned long MEM_SHOW_GAP         = 300;  // jeda antar angka
const unsigned long MEM_INPUT_TIMEOUT    = 1200; // jeda = angka selesai
const unsigned long MEM_CORRECT_DURATION = 1000;

byte memSeq[MEM_MAX_LEN];       // isi pola (angka 1..5)
int memLen = MEM_START_LEN;     // panjang pola ronde ini
int memShowIdx = -1;
int memInputIdx = 0;
int memClicks = 0;
int memScore = 0;               // jumlah ronde yang lolos
unsigned long memStateStart = 0;
unsigned long memLastClickAt = 0;
unsigned int memBeepPat[9];     // buffer pola bunyi (maks 5 bunyi)

// ================= JAM =================
// ----- ATUR JAM (ubah di sini) -----
#define JAM_ATUR_MANUAL 0      // 0 = otomatis ikut waktu saat compile, 1 = pakai nilai di bawah
#define JAM_JAM    12          // 0..23
#define JAM_MENIT  30          // 0..59
#define JAM_DETIK  0           // 0..59
// -----------------------------------
const unsigned long CLOCK_START_SEC = JAM_ATUR_MANUAL
  ? (JAM_JAM * 3600UL + JAM_MENIT * 60UL + JAM_DETIK)
  : (((__TIME__[0] - '0') * 10UL + (__TIME__[1] - '0')) * 3600UL +
     ((__TIME__[3] - '0') * 10UL + (__TIME__[4] - '0')) * 60UL +
     ((__TIME__[6] - '0') * 10UL + (__TIME__[7] - '0')));
unsigned long clockSec = CLOCK_START_SEC;   // detik sejak tengah malam
unsigned long clockLastMs = 0;
unsigned long clockAcc = 0;                 // sisa milidetik
bool clockEdit = false;                     // true = sedang mengatur jam
int setDigits[4];                           // puluhan jam, satuan jam, puluhan menit, satuan menit
int setStep = 0;                            // angka yang sedang diatur (0..3)

// ================= KODE MORSE =================
// pohon biner: titik -> indeks*2+1, garis -> indeks*2+2
const char MORSE_TREE[] PROGMEM = " ETIANMSURWDKGOHVF L PJBXCYZQ  54 3   2       16       7   8 90";
char morseText[11];
int morseLen = 0;
char morseSym[7];
int morseCnt = 0;
int morseIdx = 0;
bool morseSpacePending = false;
unsigned long morseLastAt = 0;
const unsigned long MORSE_DASH_MS   = 250;    // tekan >= ini = garis
const unsigned long MORSE_LETTER_MS = 700;    // jeda = huruf selesai
const unsigned long MORSE_WORD_MS   = 1600;   // jeda lagi = spasi

// ================= STOPWATCH =================
bool swRunning = false;
unsigned long swBase = 0;       // akumulasi waktu (ms) saat berhenti
unsigned long swStart = 0;      // millis() saat mulai jalan
unsigned long swLastClick = 0;
const unsigned long SW_DOUBLE_CLICK_MS = 350;

// ================= DADU =================
bool diceRolling = false;
unsigned long diceStart = 0, diceNextChange = 0;
int diceShown = 1, diceResult = 1;
const unsigned long DICE_DURATION = 1200;

unsigned long shutStart = 0;     // waktu mulai animasi mematikan

// ================= SETUP =================
void setup() {
  pinMode(BUTTON_PIN, INPUT_PULLUP);
  pinMode(BUZZER_PIN, OUTPUT);
  digitalWrite(BUZZER_PIN, LOW);
  randomSeed(analogRead(A0));

  if (!display.begin(SSD1306_SWITCHCAPVCC, SCREEN_ADDRESS)) {
    for (;;) { }
  }
  display.clearDisplay();
  display.display();

  loadBrightness();

  bootStart = millis();
}

void loop() {
  handleButton();
  unsigned long now = millis();
  updateClock(now);
  if (appState != SLEEP) updateBattery(now);
  updateBuzzer(now);

  switch (appState) {
    case BOOT_SPLASH:
      updateBootSplash(now);
      drawBootSplash(now);
      break;
    case DASAI:
      updateMochi(now);
      drawMochi(now);
      break;
    case MENU:
      updateMenu(now);
      drawMenu();
      break;
    case GAME_DINO:
      updateGame(now);
      drawGame(now);
      break;
    case GAME_MEMORY:
      updateMemory(now);
      drawMemory(now);
      break;
    case GAME_DICE:
      updateDice(now);
      drawDice(now);
      break;
    case STOPWATCH:
      drawStopwatch(now);
      break;
    case CLOCK:
      drawClock();
      break;
    case MORSE:
      updateMorse(now);
      drawMorse(now);
      break;
    case SLEEP:
      break;
    case SHUTDOWN:
      drawShutdown(now);
      break;
    case BRIGHTNESS:
      drawBrightness();
      break;
    case SHOW_VERSION:
      drawVersion();
      break;
  }

  if (appState == SLEEP) {
    set_sleep_mode(SLEEP_MODE_IDLE);   // CPU istirahat, timer (millis) tetap jalan
    sleep_mode();
  } else {
    delay(20);
  }
}

// ================= BOOT SPLASH =================
void updateBootSplash(unsigned long now) {
  if ((unsigned int)(now - bootStart) >= BOOT_DURATION) {
    appState = DASAI;
    enterMochiAwake();
  }
}

void drawBootSplash(unsigned long now) {
  unsigned int el = (unsigned int)(now - bootStart);

  display.clearDisplay();
  display.setTextColor(SSD1306_WHITE);

  // 1) BOLA-BOLA TERBANG: melesat dari tengah sambil berputar (spiral dua arah),
  //    makin jauh makin besar, dengan ekor memudar (0 - 2.6 dtk)
  if (el < 2600) {
    int n = (el < 1700) ? BOOT_STARS : 10;
    int spin = (int)(el >> 5);
    for (int i = 0; i < n; i++) {
      int a = ((i * 37) + ((i & 1) ? spin : -spin)) & 127;
      unsigned int ph = ((i * 53) % 256 + (el / 10) * (90 + (i % 5) * 30) / 100) % 256;
      int r = (int)(((ph * ph >> 8) * 90) >> 8);
      int ca = cos128(a), sa = sin128(a);
      for (int k = ANIMASI_LENGKAP ? 2 : 0; k >= 0; k--) {   // kepala (k=0) + 2 titik ekor
        int rr = r - k * (3 + (int)(ph >> 5));
        if (rr < 0) rr = 0;
        int x = 64 + ca * rr / 85, y = 32 + sa * rr / 127;
        int sz = (k == 0) ? rr / 24 : (k == 1 ? rr / 48 : 0);
        if (sz > 0) display.fillCircle(x, y, sz, SSD1306_WHITE);
        else        display.drawPixel(x, y, SSD1306_WHITE);
      }
    }
    if (el < 1700) display.fillCircle(64, 32, 2 + ((el >> 6) & 1), SSD1306_WHITE);   // inti berdenyut
  }

  // 3) HURUF JATUH + MEMANTUL (mulai 1.7 dtk)
  display.setTextSize(2);
  for (int i = 0; i < BOOT_TEXT_LEN; i++) {
    char ch = pgm_read_byte(&BOOT_TEXT[i]);
    if (ch == ' ') continue;
    int ti = LET_START + i * LET_GAP;
    if ((int)el < ti) continue;
    unsigned int age = el - ti;
    int x = 4 + i * 12;
    int y = 22;
    if (age < LET_FALL) {
      unsigned int q = age >> 2;
      y = -18 + (int)(q * q / 141);
    } else if (age < LET_FALL + LET_BOUNCE) {
      unsigned int q = (age - LET_FALL) >> 2;
      y = 22 - (int)(q * (65 - q) / 117);
    }
    display.setCursor(x, y);     display.write(ch);
    display.setCursor(x + 1, y); display.write(ch);
  }

  // 5) SUBJUDUL MUNCUL (3.3 dtk)
  if (el >= 3300) drawCenterF(F("Dasai Mochi v" APP_VERSION), 48, 1, false);

  // 6) KILAU: pita diagonal membalik warna menyapu judul (3.7 - 4.6 dtk)
  if (el >= 3700 && el < 4600) {
    int bx = -20 + (int)((el - 3700) * 17 / 90);
    for (int row = 0; row < 22; row++) {
      display.drawFastHLine(bx - row / 4, 19 + row, 8, SSD1306_INVERSE);
    }
  }

  // 8) TV CRT MENYALA: garis putih melebar lalu memenuhi layar (5.0 - 5.8 dtk)
  if (el >= 5000) {
    unsigned int e = el - 5000;
    int w, h;
    if (e >= 800)      { w = SCREEN_WIDTH; h = SCREEN_HEIGHT; }
    else if (e < 200)  { w = (int)(e * 16 / 25); h = 2; }
    else               { unsigned int q = (e - 200) >> 2; w = SCREEN_WIDTH; h = 2 + (int)(q * q / 363); }
    display.fillRect(64 - w / 2, 32 - h / 2, w, h, SSD1306_WHITE);
  }

  display.display();
}

// ================= TOMBOL =================
void handleButton() {
  bool reading = digitalRead(BUTTON_PIN);

  if (reading != lastReading) {
    lastDebounceTime = millis();
  }

  if ((millis() - lastDebounceTime) > DEBOUNCE_DELAY) {
    if (reading != stableState) {
      stableState = reading;
      if (stableState == LOW) {
        buttonDown = true;
        pressStartTime = millis();
      } else {
        if (buttonDown) {
          unsigned long duration = millis() - pressStartTime;
          buttonDown = false;
          if (duration >= LONG_PRESS_THRESHOLD) {
            onLongPress();
          } else {
            onShortClick();
          }
        }
      }
    }
  }
  lastReading = reading;

  if (buttonDown) {
    unsigned long held = millis() - pressStartTime;
    if (appState == SLEEP) {
      // layar mati: tahan ~0.6 dtk = nyalakan lagi (seperti tombol power HP)
      if (held >= LONG_PRESS_THRESHOLD) { buttonDown = false; wakeUp(); }
    } else if (appState != SHUTDOWN && appState != BOOT_SPLASH && held >= SHUTDOWN_HOLD_MS) {
      // tahan lama (>= 2 dtk) dari layar mana pun = matikan OLED, tanpa lewat menu
      buttonDown = false;
      startShutdown();
    }
  }
}

void onShortClick() {
  if (appState == BOOT_SPLASH) {       // klik = lewati intro
    appState = DASAI;
    enterMochiAwake();
    return;
  }
  switch (appState) {
    case DASAI:
      poking = true;
      pokeStart = millis();
      break;
    case MENU:
      onMenuSelect();
      break;
    case GAME_DINO:
      if (gameOver) {
        initGame();
        gameStarted = true;
        playPattern(PAT_DINO_START, 5);
        jump();
      } else if (!gameStarted) {
        gameStarted = true;
        playPattern(PAT_DINO_START, 5);
        jump();
      } else {
        jump();
      }
      break;
    case GAME_MEMORY:
      onMemoryClick();
      break;
    case GAME_DICE:
      onDiceClick();
      break;
    case STOPWATCH:
      onStopwatchClick();
      break;
    case MORSE:
      onMorseClick();
      break;
    case CLOCK:
      onClockClick();
      break;
    case BRIGHTNESS:
      brightLevel = (brightLevel + 1) % BRIGHT_LEVEL_COUNT;
      applyBrightness();
      EEPROM.update(BRIGHT_EEPROM_ADDR, brightLevel);
      break;
    case SHOW_VERSION:
      goToMenu(MENU_SETTINGS, 2);   // klik = balik ke menu Pengaturan
      break;
    default:
      break;
  }
}

void onLongPress() {
  if (appState == BOOT_SPLASH || appState == SLEEP) return;
  if (appState == DASAI) {
    goToMenu(MENU_MAIN, 0);
  } else {
    appState = DASAI;
    enterMochiAwake();
  }
}

// ================= MENU =================
void goToMenu(int id, int idx) {
  appState = MENU;
  menuId = (MenuId)id;
  menuIndex = idx;
  menuLastTick = millis();
}

int menuCount() {
  switch (menuId) {
    case MENU_MAIN:     return 7;
    case MENU_GAME:     return 4;
    default:            return 4; // MENU_SETTINGS
  }
}

const __FlashStringHelper* menuTitleText() {
  switch (menuId) {
    case MENU_MAIN: return F("MENU");
    case MENU_GAME: return F("GAME");
    default:        return F("PENGATURAN");
  }
}

const __FlashStringHelper* menuItemText(int i) {
  switch (menuId) {
    case MENU_MAIN:
      if (i == 0) return F("Kembali ke\nMochi");
      if (i == 1) return F("Game");
      if (i == 2) return F("Stopwatch");
      if (i == 3) return F("Jam");
      if (i == 4) return F("Kode Morse");
      if (i == 5) return F("Pengaturan");
      return F("Matikan");
    case MENU_GAME:
      if (i == 0) return F("Game Dino");
      if (i == 1) return F("Game\nMemory");
      if (i == 2) return F("Dadu");
      return F("Kembali");
    default: // MENU_SETTINGS
      if (i == 0) return F("Atur\nKecerahan");
      if (i == 1) return F("Atur Jam");
      if (i == 2) return F("Versi");
      return F("Kembali");
  }
}

void onMenuSelect() {
  switch (menuId) {
    case MENU_MAIN:
      if (menuIndex == 0) {
        appState = DASAI;
        enterMochiAwake();
      } else if (menuIndex == 1) {
        goToMenu(MENU_GAME, 0);
      } else if (menuIndex == 2) {
        appState = STOPWATCH;
        swLastClick = 0;
      } else if (menuIndex == 3) {
        appState = CLOCK;
        clockEdit = false;
      } else if (menuIndex == 4) {
        appState = MORSE;
        morseCnt = 0; morseIdx = 0; morseSym[0] = 0; morseSpacePending = false;
      } else if (menuIndex == 5) {
        goToMenu(MENU_SETTINGS, 0);
      } else {
        startShutdown();
      }
      break;

    case MENU_GAME:
      if (menuIndex == 0) {
        appState = GAME_DINO;
        initGame();
      } else if (menuIndex == 1) {
        appState = GAME_MEMORY;
        initMemory();
      } else if (menuIndex == 2) {
        appState = GAME_DICE;
        diceRolling = false;
      } else {
        goToMenu(MENU_MAIN, 1);
      }
      break;

    case MENU_SETTINGS:
      if (menuIndex == 0) {
        appState = BRIGHTNESS;
      } else if (menuIndex == 1) {
        appState = CLOCK;
        startClockEdit();
      } else if (menuIndex == 2) {
        appState = SHOW_VERSION;
      } else {
        goToMenu(MENU_MAIN, 5);
      }
      break;
  }
}

void updateMenu(unsigned long now) {
  if (now - menuLastTick >= MENU_CYCLE_INTERVAL) {
    menuIndex = (menuIndex + 1) % menuCount();
    menuLastTick = now;
  }
}

void drawMenu() {
  display.clearDisplay();
  display.fillScreen(SSD1306_WHITE);

  // Judul besar
  display.setTextColor(SSD1306_BLACK);
  drawCenterF(menuTitleText(), 0, 2, true);

  // Kotak hitam besar berisi item yang sedang menyala
  display.fillRect(4, 19, 120, 37, SSD1306_BLACK);
  display.setTextColor(SSD1306_WHITE);
  display.setTextSize(2);

  char buf[17];
  strcpy_P(buf, (PGM_P)menuItemText(menuIndex));
  char* nl = strchr(buf, '\n');                 // '\n' = tempat memecah jadi 2 baris
  if (nl) {
    *nl = 0;
    drawBoldText2((SCREEN_WIDTH - (int)(nl - buf) * 12) / 2, 22, buf);
    drawBoldText2((SCREEN_WIDTH - (int)strlen(nl + 1) * 12) / 2, 38, nl + 1);
  } else {
    drawBoldText2((SCREEN_WIDTH - (int)strlen(buf) * 12) / 2, 30, buf);
  }

  display.display();
}

// ================= KECERAHAN =================
void applyBrightness() {
  uint8_t v = pgm_read_byte(&BRIGHT_VALUES[brightLevel]);
  display.ssd1306_command(SSD1306_SETCONTRAST);
  display.ssd1306_command(v);
}

void loadBrightness() {
  int saved = EEPROM.read(BRIGHT_EEPROM_ADDR);
  if (saved < 0 || saved >= BRIGHT_LEVEL_COUNT) saved = BRIGHT_DEFAULT_LEVEL;
  brightLevel = saved;
  applyBrightness();
}

void drawBrightness() {
  display.clearDisplay();
  display.fillScreen(SSD1306_WHITE);
  display.setTextColor(SSD1306_BLACK);

  drawCenterF(F("KECERAHAN"), 2, 1, false);

  for (int i = 0; i < BRIGHT_LEVEL_COUNT; i++) {
    int x = 7 + i * 24;
    if (i <= brightLevel) display.fillRect(x, 14, 18, 16, SSD1306_BLACK);
    else                  display.fillRect(x, 28, 18, 2, SSD1306_BLACK);
  }

  drawCenterF(F("Klik = ubah"), 40, 1, false);
  drawCenterF(F("Tahan = selesai"), 52, 1, false);

  display.display();
}

// ================= VERSI =================
void drawVersion() {
  display.clearDisplay();
  display.fillScreen(SSD1306_WHITE);
  display.setTextColor(SSD1306_BLACK);

  drawCenterF(F("VERSI"), 6, 2, true);
  drawCenterF(F(APP_VERSION), 28, 3, true);
  drawCenterF(F("Klik = kembali"), 56, 1, false);

  display.display();
}

// ================= BATERAI =================
void updateBattery(unsigned long now) {
  if (now < nextBatterySampleAt) return;
  nextBatterySampleAt = now + BATTERY_SAMPLE_INTERVAL;
  int pct = (int)((analogRead(BATTERY_PIN) - 307L) * 100 / 123);   // 3.0V..4.2V
  if (pct < 0) pct = 0;
  if (pct > 100) pct = 100;
  batteryPercent = pct;
}

void drawBatteryIcon() {
  int x = 104, y = 1, w = 16, h = 6;
  display.drawRect(x, y, w, h, SSD1306_BLACK);
  display.fillRect(x + w, y + 1, 2, h - 2, SSD1306_BLACK);

  int innerW = (w - 3) * batteryPercent / 100;
  if (innerW > 0) {
    display.fillRect(x + 1, y + 1, innerW, h - 2, SSD1306_BLACK);
  }
}

// ================= LOGIKA MOCHI =================
void enterMochiAwake() {
  mochiState = M_AWAKE;
  unsigned long now = millis();
  mochiSubStateStart = now;
  nextSleepAt        = now + random(4UL * 60000, 6UL * 60000);
  nextBlinkAt        = now + random(1000, 2500);
  nextLookChangeAt   = now + random(500, 2000);
  nextExpressionChangeAt = now + random(2000, 5000);
  lookOffsetX16 = 0; lookTargetX = 0;
}

// langkah easing integer: geser sebagian jarak (minimal 1) menuju target
int easeStep(int diff, int div) {
  int s = diff / div;
  if (s == 0 && diff != 0) s = (diff > 0) ? 1 : -1;
  return s;
}

void updateMochi(unsigned long now) {
  if (poking && (now - pokeStart >= POKE_DURATION)) {
    poking = false;
  }

  switch (mochiState) {
    case M_AWAKE: {
      if (!blinking && now >= nextBlinkAt) { blinking = true; blinkStart = now; }
      if (blinking) {
        unsigned int elapsed = (unsigned int)(now - blinkStart);
        if (elapsed >= BLINK_DURATION) {
          blinking = false;
          eyeHeight = eyeBaseHeight;
          nextBlinkAt = now + random(1500, 4000);
        } else {
          int half = BLINK_DURATION / 2;
          int frac = (elapsed < half) ? (elapsed * 100 / half) : ((BLINK_DURATION - elapsed) * 100 / half);
          eyeHeight = eyeBaseHeight - eyeBaseHeight * 9 * frac / 1000;
        }
      } else {
        eyeHeight = eyeBaseHeight;
      }

      if (now >= nextLookChangeAt) {
        lookTargetX = random(-8, 9);
        nextLookChangeAt = now + random(1500, 4000);
      }
      lookOffsetX16 += easeStep(lookTargetX * 16 - lookOffsetX16, 12);

      if (now >= nextExpressionChangeAt) {
        int r = random(0, 100);
        if (r < 35)      mouthTarget = random(25, 55);
        else if (r < 70) mouthTarget = random(75, 100);
        else             mouthTarget = random(0, 15);
        nextExpressionChangeAt = now + random(4000, 9000);
      }
      mouthCurve += easeStep(mouthTarget - mouthCurve, 16);

      if (now >= nextSleepAt) {
        mochiState = M_SLEEPING;
        mochiSubStateStart = now;
        sleepDurationTarget = random(90000, 150000);
        zzzStart = now;
      }
      break;
    }

    case M_SLEEPING: {
      eyeHeight = 2;
      lookOffsetX16 = lookOffsetX16 * 9 / 10;
      mouthCurve += easeStep(15 - mouthCurve, 20);
      if (now - mochiSubStateStart >= sleepDurationTarget) {
        mochiState = M_WAKING;
        mochiSubStateStart = now;
      }
      break;
    }

    case M_WAKING: {
      unsigned long elapsed = now - mochiSubStateStart;
      int frac = (elapsed >= WAKING_DURATION) ? 100 : (int)(elapsed / 14);   // 1400 ms = 100%
      eyeHeight = 2 + (eyeBaseHeight - 2) * frac / 100;
      mouthCurve = 15 + 20 * frac / 100;
      if (elapsed >= WAKING_DURATION) {
        enterMochiAwake();
      }
      break;
    }
  }
}

// ================= GAMBAR: MOCHI =================
void drawMochi(unsigned long now) {
  display.clearDisplay();
  display.fillScreen(SSD1306_WHITE);

  int lx = leftEyeX  + lookOffsetX16 / 16;
  int rx = rightEyeX + lookOffsetX16 / 16;
  int hOffset = (eyeBaseHeight - eyeHeight) / 2;
  int ey = eyeY + hOffset;
  int h  = eyeHeight;
  if (h < 2) h = 2;

  if (poking) {
    int pokeH = 10;
    int pokeEy = eyeY + (eyeBaseHeight - pokeH) / 2;
    display.fillRoundRect(lx, pokeEy, eyeWidth, pokeH, 6, SSD1306_BLACK);
    display.fillRoundRect(rx, pokeEy, eyeWidth, pokeH, 6, SSD1306_BLACK);
    display.fillCircle(64, 48, 6, SSD1306_BLACK);
  } else {
    display.fillRoundRect(lx, ey, eyeWidth, h, 8, SSD1306_BLACK);
    display.fillRoundRect(rx, ey, eyeWidth, h, 8, SSD1306_BLACK);


    drawSmile(64, 46, 32, mouthCurve);
  }

  if (mochiState == M_SLEEPING || mochiState == M_WAKING) {
    drawZzz(now);
  }

  drawBatteryIcon();

  // indikator stopwatch yang sedang berjalan
  if (swRunning && ((now / 500) % 2 == 0)) {
    display.setTextColor(SSD1306_BLACK);
    display.setTextSize(1);
    display.setCursor(84, 0);
    display.print(F("SW"));
  }

  display.display();
}

void drawSmile(int cx, int cy, int width, int curve) {
  if (curve < 0) curve = 0;
  if (curve > 100) curve = 100;
  int r = width / 2;
  int lift = 4 + (curve * r) / 100;
  display.fillCircle(cx, cy, r, SSD1306_BLACK);
  display.fillCircle(cx, cy - lift, r, SSD1306_WHITE);
}

void drawZzz(unsigned long now) {
  int rise = (int)(((now - zzzStart) % 2000UL) * 12 / 2000UL);
  display.setTextColor(SSD1306_BLACK);
  display.setTextSize(1);
  for (int k = 0; k < 2; k++) {
    display.setCursor(rightEyeX + eyeWidth + 2 + k * 9, eyeY - k * 8 - rise);
    display.print(k ? 'Z' : 'z');
  }
}

// ================= GAME DINO =================
void initGame() {
  groundScroll = 0;
  dinoY = groundY - dinoHeight;
  dinoVelY = 0;
  obstacleX10 = (SCREEN_WIDTH + (int)random(0, 30)) * 10;
  obstacleSpeed10 = 45;
  score = 0;
  gameOver = false;
  crashing = false;
  gameStarted = false;
  gameIdleStart = millis();
}

void jump() {
  if (dinoY >= groundY - dinoHeight) {
    dinoVelY = JUMP_VELOCITY;
    playPattern(PAT_JUMP, 1);
  }
}

void updateGame(unsigned long now) {
  if (gameOver) return;

  if (crashing) {
    if (now - crashStart >= CRASH_DURATION) {
      crashing = false;
      gameOver = true;
    }
    return;
  }

  if (!gameStarted) {
    return;
  }

  dinoVelY += GRAVITY;
  dinoY += dinoVelY;
  if (dinoY > groundY - dinoHeight) {
    dinoY = groundY - dinoHeight;
    dinoVelY = 0;
  }

  groundScroll += obstacleSpeed10 / 10;
  obstacleX10 -= obstacleSpeed10;
  int obstacleX = obstacleX10 / 10;
  if (obstacleX < -obstacleWidth) {
    obstacleX10 = (SCREEN_WIDTH + (int)random(0, 40)) * 10;
    obstacleX = obstacleX10 / 10;
    score++;
    if (obstacleSpeed10 < 100) obstacleSpeed10 += 4;
    playPattern(PAT_SCORE, 1);
  }

  bool collide = (dinoX < obstacleX + obstacleWidth) &&
                 (dinoX + dinoWidth > obstacleX) &&
                 (dinoY < groundY) &&
                 (dinoY + dinoHeight > groundY - obstacleHeight);
  if (collide) {
    crashing = true;
    crashStart = now;
    playPattern(PAT_GAMEOVER, 5);
  }
}

#if ANIMASI_LENGKAP
// dino berkaki bergantian, ekor, dan mata
void drawDino(unsigned long now, uint16_t fg, uint16_t bg) {
  display.fillRect(dinoX, dinoY, dinoWidth, 9, fg);              // badan + kepala
  display.fillRect(dinoX - 2, dinoY + 3, 2, 3, fg);              // ekor
  display.drawPixel(dinoX + 9, dinoY + 2, bg);                   // mata
  int l1 = 5, l2 = 5;
  if (gameStarted && !gameOver && dinoY >= groundY - dinoHeight) {   // lari: kaki bergantian
    if ((now / 90) & 1) l1 = 3; else l2 = 3;
  }
  display.fillRect(dinoX + 1, dinoY + 9, 3, l1, fg);
  display.fillRect(dinoX + 7, dinoY + 9, 3, l2, fg);
}

// kaktus berlengan (kotak tabrakan tetap 8x16)
void drawCactus(int x, uint16_t fg) {
  int top = groundY - obstacleHeight;
  display.fillRect(x + 2, top, 4, obstacleHeight, fg);
  display.fillRect(x, top + 5, 8, 3, fg);
}
#else
void drawDino(unsigned long, uint16_t fg, uint16_t) {
  display.fillRect(dinoX, dinoY, dinoWidth, dinoHeight, fg);
}
void drawCactus(int x, uint16_t fg) {
  display.fillRect(x, groundY - obstacleHeight, obstacleWidth, obstacleHeight, fg);
}
#endif

void drawGame(unsigned long now) {
  display.clearDisplay();

  bool inv = crashing && (((now - crashStart) / 90) % 2 == 0);   // layar berkedip saat tabrakan
  uint16_t bg = inv ? SSD1306_BLACK : SSD1306_WHITE;
  uint16_t fg = inv ? SSD1306_WHITE : SSD1306_BLACK;

  display.fillScreen(bg);
  display.setTextColor(fg);

  display.drawFastHLine(0, groundY, SCREEN_WIDTH, fg);
#if ANIMASI_LENGKAP
  int sc = gameStarted ? groundScroll : (int)(now / 40);
  for (int i = 0; i < 5; i++) {                                   // tekstur tanah bergulir
    int gx = (i * 26 + 128 - (sc % 128)) % 128;
    display.drawFastHLine(gx, groundY + 3, 3, fg);
    display.drawPixel((gx + 11) % 128, groundY + 6, fg);
  }
#endif

  drawDino(now, fg, bg);

  if (!gameStarted && !gameOver) {
    drawCenterF(F("Klik untuk"), 18, 2, true);
    if ((now / 500) % 2 == 0) drawCenterF(F("Mulai"), 38, 2, true);
    display.display();
    return;
  }

  drawCactus(obstacleX10 / 10, fg);

  display.setTextSize(1);
  display.setCursor(4, 2);
  display.print(F("Skor: "));
  display.print(score);

  if (gameOver) {
    drawCenterF(F("Game Over"), 20, 2, true);
    display.setTextSize(1);
    display.setCursor(16, 44);
    display.print(F_LAGI);
  }

  display.display();
}

// ================= GAME MEMORY =================
void initMemory() {
  for (int i = 0; i < MEM_MAX_LEN; i++) {
    memSeq[i] = random(1, 6);   // angka 1..5
  }
  memLen = MEM_START_LEN;
  memScore = 0;
  memClicks = 0;
  memInputIdx = 0;
  memShowIdx = -1;
  memState = MEM_READY;
  memStateStart = millis();
}

void startMemoryRound() {
  memState = MEM_PREP;
  memStateStart = millis();
  memShowIdx = -1;
  memInputIdx = 0;
  memClicks = 0;
}

// bunyi buzzer sebanyak n kali (maks 5)
void playBeeps(int n) {
  if (n < 1) return;
  if (n > 5) n = 5;
  int len = 0;
  for (int i = 0; i < n; i++) {
    memBeepPat[len++] = 60;                 // ON
    if (i < n - 1) memBeepPat[len++] = 90;  // OFF
  }
  playPattern(memBeepPat, len);
}

void onMemoryClick() {
  switch (memState) {
    case MEM_READY:
      startMemoryRound();
      playPattern(PAT_DINO_START, 5);
      break;
    case MEM_INPUT:
      memClicks++;
      memLastClickAt = millis();
      playPattern(PAT_TICK, 1);
      break;
    case MEM_OVER:
    case MEM_WIN:
      initMemory();
      startMemoryRound();
      playPattern(PAT_DINO_START, 5);
      break;
    default:
      break; // klik diabaikan saat pola sedang ditampilkan
  }
}

void updateMemory(unsigned long now) {
  unsigned int el = (unsigned int)(now - memStateStart);   // PREP/SHOW/CORRECT singkat -> 16-bit cukup

  switch (memState) {
    case MEM_PREP:
      if (el >= MEM_PREP_DURATION) {
        memState = MEM_SHOW;
        memStateStart = now;
        memShowIdx = -1;
      }
      break;

    case MEM_SHOW: {
      int idx = el / (unsigned int)(MEM_SHOW_DURATION + MEM_SHOW_GAP);
      if (idx >= memLen) {
        memState = MEM_INPUT;
        memStateStart = now;
        memInputIdx = 0;
        memClicks = 0;
        break;
      }
      if (idx != memShowIdx) {
        memShowIdx = idx;
        playBeeps(memSeq[idx]);
      }
      break;
    }

    case MEM_INPUT:
      // berhenti klik cukup lama = satu angka dianggap selesai
      if (memClicks > 0 && (now - memLastClickAt) >= MEM_INPUT_TIMEOUT) {
        if (memClicks == memSeq[memInputIdx]) {
          memInputIdx++;
          memClicks = 0;
          if (memInputIdx >= memLen) {
            memScore++;
            memState = MEM_CORRECT;
            memStateStart = now;
            playPattern(PAT_DINO_START, 5);
          } else {
            playPattern(PAT_SCORE, 1);
          }
        } else {
          memState = MEM_OVER;
          memStateStart = now;
          playPattern(PAT_GAMEOVER, 5);
        }
      }
      break;

    case MEM_CORRECT:
      if (el >= MEM_CORRECT_DURATION) {
        memLen++;
        if (memLen > MEM_MAX_LEN) {
          memState = MEM_WIN;
          memStateStart = now;
          playPattern(PAT_BOOT_FINALE, 7);
        } else {
          startMemoryRound();
        }
      }
      break;

    default:
      break;
  }
}

// layar pesan sederhana: judul besar + (opsional) skor + petunjuk
void memMsg(const __FlashStringHelper* title, const __FlashStringHelper* hint, bool score) {
  drawCenterF(title, 10, 2, true);
  if (score) {
    display.setTextSize(1);
    display.setCursor(30, 34);
    display.print(F("Ronde lolos: "));
    display.print(memScore);
  }
  if (hint) drawCenterF(hint, 50, 1, false);
}

void drawMemory(unsigned long now) {
  unsigned int el = (unsigned int)(now - memStateStart);
  bool inv = (memState == MEM_OVER || memState == MEM_CORRECT) && el < 360 && ((el / 90) % 2 == 0);   // kedip saat benar/salah
  display.clearDisplay();
  display.fillScreen(inv ? SSD1306_BLACK : SSD1306_WHITE);
  display.setTextColor(inv ? SSD1306_WHITE : SSD1306_BLACK);

  if (memState == MEM_SHOW || memState == MEM_INPUT) {
    display.setTextSize(1);
    display.setCursor(4, 2);
    int idx;
    if (memState == MEM_SHOW) {
      display.print(F("Hafalkan "));
      idx = (memShowIdx < 0) ? 1 : memShowIdx + 1;
    } else {
      display.print(F("Angka ke-"));
      idx = memInputIdx + 1;
    }
    display.print(idx);
    display.print('/');
    display.print(memLen);

    if (memState == MEM_SHOW) {
      unsigned int slot = el % (unsigned int)(MEM_SHOW_DURATION + MEM_SHOW_GAP);
      if (memShowIdx >= 0 && memShowIdx < memLen && slot < MEM_SHOW_DURATION) {
        int n = memSeq[memShowIdx];
#if ANIMASI_LENGKAP
        int s = (slot < 90) ? 3 : (slot < 180) ? 4 : 5;            // angka "membesar" saat muncul
#else
        int s = 5;
#endif
        display.setTextSize(s);
        display.setCursor(64 - 3 * s, 34 - 4 * s);
        display.print(n);
        int shown = (int)(slot / 70) + 1;                          // titik muncul satu per satu
        if (shown > n) shown = n;
        int x0 = 64 - ((n - 1) * 10) / 2;
        for (int i = 0; i < shown; i++) display.fillCircle(x0 + i * 10, 59, 3, SSD1306_BLACK);
      }
    } else {
#if ANIMASI_LENGKAP
      int s = (memClicks > 0 && (now - memLastClickAt) < 90) ? 5 : 4;   // angka "pop" saat diklik
#else
      int s = 4;
#endif
      display.setTextSize(s);
      display.setCursor((SCREEN_WIDTH - (memClicks >= 10 ? 2 : 1) * 6 * s) / 2, 34 - 4 * s);
      if (memClicks > 0) display.print(memClicks);
      else               display.print('?');
      drawCenterF(F("Jeda = angka selesai"), 54, 1, false);
    }
  } else {
    if (memState == MEM_READY)        memMsg(F("Memory"), F("Klik untuk mulai"), false);
    else if (memState == MEM_PREP)    memMsg(F("Hafalkan!"), nullptr, false);
    else if (memState == MEM_CORRECT) memMsg(F("Benar!"), nullptr, true);
    else if (memState == MEM_OVER)    memMsg(F("Salah!"), F_LAGI, true);
    else                              memMsg(F("Menang!"), F_LAGI, false);
  }
  display.display();
}

// ================= STOPWATCH =================
// Variabel stopwatch bersifat global dan tidak bergantung layar,
// jadi tetap berjalan walau menu ditinggalkan.
unsigned long swElapsed(unsigned long now) {
  return swBase + (swRunning ? (now - swStart) : 0);
}

void onStopwatchClick() {
  unsigned long now = millis();
  if (swLastClick != 0 && (now - swLastClick) < SW_DOUBLE_CLICK_MS) {
    swRunning = false;        // klik 2x cepat = reset
    swBase = 0;
    swLastClick = 0;
    return;
  }
  if (swRunning) {
    swBase += now - swStart;
    swRunning = false;
  } else {
    swStart = now;
    swRunning = true;
  }
  swLastClick = now;
}

void print2(unsigned long v) {
  if (v < 10) display.print('0');
  display.print(v);
}

void drawStopwatch(unsigned long now) {
  unsigned long ms = swElapsed(now);

  display.clearDisplay();
  display.fillScreen(SSD1306_WHITE);
  display.setTextColor(SSD1306_BLACK);

  drawCenterF(F("STOPWATCH"), 0, 1, false);

  display.setTextSize(3);
  display.setCursor(1, 11);
  print2((ms / 60000UL) % 100);
  display.print(':');
  print2((ms / 1000UL) % 60);
  display.print('.');
  display.print((ms / 100UL) % 10);

  if (swRunning)       drawCenterF(F("JALAN"), 38, 2, true);
  else if (swBase > 0) drawCenterF(F("BERHENTI"), 38, 2, true);
  else                 drawCenterF(F("SIAP"), 38, 2, true);

  drawCenterF(F("Klik:ON/OFF 2x:reset"), 56, 1, false);
  display.display();
}

// ================= DADU =================
void onDiceClick() {
  if (diceRolling) return;
  diceRolling = true;
  diceStart = millis();
  diceNextChange = diceStart;
  diceResult = random(1, 7);
}

void updateDice(unsigned long now) {
  if (!diceRolling) return;
  unsigned long el = now - diceStart;
  if (el >= DICE_DURATION) {
    diceRolling = false;
    diceShown = diceResult;
    playPattern(PAT_DINO_START, 5);
    return;
  }
  if (now >= diceNextChange) {
    diceShown = random(1, 7);
    diceNextChange = now + 50 + (unsigned int)(el / 10) * (unsigned int)(el / 10) / 60;   // makin lama makin lambat
    playPattern(PAT_TICK, 1);
  }
}

void drawPip(int x, int y) {
  display.fillCircle(x, y, 4, SSD1306_BLACK);
}

void drawDice(unsigned long now) {
  display.clearDisplay();
  display.fillScreen(SSD1306_WHITE);
  display.setTextColor(SSD1306_BLACK);

#if ANIMASI_LENGKAP
  int h = diceRolling ? abs(sin128((int)((now - diceStart) / 9))) * 12 / 127 : 0;   // dadu memantul
#else
  int h = 0;
#endif
  int dx = 10, dy = 20 - h;                            // dadu 36x36
  display.fillRoundRect(dx, dy, 36, 36, 7, SSD1306_BLACK);
  display.fillRoundRect(dx + 2, dy + 2, 32, 32, 5, SSD1306_WHITE);
  int v = diceShown, cx = dx + 18, cy = dy + 18, o = 9;
  if (v & 1) drawPip(cx, cy);
  if (v >= 2) { drawPip(cx - o, cy - o); drawPip(cx + o, cy + o); }
  if (v >= 4) { drawPip(cx + o, cy - o); drawPip(cx - o, cy + o); }
  if (v == 6) { drawPip(cx - o, cy);     drawPip(cx + o, cy); }

  // angka besar di kanan
  display.setTextSize(5);
  display.setCursor(86, 16);
  display.print(v);

  drawCenterF(diceRolling ? F("Mengocok...") : F("Klik = lempar"), 0, 1, false);
  display.display();
}

// ================= JAM =================
// dipanggil terus (juga saat layar mati) -> aman terhadap overflow millis()
void updateClock(unsigned long now) {
  clockAcc += now - clockLastMs;
  clockLastMs = now;
  while (clockAcc >= 1000) {
    clockAcc -= 1000;
    if (++clockSec >= 86400UL) clockSec = 0;
  }
}

void loadClockDigits() {
  unsigned int h = clockSec / 3600UL, m = (clockSec / 60UL) % 60;
  setDigits[0] = h / 10; setDigits[1] = h % 10;
  setDigits[2] = m / 10; setDigits[3] = m % 10;
}

void startClockEdit() {
  loadClockDigits();
  setStep = 0;
  clockEdit = true;
}

// layar Jam: klik agak lama = mulai atur.  Saat mengatur:
// cepat = angka +1, agak lama = lanjut / simpan
void onClockClick() {
  bool longer = (millis() - pressStartTime) >= MORSE_DASH_MS;
  if (!clockEdit) {
    if (longer) startClockEdit();
    return;
  }
  if (!longer) {
    setDigits[setStep] = (setDigits[setStep] + 1) % 10;
    return;
  }
  if (setStep == 1 && setDigits[0] * 10 + setDigits[1] > 23) { setDigits[0] = 2; setDigits[1] = 3; }
  if (setStep < 3) {
    setStep++;
    return;
  }
  if (setDigits[2] > 5) { setDigits[2] = 5; setDigits[3] = 9; }
  clockSec = ((setDigits[0] * 10 + setDigits[1]) * 60UL + setDigits[2] * 10 + setDigits[3]) * 60UL;
  clockAcc = 0;
  clockEdit = false;
}

void drawClock() {
  display.clearDisplay();
  display.fillScreen(SSD1306_WHITE);
  display.setTextColor(SSD1306_BLACK);
  if (!clockEdit) loadClockDigits();

  drawCenterF(clockEdit ? F("ATUR JAM") : F("JAM"), 0, 1, false);
  display.setTextSize(4);
  display.setCursor(4, 14);
  display.print(setDigits[0]);
  display.print(setDigits[1]);
  display.print((clockEdit || clockAcc < 500) ? ':' : ' ');
  display.print(setDigits[2]);
  display.print(setDigits[3]);

  if (clockEdit) {
    // angka aktif: balik warna (kotak hitam, angka putih)
    display.fillRect(4 + (setStep < 2 ? setStep : setStep + 1) * 24, 11, 24, 34, SSD1306_INVERSE);
    drawCenterF(F("Cepat = +1"), 47, 1, false);
    drawCenterF(setStep == 3 ? F("Agak lama = SIMPAN") : F("Agak lama = lanjut"), 56, 1, false);
  } else {
    display.setTextSize(2);
    display.setCursor(52, 48);
    print2(clockSec % 60);
  }
  display.display();
}

// ================= KODE MORSE =================
void morsePush(char c) {
  if (morseLen >= 10) {
    for (int i = 0; i < 9; i++) morseText[i] = morseText[i + 1];
    morseLen = 9;
  }
  morseText[morseLen++] = c;
  morseText[morseLen] = 0;
}

// dipanggil saat tombol dilepas (durasi tekan < 0.6 dtk)
void onMorseClick() {
  if (morseCnt >= 5) return;
  bool dash = (millis() - pressStartTime) >= MORSE_DASH_MS;
  morseSym[morseCnt++] = dash ? '-' : '.';
  morseSym[morseCnt] = 0;
  morseIdx = morseIdx * 2 + (dash ? 2 : 1);
  morseLastAt = millis();
  morseSpacePending = false;
}

void updateMorse(unsigned long now) {
  if (morseCnt > 0 && (now - morseLastAt) >= MORSE_LETTER_MS) {
    char c = pgm_read_byte(&MORSE_TREE[morseIdx]);
    morsePush(c == ' ' ? '?' : c);
    morseCnt = 0; morseIdx = 0; morseSym[0] = 0;
    morseLastAt = now;
    morseSpacePending = true;
  } else if (morseCnt == 0 && morseSpacePending && (now - morseLastAt) >= MORSE_WORD_MS) {
    morsePush(' ');
    morseSpacePending = false;
  }
}

void drawMorse(unsigned long now) {
  display.clearDisplay();
  display.fillScreen(SSD1306_WHITE);
  display.setTextColor(SSD1306_BLACK);

  drawCenterF(F("KODE MORSE"), 0, 1, false);

  // rangkaian titik (bulat) / garis (batang); simbol terbaru "pop"
#if ANIMASI_LENGKAP
  int tw = 0;
  for (int i = 0; i < morseCnt; i++) tw += (morseSym[i] == '-' ? 22 : 8) + (i ? 8 : 0);
  int x = (SCREEN_WIDTH - tw) / 2;
#endif
#if ANIMASI_LENGKAP
  for (int i = 0; i < morseCnt; i++) {
    if (morseSym[i] == '-') { display.fillRect(x, 15, 22, 7, SSD1306_BLACK); x += 30; }
    else                    { display.fillCircle(x + 4, 18, 4, SSD1306_BLACK); x += 16; }
  }
#else
  display.setTextSize(3);
  display.setCursor((SCREEN_WIDTH - morseCnt * 18) / 2, 11);
  display.print(morseSym);
#endif

#if ANIMASI_LENGKAP
  if (buttonDown) {                                    // bar tumbuh; penuh & tebal = garis
    unsigned int d = (unsigned int)(now - pressStartTime);
    bool dash = d >= MORSE_DASH_MS;
    display.fillRect(4, 28, dash ? 120 : d * 12 / 25, dash ? 4 : 2, SSD1306_BLACK);
  }
#endif

  // hasil terjemahan + kursor berkedip
  display.setTextSize(2);
  display.setCursor(4, 36);
  display.print(morseText);
  if (morseLen < 10 && ((now / 400) % 2 == 0)) display.print('_');

  drawCenterF(F("Cepat:.  Agak lama:-"), 56, 1, false);
  display.display();
}

// ================= MODE MATI / NYALA =================
void enterSleep() {
  display.clearDisplay();
  display.display();
  display.ssd1306_command(0x8D);              // charge pump OFF
  display.ssd1306_command(0x10);
  display.ssd1306_command(SSD1306_DISPLAYOFF);
  digitalWrite(BUZZER_PIN, LOW);              // buzzer diam
  buzzActive = false;
  appState = SLEEP;
}

void wakeUp() {
  display.ssd1306_command(0x8D);              // charge pump ON
  display.ssd1306_command(0x14);
  display.ssd1306_command(SSD1306_DISPLAYON);
  appState = DASAI;
  enterMochiAwake();
}

// ================= ANIMASI MEMATIKAN =================
// 1) Mochi mengantuk: mata menutup + zZ,  2) layar menyusut seperti TV CRT mati,
// 3) OLED benar-benar mati (enterSleep)
void startShutdown() {
  appState = SHUTDOWN;
  shutStart = millis();
  zzzStart = shutStart;
  mochiState = M_SLEEPING;
}

void drawShutdown(unsigned long now) {
  unsigned int el = (unsigned int)(now - shutStart);
#if ANIMASI_LENGKAP
  if (el < 800) {                                  // Mochi mengantuk: mata menutup + zZ
    eyeHeight = eyeBaseHeight - (int)((eyeBaseHeight - 2) * el / 800);
    mouthCurve = 15;
    drawMochi(now);
    return;
  }
  unsigned int e = el - 800;
#else
  unsigned int e = el;
#endif
  if (e >= 600) { enterSleep(); return; }
  int w = SCREEN_WIDTH, h = 2;
  if (e < 300) { unsigned int q = (300 - e) / 3; h = 2 + (int)(q * q / 161); }     // layar menyusut jadi garis
  else         { unsigned int q = (600 - e) / 3; w = 2 + (int)(q * q / 79); }      // garis menyusut jadi titik
  display.clearDisplay();
  display.fillRect(64 - w / 2, 32 - h / 2, w, h, SSD1306_WHITE);
  display.display();
}
