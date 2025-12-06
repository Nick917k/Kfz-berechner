#include "Bremsen.h"
#include "Motor.h"
#include "Elektro.h"

#include <algorithm>
#include <cassert>
#include <cmath>
#include <cstdint>
#include <exception>
#include <iostream>

namespace {

constexpr double kPi = 3.14159265358979323846;
constexpr double kBarToPa = 100000.0;
constexpr double kMmToM = 0.001;

bool approxEqual(double a, double b, double relTol = 1e-9, double absTol = 1e-9) {
    double diff = std::fabs(a - b);
    if (diff <= absTol) {
        return true;
    }
    double scale = std::max(1.0, std::max(std::fabs(a), std::fabs(b)));
    return diff <= relTol * scale;
}

void testKolbenkraft() {
    Bremsen bremsen;
    double result = bremsen.kolbenkraft(100.0, 40.0, static_cast<std::uint16_t>(2));

    double radius = (40.0 * kMmToM) / 2.0;
    double expected = 100.0 * kBarToPa * (kPi * radius * radius) * 2.0;

    assert(approxEqual(result, expected));
}

void testMotorHubAusVerhaeltnis() {
    Motor motor;
    double hub = motor.hubAusVerhaeltnis(1.1, 82.0);
    double expected = 1.1 * 82.0;
    assert(approxEqual(hub, expected));
}

void testMotorBohrungAusVerhaeltnis() {
    Motor motor;
    double bohrung = motor.bohrungAusVerhaeltnis(0.95, 78.0);
    double expected = 78.0 / 0.95;
    assert(approxEqual(bohrung, expected));
}

void testDruckFuerKlemmkraft() {
    Bremsen bremsen;
    double result = bremsen.druckFuerKlemmkraft(15000.0, 38.0, static_cast<std::uint16_t>(2));

    double area = kPi * std::pow((38.0 * kMmToM) / 2.0, 2);
    double expected = (15000.0 / (area * 2.0)) / kBarToPa;

    assert(approxEqual(result, expected));
}

void testKolbenDurchmesserFuerKlemmkraft() {
    Bremsen bremsen;
    double diameter = bremsen.kolbenDurchmesserFuerKlemmkraft(16000.0, 90.0, static_cast<std::uint16_t>(2));

    double druckPa = 90.0 * kBarToPa;
    double area = 16000.0 / (druckPa * 2.0);
    double expected = (2.0 * std::sqrt(area / kPi)) / kMmToM;

    assert(approxEqual(diameter, expected));
}

void testBremsmoment() {
    Bremsen bremsen;
    double result = bremsen.bremsmomentScheibe(20000.0, 0.4, 150.0);

    double expected = 20000.0 * 0.4 * (150.0 * kMmToM);

    assert(approxEqual(result, expected));
}

void testKlemmkraftFuerMoment() {
    Bremsen bremsen;
    double result = bremsen.klemmkraftFuerMoment(3500.0, 0.35, 140.0);

    double expected = 3500.0 / (0.35 * (140.0 * kMmToM));

    assert(approxEqual(result, expected));
}

void testReibwertFuerMoment() {
    Bremsen bremsen;
    double result = bremsen.reibwertFuerMoment(3200.0, 18000.0, 160.0);

    double expected = 3200.0 / (18000.0 * (160.0 * kMmToM));

    assert(approxEqual(result, expected));
}

void testRadiusFuerMoment() {
    Bremsen bremsen;
    double result = bremsen.radiusFuerMoment(2800.0, 15000.0, 0.38);

    double expected = (2800.0 / (15000.0 * 0.38)) / kMmToM;

    assert(approxEqual(result, expected));
}

void testDruckAusPedalkraft() {
    Bremsen bremsen;
    double result = bremsen.druckAusPedalkraft(300.0, 4.0, 20.0, 5.0);

    double flaeche = kPi * std::pow((20.0 * kMmToM) / 2.0, 2);
    double expected = (300.0 * 4.0 * 5.0) / flaeche / kBarToPa;

    assert(approxEqual(result, expected));
}

void testPedalkraftFuerDruck() {
    Bremsen bremsen;
    double result = bremsen.pedalkraftFuerDruck(100.0, 4.0, 20.0, 5.0);

    double flaeche = kPi * std::pow((20.0 * kMmToM) / 2.0, 2);
    double expected = (100.0 * kBarToPa * flaeche) / (4.0 * 5.0);

    assert(approxEqual(result, expected));
}

void testPedaluebersetzungFuerDruck() {
    Bremsen bremsen;
    double result = bremsen.pedalUebersetzungFuerDruck(110.0, 320.0, 22.0, 4.5);

    double flaeche = kPi * std::pow((22.0 * kMmToM) / 2.0, 2);
    double expected = (110.0 * kBarToPa * flaeche) / (320.0 * 4.5);

    assert(approxEqual(result, expected));
}

void testVerstaerkungFuerDruck() {
    Bremsen bremsen;
    double result = bremsen.verstaerkungFuerDruck(95.0, 280.0, 3.8, 19.0);

    double flaeche = kPi * std::pow((19.0 * kMmToM) / 2.0, 2);
    double expected = (95.0 * kBarToPa * flaeche) / (280.0 * 3.8);

    assert(approxEqual(result, expected));
}

void testHbzDurchmesserFuerDruck() {
    Bremsen bremsen;
    double result = bremsen.hbzDurchmesserFuerDruck(105.0, 310.0, 4.2, 5.0);

    double druckPa = 105.0 * kBarToPa;
    double area = (310.0 * 4.2 * 5.0) / druckPa;
    double expected = (2.0 * std::sqrt(area / kPi)) / kMmToM;

    assert(approxEqual(result, expected));
}

void testElektroSpannungAusLeistung() {
    Elektro elektro;
    double spannung = elektro.spannungAusLeistung(440.0, 8.0);
    double expected = 440.0 / 8.0;
    assert(approxEqual(spannung, expected));
}

void testElektroStromAusLeistung() {
    Elektro elektro;
    double strom = elektro.stromAusLeistung(360.0, 230.0);
    double expected = 360.0 / 230.0;
    assert(approxEqual(strom, expected));
}

} // namespace

int main() {
    try {
        testKolbenkraft();
        testDruckFuerKlemmkraft();
        testKolbenDurchmesserFuerKlemmkraft();
        testMotorHubAusVerhaeltnis();
        testMotorBohrungAusVerhaeltnis();
        testBremsmoment();
        testKlemmkraftFuerMoment();
        testReibwertFuerMoment();
        testRadiusFuerMoment();
        testDruckAusPedalkraft();
        testPedalkraftFuerDruck();
        testPedaluebersetzungFuerDruck();
        testVerstaerkungFuerDruck();
        testHbzDurchmesserFuerDruck();
        testElektroSpannungAusLeistung();
        testElektroStromAusLeistung();
    } catch (const std::exception& error) {
        std::cerr << "Test threw exception: " << error.what() << '\n';
        return 1;
    }

    std::cout << "Bremsen regression tests passed." << std::endl;
    return 0;
}
