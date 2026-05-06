// =========================================================
// KODE KALIBRASI SENSOR + TAMPILAN LCD
// Output: Serial Monitor (115200) & LCD 16x2
// =========================================================

#include <Wire.h>
#include <LiquidCrystal_I2C.h>

// Inisialisasi LCD pada alamat 0x27 (atau sesuaikan jika berbeda)
LiquidCrystal_I2C lcd(0x27, 16, 2); 

// Definisi Pin Sensor Keamanan & Trigger
const int pinBuzzer = 13;      
const int pinGetar  = 14;      
const int pinReed   = 27;      

const int pinIR_Logam  = 34;    
const int pinIR_Kertas = 35;    

// Definisi Pin Sensor Warna (TCS3200)
const int pinS1  = 25;         
const int pinS2  = 26;         
const int pinOut = 32;               

void setup() {
  Serial.begin(115200);
  
  // Inisialisasi I2C untuk LCD persis seperti konfigurasi Anda sebelumnya
  Wire.begin(21, 19); 
  lcd.init(); 
  lcd.backlight();
  
  // Inisialisasi Pin
  pinMode(pinBuzzer, OUTPUT); digitalWrite(pinBuzzer, LOW); 
  pinMode(pinGetar, INPUT); pinMode(pinReed, INPUT_PULLUP); 
  pinMode(pinIR_Logam, INPUT); pinMode(pinIR_Kertas, INPUT);
  pinMode(pinS1, OUTPUT); pinMode(pinS2, OUTPUT); pinMode(pinOut, INPUT);

  // Pesan Awal Serial
  Serial.println("\n========================================");
  Serial.println("   ALAT SIAP - MODE KALIBRASI SENSOR");
  Serial.println("========================================");

  // Tampilan Standby LCD
  tampilanStandby();
}

void loop() {
  // 1. UJI SENSOR KEAMANAN (Pintu & Getaran)
  if (digitalRead(pinReed) == HIGH) {
    Serial.println("[ALARM] Pintu (Reed Switch) Terbuka!");
    lcd.clear(); 
    lcd.setCursor(0, 0); lcd.print("ALARM AKTIF!");
    lcd.setCursor(0, 1); lcd.print("Pintu Terbuka!");
    beepAlarm();
    delay(1000); // Jeda agar tidak spam
    tampilanStandby();
  }
  
  if (digitalRead(pinGetar) == HIGH) {
    Serial.println("[ALARM] Getaran Terdeteksi!");
    lcd.clear(); 
    lcd.setCursor(0, 0); lcd.print("ALARM AKTIF!");
    lcd.setCursor(0, 1); lcd.print("Ada Getaran!");
    beepAlarm();
    delay(1000);
    tampilanStandby();
  }

  // 2. UJI SENSOR UANG LOGAM (KOIN)
  if (digitalRead(pinIR_Logam) == LOW) {
    Serial.println("[KOIN] Koin terdeteksi!");
    lcd.clear(); 
    lcd.setCursor(0, 0); lcd.print("Koin Terdeteksi");
    lcd.setCursor(0, 1); lcd.print("Sensor Logam OK");
    beepSukses();
    delay(1500);
    tampilanStandby();
  }

  // 3. KALIBRASI SENSOR WARNA (UANG KERTAS)
  if (digitalRead(pinIR_Kertas) == LOW) {
    Serial.println("\n[KERTAS] Uang terdeteksi. Menganalisa RGB...");
    
    lcd.clear(); 
    lcd.setCursor(0, 0); lcd.print("Uang Kertas...");
    lcd.setCursor(0, 1); lcd.print("Membaca RGB...");
    
    delay(800); // Jeda agar posisi uang stabil
    
    int r, g, b;
    bacaRGB_RataRata(r, g, b);
    
    // Tampilkan di Serial (Format Copy-Paste)
    Serial.println("----- HASIL PEMBACAAN RGB -----");
    Serial.print("Format Array : {");
    Serial.print(r); Serial.print(",");
    Serial.print(g); Serial.print(",");
    Serial.print(b); Serial.println(", NOMINAL_UANG},");
    Serial.println("-------------------------------");

    // Tampilkan di LCD (Format Singkat)
    lcd.clear(); 
    lcd.setCursor(0, 0);
    lcd.print("R:"); lcd.print(r);
    lcd.print(" G:"); lcd.print(g);
    lcd.print(" B:"); lcd.print(b);
    lcd.setCursor(0, 1); lcd.print("Cek Serial Mon!");
    
    beepSukses();
    delay(2500); // Beri waktu untuk membaca LCD
    tampilanStandby();
  }
}

// =========================================================
// FUNGSI BANTUAN
// =========================================================

void tampilanStandby() {
  lcd.clear();
  lcd.setCursor(0, 0); lcd.print("Mode Kalibrasi");
  lcd.setCursor(0, 1); lcd.print("Alat Siap Uji...");
}

void beepSukses() { 
  digitalWrite(pinBuzzer, HIGH); 
  delay(200); 
  digitalWrite(pinBuzzer, LOW); 
}

void beepAlarm() {
  for(int i=0; i<3; i++) {
    digitalWrite(pinBuzzer, HIGH); delay(100); 
    digitalWrite(pinBuzzer, LOW); delay(100);
  }
}

void bacaRGB_RataRata(int &r, int &g, int &b) {
  long totalR = 0, totalG = 0, totalB = 0;
  int jumlahSampel = 10;
  
  for (int i = 0; i < jumlahSampel; i++) { 
    digitalWrite(pinS1, LOW); digitalWrite(pinS2, LOW);   totalR += pulseIn(pinOut, LOW); delay(10);
    digitalWrite(pinS1, LOW); digitalWrite(pinS2, HIGH);  totalB += pulseIn(pinOut, LOW); delay(10);
    digitalWrite(pinS1, HIGH); digitalWrite(pinS2, HIGH); totalG += pulseIn(pinOut, LOW); delay(10);
  }
  
  r = totalR / jumlahSampel; 
  g = totalG / jumlahSampel; 
  b = totalB / jumlahSampel;
}