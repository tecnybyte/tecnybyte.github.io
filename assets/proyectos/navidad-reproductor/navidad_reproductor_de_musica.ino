#include <Wire.h>
#include <LiquidCrystal_I2C.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>

// ============================================================
// TECNYBYTE CHRISTMAS PLAYER v2.0
// ESP32 + LCD I2C 16x2 + OLED SSD1306 128x64 + buzzer pasivo
// Seleccion de canciones por Monitor Serial (115200 baudios).
// ============================================================

#define SDA_PIN       21
#define SCL_PIN       22
#define BUZZER_PIN    25
#define LCD_ADDRESS   0x27
#define OLED_ADDRESS  0x3C
#define SCREEN_WIDTH  128
#define SCREEN_HEIGHT 64

#define REST 0

// Notas musicales (Hz)
#define C4 262
#define D4 294
#define E4 330
#define F4 349
#define G4 392
#define A4 440
#define B4 494
#define C5 523
#define D5 587
#define E5 659
#define F5 698
#define G5 784
#define A5 880

LiquidCrystal_I2C lcd(LCD_ADDRESS, 16, 2);
Adafruit_SSD1306 oled(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, -1);

struct Note {
  uint16_t frequency;
  uint16_t duration;
};

struct LyricCue {
  uint16_t note;
  const char* line1;
  const char* line2;
};

struct Song {
  const char* title;
  const Note* notes;
  uint16_t noteCount;
  const LyricCue* lyrics;
  uint8_t lyricCount;
  uint8_t iconA;
  uint8_t iconB;
};

// Cada entrada es una nota y su duracion en milisegundos.
#define N(freq, ms) {freq, ms}

// ---------------- ICONOS LCD (caracteres personalizados 0-7) ----------------
// LCD HD44780: cada icono ocupa una celda de 5x8 pixeles.
byte iconSnow[8]  = {B00100,B10101,B01110,B11111,B01110,B10101,B00100,B00000};
byte iconTree[8]  = {B00100,B01110,B00100,B01110,B11111,B00100,B01110,B00000};
byte iconStar[8]  = {B00100,B10101,B01110,B11111,B01110,B10101,B00100,B00000};
byte iconBell[8]  = {B00100,B01110,B01110,B01110,B11111,B00100,B00000,B00100};
byte iconGift[8]  = {B00000,B01110,B11111,B10101,B11111,B11111,B01110,B00000};
byte iconHeart[8] = {B00000,B01010,B11111,B11111,B01110,B00100,B00000,B00000};
byte iconCane[8]  = {B01100,B01010,B01001,B01001,B01001,B01001,B01110,B00000};
byte iconFire[8]  = {B00100,B00100,B01110,B01110,B11111,B11111,B01110,B00000};

void createLcdIcons() {
  lcd.createChar(0, iconSnow);
  lcd.createChar(1, iconTree);
  lcd.createChar(2, iconStar);
  lcd.createChar(3, iconBell);
  lcd.createChar(4, iconGift);
  lcd.createChar(5, iconHeart);
  lcd.createChar(6, iconCane);
  lcd.createChar(7, iconFire);
}

// ---------------- CANCION 1: JINGLE BELLS ----------------
// Melodia tradicional ampliada: coro y segunda frase.
const Note jingleNotes[] = {
  N(E5,260),N(E5,260),N(E5,520), N(E5,260),N(E5,260),N(E5,520),
  N(E5,260),N(G5,260),N(C5,360),N(D5,180),N(E5,760),
  N(F5,260),N(F5,260),N(F5,360),N(F5,260),N(F5,260),N(E5,260),N(E5,260),
  N(E5,260),N(E5,260),N(D5,260),N(D5,260),N(E5,260),N(D5,520),N(G5,520),
  N(E5,260),N(E5,260),N(E5,520),N(E5,260),N(E5,260),N(E5,520),
  N(E5,260),N(G5,260),N(C5,360),N(D5,180),N(E5,760),
  N(F5,260),N(F5,260),N(F5,260),N(F5,260),N(F5,260),N(E5,260),N(E5,260),
  N(E5,260),N(E5,260),N(G5,260),N(G5,260),N(F5,260),N(D5,260),N(C5,900)
};
const LyricCue jingleLyrics[] = {
  {0,"Dashing through","the snow today"},
  {6,"In a one-horse","open sleigh"},
  {11,"O'er the fields","we go laughing"},
  {17,"Bells on bobtails","ring and sing"},
  {25,"Jingle bells,","jingle bells!"},
  {31,"Oh what fun it","is to ride"},
  {37,"In a one-horse","open sleigh"},
  {44,"Jingle all the","way tonight"}
};

