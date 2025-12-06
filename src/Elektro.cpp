#include "Elektro.h"
#include "ConsoleIO.h"

#include <iostream>
#include <stdexcept>
#include <string>
#include <vector>

double Elektro::spannung(double strom, double widerstand) const {
    if (strom <= 0.0 || widerstand <= 0.0) {
        throw std::invalid_argument("Strom und Widerstand muessen groesser als 0 sein.");
    }

    return strom * widerstand;
}

double Elektro::strom(double spannung, double widerstand) const {
    if (spannung <= 0.0 || widerstand <= 0.0) {
        throw std::invalid_argument("Spannung und Widerstand muessen groesser als 0 sein.");
    }

    return spannung / widerstand;
}

double Elektro::widerstand(double spannung, double strom) const {
    if (spannung <= 0.0 || strom <= 0.0) {
        throw std::invalid_argument("Spannung und Strom muessen groesser als 0 sein.");
    }

    return spannung / strom;
}

double Elektro::leistung(double spannung, double strom) const {
    if (spannung <= 0.0 || strom <= 0.0) {
        throw std::invalid_argument("Spannung und Strom muessen groesser als 0 sein.");
    }

    return spannung * strom;
}

double Elektro::spannungAusLeistung(double leistungWert, double strom) const {
    if (leistungWert <= 0.0 || strom <= 0.0) {
        throw std::invalid_argument("Leistung und Strom muessen groesser als 0 sein.");
    }

    return leistungWert / strom;
}

double Elektro::stromAusLeistung(double leistungWert, double spannung) const {
    if (leistungWert <= 0.0 || spannung <= 0.0) {
        throw std::invalid_argument("Leistung und Spannung muessen groesser als 0 sein.");
    }

    return leistungWert / spannung;
}

double Elektro::spannungsteilerUnbelastet(double eingangsspannung, double widerstandOben, double widerstandUnten) const {
    if (eingangsspannung <= 0.0 || widerstandOben <= 0.0 || widerstandUnten <= 0.0) {
        throw std::invalid_argument("Alle Werte muessen groesser als 0 sein.");
    }

    double summe = widerstandOben + widerstandUnten;
    return eingangsspannung * (widerstandUnten / summe);
}

double Elektro::spannungsteilerBelastet(double eingangsspannung, double widerstandOben, double widerstandUnten, double lastwiderstand) const {
    if (eingangsspannung <= 0.0 || widerstandOben <= 0.0 || widerstandUnten <= 0.0 || lastwiderstand <= 0.0) {
        throw std::invalid_argument("Alle Werte muessen groesser als 0 sein.");
    }

    double parallel = (widerstandUnten * lastwiderstand) / (widerstandUnten + lastwiderstand);
    double summe = widerstandOben + parallel;
    return eingangsspannung * (parallel / summe);
}

double Elektro::trafoSekundaerSpannung(double primaerSpannung, double wicklungenPrimaer, double wicklungenSekundaer) const {
    if (primaerSpannung <= 0.0 || wicklungenPrimaer <= 0.0 || wicklungenSekundaer <= 0.0) {
        throw std::invalid_argument("Spannung und Windungszahlen muessen groesser als 0 sein.");
    }

    return primaerSpannung * (wicklungenSekundaer / wicklungenPrimaer);
}

double Elektro::trafoSekundaerStrom(double primaerStrom, double wicklungenPrimaer, double wicklungenSekundaer) const {
    if (primaerStrom <= 0.0 || wicklungenPrimaer <= 0.0 || wicklungenSekundaer <= 0.0) {
        throw std::invalid_argument("Strom und Windungszahlen muessen groesser als 0 sein.");
    }

    return primaerStrom * (wicklungenPrimaer / wicklungenSekundaer);
}

double Elektro::transistorKollektorstrom(double basisstrom, double stromverstaerkung) const {
    if (basisstrom <= 0.0 || stromverstaerkung <= 0.0) {
        throw std::invalid_argument("Basisstrom und Stromverstaerkung muessen groesser als 0 sein.");
    }

    return basisstrom * stromverstaerkung;
}

double Elektro::transistorBasestrom(double kollektorstrom, double stromverstaerkung) const {
    if (kollektorstrom <= 0.0 || stromverstaerkung <= 0.0) {
        throw std::invalid_argument("Kollektorstrom und Stromverstaerkung muessen groesser als 0 sein.");
    }

    return kollektorstrom / stromverstaerkung;
}

