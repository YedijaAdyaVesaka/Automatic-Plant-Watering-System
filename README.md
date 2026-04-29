🌱 Automatic Plant Watering System (IoT)

An IoT-based system that automatically waters plants by monitoring soil moisture and environmental temperature using NodeMCU ESP8266, integrated with the Blynk mobile application for real-time monitoring and control.

⚙️ Hardware Components
🔌 Main Components
  - NodeMCU ESP8266
  - Soil Moisture Sensor
  - DHT11 Temperature Sensor
  - Relay Module (5V)
  - Water Pump (5V)
  - Breadboard & Jumper Wires
  - 9V Battery / Power Supply

🔌 Wiring Configuration
  NodeMCU → Breadboard
  | NodeMCU | Breadboard |
  | ------- | ---------- |
  | VIN     | +          |
  | GND     | -          |

  Soil Moisture Sensor
  | Sensor | NodeMCU |
  | ------ | ------- |
  | VCC    | +       |
  | GND    | -       |
  | A0     | A0      |

  Relay Module
  | NodeMCU | Relay |
  | ------- | ----- |
  | 3V      | VCC   |
  | GND     | GND   |
  | D1      | IN    |

  Pump Connection
  | Relay | Pump | Battery |
  | ----- | ---- | ------- |
  | COM   | +    | -       |
  | NO    | -    | +       |

  🔄 System Workflow
  System starts
  1. Read soil moisture value
  2. If moisture < 50% → 💧 Pump ON
  3. If moisture ≥ 50% → ⛔ Pump OFF
  4. Send data to Blynk
  5. Repeat continuously

