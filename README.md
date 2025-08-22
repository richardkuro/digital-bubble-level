# digital-bubble-level
This Arduino project implements a digital bubble level using an MPU6050 accelerometer/gyroscope module and a 128x64 I2C OLED display driven by the U8g2 library. The tilt of the device is visualized in real-time as a moving bubble on the screen, mimicking a traditional spirit level.
# Wiring and Connections
This Project uses a 0.96 inch Oled Display and MPU6050 Accelerometer Gyroscope, both of which have I2C.
Connect the SDA and SCL lines to the Arduino depending on what model you have, connections might vary.
If both your modules can work on 5V, you can connect them both to the VCC or 5V line from the Arduino.
Change the values on line 68 and 69 depending on the orientation of the MPU6050 you will use at. (Change only the signs of the angle values -45 -> 45 and vice versa)