// ---------------- CANCION 2: WE WISH YOU A MERRY CHRISTMAS ----------------
const Note merryNotes[] = {
  N(C4,300),N(F4,300),N(F4,300),N(G4,300),N(F4,300),N(E4,300),N(D4,450),N(D4,300),N(D4,300),
  N(G4,300),N(G4,300),N(A4,300),N(G4,300),N(F4,300),N(E4,300),N(C4,450),N(C4,300),
  N(A4,300),N(A4,300),N(B4,300),N(A4,300),N(G4,300),N(F4,300),N(D4,450),N(C4,300),
  N(C4,300),N(D4,300),N(G4,300),N(E4,300),N(F4,850),
  N(C4,300),N(F4,300),N(F4,300),N(F4,300),N(E4,300),N(E4,300),N(F4,300),N(E4,300),N(D4,300),N(C4,450),
  N(G4,300),N(A4,300),N(G4,300),N(G4,300),N(F4,300),N(F4,300),N(C5,850),
  N(C4,300),N(C4,300),N(D4,300),N(G4,300),N(E4,300),N(F4,1000)
};
const LyricCue merryLyrics[] = {
  {0,"We wish you a","Merry Christmas"},
  {9,"We wish you a","Merry Christmas"},
  {17,"We wish you a","Merry Christmas"},
  {25,"And a Happy","New Year!"},
  {30,"Good tidings","we bring"},
  {40,"To you and","your kin"},
  {47,"Good tidings","for Christmas"}
};

// ---------------- CANCION 3: DECK THE HALLS ----------------
const Note deckNotes[] = {
  N(G4,260),N(F4,260),N(E4,260),N(D4,260),N(C4,260),N(D4,260),N(E4,260),N(C4,520),
  N(D4,260),N(E4,260),N(F4,260),N(D4,260),N(E4,260),N(D4,260),N(C4,520),N(B4,520),
  N(C5,260),N(A4,260),N(B4,260),N(C5,260),N(A4,260),N(B4,260),N(C5,260),N(A4,520),
  N(G4,260),N(F4,260),N(E4,260),N(D4,260),N(C4,800),
  N(G4,260),N(F4,260),N(E4,260),N(D4,260),N(C4,260),N(D4,260),N(E4,260),N(C4,520),
  N(D4,260),N(E4,260),N(F4,260),N(D4,260),N(E4,260),N(D4,260),N(C4,520),N(B4,520),
  N(C5,260),N(A4,260),N(B4,260),N(C5,260),N(A4,260),N(B4,260),N(C5,260),N(A4,520),
  N(G4,260),N(F4,260),N(E4,260),N(D4,260),N(C4,900)
};
const LyricCue deckLyrics[] = {
  {0,"Deck the halls","with boughs of"},
  {8,"Fa la la la,","la la la la"},
  {16,"Tis the season","to be jolly"},
  {24,"Fa la la la,","la la la la"},
  {29,"Deck the halls","with boughs of"},
  {37,"Fa la la la,","la la la la"},
  {45,"Tis the season","to be jolly"},
  {53,"Fa la la la,","la la la la"}
};

