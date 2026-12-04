#include <WiFi.h>
#include <WiFiUdp.h>

// Network parameters
const char* ssid = "Your_WiFi_Name";
const char* password = "Your_WiFi_Password";

IPAddress receiverIP(192, 168, 1, 100); // Replace with the receiver IP address
int port = 5000;

WiFiUDP udp;
int updateNumber = 0;
int X = 0;
int p = 20;
int T = 3;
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
}




void loop() {
    updateNumber = updateNumber + 1;

    // Markov source
    int r = random(0, 100);

    if (r < p) {
        X = 1 - X;
    }

    // Scheduling policy
    int a = 0;

    if ((updateNumber - 1) % T == 0) {
        a = 1;
    }

    // Transmitting packets
    if (a == 1) {
        udp.beginPacket(receiverIP, port);
        udp.print(updateNumber);
        udp.print(",");
        udp.print(X);
        int result = udp.endPacket();

        if (result != 1) {
            Serial.println("Sending failed");
        }
    }

    // Displaying the system state
    Serial.print("Slot: ");
    Serial.print(updateNumber);
    Serial.print("  Source: ");
    Serial.print(X);
    Serial.print("  Action: ");
    Serial.println(a);

    delay(1000);
}
