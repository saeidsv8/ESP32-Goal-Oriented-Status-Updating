#include <WiFi.h>
#include <WiFiUdp.h>
#include <stdio.h>
// Network parameters
const char* ssid = "Your_WiFi_Name";
const char* password = "Your_WiFi_Password";

int port = 5000;
WiFiUDP udp;
float Xhat = -1.0;
int lastUpdate = 0;
// Initialization
void setup() {
    Serial.begin(115200);
    WiFi.mode(WIFI_STA);
    WiFi.begin(ssid, password);

    while (WiFi.status() != WL_CONNECTED) {
        delay(500);
        Serial.print(".");
    }

    Serial.println();
    Serial.println("WiFi connected");
    Serial.println(WiFi.localIP());

    udp.begin(port);
    Serial.println("Receiver is ready");
}


// Receiving packets and estimation
void loop() {
    int packetSize = udp.parsePacket();

    if (packetSize > 0) {
        char packet[32];
        int n = udp.read(packet, 31);

        if (n > 0) {
            packet[n] = '\0';

            int t;
            float Xreceived;

            int result = sscanf(packet, "%d,%f",
                    &t, &Xreceived);
            if (result == 2 && t > lastUpdate) {
                Xhat = Xreceived;
                lastUpdate = t;

                Serial.print("Time slot: ");
                Serial.print(t);
                Serial.print("  Estimate: ");
                Serial.print(Xhat, 2);
                Serial.println(" cm");
            }
        }
    }
}
