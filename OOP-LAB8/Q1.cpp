#include <iostream>
using namespace std;
class SecuritySystem;
class MaintenanceTool;
class DeviceManagement {
protected:
    string deviceId;
    string deviceType;
    double powerRating;
    bool status;
public:
    DeviceManagement(string id, string type, double power) {
        deviceId = id;
        deviceType = type;
        powerRating = power;
        status = false;
    }
    virtual void turnOn() {
        status = true;
        cout << deviceType << " [ID: " << deviceId << "] turned ON." << endl;
    }
    virtual void turnOff() {
        status = false;
        cout << deviceType << " [ID: " << deviceId << "] turned OFF." << endl;
    }
    virtual double calculatePowerUsage(int hours) = 0;
    string getType() {
        return deviceType;
    }
};
class Light : public DeviceManagement {
public:
    Light(string id, double power)
        : DeviceManagement(id, "LED Light", power) {}

    double calculatePowerUsage(int hours) override {
        return powerRating * hours;
    }
};
class Fan : public DeviceManagement {
    int speedFactor;
public:
    Fan(string id, double power, int speed)
        : DeviceManagement(id, "Ceiling Fan", power), speedFactor(speed) {}

    void turnOn() override {
        status = true;
        cout << deviceType << " [ID: " << deviceId
             << "] turned ON at Speed " << speedFactor << "." << endl;
    }

    double calculatePowerUsage(int hours) override {
        return powerRating * hours * speedFactor;
    }
};

class AirConditioner : public DeviceManagement {
    double currentTemp;
    double desiredTemp;

public:
    AirConditioner(string id, double power, double desired)
        : DeviceManagement(id, "Split AC", power) {
        currentTemp = 30;
        desiredTemp = desired;
    }

    void turnOn() override {
        status = true;
        cout << deviceType << " [ID: " << deviceId
             << "] turned ON. Cooling to " << desiredTemp << "°C." << endl;
    }

    double calculatePowerUsage(int hours) override {
        return powerRating * hours *
               (1 - (currentTemp - desiredTemp) / 100.0);
    }
};
class SecuritySystem : public DeviceManagement {
public:
    SecuritySystem(string id, double power)
        : DeviceManagement(id, "Home Alarm", power) {}
    void turnOn() override {
        status = true;
        cout << deviceType << " [ID: " << deviceId << "] activated." << endl;
    }
    void turnOff() override {
        cout << "Authorization required to turn OFF Security System!" << endl;
    }

    double calculatePowerUsage(int hours) override {
        cout << "(Includes security checks)" << endl;
        return powerRating * hours;
    }

    friend void accessSecurityLogs(string role, SecuritySystem &s);
    friend class MaintenanceTool;
};

void accessSecurityLogs(string role, SecuritySystem &s) {
    if (role == "Maintenance Staff") {
        cout << "- Intrusion Detected at 3:00 AM" << endl;
        cout << "- System Reset Required" << endl;
    } else {
        cout << "Access Denied!" << endl;
    }
}

class MaintenanceTool {
public:
    void resetSystem(SecuritySystem &s) {
        cout << "Security system reset successfully." << endl;
    }
};
class UserManagement {
    string userId;
    string userRole;
    int accessLevel;

public:
    UserManagement(string id, string role, int level) {
        userId = id;
        userRole = role;
        accessLevel = level;
    }

    void viewAccessibleDevices(DeviceManagement* d1,
                               DeviceManagement* d2,
                               DeviceManagement* d3,
                               DeviceManagement* d4) {
        cout << "User: " << userId << " - Accessible Devices:" << endl;

        if (d1->getType() != "Home Alarm") cout << "- " << d1->getType() << endl;
        if (d2->getType() != "Home Alarm") cout << "- " << d2->getType() << endl;
        if (d3->getType() != "Home Alarm") cout << "- " << d3->getType() << endl;
        if (d4->getType() != "Home Alarm") cout << "- " << d4->getType() << endl;
    }

    void accessLogs(SecuritySystem &s) {
        cout << "User: " << userId << " - Security Logs Accessed:" << endl;
        accessSecurityLogs(userRole, s);
    }
};
int main() {
    UserManagement user1("U001", "Regular User", 1);
    UserManagement user2("U002", "Maintenance Staff", 2);
    Light light1("L001", 10);
    Fan fan1("F001", 75, 1);
    AirConditioner ac1("AC001", 1500, 25);
    SecuritySystem secSys1("S001", 100);
    light1.turnOn();
    fan1.turnOn();
    ac1.turnOn();
    secSys1.turnOn();
    cout << "\nPower Consumption:" << endl;
    cout << "LED Light: " << light1.calculatePowerUsage(5) << " Watts" << endl;
    cout << "Ceiling Fan: " << fan1.calculatePowerUsage(3) << " Watts" << endl;
    cout << "Split AC: " << ac1.calculatePowerUsage(6) << " Watts" << endl;
    cout << "Security System: " << secSys1.calculatePowerUsage(24) << " Watts" << endl;
    cout << endl;
    user1.viewAccessibleDevices(&light1, &fan1, &ac1, &secSys1);
    cout << endl;
    user2.accessLogs(secSys1);

    return 0;
}
