#include "Bremsen.h"
#include "ConsoleIO.h"

#include <cmath>
#include <cstdint>
#include <iostream>
#include <stdexcept>
#include <string>
#include <vector>

namespace {
constexpr double kPi = 3.14159265358979323846;
constexpr double kBarToPa = 100000.0;
constexpr double kMmToM = 0.001;

double kreisflaeche(double durchmesserMm) {
    if (durchmesserMm <= 0.0) {
        throw std::invalid_argument("Durchmesser muss groesser als 0 sein.");
    }

    double radius = (durchmesserMm * kMmToM) / 2.0;
    return kPi * radius * radius;
}
}

double Bremsen::kolbenkraft(double druckBar, double kolbenDurchmesserMm, std::uint16_t kolbenAnzahl) const {
    if (druckBar <= 0.0) {
        throw std::invalid_argument("Druck muss groesser als 0 sein.");
    }
    if (kolbenDurchmesserMm <= 0.0) {
        throw std::invalid_argument("Kolbendurchmesser muss groesser als 0 sein.");
    }
    if (kolbenAnzahl == 0) {
        throw std::invalid_argument("Kolbenanzahl muss groesser als 0 sein.");
    }

    double druckPa = druckBar * kBarToPa;
    double flaeche = kreisflaeche(kolbenDurchmesserMm);
    return druckPa * flaeche * static_cast<double>(kolbenAnzahl);
}

double Bremsen::druckFuerKlemmkraft(double klemmkraft, double kolbenDurchmesserMm, std::uint16_t kolbenAnzahl) const {
    if (klemmkraft <= 0.0) {
        throw std::invalid_argument("Klemmkraft muss groesser als 0 sein.");
    }
    if (kolbenDurchmesserMm <= 0.0) {
        throw std::invalid_argument("Kolbendurchmesser muss groesser als 0 sein.");
    }
    if (kolbenAnzahl == 0) {
        throw std::invalid_argument("Kolbenanzahl muss groesser als 0 sein.");
    }

    double flaeche = kreisflaeche(kolbenDurchmesserMm);
    double druckPa = klemmkraft / (flaeche * static_cast<double>(kolbenAnzahl));
    return druckPa / kBarToPa;
}

double Bremsen::kolbenDurchmesserFuerKlemmkraft(double klemmkraft, double druckBar, std::uint16_t kolbenAnzahl) const {
    if (klemmkraft <= 0.0) {
        throw std::invalid_argument("Klemmkraft muss groesser als 0 sein.");
    }
    if (druckBar <= 0.0) {
        throw std::invalid_argument("Druck muss groesser als 0 sein.");
    }
    if (kolbenAnzahl == 0) {
        throw std::invalid_argument("Kolbenanzahl muss groesser als 0 sein.");
    }

    double druckPa = druckBar * kBarToPa;
    double flaeche = klemmkraft / (druckPa * static_cast<double>(kolbenAnzahl));
    if (flaeche <= 0.0) {
        throw std::invalid_argument("Eingaben fuehren zu ungueltiger Kolbenflaeche.");
    }

    double radius = std::sqrt(flaeche / kPi);
    return (radius * 2.0) / kMmToM;
}

double Bremsen::bremsmomentScheibe(double klemmkraft, double reibwert, double effektiverRadiusMm) const {
    if (klemmkraft <= 0.0) {
        throw std::invalid_argument("Klemmkraft muss groesser als 0 sein.");
    }
    if (reibwert <= 0.0 || reibwert > 2.0) {
        throw std::invalid_argument("Reibwert muss zwischen 0 und 2 liegen.");
    }
    if (effektiverRadiusMm <= 0.0) {
        throw std::invalid_argument("Effektiver Radius muss groesser als 0 sein.");
    }

    double radius = effektiverRadiusMm * kMmToM;
    return klemmkraft * reibwert * radius;
}

