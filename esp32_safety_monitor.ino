
#define BLYNK_TEMPLATE_ID "TMPL3XBIQ567u"
#define BLYNK_TEMPLATE_NAME "ESP32 SAFETY MONITOR"
#define BLYNK_AUTH_TOKEN "YOUR_NEW_BLYNK_AUTH_TOKEN"

#define BLYNK_PRINT Serial

#include <WiFi.h>
#include <BlynkSimpleEsp32.h>
#include <Wire.h>
#include <LiquidCrystal_I2C.h>
#include <DHT.h>

// ===============================
// WIFI
// ===============================

char ssid[] = "YOUR_WIFI_NAME";
char pass[] = "YOUR_WIFI_PASSWORD";

// ===============================
// LCD
// ===============================

LiquidCrystal_I2C lcd(0x27, 16, 2);

// ===============================
// DHT11
// ===============================

#define DHTPIN 4
#define DHTTYPE DHT11

DHT dht(DHTPIN, DHTTYPE);

// ===============================
// SENSORS
// ===============================

#define VIBRATION_PIN 27
#define MQ2_PIN 34
#define MQ6_PIN 35

// ===============================
// TIMER
// ===============================

BlynkTimer timer;

// ===============================
// VARIABLES
// ===============================

float temperature = 0;
float humidity = 0;

int smokeValue = 0;
int methaneValue = 0;

bool vibrationDetected = false;

int lcdPage = 0;

// =====================================================
// WIFI CONNECTION
// =====================================================

void connectWiFi()
{
  lcd.clear();

  lcd.setCursor(0, 0);
  lcd.print("Connecting WiFi");

  Serial.println();
  Serial.println("Connecting to WiFi...");

  WiFi.begin(ssid, pass);

  int count = 0;

  while (WiFi.status() != WL_CONNECTED && count < 30)
  {
    delay(500);

    Serial.print(".");

    lcd.setCursor(0, 1);

    if (count % 2 == 0)
    {
      lcd.print("Please wait... ");
    }
    else
    {
      lcd.print("                ");
    }

    count++;
  }

  Serial.println();

  if (WiFi.status() == WL_CONNECTED)
  {
    Serial.println("WIFI CONNECTED!");

    Serial.print("IP Address: ");
    Serial.println(WiFi.localIP());

    lcd.clear();

    lcd.setCursor(0, 0);
    lcd.print("WiFi Connected");

    lcd.setCursor(0, 1);
    lcd.print(WiFi.localIP());

    delay(2000);
  }
  else
  {
    Serial.println("WIFI FAILED");

    lcd.clear();

    lcd.setCursor(0, 0);
    lcd.print("WiFi FAILED");

    lcd.setCursor(0, 1);
    lcd.print("Check Network");

    delay(3000);
  }
}

// =====================================================
// BLYNK CONNECTION
// =====================================================

void connectBlynk()
{
  if (WiFi.status() == WL_CONNECTED)
  {
    lcd.clear();

    lcd.setCursor(0, 0);
    lcd.print("Connecting Blynk");

    Serial.println("Connecting to Blynk...");

    Blynk.config(BLYNK_AUTH_TOKEN);

    bool result = Blynk.connect(10000);

    if (result)
    {
      Serial.println("BLYNK CONNECTED!");

      lcd.clear();

      lcd.setCursor(0, 0);
      lcd.print("Blynk Connected");

      lcd.setCursor(0, 1);
      lcd.print("System Ready");

      delay(2000);
    }
    else
    {
      Serial.println("BLYNK FAILED");

      lcd.clear();

      lcd.setCursor(0, 0);
      lcd.print("Blynk Offline");

      lcd.setCursor(0, 1);
      lcd.print("Sensors Working");

      delay(2000);
    }
  }
}

// =====================================================
// READ SENSORS
// =====================================================

