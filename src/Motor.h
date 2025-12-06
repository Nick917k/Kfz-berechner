#pragma once

#include <cstdint>

class Motor {
public:
    Motor() = default;

    void motorMenu();

    double hubBohrungsVerhaeltnis(double hub, double bohrung) const;
    double kolbenflaeche(double bohrung) const;
    double hubraum(double bohrung, double hub, std::uint16_t zylinder) const;
    double bohrung(double hubraum, double hub, std::uint16_t zylinder) const;
    double hub(double hubraum, double bohrung, std::uint16_t zylinder) const;
    double hubAusVerhaeltnis(double verhaeltnis, double bohrung) const;
    double bohrungAusVerhaeltnis(double verhaeltnis, double hub) const;
};
