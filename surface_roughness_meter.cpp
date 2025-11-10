#include <BH1750.h>
#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>
#include <math.h>

BH1750 lightMeter;

#define SCREEN_WIDTH 128
#define SCREEN_HEIGHT 64

#define OLED_RESET -1
#define SCREEN_ADDRESS 0x3C
Adafruit_SSD1306 display(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, OLED_RESET);

// === Laser and Calculation Constants ===
const int laserPin = 2;            // Laser control pin (S pin to D2)
const float lambda_m = 650e-9;     // Wavelength: 650 nm
const float deg_to_rad = 3.14159265358979323846 / 180.0;
const float theta_deg = 78.0;      // Incident angle in degrees
const int AVG_COUNT = 10;          // Average 10 samples
float I0 = 0.0;                    // Baseline light intensity (lux)

// NEW: Single-point calibration factor based on your 2.94um sample.
// (Actual Ra / Measured Ra) = (2.94 / 0.32) = 9.1875
const float CALIBRATION_FACTOR = 9.1875;

// === Setup ===
void setup() {
  Serial.begin(9600);
  Wire.begin();
  lightMeter.begin();
  Serial.println(F("BH1750 Test begin"));

  if (!display.begin(SSD1306_SWITCHCAPVCC, SCREEN_ADDRESS)) {
    Serial.println(F("SSD1306 allocation failed"));
    for (;;);
  }

  display.display();
  delay(2000);
  display.clearDisplay();

  pinMode(laserPin, OUTPUT);
  digitalWrite(laserPin, LOW);

  // Fixed baseline value (measured under sunglass lens)
  // This value is critical and must be stable.
  I0 = 72.25; 
  Serial.print("I0 fixed = ");
  Serial.println(I0);

  delay(1000);
}

// === Main Loop ===
void loop() {
  // Turn laser on
  digitalWrite(laserPin, HIGH);
  delay(120); // let it stabilize

  // Average BH1750 readings
  float sum = 0.0;
  for (int i = 0; i < AVG_COUNT; i++) {
    sum += lightMeter.readLightLevel();
    delay(50);
  }
  float Ibar = sum / AVG_COUNT;

  // Turn laser off
  digitalWrite(laserPin, LOW);

  // Compute ratio
  float ratio = 0.0;
  if (I0 > 0.0) ratio = Ibar / I0;
  if (ratio >= 1.0) ratio = 0.999999;
  if (ratio <= 0.0) ratio = 0.000001;

  // Compute sigma and Ra (Raw)
  float theta_rad = theta_deg * deg_to_rad;
  float factor = lambda_m / (4.0 * 3.14159265358979323846 * cos(theta_rad));
  float sigma_m = factor * sqrt(-log(ratio));
  float sigma_um = sigma_m * 1e6;
  float Ra_um_raw = sigma_um / 1.11; // This is the uncalibrated value

  // NEW: Apply the calibration factor to get the final, accurate Ra
  float Ra_um = Ra_um_raw * CALIBRATION_FACTOR;

  // Serial Output
  Serial.println("---- Measurement ----");
  Serial.print("Ibar (lux): "); Serial.println(Ibar);
  Serial.print("ratio: "); Serial.println(ratio, 3);
  Serial.print("Ra_raw (um): "); Serial.println(Ra_um_raw, 3); // NEW: Log raw value
  Serial.print("Ra_cal (um): "); Serial.println(Ra_um, 3);    // NEW: Log calibrated value

  // === OLED Display ===
  display.clearDisplay();
  display.setTextSize(2);
  display.setTextColor(SSD1306_WHITE);

  // Show Ra big on top
  display.setCursor(0, 0);
  display.print("Ra:");
  display.setCursor(50, 0);
  // NEW: Display the final calibrated value
  display.print(Ra_um, 2); 
  display.print("u");

  // Smaller info below
  display.setTextSize(1);
  display.setCursor(0, 28);
  display.print("ratio:");
  display.setCursor(52, 28);
  display.print(ratio, 3);
  display.setCursor(0, 38);
  display.print("Lux:");
  display.setCursor(52, 38);
  display.print((int)Ibar);
  display.display();

  delay(1000);
}