// ---------------- CANCION 4: SILENT NIGHT ----------------
const Note silentNotes[] = {
  N(G4,650),N(A4,300),N(G4,650),N(E4,1000),
  N(G4,650),N(A4,300),N(G4,650),N(E4,1000),
  N(D5,650),N(D5,300),N(B4,1000),
  N(C5,650),N(C5,300),N(G4,1000),
  N(A4,650),N(A4,300),N(C5,650),N(B4,300),N(A4,650),
  N(G4,650),N(A4,300),N(G4,650),N(E4,1000),
  N(A4,650),N(A4,300),N(C5,650),N(B4,300),N(A4,650),
  N(G4,650),N(A4,300),N(G4,650),N(E4,1200),
  N(D5,650),N(D5,300),N(F5,650),N(D5,300),N(B4,1000),
  N(C5,650),N(E5,650),N(C5,650),N(G4,1200)
};
const LyricCue silentLyrics[] = {
  {0,"Silent night,","holy night"},
  {4,"All is calm,","all is bright"},
  {8,"Round yon","Virgin Mother"},
  {11,"Child so tender","and mild"},
  {14,"Sleep in","heavenly peace"},
  {19,"Sleep in","heavenly peace"},
  {23,"Silent night,","holy night"},
  {28,"Son of God,","love's pure light"},
  {32,"Radiant beams","from Thy face"},
  {37,"With the dawn","of redeeming grace"}
};

// ---------------- CANCION 5: JOY TO THE WORLD ----------------
const Note joyNotes[] = {
  N(G4,380),N(F4,380),N(E4,380),N(D4,380),N(C4,760),
  N(C4,380),N(D4,380),N(E4,380),N(E4,380),N(F4,380),N(F4,380),N(G4,760),N(G4,760),
  N(G4,380),N(G4,380),N(A4,380),N(B4,380),N(C5,760),N(C5,760),
  N(C5,380),N(B4,380),N(A4,380),N(G4,380),N(F4,380),N(E4,380),N(D4,380),N(C4,1000),
  N(C5,380),N(C5,380),N(B4,380),N(A4,380),N(G4,760),N(F4,760),
  N(E4,380),N(E4,380),N(D4,380),N(D4,380),N(C4,1200)
};
const LyricCue joyLyrics[] = {
  {0,"Joy to the","world!"},
  {5,"The Lord is","come"},
  {13,"Let earth","receive her King"},
  {19,"Let every","heart prepare"},
  {27,"And heaven and","nature sing"},
  {33,"And heaven, and","heaven sing"}
};

// ---------------- REPERTORIO ----------------
const Song songs[] = {
  {"Jingle Bells", jingleNotes, sizeof(jingleNotes)/sizeof(Note), jingleLyrics, sizeof(jingleLyrics)/sizeof(LyricCue), 3, 2},
  {"We Wish You a Merry Christmas", merryNotes, sizeof(merryNotes)/sizeof(Note), merryLyrics, sizeof(merryLyrics)/sizeof(LyricCue), 4, 2},
  {"Deck the Halls", deckNotes, sizeof(deckNotes)/sizeof(Note), deckLyrics, sizeof(deckLyrics)/sizeof(LyricCue), 1, 2},
  {"Silent Night", silentNotes, sizeof(silentNotes)/sizeof(Note), silentLyrics, sizeof(silentLyrics)/sizeof(LyricCue), 0, 5},
  {"Joy to the World", joyNotes, sizeof(joyNotes)/sizeof(Note), joyLyrics, sizeof(joyLyrics)/sizeof(LyricCue), 2, 1}
};
const uint8_t SONG_COUNT = sizeof(songs)/sizeof(Song);

// ---------------- ESTADO ----------------
const Song* currentSong = nullptr;
bool playing = false;
bool noteActive = false;
bool noteSounding = false;
uint16_t currentNote = 0;
int currentLyric = -1;
unsigned long noteStart = 0;
unsigned long noteDuration = 0;
unsigned long soundDuration = 0;
unsigned long lastAnimation = 0;
uint8_t animationFrame = 0;
uint8_t lcdIconFrame = 0;

// ---------------- LCD ----------------
void printPaddedLine(uint8_t row, const char* text) {
  lcd.setCursor(1, row);
  uint8_t i = 0;
  while (text[i] && i < 15) {
    lcd.print(text[i]);
    i++;
  }
  while (i < 15) {
    lcd.print(' ');
    i++;
  }
}

