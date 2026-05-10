#include <SPI.h>
#include <MFRC522.h>
#include <Wire.h>
#include <LiquidCrystal_I2C.h>

// RFID Pins
#define SS_PIN 5
#define RST_PIN 27

// LEDs and Buzzer
#define GREEN_LED 2
#define RED_LED 4
#define BUZZER 15

// RFID Object
MFRC522 rfid(SS_PIN, RST_PIN);

// LCD Object
LiquidCrystal_I2C lcd(0x27, 16, 2);

// Valid UID
byte validUID[4] = {0x63, 0x9F, 0x54, 0x13};

void setup()
{
  Serial.begin(115200);

  // SPI Start
  SPI.begin(18, 19, 23, 5);

  // RFID Start
  rfid.PCD_Init();

  // Output Pins
  pinMode(GREEN_LED, OUTPUT);
  pinMode(RED_LED, OUTPUT);
  pinMode(BUZZER, OUTPUT);

  digitalWrite(GREEN_LED, LOW);
  digitalWrite(RED_LED, LOW);

  // LCD I2C Start
  Wire.begin(21, 22);

  lcd.init();
  lcd.backlight();

  // Startup Message
  lcd.setCursor(2, 0);
  lcd.print("SMART RFID");

  lcd.setCursor(0, 1);
  lcd.print("Security System");

  delay(3000);

  lcd.clear();

  lcd.setCursor(1, 0);
  lcd.print("Scan Card...");
}

void loop()
{
  // Wait for card
  if (!rfid.PICC_IsNewCardPresent())
  {
    return;
  }

  // Read card
  if (!rfid.PICC_ReadCardSerial())
  {
    return;
  }

  Serial.print("UID: ");

  bool isValid = true;

  // Read UID
  for (byte i = 0; i < 4; i++)
  {
    Serial.print(rfid.uid.uidByte[i], HEX);
    Serial.print(" ");

    if (rfid.uid.uidByte[i] != validUID[i])
    {
      isValid = false;
    }
  }

  Serial.println();

  lcd.clear();

  // ================= VALID CARD =================
  if (isValid)
  {
    lcd.setCursor(3, 0);
    lcd.print("WELCOME");

    lcd.setCursor(0, 1);
    lcd.print("Access Granted");

    digitalWrite(GREEN_LED, HIGH);

    tone(BUZZER, 5000);

    delay(500);

    noTone(BUZZER);

    delay(1500);

    digitalWrite(GREEN_LED, LOW);
  }

  // ================= INVALID CARD =================
  else
  {
    lcd.setCursor(2, 0);
    lcd.print("ACCESS DENIED");

    lcd.setCursor(2, 1);
    lcd.print("Invalid Card");

    digitalWrite(RED_LED, HIGH);

    // Alert Buzzer
    for (int i = 0; i < 3; i++)
    {
      tone(BUZZER, 5000);

      delay(300);

      noTone(BUZZER);

      delay(200);
    }

    digitalWrite(RED_LED, LOW);
  }

  delay(2000);

  lcd.clear();

  lcd.setCursor(1, 0);
  lcd.print("Scan Again");
}