double Bremsen::klemmkraftFuerMoment(double moment, double reibwert, double effektiverRadiusMm) const {
    if (moment <= 0.0) {
        throw std::invalid_argument("Bremsmoment muss groesser als 0 sein.");
    }
    if (reibwert <= 0.0 || reibwert > 2.0) {
        throw std::invalid_argument("Reibwert muss zwischen 0 und 2 liegen.");
    }
    if (effektiverRadiusMm <= 0.0) {
        throw std::invalid_argument("Effektiver Radius muss groesser als 0 sein.");
    }

    double radius = effektiverRadiusMm * kMmToM;
    return moment / (reibwert * radius);
}

double Bremsen::reibwertFuerMoment(double moment, double klemmkraft, double effektiverRadiusMm) const {
    if (moment <= 0.0) {
        throw std::invalid_argument("Bremsmoment muss groesser als 0 sein.");
    }
    if (klemmkraft <= 0.0) {
        throw std::invalid_argument("Klemmkraft muss groesser als 0 sein.");
    }
    if (effektiverRadiusMm <= 0.0) {
        throw std::invalid_argument("Effektiver Radius muss groesser als 0 sein.");
    }

    double radius = effektiverRadiusMm * kMmToM;
    double reibwert = moment / (klemmkraft * radius);
    if (reibwert <= 0.0 || reibwert > 2.0) {
        throw std::invalid_argument("Berechneter Reibwert liegt ausserhalb des erlaubten Bereichs (0 < mu <= 2).");
    }
    return reibwert;
}

double Bremsen::radiusFuerMoment(double moment, double klemmkraft, double reibwert) const {
    if (moment <= 0.0) {
        throw std::invalid_argument("Bremsmoment muss groesser als 0 sein.");
    }
    if (klemmkraft <= 0.0) {
        throw std::invalid_argument("Klemmkraft muss groesser als 0 sein.");
    }
    if (reibwert <= 0.0 || reibwert > 2.0) {
        throw std::invalid_argument("Reibwert muss zwischen 0 und 2 liegen.");
    }

    double radius = moment / (klemmkraft * reibwert);
    return radius / kMmToM;
}

double Bremsen::druckAusPedalkraft(double pedalkraft, double pedalUebersetzung, double hbzDurchmesserMm, double verstaerkung) const {
    if (pedalkraft <= 0.0) {
        throw std::invalid_argument("Pedalkraft muss groesser als 0 sein.");
    }
    if (pedalUebersetzung <= 0.0) {
        throw std::invalid_argument("Pedaluebersetzung muss groesser als 0 sein.");
    }
    if (hbzDurchmesserMm <= 0.0) {
        throw std::invalid_argument("HBZ-Durchmesser muss groesser als 0 sein.");
    }
    if (verstaerkung <= 0.0) {
        throw std::invalid_argument("Verstaerkung muss groesser als 0 sein.");
    }

    double flaeche = kreisflaeche(hbzDurchmesserMm);
    double kraftAmHbz = pedalkraft * pedalUebersetzung * verstaerkung;
    double druckPa = kraftAmHbz / flaeche;
    return druckPa / kBarToPa;
}

double Bremsen::pedalkraftFuerDruck(double zielDruckBar, double pedalUebersetzung, double hbzDurchmesserMm, double verstaerkung) const {
    if (zielDruckBar <= 0.0) {
        throw std::invalid_argument("Zieldruck muss groesser als 0 sein.");
    }
    if (pedalUebersetzung <= 0.0) {
        throw std::invalid_argument("Pedaluebersetzung muss groesser als 0 sein.");
    }
    if (hbzDurchmesserMm <= 0.0) {
        throw std::invalid_argument("HBZ-Durchmesser muss groesser als 0 sein.");
    }
    if (verstaerkung <= 0.0) {
        throw std::invalid_argument("Verstaerkung muss groesser als 0 sein.");
    }

    double flaeche = kreisflaeche(hbzDurchmesserMm);
    double druckPa = zielDruckBar * kBarToPa;
    double kraftAmHbz = druckPa * flaeche;
    double verhaeltnis = pedalUebersetzung * verstaerkung;
    if (verhaeltnis <= 0.0) {
        throw std::invalid_argument("Gesamtuebersetzung muss groesser als 0 sein.");
    }
    return kraftAmHbz / verhaeltnis;
}

