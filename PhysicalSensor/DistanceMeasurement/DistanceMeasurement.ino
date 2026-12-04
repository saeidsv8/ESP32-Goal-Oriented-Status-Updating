// Parameters
int Trig = 25;
int Echo = 26;
float c = 0.0343;

// Initialization
void setup() {
    Serial.begin(115200);

    pinMode(Trig, OUTPUT);
    pinMode(Echo, INPUT);

    digitalWrite(Trig, LOW);
}

// Distance measurement
void loop() {

    // Trigger signal
    digitalWrite(Trig, LOW);
    delayMicroseconds(2);

    digitalWrite(Trig, HIGH);
    delayMicroseconds(10);

    digitalWrite(Trig, LOW);

    // Measuring the echo duration
    unsigned long tau = pulseIn(Echo, HIGH, 30000);

    // Calculating distance
    if (tau > 0) {
        float d = c * tau / 2;

        Serial.print("Distance: ");
        Serial.print(d);
        Serial.println(" cm");
    }
    else {
        Serial.println("No echo detected");
    }

    delay(1000);
}
