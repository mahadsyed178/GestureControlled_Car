# GestureControlled_Car
ESP-32 Based Hand-Gesture Controlled Car
### Project Overview

The **ESP32 Gesture-Controlled Car** is a wireless robotic vehicle operated by natural hand tilts rather than a traditional joystick or smartphone app. Using **ESP-NOW**—Espressif’s low-latency, peer-to-peer wireless communication protocol—a handheld/glove-mounted transmitter continuously reads motion data from a 6-axis inertial sensor and transmits real-time movement commands directly to an onboard vehicle receiver without requiring an external Wi-Fi router or internet connection.

---

### System Architecture & Working Principle

1. **Motion Sensing & Input Acquisition (Transmitter Side)**
* An **MPU6050** (3-axis accelerometer + 3-axis gyroscope) communicates with the transmitter **ESP32** over the **I2C protocol** (`GPIO 21` SDA, `GPIO 22` SCL).
* Tilting the hand forward or backward changes acceleration along the **X-axis** (controlling forward/reverse throttle and proportional speed), while tilting left or right changes acceleration along the **Y-axis** (controlling steering).
* Two tactile **push buttons** (`GPIO 4` and `GPIO 5`, configured with internal pull-up resistors) provide auxiliary digital controls: a **Turbo Speed Boost** that unlocks full PWM duty cycle and an **Emergency Brake** that immediately halts all motors.


2. **Low-Latency Wireless Transmission (ESP-NOW)**
* The transmitter packages the floating-point tilt angles and boolean button states into a compact data structure and broadcasts packets every **40 milliseconds (~25 Hz)** directly to the receiver ESP32's hardware MAC address.
* Because ESP-NOW operates at the data-link layer without TCP/IP handshake overhead, response times feel instantaneous.


3. **Differential Drive & Motor Control (Receiver Side)**
* Upon receiving a packet, the receiver **ESP32** filters out minor hand tremors using a software **deadzone** and maps the remaining tilt angle proportionally to a **PWM speed value**.
* It applies **differential (tank) steering mixing**—combining throttle and steering values so one side spins faster or reverses relative to the other during turns—and sends logic direction signals (`IN1`–`IN4`) and PWM speed signals (`ENA`, `ENB`) to an **L298N Dual H-Bridge Motor Driver**.
* The L298N steps up current from the onboard battery pack (7.4V–12V) to drive the left and right DC gear motors while supplying a regulated **5V** rail back to power the receiver ESP32.
* A built-in **500 ms watchdog failsafe** automatically cuts motor power if wireless packets stop arriving, preventing a runaway vehicle if the controller goes out of range or loses power.



---

### Key Features

* **Router-Free Wireless Control:** Direct ESP32-to-ESP32 communication via ESP-NOW with minimal latency.
* **Proportional Speed & Steering:** Deeper hand tilts smoothly accelerate the car or sharpen turns rather than relying on abrupt on/off switching.
* **Tactile Override Controls:** Dedicated physical buttons for instant emergency braking and speed boosting.
* **Automatic Signal-Loss Failsafe:** Stops the vehicle automatically if communication is interrupted for more than half a second.
