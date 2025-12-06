#include "Motor.h"
#include "ConsoleIO.h"

#include <cmath>
#include <cstdint>
#include <iostream>
#include <stdexcept>
#include <string>
#include <vector>

namespace {
constexpr double kPi = 3.14159265358979323846;
}

double Motor::hubBohrungsVerhaeltnis(double hub, double bohrung) const {
    if (hub <= 0.0 || bohrung <= 0.0) {
        throw std::invalid_argument("Hub und Bohrung muessen groesser als 0 sein.");
    }

    return hub / bohrung;
}

double Motor::kolbenflaeche(double bohrung) const {
    if (bohrung <= 0.0) {
        throw std::invalid_argument("Bohrung muss groesser als 0 sein.");
    }

    double radius = bohrung / 2.0;
    return kPi * radius * radius;
}

double Motor::hubraum(double bohrung, double hub, std::uint16_t zylinder) const {
    if (bohrung <= 0.0 || hub <= 0.0 || zylinder == 0) {
        throw std::invalid_argument("Bohrung, Hub und Zylinderanzahl muessen groesser als 0 sein.");
    }

    double kolben = kolbenflaeche(bohrung);
    return (kolben * hub * static_cast<double>(zylinder)) / 1000.0;
}

double Motor::bohrung(double hubraumWert, double hub, std::uint16_t zylinder) const {
    if (hubraumWert <= 0.0 || hub <= 0.0 || zylinder == 0) {
        throw std::invalid_argument("Hubraum, Hub und Zylinderanzahl muessen groesser als 0 sein.");
    }

    double numerator = 4.0 * hubraumWert * 1000.0;
    double denominator = kPi * hub * static_cast<double>(zylinder);
    return std::sqrt(numerator / denominator);
}

double Motor::hub(double hubraumWert, double bohrung, std::uint16_t zylinder) const {
    if (hubraumWert <= 0.0 || bohrung <= 0.0 || zylinder == 0) {
        throw std::invalid_argument("Hubraum, Bohrung und Zylinderanzahl muessen groesser als 0 sein.");
    }

    double denominator = kPi * bohrung * bohrung * static_cast<double>(zylinder);
    return (4.0 * 1000.0 * hubraumWert) / denominator;
}

double Motor::hubAusVerhaeltnis(double verhaeltnis, double bohrung) const {
    if (verhaeltnis <= 0.0) {
        throw std::invalid_argument("Verhaeltnis muss groesser als 0 sein.");
    }
    if (bohrung <= 0.0) {
        throw std::invalid_argument("Bohrung muss groesser als 0 sein.");
    }

    return verhaeltnis * bohrung;
}

double Motor::bohrungAusVerhaeltnis(double verhaeltnis, double hub) const {
    if (verhaeltnis <= 0.0) {
        throw std::invalid_argument("Verhaeltnis muss groesser als 0 sein.");
    }
    if (hub <= 0.0) {
        throw std::invalid_argument("Hub muss groesser als 0 sein.");
    }

    return hub / verhaeltnis;
}

void Motor::motorMenu() {
    const std::vector<std::string> options = {
        "Hub/Bohrungs-Verhaeltnis",
        "Hub aus Verhaeltnis",
        "Bohrung aus Verhaeltnis",
        "Hubraum",
        "Bohrung",
        "Hub",
        "Zurueck zum Hauptmenu"
    };

    bool keepRunning = true;
    while (keepRunning) {
        int selection = console::promptMenuSelection("Motor-Menu", options);

        try {
            switch (selection) {
            case 1: {
                double bohrungWert = console::promptPositiveDouble("\nBitte geben Sie die Bohrung in mm ein: ");
                double hubWert = console::promptPositiveDouble("Bitte geben Sie den Hub in mm ein: ");
                double verhaeltnis = hubBohrungsVerhaeltnis(hubWert, bohrungWert);
                console::printWithPrecision("Das Hub/Bohrungs-Verhaeltnis betraegt", verhaeltnis, "");
                break;
            }
            case 2: {
                double verhaeltnis = console::promptPositiveDouble("\nBitte geben Sie das Hub/Bohrungs-Verhaeltnis ein: ");
                double bohrungWert = console::promptPositiveDouble("Bitte geben Sie die Bohrung in mm ein: ");
                double hubWert = hubAusVerhaeltnis(verhaeltnis, bohrungWert);
                console::printWithPrecision("Der Hub betraegt", hubWert, "mm");
                break;
            }
            case 3: {
                double verhaeltnis = console::promptPositiveDouble("\nBitte geben Sie das Hub/Bohrungs-Verhaeltnis ein: ");
                double hubWert = console::promptPositiveDouble("Bitte geben Sie den Hub in mm ein: ");
                double bohrungWert = bohrungAusVerhaeltnis(verhaeltnis, hubWert);
                console::printWithPrecision("Die Bohrung betraegt", bohrungWert, "mm");
                break;
            }
            case 4: {
                double bohrungWert = console::promptPositiveDouble("\nBitte geben Sie die Bohrung in mm ein: ");
                double hubWert = console::promptPositiveDouble("Bitte geben Sie den Hub in mm ein: ");
                std::uint16_t zylinder = console::promptPositiveUint16("Bitte geben Sie die Zylinderanzahl ein: ");
                double hubraumWert = hubraum(bohrungWert, hubWert, zylinder);
                console::printWithPrecision("Der Hubraum betraegt", hubraumWert, "cm^3");
                break;
            }
            case 5: {
                double hubraumWert = console::promptPositiveDouble("\nBitte geben Sie den Hubraum in cm^3 ein: ");
                double hubWert = console::promptPositiveDouble("Bitte geben Sie den Hub in mm ein: ");
                std::uint16_t zylinder = console::promptPositiveUint16("Bitte geben Sie die Zylinderanzahl ein: ");
                double bohrungWert = bohrung(hubraumWert, hubWert, zylinder);
                console::printWithPrecision("Die Bohrung betraegt", bohrungWert, "mm");
                break;
            }
            case 6: {
                double hubraumWert = console::promptPositiveDouble("\nBitte geben Sie den Hubraum in cm^3 ein: ");
                double bohrungWert = console::promptPositiveDouble("Bitte geben Sie die Bohrung in mm ein: ");
                std::uint16_t zylinder = console::promptPositiveUint16("Bitte geben Sie die Zylinderanzahl ein: ");
                double hubWert = hub(hubraumWert, bohrungWert, zylinder);
                console::printWithPrecision("Der Hub betraegt", hubWert, "mm");
                break;
            }
            case 7:
                keepRunning = false;
                break;
            default:
                std::cout << "Ungueltige Auswahl!\n";
                break;
            }
        } catch (const std::invalid_argument& error) {
            std::cout << "Fehler: " << error.what() << "\n";
        }
    }
}