void showLyrics(const char* line1, const char* line2) {
  lcd.setCursor(0, 0);
  lcd.write((uint8_t)(currentSong ? currentSong->iconA : 2));
  printPaddedLine(0, line1);
  lcd.setCursor(0, 1);
  uint8_t secondIcon = currentSong ? currentSong->iconB : 0;
  // Alterna un segundo adorno para dar variedad sin desplazar la letra.
  if (lcdIconFrame % 3 == 1) secondIcon = 6;
  if (lcdIconFrame % 3 == 2) secondIcon = 7;
  lcd.write(secondIcon);
  printPaddedLine(1, line2);
  lcdIconFrame++;
}

void updateLyrics() {
  if (!currentSong) return;
  int cue = -1;
  for (uint8_t i = 0; i < currentSong->lyricCount; i++) {
    if (currentNote >= currentSong->lyrics[i].note) cue = i;
  }
  if (cue >= 0 && cue != currentLyric) {
    currentLyric = cue;
    showLyrics(currentSong->lyrics[cue].line1, currentSong->lyrics[cue].line2);
  }
}

// ---------------- OLED: MASCOTA BAILANDO ----------------
void drawMascot() {
  oled.clearDisplay();
  int bounce = 0;
  if (animationFrame == 1) bounce = -3;
  if (animationFrame == 2) bounce = 2;
  if (animationFrame == 3) bounce = -1;

  oled.setTextSize(1);
  oled.setTextColor(SSD1306_WHITE);
  if (playing) {
    oled.setCursor(10, 10); oled.print(animationFrame % 2 ? "*" : "~");
    oled.setCursor(105, 15); oled.print(animationFrame % 2 ? "~" : "*");
    oled.setCursor(14, 48); oled.print("MERRY");
    oled.setCursor(91, 48); oled.print("XMAS");
  } else {
    oled.setCursor(29, 5); oled.print("TECNYBYTE");
    oled.setCursor(37, 54); oled.print("READY!");
  }

  oled.drawRoundRect(39, 15 + bounce, 50, 43, 12, SSD1306_WHITE);
  if (animationFrame == 3) {
    oled.drawLine(49, 32 + bounce, 57, 32 + bounce, SSD1306_WHITE);
    oled.drawLine(70, 32 + bounce, 78, 32 + bounce, SSD1306_WHITE);
  } else {
    oled.fillCircle(53, 31 + bounce, 3, SSD1306_WHITE);
    oled.fillCircle(74, 31 + bounce, 3, SSD1306_WHITE);
  }
  if (animationFrame == 2) oled.drawCircle(64, 43 + bounce, 5, SSD1306_WHITE);
  else {
    oled.drawLine(59, 43 + bounce, 64, 46 + bounce, SSD1306_WHITE);
    oled.drawLine(64, 46 + bounce, 69, 43 + bounce, SSD1306_WHITE);
  }
  if (animationFrame % 2 == 0) {
    oled.drawLine(39, 32 + bounce, 25, 23, SSD1306_WHITE);
    oled.drawLine(89, 32 + bounce, 103, 23, SSD1306_WHITE);
  } else {
    oled.drawLine(39, 32 + bounce, 25, 43, SSD1306_WHITE);
    oled.drawLine(89, 32 + bounce, 103, 43, SSD1306_WHITE);
  }
  oled.drawLine(51, 58 + bounce, 46, 63, SSD1306_WHITE);
  oled.drawLine(77, 58 + bounce, 82, 63, SSD1306_WHITE);
  oled.display();
}

void updateAnimation() {
  unsigned long now = millis();
  unsigned long interval = playing ? 130 : 550;
  if (now - lastAnimation >= interval) {
    lastAnimation = now;
    animationFrame = (animationFrame + 1) % 4;
    drawMascot();
  }
}

// ---------------- SERIAL ----------------
void showMenu() {
  Serial.println();
  Serial.println(F("===================================="));
  Serial.println(F("      TECNYBYTE CHRISTMAS PLAYER"));
  Serial.println(F("===================================="));
  for (uint8_t i = 0; i < SONG_COUNT; i++) {
    Serial.print(i + 1);
    Serial.print(F(". "));
    Serial.println(songs[i].title);
  }
  Serial.println(F("Escribe un numero y pulsa ENTER:"));
}

