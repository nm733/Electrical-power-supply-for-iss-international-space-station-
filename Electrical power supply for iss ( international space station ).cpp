#include <iostream>
#include <string>
using namespace std;
 
// ============================================================
//  WHAT IS THIS PROGRAM?
//  This simulates the ISS (International Space Station) power
//  system. The station gets power from solar panels, stores it
//  in batteries, and distributes it to equipment on board.
//  During an eclipse (no sunlight), if the battery is low,
//  non-essential equipment gets turned off to save power.
// ============================================================
 
 
// ------------------------------------------------------------
//  BASE CLASS: Component
//  Every part of the ISS is a "Component".
//  All components have a name and can be on or off.
// ------------------------------------------------------------
class Component {
private:
    string name;
 
public:
    bool isWorking;
 
    // Constructor: sets the name when the component is created
    Component(string componentName) {
        name = componentName;
        isWorking = true; // everything starts on by default
    }
 
    // Getter: the only way to read the name from outside
    string getName() {
        return name;
    }
 
    // Every child class MUST define its own version of run()
    // This is left empty here on purpose (pure virtual)
    virtual void run() = 0;
};
 
 
// ------------------------------------------------------------
//  CHILD CLASS: SolarArray
//  The solar panels that generate power from sunlight.
// ------------------------------------------------------------
class SolarArray : public Component {
public:
    SolarArray(string componentName) : Component(componentName) {}
 
    void run() override {
        cout << "[SOLAR PANEL]  " << getName() << " is rotating to face the sun." << endl;
    }
};
 
 
// ------------------------------------------------------------
//  CHILD CLASS: Battery
//  Stores power when the sun is available,
//  and releases it during an eclipse.
// ------------------------------------------------------------
class Battery : public Component {
private:
    int chargeLevel; // battery percentage: 0 to 100
 
public:
    Battery(string componentName) : Component(componentName) {
        chargeLevel = 100; // starts fully charged
    }
 
    void run() override {
        cout << "[BATTERY]      " << getName() << " charge level: " << chargeLevel << "%" << endl;
    }
 
    void setCharge(int level) {
        chargeLevel = level;
    }
 
    int getCharge() {
        return chargeLevel;
    }
};
 
 
// ------------------------------------------------------------
//  CHILD CLASS: StationEquipment
//  Any device on the station: life support, labs, lights, etc.
//  Life support = cannot be turned off no matter what.
//  Non-essential = can be turned off to save power.
// ------------------------------------------------------------
class StationEquipment : public Component {
public:
    bool isLifeSupport; // true = critical, false = can be shed
 
    StationEquipment(string componentName, bool essential) : Component(componentName) {
        isLifeSupport = essential;
    }
 
    void run() override {
        if (isWorking) {
            cout << "[EQUIPMENT]    " << getName() << " is ON and receiving power." << endl;
        } else {
            cout << "[EQUIPMENT]    " << getName() << " has been turned OFF to save power." << endl;
        }
    }
};
 
 
// ------------------------------------------------------------
//  CONTROLLER CLASS: ISS_Brain
//  This is the decision-making system of the station.
//  It checks the power situation and decides what to turn off.
// ------------------------------------------------------------
class ISS_Brain {
public:
    void survivalCheck(StationEquipment* equipment, bool sunIsVisible, int batteryCharge) {
 
        // If we are in eclipse AND battery is critically low...
        if (sunIsVisible == false && batteryCharge < 30) {
 
            // ...turn off non-essential equipment to save power
            if (equipment->isLifeSupport == false) {
                equipment->isWorking = false;
            }
 
        } else {
            // Power is fine, everything can stay on
            equipment->isWorking = true;
        }
 
        // Report the current status of this equipment
        equipment->run();
    }
};

// ------------------------------------------------------------
//  MAIN: Where the simulation runs
//  The user enters the current situation (eclipse? battery %?)
//  and the system decides what to do.
// ------------------------------------------------------------
int main() {
 
    // --- STEP 1: Set up the station components ---
    SolarArray solarPanel("Solar Wing Alpha");
    Battery    mainBattery("Main Li-Ion Battery Bank");
 
    StationEquipment oxygenSystem ("Oxygen Scrubber",    true);  // life support
    StationEquipment co2Scrubber  ("CO2 Scrubber",       true);  // life support
    StationEquipment plantLab     ("Plant Growth Lab",   false); // non-essential
    StationEquipment cabinLights  ("Cabin Lights",       false); // non-essential
 
    ISS_Brain missionControl;
 
    // --- STEP 2: Ask the user for the current situation ---
    cout << "========================================" << endl;
    cout << "   ISS POWER MANAGEMENT SIMULATOR" << endl;
    cout << "========================================" << endl;
    cout << endl;
 
    // Is the station in sunlight or eclipse?
    int sunChoice;
    cout << "Is the station currently in sunlight?" << endl;
    cout << "  Enter 1 for YES (sunlight)" << endl;
    cout << "  Enter 0 for NO  (eclipse)" << endl;
    cout << "Your choice: ";
    cin >> sunChoice;
    bool sunIsVisible = (sunChoice == 1);
    cout << endl;
 
    // What is the battery level?
    int batteryCharge;
    cout << "What is the current battery charge level? (0 to 100)" << endl;
    cout << "Your input: ";
    cin >> batteryCharge;
    cout << endl;
 
    // Keep battery level within valid range
    if (batteryCharge < 0)   batteryCharge = 0;
    if (batteryCharge > 100) batteryCharge = 100;
 
    // Update the battery with the user's value
    mainBattery.setCharge(batteryCharge);
 
    // --- STEP 3: Show current station status ---
    cout << "========================================" << endl;
    cout << "   CURRENT STATION STATUS" << endl;
    cout << "========================================" << endl;
 
    if (sunIsVisible) {
        cout << "[SITUATION]    Station is in SUNLIGHT. Solar panels active." << endl;
    } else {
        cout << "[SITUATION]    Station is in ECLIPSE. Running on battery only." << endl;
    }
 
    solarPanel.run();
    mainBattery.run();
    cout << endl;
 
    // --- STEP 4: Run the survival check on all equipment ---
    cout << "========================================" << endl;
    cout << "   POWER DISTRIBUTION REPORT" << endl;
    cout << "========================================" << endl;
 
    missionControl.survivalCheck(&oxygenSystem, sunIsVisible, mainBattery.getCharge());
    missionControl.survivalCheck(&co2Scrubber,  sunIsVisible, mainBattery.getCharge());
    missionControl.survivalCheck(&plantLab,     sunIsVisible, mainBattery.getCharge());
    missionControl.survivalCheck(&cabinLights,  sunIsVisible, mainBattery.getCharge());
 
    // --- STEP 5: Final summary ---
    cout << endl;
    cout << "========================================" << endl;
    if (!sunIsVisible && batteryCharge < 30) {
        cout << "   WARNING: LOW POWER MODE ACTIVATED" << endl;
        cout << "   Non-essential systems have been shut down." << endl;
    } else {
        cout << "   ALL SYSTEMS NOMINAL" << endl;
        cout << "   Power levels are sufficient." << endl;
    }
    cout << "========================================" << endl;
 
    return 0;
}