double Elektro::transistorBasiswiderstand(double versorgungsspannung, double basisstrom, double basisEmitterSpannung) const {
    if (versorgungsspannung <= 0.0 || basisstrom <= 0.0 || basisEmitterSpannung < 0.0) {
        throw std::invalid_argument("Versorgungsspannung und Basisstrom muessen groesser als 0 sein, Basis-Emitter-Spannung darf nicht negativ sein.");
    }
    if (versorgungsspannung <= basisEmitterSpannung) {
        throw std::invalid_argument("Versorgungsspannung muss groesser als Basis-Emitter-Spannung sein.");
    }

    double spannungsabfall = versorgungsspannung - basisEmitterSpannung;
    return spannungsabfall / basisstrom;
}

void Elektro::menu() {
    const std::vector<std::string> options = {
        "Spannung (U = R * I)",
        "Strom (I = U / R)",
        "Widerstand (R = U / I)",
        "Leistung (P = U * I)",
        "Spannung aus Leistung (U = P / I)",
        "Strom aus Leistung (I = P / U)",
        "Spannungsteiler (unbelastet)",
        "Spannungsteiler (belastet)",
        "Trafo Sekundaerspannung (U2)",
        "Trafo Sekundaerstrom (I2)",
        "Transistor Kollektorstrom (Ic)",
        "Transistor Basestrom (Ib)",
        "Transistor Basiswiderstand (Rb)",
        "Zurueck zum Hauptmenu"
    };

    bool keepRunning = true;
    while (keepRunning) {
        int selection = console::promptMenuSelection("Elektro-Menu", options);

        try {
            switch (selection) {
            case 1: {
                double stromWert = console::promptPositiveDouble("\nBitte geben Sie den Strom in Ampere (A) ein: ");
                double widerstandWert = console::promptPositiveDouble("Bitte geben Sie den Widerstand in Ohm ein: ");
                double spannungWert = spannung(stromWert, widerstandWert);
                console::printWithPrecision("Die Spannung betraegt", spannungWert, "V");
                break;
            }
            case 2: {
                double spannungWert = console::promptPositiveDouble("\nBitte geben Sie die Spannung in Volt (V) ein: ");
                double widerstandWert = console::promptPositiveDouble("Bitte geben Sie den Widerstand in Ohm ein: ");
                double stromWert = strom(spannungWert, widerstandWert);
                console::printWithPrecision("Der Strom betraegt", stromWert, "A");
                break;
            }
            case 3: {
                double spannungWert = console::promptPositiveDouble("\nBitte geben Sie die Spannung in Volt (V) ein: ");
                double stromWert = console::promptPositiveDouble("Bitte geben Sie den Strom in Ampere (A) ein: ");
                double widerstandWert = widerstand(spannungWert, stromWert);
                console::printWithPrecision("Der Widerstand betraegt", widerstandWert, "Ohm");
                break;
            }
            case 4: {
                double spannungWert = console::promptPositiveDouble("\nBitte geben Sie die Spannung in Volt (V) ein: ");
                double stromWert = console::promptPositiveDouble("Bitte geben Sie den Strom in Ampere (A) ein: ");
                double leistungWert = leistung(spannungWert, stromWert);
                console::printWithPrecision("Die Leistung betraegt", leistungWert, "W");
                break;
            }
            case 5: {
                double leistungWert = console::promptPositiveDouble("\nBitte geben Sie die Leistung in Watt (W) ein: ");
                double stromWert = console::promptPositiveDouble("Bitte geben Sie den Strom in Ampere (A) ein: ");
                double spannungWert = spannungAusLeistung(leistungWert, stromWert);
                console::printWithPrecision("Die Spannung betraegt", spannungWert, "V");
                break;
            }
            case 6: {
                double leistungWert = console::promptPositiveDouble("\nBitte geben Sie die Leistung in Watt (W) ein: ");
                double spannungWert = console::promptPositiveDouble("Bitte geben Sie die Spannung in Volt (V) ein: ");
                double stromWert = stromAusLeistung(leistungWert, spannungWert);
                console::printWithPrecision("Der Strom betraegt", stromWert, "A");
                break;
            }
            case 7: {
                double eingangsspannung = console::promptPositiveDouble("\nBitte geben Sie die Eingangsspannung in Volt (V) ein: ");
                double widerstandOben = console::promptPositiveDouble("Bitte geben Sie R1 (oben) in Ohm ein: ");
                double widerstandUnten = console::promptPositiveDouble("Bitte geben Sie R2 (unten) in Ohm ein: ");
                double spannungAus = spannungsteilerUnbelastet(eingangsspannung, widerstandOben, widerstandUnten);
                console::printWithPrecision("Die Ausgangsspannung betraegt", spannungAus, "V");
                break;
            }
            case 8: {
                double eingangsspannung = console::promptPositiveDouble("\nBitte geben Sie die Eingangsspannung in Volt (V) ein: ");
                double widerstandOben = console::promptPositiveDouble("Bitte geben Sie R1 (oben) in Ohm ein: ");
                double widerstandUnten = console::promptPositiveDouble("Bitte geben Sie R2 (unten) in Ohm ein: ");
                double lastwiderstand = console::promptPositiveDouble("Bitte geben Sie den Lastwiderstand in Ohm ein: ");
                double spannungAus = spannungsteilerBelastet(eingangsspannung, widerstandOben, widerstandUnten, lastwiderstand);
                console::printWithPrecision("Die belastete Ausgangsspannung betraegt", spannungAus, "V");
                break;
            }
            case 9: {
                double primaerSpannung = console::promptPositiveDouble("\nBitte geben Sie die Primaerspannung in Volt (V) ein: ");
                double wicklungenPrimaer = console::promptPositiveDouble("Bitte geben Sie die Zahl der Primaerwindungen an: ");
                double wicklungenSekundaer = console::promptPositiveDouble("Bitte geben Sie die Zahl der Sekundaerwindungen an: ");
                double sekundaerSpannung = trafoSekundaerSpannung(primaerSpannung, wicklungenPrimaer, wicklungenSekundaer);
                console::printWithPrecision("Die Sekundaerspannung betraegt", sekundaerSpannung, "V");
                break;
            }
            case 10: {
                double primaerStrom = console::promptPositiveDouble("\nBitte geben Sie den Primaerstrom in Ampere (A) ein: ");
                double wicklungenPrimaer = console::promptPositiveDouble("Bitte geben Sie die Zahl der Primaerwindungen an: ");
                double wicklungenSekundaer = console::promptPositiveDouble("Bitte geben Sie die Zahl der Sekundaerwindungen an: ");
                double sekundaerStrom = trafoSekundaerStrom(primaerStrom, wicklungenPrimaer, wicklungenSekundaer);
                console::printWithPrecision("Der Sekundaerstrom betraegt", sekundaerStrom, "A");
                break;
            }
            case 11: {
                double basisstrom = console::promptPositiveDouble("\nBitte geben Sie den Basisstrom in Ampere (A) ein: ");
                double stromverstaerkung = console::promptPositiveDouble("Bitte geben Sie die Stromverstaerkung (Beta) an: ");
                double kollektorstrom = transistorKollektorstrom(basisstrom, stromverstaerkung);
                console::printWithPrecision("Der Kollektorstrom betraegt", kollektorstrom, "A");
                break;
            }
            case 12: {
                double kollektorstrom = console::promptPositiveDouble("\nBitte geben Sie den Kollektorstrom in Ampere (A) ein: ");
                double stromverstaerkung = console::promptPositiveDouble("Bitte geben Sie die Stromverstaerkung (Beta) an: ");
                double basisstrom = transistorBasestrom(kollektorstrom, stromverstaerkung);
                console::printWithPrecision("Der Basestrom betraegt", basisstrom, "A");
                break;
            }
            case 13: {
                double versorgung = console::promptPositiveDouble("\nBitte geben Sie die Versorgungsspannung in Volt (V) ein: ");
                double basisstrom = console::promptPositiveDouble("Bitte geben Sie den gewuenschten Basisstrom in Ampere (A) ein: ");
                double basisEmitterSpannung = console::promptPositiveDouble("Bitte geben Sie die Basis-Emitter-Spannung in Volt (V) ein: ");
                double widerstand = transistorBasiswiderstand(versorgung, basisstrom, basisEmitterSpannung);
                console::printWithPrecision("Der Basiswiderstand betraegt", widerstand, "Ohm");
                break;
            }
            case 14:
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
