#include <Wire.h>
#include <Adafruit_MPU6050.h>
#include <Adafruit_Sensor.h>
#include <U8g2lib.h>

// --- U8g2 Display Configuration ---
// Using the memory-efficient page buffer constructor
U8G2_SSD1306_128X64_NONAME_1_HW_I2C u8g2(U8G2_R0, /* reset=*/ U8X8_PIN_NONE);

// --- MPU6050 Sensor Object ---
Adafruit_MPU6050 mpu;

// Screen dimensions for calculations
const int SCREEN_WIDTH = 128;
const int SCREEN_HEIGHT = 64;

void setup() {
  Serial.begin(115200);
  delay(500);
  Serial.println(F("MPU6050 Bubble Level Initializing..."));

  // --- Initialize Display (U8g2) ---
  if (!u8g2.begin()) {
    Serial.println(F("U8g2 display initialization failed. Freezing."));
    while(1);
  }
  Serial.println(F("Display Initialized."));
  
  // --- Initialize MPU6050 Accelerometer ---
  if (!mpu.begin()) {
    Serial.println(F("MPU6050 failed to initialize. Freezing."));
    u8g2.firstPage();
    do {
      u8g2.setFont(u8g2_font_ncenB08_tr);
      u8g2.drawStr(0, 30, "MPU6050 Error");
    } while (u8g2.nextPage());
    while (1);
  }
  mpu.setAccelerometerRange(MPU6050_RANGE_8_G);
  mpu.setFilterBandwidth(MPU6050_BAND_21_HZ);
  Serial.println(F("MPU6050 Initialized."));

  u8g2.firstPage();
  do {
    u8g2.setFont(u8g2_font_ncenB08_tr);
    u8g2.drawStr(0, 30, "Ready!");
  } while (u8g2.nextPage());
  delay(1000);

  Serial.println(F("Setup complete. Entering main loop."));
}

void loop() {
  // Get new sensor data
  sensors_event_t a, g, temp;
  mpu.getEvent(&a, &g, &temp);

  // --- Calculate Roll and Pitch ---
  // These calculations convert the raw acceleration values into degrees of tilt.
  float roll = atan2(a.acceleration.y, a.acceleration.z) * 180 / M_PI;
  float pitch = atan2(-a.acceleration.x, sqrt(a.acceleration.y * a.acceleration.y + a.acceleration.z * a.acceleration.z)) * 180 / M_PI;

  // --- Map angles to screen coordinates ---
  // We'll map a tilt range of -45 to +45 degrees to the edges of the screen.
  
  // --- EDITED: Both axes are now inverted ---
  // The last two arguments of map() are swapped for both axes to reverse the output.
  int bubbleX = map(roll, 45, -45, SCREEN_WIDTH, 0); 
  int bubbleY = map(pitch, -45, 45, SCREEN_HEIGHT, 0);

  // Constrain the bubble to stay within the screen boundaries
  bubbleX = constrain(bubbleX, 0, SCREEN_WIDTH);
  bubbleY = constrain(bubbleY, 0, SCREEN_HEIGHT);

  // --- Draw to the display ---
  u8g2.firstPage();
  do {
    // 1. Draw the target (center circle and crosshairs)
    u8g2.drawCircle(SCREEN_WIDTH / 2, SCREEN_HEIGHT / 2, 10); // Target circle
    u8g2.drawHLine(0, SCREEN_HEIGHT / 2, SCREEN_WIDTH);      // Horizontal line
    u8g2.drawVLine(SCREEN_WIDTH / 2, 0, SCREEN_HEIGHT);      // Vertical line

    // 2. Draw the moving bubble
    u8g2.drawDisc(bubbleX, bubbleY, 5); // Filled circle for the bubble

  } while (u8g2.nextPage());
  
  // A small delay to keep the refresh rate reasonable
  delay(10); 
}
