#include <Arduino.h>
#include <strings.h>

typedef enum {
    LED_OFF,
    LED_ON,
    LED_BLINK
} led_state_t;

led_state_t current_state = LED_OFF;

char command_buffer[6];          // "BLINK" + '\0'
int buffer_index = 0;

unsigned long last_toggle_time = 0;
const unsigned long BLINK_INTERVAL_MS = 500;

bool handleSerialInput() {
    while (Serial.available() > 0) {
        char c = Serial.read();

        if (c == '\n') {
            command_buffer[buffer_index] = '\0';
            buffer_index = 0;
            return true;
        }

        if (buffer_index < sizeof(command_buffer) - 1) {
            command_buffer[buffer_index++] = c;
        } else {
            Serial.println("Error: Command too long");
            buffer_index = 0;
            command_buffer[0] = '\0';
        }
    }
    return false;
}

void processCommand() {
    if (strcasecmp(command_buffer, "ON") == 0) {
        current_state = LED_ON;
        Serial.println("LED ON");
    }
    else if (strcasecmp(command_buffer, "OFF") == 0) {
        current_state = LED_OFF;
        Serial.println("LED OFF");
    }
    else if (strcasecmp(command_buffer, "BLINK") == 0) {
        current_state = LED_BLINK;
        Serial.println("LED BLINK");
    }
    else {
        Serial.print("Invalid command: ");
        Serial.println(command_buffer);
    }
}

void updateLEDBehavior() {
    unsigned long current_time = millis();

    switch (current_state) {

        case LED_ON:
            digitalWrite(LED_BUILTIN, LOW);   // Active LOW
            break;

        case LED_OFF:
            digitalWrite(LED_BUILTIN, HIGH);
            break;

        case LED_BLINK:
            if (current_time - last_toggle_time >= BLINK_INTERVAL_MS) {
                digitalWrite(LED_BUILTIN, !digitalRead(LED_BUILTIN));
                last_toggle_time = current_time;
            }
            break;
    }
}

void setup() {
    pinMode(LED_BUILTIN, OUTPUT);
    digitalWrite(LED_BUILTIN, HIGH);   // LED OFF at boot

    Serial.begin(115200);
    Serial.println("ESP8266 Ready");
    Serial.println("Commands: ON, OFF, BLINK");

    current_state = LED_OFF;
    buffer_index = 0;
    command_buffer[0] = '\0';
    last_toggle_time = 0;
}

void loop() {
    if (handleSerialInput()) {
        processCommand();
    }

    updateLEDBehavior();
}
