#include <WiFi.h>
#include <WiFiUdp.h>
#include <math.h>
// Network parameters
const char* ssid = "Your_WiFi_Name";
const char* password = "Your_WiFi_Password";

IPAddress receiverIP(192, 168, 1, 100); // Replace with the receiver IP address
int port = 5000;

WiFiUDP udp;

// Sensor parameters
int Trig = 25;
int Echo = 26;
float c = 0.0343;
float Xsent = -1.0;
float delta = 3.0;

int lastSent = 0;
int Tmax = 10;
int updateNumber = 0;

// Initialization
void setup() {
    Serial.begin(115200);

    pinMode(Trig, OUTPUT);
    pinMode(Echo, INPUT);
    digitalWrite(Trig, LOW);

    // Connecting to Wi-Fi
    WiFi.mode(WIFI_STA);
    WiFi.begin(ssid, password);

    while (WiFi.status() != WL_CONNECTED) {
        delay(500);
        Serial.print(".");
    }

    Serial.println();
    Serial.println("WiFi connected");
    Serial.println(WiFi.localIP());
}


void loop() {
    updateNumber = updateNumber + 1;

    // Trigger signal
    digitalWrite(Trig, LOW);
    delayMicroseconds(2);

    digitalWrite(Trig, HIGH);
    delayMicroseconds(10);

    digitalWrite(Trig, LOW);

    // Distance measurement
    unsigned long tau = pulseIn(Echo, HIGH, 30000);

    if (tau > 0) {
        float X = c * tau / 2;

        // Scheduling policy
        float error = fabsf(X - Xsent);
        int a = 0;

        if (Xsent < 0 || error >= delta ||
            updateNumber - lastSent >= Tmax) {
            a = 1;
        }

        // Transmitting packets
        if (a == 1) {
            udp.beginPacket(receiverIP, port);
            udp.print(updateNumber);
            udp.print(",");
            udp.print(X, 2);
            int result = udp.endPacket();

            if (result == 1) {
                Xsent = X;
                lastSent = updateNumber;
            }
            else {
                Serial.println("Sending failed");
            }
        }

        // Displaying the system state
        Serial.print("Slot: ");
        Serial.print(updateNumber);
        Serial.print("  Source: ");
        Serial.print(X, 2);
        Serial.print("  Action: ");
        Serial.println(a);
    }
    else {
        Serial.println("No echo detected");
    }

    delay(1000);
}
