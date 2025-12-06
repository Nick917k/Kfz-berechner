#pragma once

#include <cstdint>

class Bremsen {
public:
    Bremsen() = default;

    void menu();

    double kolbenkraft(double druckBar, double kolbenDurchmesserMm, std::uint16_t kolbenAnzahl) const;
    double druckFuerKlemmkraft(double klemmkraft, double kolbenDurchmesserMm, std::uint16_t kolbenAnzahl) const;
    double kolbenDurchmesserFuerKlemmkraft(double klemmkraft, double druckBar, std::uint16_t kolbenAnzahl) const;
    double bremsmomentScheibe(double klemmkraft, double reibwert, double effektiverRadiusMm) const;
    double klemmkraftFuerMoment(double moment, double reibwert, double effektiverRadiusMm) const;
    double reibwertFuerMoment(double moment, double klemmkraft, double effektiverRadiusMm) const;
    double radiusFuerMoment(double moment, double klemmkraft, double reibwert) const;
    double druckAusPedalkraft(double pedalkraft, double pedalUebersetzung, double hbzDurchmesserMm, double verstaerkung) const;
    double pedalkraftFuerDruck(double zielDruckBar, double pedalUebersetzung, double hbzDurchmesserMm, double verstaerkung) const;
    double pedalUebersetzungFuerDruck(double zielDruckBar, double pedalkraft, double hbzDurchmesserMm, double verstaerkung) const;
    double verstaerkungFuerDruck(double zielDruckBar, double pedalkraft, double pedalUebersetzung, double hbzDurchmesserMm) const;
    double hbzDurchmesserFuerDruck(double zielDruckBar, double pedalkraft, double pedalUebersetzung, double verstaerkung) const;
};
