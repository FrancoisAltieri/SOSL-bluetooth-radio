/*
 * 8-WIRE ETHERNET CABLE TESTER
 * 
 * WIRING INSTRUCTIONS:
 * =====================
 * Cable End 1 (OUTPUT PINS - one breadboard side):
 *   - Odd wires (1,3,5,7) on pins: 16 (wire 1 arrow) → 4 → 0 → 2
 *   - Even wires (2,4,6,8) on pins: 19 (wire 2 arrow) → 18 → 5 → 17
 * 
 * Cable End 2 (INPUT PINS - other breadboard side):
 *   - All 8 wires on pins: 35 → 32 → 33 → 25 → 26 → 27 → 14 → 12 ( wire 8, arrow)
 * 
 * EXPECTED BEHAVIOR:
 * ==================
 * Terminal Output:
 *   - Shows each wire connection status (✓ or ✗)
 *   - Shows where mismatched wires are detected
 *   - Final result: "✓ CABLE OK!" or "✗ MISMATCH!"
 * 
 * Onboard LED (GPIO 2):
 *   - SLOW BLINK (500ms): Cable is properly wired ✓
 *   - FAST BLINK (100ms): Wire mismatch or break detected ✗
 */

// Wire configuration (output pin, input pin for each wire)
const int WIRE1_OUT = 16;  const int WIRE1_IN = 35;
const int WIRE2_OUT = 19;   const int WIRE2_IN = 32;
const int WIRE3_OUT = 4;  const int WIRE3_IN = 33;
const int WIRE4_OUT = 18;  const int WIRE4_IN = 25;
const int WIRE5_OUT = 0;   const int WIRE5_IN = 26;
const int WIRE6_OUT = 5;   const int WIRE6_IN = 27;
const int WIRE7_OUT = 2;   const int WIRE7_IN = 14;
const int WIRE8_OUT = 17;  const int WIRE8_IN = 12;

#define NUM_WIRES 8

// Build arrays from wire definitions
const int OUTPUT_PINS[NUM_WIRES] = {WIRE1_OUT, WIRE2_OUT, WIRE3_OUT, WIRE4_OUT, WIRE5_OUT, WIRE6_OUT, WIRE7_OUT, WIRE8_OUT};
const int INPUT_PINS[NUM_WIRES] = {WIRE1_IN, WIRE2_IN, WIRE3_IN, WIRE4_IN, WIRE5_IN, WIRE6_IN, WIRE7_IN, WIRE8_IN};

// Onboard LED
const int LED_PIN = 2;


void setup() {
  Serial.begin(115200);
  delay(500);
  
  Serial.println("HELLO");
  pinMode(LED_PIN, OUTPUT);
  for (int i = 0; i < NUM_WIRES; i++) {
    pinMode(OUTPUT_PINS[i], OUTPUT);
    pinMode(INPUT_PINS[i], INPUT_PULLDOWN);
    digitalWrite(OUTPUT_PINS[i], LOW);
  }
}

void loop() {
    
    bool allCorrect = true;
    
    // Test each wire
    for (int i = 0; i < NUM_WIRES; i++) {
      // Drive output pin HIGH
      digitalWrite(OUTPUT_PINS[i], HIGH);
      delayMicroseconds(100);
      
      // Check if it appears on the correct input pin
      bool correctPin = digitalRead(INPUT_PINS[i]) == HIGH;
      
      digitalWrite(OUTPUT_PINS[i], LOW);
      delayMicroseconds(100);
      
      // Visual feedback
      //digitalWrite(LED_PINS[i], correctPin ? HIGH : LOW);
      
      Serial.print("Wire "); Serial.print(i + 1); Serial.print(": ");
      Serial.println(correctPin ? "✓" : "✗");
      
      if (!correctPin) {
        // Find where it actually connected
        for (int j = 0; j < NUM_WIRES; j++) {
          if (digitalRead(INPUT_PINS[j]) == HIGH) {
            Serial.print("  (detected on input pin "); Serial.print(j + 1); Serial.println(")");
          }
        }
        allCorrect = false;
      }
    }
    
    Serial.println(allCorrect ? "✓ CABLE OK!" : "✗ MISMATCH!");
    Serial.println();
    
    // LED feedback: slow blink if OK, fast blink if mismatch
    if (allCorrect) {
      digitalWrite(LED_PIN, HIGH);
      delay(500);
      digitalWrite(LED_PIN, LOW);
      delay(500);
    } else {
      digitalWrite(LED_PIN, HIGH);
      delay(100);
      digitalWrite(LED_PIN, LOW);
      delay(100);
      digitalWrite(LED_PIN, HIGH);
      delay(100);
      digitalWrite(LED_PIN, LOW);
      delay(100);
    }
}