void readSensors()
{
  // DHT11

  float newTemperature = dht.readTemperature();
  float newHumidity = dht.readHumidity();

  if (!isnan(newTemperature))
  {
    temperature = newTemperature;
  }

  if (!isnan(newHumidity))
  {
    humidity = newHumidity;
  }

  // MQ2

  smokeValue = analogRead(MQ2_PIN);

  // MQ6

  methaneValue = analogRead(MQ6_PIN);

  // Vibration

  if (digitalRead(VIBRATION_PIN) == LOW)
  {
    vibrationDetected = true;
  }
  else
  {
    vibrationDetected = false;
  }

  // Serial Monitor

  Serial.println("------------------------");

  Serial.print("Temperature: ");
  Serial.print(temperature);
  Serial.println(" C");

  Serial.print("Humidity: ");
  Serial.print(humidity);
  Serial.println(" %");

  Serial.print("MQ2: ");
  Serial.println(smokeValue);

  Serial.print("MQ6: ");
  Serial.println(methaneValue);

  Serial.print("Vibration: ");

  if (vibrationDetected)
  {
    Serial.println("DETECTED");
  }
  else
  {
    Serial.println("NORMAL");
  }

  // Blynk

  if (Blynk.connected())
  {
    Blynk.virtualWrite(V0, temperature);
    Blynk.virtualWrite(V1, humidity);
    Blynk.virtualWrite(V2, smokeValue);
    Blynk.virtualWrite(V3, methaneValue);

    if (vibrationDetected)
    {
      Blynk.virtualWrite(V4, 1);
      Blynk.virtualWrite(V5, "VIBRATION DETECTED");
    }
    else
    {
      Blynk.virtualWrite(V4, 0);
      Blynk.virtualWrite(V5, "NORMAL");
    }
  }
}

// =====================================================
// LCD DISPLAY
// =====================================================

void displayLCD()
{
  lcd.clear();

  // PAGE 0
  if (lcdPage == 0)
  {
    lcd.setCursor(0, 0);
    lcd.print("Temp:");
    lcd.print(temperature, 1);
    lcd.print((char)223);
    lcd.print("C");

    lcd.setCursor(0, 1);
    lcd.print("Humidity:");
    lcd.print(humidity, 0);
    lcd.print("%");
  }

  // PAGE 1
  else if (lcdPage == 1)
  {
    lcd.setCursor(0, 0);
    lcd.print("MQ2 SMOKE");

    lcd.setCursor(0, 1);
    lcd.print("Value:");
    lcd.print(smokeValue);
  }

  // PAGE 2
  else if (lcdPage == 2)
  {
    lcd.setCursor(0, 0);
    lcd.print("MQ6 METHANE");

    lcd.setCursor(0, 1);
    lcd.print("Value:");
    lcd.print(methaneValue);
  }

  // PAGE 3
  else if (lcdPage == 3)
  {
    lcd.setCursor(0, 0);
    lcd.print("VIBRATION");

    lcd.setCursor(0, 1);

    if (vibrationDetected)
    {
      lcd.print("DETECTED!");
    }
    else
    {
      lcd.print("NORMAL");
    }
  }

  lcdPage++;

  if (lcdPage > 3)
  {
    lcdPage = 0;
  }
}

// =====================================================
// SETUP
// =====================================================

void setup()
{
  Serial.begin(115200);

  // Sensor pins

  pinMode(VIBRATION_PIN, INPUT);

  // LCD

  Wire.begin(21, 22);

  lcd.init();
  lcd.backlight();

  lcd.clear();

  lcd.setCursor(0, 0);
  lcd.print("ESP32 SAFETY");

  lcd.setCursor(0, 1);
  lcd.print("MONITOR");

  delay(2000);

  // DHT

  dht.begin();

  // Connect WiFi

  connectWiFi();

  // Connect Blynk

  connectBlynk();

  // Read sensors every 2 seconds

  timer.setInterval(2000L, readSensors);

  // Change LCD page every 3 seconds

  timer.setInterval(3000L, displayLCD);

  // First sensor reading

  readSensors();

  // First LCD display

  displayLCD();
}

// =====================================================
// LOOP
// =====================================================

void loop()
{
  Blynk.run();

  timer.run();

  // If WiFi gets disconnected

  if (WiFi.status() != WL_CONNECTED)
  {
    Serial.println("WiFi disconnected!");
  }
}
