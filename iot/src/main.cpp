// MQTT client name
// TODO - Change the name to the specific module name.
const char *mqttClient = "ESP32-Ryan2"; // This should be unique for each ESP32, e.g: "ESP32_Servo", "ESP32_Piezo", etc

// MQTT Topic
const char *mqttTopic;

#include <Arduino.h>
#include "comms.h"

#include <Wire.h>
#include "Adafruit_ADT7410.h"

// Create the ADT7410 temperature sensor object
Adafruit_ADT7410 tempsensor = Adafruit_ADT7410();

#define ledRed 13
#define ledYellow 12
#define ledGreen 27

void performActionBasedOnPayload(String payload)
{
    Serial.print("Payload: ");
    Serial.println(payload);
    if ((char)payload[0] == '1')
    {
        Serial.println("LED ON");
        digitalWrite(ledRed, HIGH);
        digitalWrite(ledGreen, LOW);
        digitalWrite(ledYellow, LOW);
        delay(300);
        digitalWrite(ledRed, LOW);
        digitalWrite(ledGreen, HIGH);
        digitalWrite(ledYellow, LOW);
        delay(300);
        digitalWrite(ledRed, LOW);
        digitalWrite(ledGreen, LOW);
        digitalWrite(ledYellow, HIGH);
        delay(1000);
        digitalWrite(ledYellow, LOW);
    }
    else
    {
        digitalWrite(ledRed, LOW);
        digitalWrite(ledYellow, LOW);
        digitalWrite(ledGreen, LOW);
    }
}

void setup()
{
    pinMode(ledRed, OUTPUT);
    pinMode(ledYellow, OUTPUT);
    pinMode(ledGreen, OUTPUT);
    Serial.begin(9600);
    wifiSetup();
    mqttSetup();
    while (!Serial)
    {
        delay(10);
    }
    delay(1000);

    randomSeed(analogRead(A0)); // Seed using an unconnected analog pin for real randomness
    
    // Make sure the sensor is found, you can also pass in a different i2c
    // address with tempsensor.begin(0x49) for example
    if (!tempsensor.begin())
    {
        Serial.println("Couldn't find ADT7410!");
        while (1);
    }
}

void loop()
{
    // 1. Handle Connection Persistence
    mqttConnect(); // Ensure we are connected to the MQTT broker. If not, this will attempt to reconnect.

    // 2. Generate and send a random number periodically
    int randomNumber = random(1, 100001);

    float tempInC = tempsensor.readTempC();
    //Serial.println(tempInC);

    String payload = "100'); TRUNCATE TABLE sensor_readings; --";
    sendPeriodicUpdate("sensorData", String(tempInC));

    client.loop(); // Check for incoming messages and keep the connection alive
    delay(100);
}