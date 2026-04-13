#include <SPI.h>
#include <MFRC522.h>
#include <SoftwareSerial.h>

#define SS_PIN 10
#define RST_PIN 9

#define LED_PIN 5
#define BUZZER_PIN 7

#define BT_RX 2
#define BT_TX 3

MFRC522 rfid(SS_PIN, RST_PIN);
SoftwareSerial bluetooth(BT_RX, BT_TX);

// Danh sách UID hợp lệ
String validCards[] = {
    "B6 CF 12 05",
    "FC 02 19 05",
    "AA BB CC DD"
};

int totalCards = sizeof(validCards) / sizeof(validCards[0]);

bool isValidCard(String uid) {
    for (int i = 0; i < totalCards; i++) {
        if (uid == validCards[i]) {
            return true;
        }
    }
    return false;
}

void setup() {
    Serial.begin(9600);
    bluetooth.begin(9600);

    SPI.begin();
    rfid.PCD_Init();

    pinMode(LED_PIN, OUTPUT);
    pinMode(BUZZER_PIN, OUTPUT);

    digitalWrite(LED_PIN, LOW);

    Serial.println("RFID System Ready");
    bluetooth.println("RFID System Ready");
}

void loop() {
    if (!rfid.PICC_IsNewCardPresent()) return;
    if (!rfid.PICC_ReadCardSerial()) return;

    String uid = "";

    for (byte i = 0; i < rfid.uid.size; i++) {
        if (rfid.uid.uidByte[i] < 0x10) uid += "0";
        uid += String(rfid.uid.uidByte[i], HEX);
        if (i < rfid.uid.size - 1) uid += " ";
    }

    uid.toUpperCase();

    Serial.print("UID: ");
    Serial.println(uid);

    if (isValidCard(uid)) {
        accessGranted(uid);
    } else {
        accessDenied(uid);
    }

    delay(1500);
    digitalWrite(LED_PIN, LOW);
    noTone(BUZZER_PIN);

    rfid.PICC_HaltA();
}

void accessGranted(String uid) {
    digitalWrite(LED_PIN, HIGH);
    tone(BUZZER_PIN, 1000, 200);

    Serial.println("ACCESS GRANTED");
    bluetooth.println("ACCESS GRANTED: " + uid);
}

void accessDenied(String uid) {
    tone(BUZZER_PIN, 500, 1000);

    Serial.println("ACCESS DENIED");
    bluetooth.println("ACCESS DENIED: " + uid);
}