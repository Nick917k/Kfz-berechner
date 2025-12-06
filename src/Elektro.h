#pragma once

class Elektro {
public:
    Elektro() = default;

    void menu();

    double spannung(double strom, double widerstand) const;
    double strom(double spannung, double widerstand) const;
    double widerstand(double spannung, double strom) const;
    double leistung(double spannung, double strom) const;
    double spannungAusLeistung(double leistung, double strom) const;
    double stromAusLeistung(double leistung, double spannung) const;

    double spannungsteilerUnbelastet(double eingangsspannung, double widerstandOben, double widerstandUnten) const;
    double spannungsteilerBelastet(double eingangsspannung, double widerstandOben, double widerstandUnten, double lastwiderstand) const;

    double trafoSekundaerSpannung(double primaerSpannung, double wicklungenPrimaer, double wicklungenSekundaer) const;
    double trafoSekundaerStrom(double primaerStrom, double wicklungenPrimaer, double wicklungenSekundaer) const;

    double transistorKollektorstrom(double basisstrom, double stromverstaerkung) const;
    double transistorBasestrom(double kollektorstrom, double stromverstaerkung) const;
    double transistorBasiswiderstand(double versorgungsspannung, double basisstrom, double basisEmitterSpannung) const;
};