double Bremsen::pedalUebersetzungFuerDruck(double zielDruckBar, double pedalkraft, double hbzDurchmesserMm, double verstaerkung) const {
    if (zielDruckBar <= 0.0) {
        throw std::invalid_argument("Zieldruck muss groesser als 0 sein.");
    }
    if (pedalkraft <= 0.0) {
        throw std::invalid_argument("Pedalkraft muss groesser als 0 sein.");
    }
    if (hbzDurchmesserMm <= 0.0) {
        throw std::invalid_argument("HBZ-Durchmesser muss groesser als 0 sein.");
    }
    if (verstaerkung <= 0.0) {
        throw std::invalid_argument("Verstaerkung muss groesser als 0 sein.");
    }

    double flaeche = kreisflaeche(hbzDurchmesserMm);
    double druckPa = zielDruckBar * kBarToPa;
    double kraftAmHbz = druckPa * flaeche;
    return kraftAmHbz / (pedalkraft * verstaerkung);
}

double Bremsen::verstaerkungFuerDruck(double zielDruckBar, double pedalkraft, double pedalUebersetzung, double hbzDurchmesserMm) const {
    if (zielDruckBar <= 0.0) {
        throw std::invalid_argument("Zieldruck muss groesser als 0 sein.");
    }
    if (pedalkraft <= 0.0) {
        throw std::invalid_argument("Pedalkraft muss groesser als 0 sein.");
    }
    if (pedalUebersetzung <= 0.0) {
        throw std::invalid_argument("Pedaluebersetzung muss groesser als 0 sein.");
    }
    if (hbzDurchmesserMm <= 0.0) {
        throw std::invalid_argument("HBZ-Durchmesser muss groesser als 0 sein.");
    }

    double flaeche = kreisflaeche(hbzDurchmesserMm);
    double druckPa = zielDruckBar * kBarToPa;
    double kraftAmHbz = druckPa * flaeche;
    return kraftAmHbz / (pedalkraft * pedalUebersetzung);
}

double Bremsen::hbzDurchmesserFuerDruck(double zielDruckBar, double pedalkraft, double pedalUebersetzung, double verstaerkung) const {
    if (zielDruckBar <= 0.0) {
        throw std::invalid_argument("Zieldruck muss groesser als 0 sein.");
    }
    if (pedalkraft <= 0.0) {
        throw std::invalid_argument("Pedalkraft muss groesser als 0 sein.");
    }
    if (pedalUebersetzung <= 0.0) {
        throw std::invalid_argument("Pedaluebersetzung muss groesser als 0 sein.");
    }
    if (verstaerkung <= 0.0) {
        throw std::invalid_argument("Verstaerkung muss groesser als 0 sein.");
    }

    double druckPa = zielDruckBar * kBarToPa;
    double kraftAmHbz = pedalkraft * pedalUebersetzung * verstaerkung;
    double flaeche = kraftAmHbz / druckPa;
    if (flaeche <= 0.0) {
        throw std::invalid_argument("Eingaben fuehren zu ungueltiger HBZ-Flaeche.");
    }

    double radius = std::sqrt(flaeche / kPi);
    return (radius * 2.0) / kMmToM;
}

