#include "HomeSpan.h"

// ─────────────────────────────────────────────
// StatusToggle
//
// A HomeKit Switch that can be turned on/off from the Home app or Siri.
// The current state is always readable, making it usable as a condition
// in HomeKit automations (e.g. "if Status Toggle is On, then...").
//
// Pairing code: 466-37-726  (change SETUP_CODE below to use your own)
// ─────────────────────────────────────────────

#define SETUP_CODE "46637726"   // digits only, no dashes — displayed as 466-37-726
#define DEVICE_NAME "Status Toggle"

struct StatusToggle : Service::Switch {

    SpanCharacteristic *power;

    StatusToggle() : Service::Switch() {
        power = new Characteristic::On(false, true);  // default off, non-volatile (persists across reboots)
        Serial.printf("\n[StatusToggle] Initialized. Current state: %s\n",
                      power->getVal<bool>() ? "ON" : "OFF");
    }

    // Called by HomeSpan when HomeKit sends a new value.
    boolean update() override {
        bool newState = power->getNewVal<bool>();
        Serial.printf("[StatusToggle] State changed → %s\n", newState ? "ON" : "OFF");
        return true;  // return true to confirm the update to HomeKit
    }
};

// ─────────────────────────────────────────────
// setup / loop
// ─────────────────────────────────────────────

void setup() {
    Serial.begin(115200);
    delay(500);

    // HomeSpan initialization
    // Category::Switches tells the Home app what icon to show.
    homeSpan.setSketchVersion("1.0.0");
    homeSpan.enableOTA();                   // allow over-the-air firmware updates
    homeSpan.setStatusPin(2);              // onboard LED on most ESP32 dev boards
    homeSpan.setControlPin(0);             // BOOT button — hold 3s to enter pairing mode,
                                            //               hold 10s to factory reset
    homeSpan.setPairingCode(SETUP_CODE);

    homeSpan.begin(Category::Switches, DEVICE_NAME);

    // Single accessory: the status toggle
    new SpanAccessory();

        new Service::AccessoryInformation();
            new Characteristic::Name(DEVICE_NAME);
            new Characteristic::Manufacturer("DIY");
            new Characteristic::SerialNumber("ESP32-ST-001");
            new Characteristic::Model("StatusToggle v1.0");
            new Characteristic::FirmwareRevision("1.0.0");
            new Characteristic::Identify();

        new StatusToggle();
}

void loop() {
    homeSpan.poll();  // HomeSpan runs entirely from here
}