void startSong(uint8_t index) {
  if (index >= SONG_COUNT) return;
  noTone(BUZZER_PIN);
  currentSong = &songs[index];
  currentNote = 0;
  currentLyric = -1;
  noteActive = false;
  noteSounding = false;
  playing = true;
  lcd.clear();
  showLyrics("Preparando...", currentSong->title);
  Serial.print(F("Reproduciendo: "));
  Serial.println(currentSong->title);
  drawMascot();
}

void stopSong() {
  noTone(BUZZER_PIN);
  playing = false;
  noteActive = false;
  noteSounding = false;
  currentSong = nullptr;
  lcd.clear();
  lcd.setCursor(0, 0); lcd.write((uint8_t)2); lcd.print(F(" Fin de cancion"));
  lcd.setCursor(0, 1); lcd.write((uint8_t)4); lcd.print(F(" Elige otra"));
  Serial.println(F("\nCancion finalizada."));
  showMenu();
}

void processSerial() {
  if (!Serial.available()) return;
  String input = Serial.readStringUntil('\n');
  input.trim();
  if (!input.length()) return;
  int selection = input.toInt();
  if (selection >= 1 && selection <= SONG_COUNT) {
    startSong((uint8_t)(selection - 1));
  } else {
    Serial.println(F("Opcion no valida."));
    showMenu();
  }
}

// ---------------- MOTOR MUSICAL NO BLOQUEANTE ----------------
void updateMusic() {
  if (!playing || !currentSong) return;
  unsigned long now = millis();

  if (!noteActive) {
    if (currentNote >= currentSong->noteCount) {
      stopSong();
      return;
    }
    const Note &n = currentSong->notes[currentNote];
    noteDuration = n.duration;
    soundDuration = (noteDuration * 88UL) / 100UL;
    noteStart = now;
    noteActive = true;
    if (n.frequency > 0) {
      tone(BUZZER_PIN, n.frequency);
      noteSounding = true;
    } else {
      noTone(BUZZER_PIN);
      noteSounding = false;
    }
    updateLyrics();
  }

  if (noteSounding && now - noteStart >= soundDuration) {
    noTone(BUZZER_PIN);
    noteSounding = false;
  }

  if (now - noteStart >= noteDuration) {
    currentNote++;
    noteActive = false;
    if (currentNote >= currentSong->noteCount) stopSong();
  }
}

// ---------------- SETUP / LOOP ----------------
void setup() {
  Serial.begin(115200);
  Serial.setTimeout(30);
  pinMode(BUZZER_PIN, OUTPUT);
  noTone(BUZZER_PIN);

  Wire.begin(SDA_PIN, SCL_PIN);
  lcd.init();
  lcd.backlight();
  createLcdIcons();

  lcd.clear();
  lcd.setCursor(0, 0); lcd.write((uint8_t)2); lcd.print(F(" TECNYBYTE"));
  lcd.setCursor(0, 1); lcd.write((uint8_t)1); lcd.print(F(" Christmas v2"));

  if (!oled.begin(SSD1306_SWITCHCAPVCC, OLED_ADDRESS)) {
    Serial.println(F("ERROR: No se detecto la OLED. Revisa direccion 0x3C y cableado."));
    while (true) delay(1000);
  }

  oled.clearDisplay();
  oled.setTextColor(SSD1306_WHITE);
  oled.setTextSize(2);
  oled.setCursor(12, 15); oled.println(F("TECNYBYTE"));
  oled.setTextSize(1);
  oled.setCursor(22, 40); oled.println(F("Christmas Player"));
  oled.display();
  delay(1200);

  lcd.clear();
  lcd.setCursor(0, 0); lcd.write((uint8_t)0); lcd.print(F(" Esperando..."));
  lcd.setCursor(0, 1); lcd.write((uint8_t)4); lcd.print(F(" Monitor Serial"));

  Serial.println(F("\nTECNYBYTE CHRISTMAS PLAYER v2.0"));
  Serial.println(F("Sistema iniciado. Selecciona una cancion."));
  showMenu();
  drawMascot();
}

void loop() {
  processSerial();
  updateMusic();
  updateAnimation();
}