void Bremsen::menu() {
    const std::vector<std::string> options = {
        "Klemmkraft aus Hydraulikdruck",
        "Bremsdruck fuer Zielklemmkraft",
        "Kolbendurchmesser fuer Zielklemmkraft",
        "Bremsmoment (Scheibenbremse)",
        "Klemmkraft fuer Bremsmoment",
        "Reibwert fuer Bremsmoment",
        "Scheibenradius fuer Bremsmoment",
        "Hydraulikdruck aus Pedalkraft (mit BKV)",
        "Pedalkraft fuer Zielbremsdruck",
        "Pedaluebersetzung fuer Zielbremsdruck",
        "Bremskraftverstaerker-Verhaeltnis fuer Zielbremsdruck",
        "HBZ-Durchmesser fuer Zielbremsdruck",
        "Zurueck zum Hauptmenu"
    };

    bool keepRunning = true;
    while (keepRunning) {
        int selection = console::promptMenuSelection("Bremsen-Menu", options);

        try {
            switch (selection) {
            case 1: {
                double druckBar = console::promptPositiveDouble("\nBremsdruck in bar: ");
                double kolbenDurchmesser = console::promptPositiveDouble("Kolbendurchmesser in mm: ");
                std::uint16_t kolbenAnzahl = console::promptPositiveUint16("Kolbenanzahl pro Bremse: ");
                double klemmkraft = kolbenkraft(druckBar, kolbenDurchmesser, kolbenAnzahl);
                console::printWithPrecision("Die Klemmkraft betraegt", klemmkraft, "N");
                break;
            }
            case 2: {
                double klemmkraft = console::promptPositiveDouble("\nZiel-Klemmkraft in Newton (N): ");
                double kolbenDurchmesser = console::promptPositiveDouble("Kolbendurchmesser in mm: ");
                std::uint16_t kolbenAnzahl = console::promptPositiveUint16("Kolbenanzahl pro Bremse: ");
                double druck = druckFuerKlemmkraft(klemmkraft, kolbenDurchmesser, kolbenAnzahl);
                console::printWithPrecision("Der erforderliche Hydraulikdruck betraegt", druck, "bar");
                break;
            }
            case 3: {
                double klemmkraft = console::promptPositiveDouble("\nZiel-Klemmkraft in Newton (N): ");
                double druckBar = console::promptPositiveDouble("Bremsdruck in bar: ");
                std::uint16_t kolbenAnzahl = console::promptPositiveUint16("Kolbenanzahl pro Bremse: ");
                double durchmesser = kolbenDurchmesserFuerKlemmkraft(klemmkraft, druckBar, kolbenAnzahl);
                console::printWithPrecision("Der erforderliche Kolbendurchmesser betraegt", durchmesser, "mm");
                break;
            }
            case 4: {
                double klemmkraft = console::promptPositiveDouble("\nKlemmkraft in Newton (N): ");
                double reibwert = console::promptPositiveDouble("Reibwert Belag/Scheibe: ");
                double effektiverRadius = console::promptPositiveDouble("Effektiver Scheibenradius in mm: ");
                double moment = bremsmomentScheibe(klemmkraft, reibwert, effektiverRadius);
                console::printWithPrecision("Das Bremsmoment betraegt", moment, "Nm");
                break;
            }
            case 5: {
                double moment = console::promptPositiveDouble("\nBremsmoment in Newtonmeter (Nm): ");
                double reibwert = console::promptPositiveDouble("Reibwert Belag/Scheibe: ");
                double effektiverRadius = console::promptPositiveDouble("Effektiver Scheibenradius in mm: ");
                double klemmkraft = klemmkraftFuerMoment(moment, reibwert, effektiverRadius);
                console::printWithPrecision("Die erforderliche Klemmkraft betraegt", klemmkraft, "N");
                break;
            }
            case 6: {
                double moment = console::promptPositiveDouble("\nBremsmoment in Newtonmeter (Nm): ");
                double klemmkraft = console::promptPositiveDouble("Klemmkraft in Newton (N): ");
                double effektiverRadius = console::promptPositiveDouble("Effektiver Scheibenradius in mm: ");
                double reibwert = reibwertFuerMoment(moment, klemmkraft, effektiverRadius);
                console::printWithPrecision("Der erforderliche Reibwert betraegt", reibwert, "");
                break;
            }
            case 7: {
                double moment = console::promptPositiveDouble("\nBremsmoment in Newtonmeter (Nm): ");
                double klemmkraft = console::promptPositiveDouble("Klemmkraft in Newton (N): ");
                double reibwert = console::promptPositiveDouble("Reibwert Belag/Scheibe: ");
                double radius = radiusFuerMoment(moment, klemmkraft, reibwert);
                console::printWithPrecision("Der erforderliche Scheibenradius betraegt", radius, "mm");
                break;
            }
            case 8: {
                double pedalkraft = console::promptPositiveDouble("\nPedalkraft in Newton (N): ");
                double pedalUebersetzung = console::promptPositiveDouble("Pedaluebersetzung (Hebelverhaeltnis): ");
                double hbzDurchmesser = console::promptPositiveDouble("HBZ-Durchmesser in mm: ");
                double verstaerkung = console::promptPositiveDouble("Bremskraftverstaerker-Verhaeltnis: ");
                double druck = druckAusPedalkraft(pedalkraft, pedalUebersetzung, hbzDurchmesser, verstaerkung);
                console::printWithPrecision("Der erzeugte Hydraulikdruck betraegt", druck, "bar");
                break;
            }
            case 9: {
                double zielDruck = console::promptPositiveDouble("\nZiel-Bremsdruck in bar: ");
                double pedalUebersetzung = console::promptPositiveDouble("Pedaluebersetzung (Hebelverhaeltnis): ");
                double hbzDurchmesser = console::promptPositiveDouble("HBZ-Durchmesser in mm: ");
                double verstaerkung = console::promptPositiveDouble("Bremskraftverstaerker-Verhaeltnis: ");
                double pedalkraft = pedalkraftFuerDruck(zielDruck, pedalUebersetzung, hbzDurchmesser, verstaerkung);
                console::printWithPrecision("Die erforderliche Pedalkraft betraegt", pedalkraft, "N");
                break;
            }
            case 10: {
                double zielDruck = console::promptPositiveDouble("\nZiel-Bremsdruck in bar: ");
                double pedalkraft = console::promptPositiveDouble("Pedalkraft in Newton (N): ");
                double hbzDurchmesser = console::promptPositiveDouble("HBZ-Durchmesser in mm: ");
                double verstaerkung = console::promptPositiveDouble("Bremskraftverstaerker-Verhaeltnis: ");
                double uebersetzung = pedalUebersetzungFuerDruck(zielDruck, pedalkraft, hbzDurchmesser, verstaerkung);
                console::printWithPrecision("Die erforderliche Pedaluebersetzung betraegt", uebersetzung, "");
                break;
            }
            case 11: {
                double zielDruck = console::promptPositiveDouble("\nZiel-Bremsdruck in bar: ");
                double pedalkraft = console::promptPositiveDouble("Pedalkraft in Newton (N): ");
                double pedalUebersetzung = console::promptPositiveDouble("Pedaluebersetzung (Hebelverhaeltnis): ");
                double hbzDurchmesser = console::promptPositiveDouble("HBZ-Durchmesser in mm: ");
                double verstaerkung = verstaerkungFuerDruck(zielDruck, pedalkraft, pedalUebersetzung, hbzDurchmesser);
                console::printWithPrecision("Das erforderliche Bremskraftverstaerker-Verhaeltnis betraegt", verstaerkung, "");
                break;
            }
            case 12: {
                double zielDruck = console::promptPositiveDouble("\nZiel-Bremsdruck in bar: ");
                double pedalkraft = console::promptPositiveDouble("Pedalkraft in Newton (N): ");
                double pedalUebersetzung = console::promptPositiveDouble("Pedaluebersetzung (Hebelverhaeltnis): ");
                double verstaerkung = console::promptPositiveDouble("Bremskraftverstaerker-Verhaeltnis: ");
                double durchmesser = hbzDurchmesserFuerDruck(zielDruck, pedalkraft, pedalUebersetzung, verstaerkung);
                console::printWithPrecision("Der erforderliche HBZ-Durchmesser betraegt", durchmesser, "mm");
                break;
            }
            case 13:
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
