# Lymphedema Monitoring System

A multi-sensor IoT system for early detection of cancer-related lymphedema. The system continuously monitors physiological parameters of the affected limb using multiple sensors interfaced with an ESP32 microcontroller. Sensor data is processed using a threshold-based algorithm to classify the condition as NORMAL or SWELLING, displayed on an LCD, and transmitted wirelessly to the Blynk cloud dashboard for remote monitoring and alert generation.



## Components Used
- ESP32 DevKit V1
- Flex Sensor
- FSR 402 (Force Sensitive Resistor)
- Strain Sensor + HX711 Amplifier
- LM35 Temperature Sensor
- MPU6050 Motion Sensor
- 16x2 I2C LCD Display
- Blynk IoT Cloud Dashboard



## Methodology
1. Flex sensor, FSR, strain sensor, LM35, and MPU6050 continuously collect physiological data from the limb
2. ESP32 reads all sensor values via analog (ADC) and I2C interfaces
3. Raw sensor values are processed and converted into meaningful units (e.g. voltage to °C for LM35)
4. Processed values are compared against predefined threshold limits
5. If any value exceeds its threshold → condition classified as SWELLING
6. If all values are within safe range → condition classified as NORMAL
7. Classification result and sensor readings displayed on 16x2 LCD locally
8. All data transmitted wirelessly to Blynk cloud dashboard every 1 second
9. Alert LED activated on Blynk dashboard when SWELLING is detected



## Outcomes
- Real-time detection of early-stage lymphedema symptoms
- Wireless cloud-based remote monitoring via Blynk
- Instant alert generation on abnormal readings
- Cost-effective and portable monitoring solution
- Reduces dependency on frequent hospital visits

