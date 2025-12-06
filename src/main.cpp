#include "Bremsen.h"
#include "Motor.h"
#include "Elektro.h"
#include "ConsoleIO.h"

#include <csignal>
#include <cstdlib>
#include <exception>
#include <iostream>
#include <stdexcept>
#include <limits>
#include <string>
#include <unordered_map>
#include <vector>

namespace {

void notifyNotImplemented(const std::string& modul) {
    std::cout << "\n" << modul << " ist noch nicht implementiert.\n";
}

void handleSignal(int) {
    std::cout << "\nProgramm wurde beendet.\n";
    std::exit(0);
}

void printUsage() {
    std::cout
        << "Verwendung: berechner [modul] [operation] [--argument wert ...]\n\n"
        << "Ohne Argumente startet das interaktive Hauptmenue.\n\n"
        << "Module und Operationen:\n"
        << "  motor    hubverhaeltnis (--hub|-hu) mm (--bohrung|-bo) mm\n"
        << "           hub_aus_verhaeltnis (--verhaeltnis|-hv) faktor (--bohrung|-bo) mm\n"
        << "           bohrung_aus_verhaeltnis (--verhaeltnis|-hv) faktor (--hub|-hu) mm\n"
        << "           hubraum (--bohrung|-bo) mm (--hub|-hu) mm (--zylinder|-zy) anzahl\n"
        << "           bohrung (--hubraum|-hr) cm3 (--hub|-hu) mm (--zylinder|-zy) anzahl\n"
        << "           hub (--hubraum|-hr) cm3 (--bohrung|-bo) mm (--zylinder|-zy) anzahl\n"
        << "  elektro  spannung (--strom|-st) A (--widerstand|-wi) Ohm\n"
        << "           strom (--spannung|-sa) V (--widerstand|-wi) Ohm\n"
        << "           widerstand (--spannung|-sa) V (--strom|-st) A\n"
        << "           leistung (--spannung|-sa) V (--strom|-st) A\n"
        << "           spannung_aus_leistung (--leistung|-le) W (--strom|-st) A\n"
        << "           strom_aus_leistung (--leistung|-le) W (--spannung|-sa) V\n"
        << "           spannungsteiler_unbelastet (--eingang|-ei) V (--r_oben|-r1) Ohm (--r_unten|-r2) Ohm\n"
        << "           spannungsteiler_belastet (--eingang|-ei) V (--r_oben|-r1) Ohm (--r_unten|-r2) Ohm (--last|-la) Ohm\n"
        << "           trafo_spannung (--u1|-u1) V (--n1|-n1) windungen (--n2|-n2) windungen\n"
        << "           trafo_strom (--i1|-i1) A (--n1|-n1) windungen (--n2|-n2) windungen\n"
        << "           transistor_ic (--ib|-ib) A (--beta|-bt) faktor\n"
        << "           transistor_ib (--ic|-ic) A (--beta|-bt) faktor\n"
        << "           transistor_rb (--u_v|-uv) V (--ib|-ib) A (--u_be|-ub) V\n"
        << "  bremsen kolbenkraft (--druck|-dr) bar (--kolben_durchmesser|-kd) mm (--kolbenanzahl|-ka) anzahl\n"
        << "          bremsmoment (--klemmkraft|-kk) N (--reibwert|-rw) faktor (--radius|-ra) mm\n"
        << "          druck_aus_pedalkraft (--pedalkraft|-pk) N (--pedaluebersetzung|-pu) faktor (--hbz_durchmesser|-hbz) mm (--verstaerkung|-ve) faktor\n"
        << "          pedalkraft_fuer_druck (--druck|-dr) bar (--pedaluebersetzung|-pu) faktor (--hbz_durchmesser|-hbz) mm (--verstaerkung|-ve) faktor\n"
        << "          druck_fuer_klemmkraft (--klemmkraft|-kk) N (--kolben_durchmesser|-kd) mm (--kolbenanzahl|-ka) anzahl\n"
        << "          kolben_durchmesser_fuer_klemmkraft (--klemmkraft|-kk) N (--druck|-dr) bar (--kolbenanzahl|-ka) anzahl\n"
        << "          klemmkraft_fuer_moment (--moment|-mo) Nm (--reibwert|-rw) faktor (--radius|-ra) mm\n"
        << "          reibwert_fuer_moment (--moment|-mo) Nm (--klemmkraft|-kk) N (--radius|-ra) mm\n"
        << "          radius_fuer_moment (--moment|-mo) Nm (--klemmkraft|-kk) N (--reibwert|-rw) faktor\n"
        << "          pedaluebersetzung_fuer_druck (--druck|-dr) bar (--pedalkraft|-pk) N (--hbz_durchmesser|-hbz) mm (--verstaerkung|-ve) faktor\n"
        << "          verstaerkung_fuer_druck (--druck|-dr) bar (--pedalkraft|-pk) N (--pedaluebersetzung|-pu) faktor (--hbz_durchmesser|-hbz) mm\n"
        << "          hbz_durchmesser_fuer_druck (--druck|-dr) bar (--pedalkraft|-pk) N (--pedaluebersetzung|-pu) faktor (--verstaerkung|-ve) faktor\n";
}

} // namespace

namespace cli {

using ArgMap = std::unordered_map<std::string, std::string>;

const std::unordered_map<std::string, std::string>& aliasMap() {
    static const std::unordered_map<std::string, std::string> aliases = {
        {"hu", "hub"},
        {"bo", "bohrung"},
        {"hr", "hubraum"},
        {"zy", "zylinder"},
        {"sa", "spannung"},
        {"st", "strom"},
        {"wi", "widerstand"},
        {"ei", "eingang"},
        {"r1", "r_oben"},
        {"r2", "r_unten"},
        {"la", "last"},
        {"dr", "druck"},
        {"kd", "kolben_durchmesser"},
        {"ka", "kolbenanzahl"},
        {"kk", "klemmkraft"},
        {"rw", "reibwert"},
        {"ra", "radius"},
        {"mo", "moment"},
        {"hv", "verhaeltnis"},
        {"pk", "pedalkraft"},
        {"pu", "pedaluebersetzung"},
        {"hbz", "hbz_durchmesser"},
        {"ve", "verstaerkung"},
        {"le", "leistung"},
        {"u1", "u1"},
        {"n1", "n1"},
        {"n2", "n2"},
        {"i1", "i1"},
        {"ib", "ib"},
        {"bt", "beta"},
        {"ic", "ic"},
        {"uv", "u_v"},
        {"ub", "u_be"}
    };

    return aliases;
}

std::string resolveKeyToken(const std::string& token) {
    if (token.rfind("--", 0) == 0) {
        return token.substr(2);
    }

    if (token.rfind('-', 0) == 0) {
        std::string alias = token.substr(1);
        if (alias.empty()) {
            throw std::invalid_argument("Leere Kurzform ist nicht erlaubt.");
        }

        const auto& aliases = aliasMap();
        auto it = aliases.find(alias);
        if (it == aliases.end()) {
            throw std::invalid_argument("Unbekannte Kurzform -" + alias + ".");
        }
        return it->second;
    }

    throw std::invalid_argument("Unerwartetes Argument: " + token);
}

ArgMap parseNamedArgs(const std::vector<std::string>& args, std::size_t startIndex) {
    ArgMap parsed;
    for (std::size_t index = startIndex; index < args.size(); ++index) {
        const std::string& token = args[index];
        std::string key = resolveKeyToken(token);
        if (key.empty()) {
            throw std::invalid_argument("Leerer Argumentname nicht erlaubt.");
        }
        if (index + 1 >= args.size()) {
            throw std::invalid_argument("Fehlender Wert fuer Argument --" + key + ".");
        }
        parsed[key] = args[++index];
    }
    return parsed;
}

double requireDouble(const ArgMap& args, const std::string& key) {
    auto it = args.find(key);
    if (it == args.end()) {
        throw std::invalid_argument("Argument --" + key + " fehlt.");
    }

    try {
        return std::stod(it->second);
    } catch (const std::exception&) {
        throw std::invalid_argument("Argument --" + key + " muss eine Zahl sein.");
    }
}

std::uint16_t requireUint16(const ArgMap& args, const std::string& key) {
    auto it = args.find(key);
    if (it == args.end()) {
        throw std::invalid_argument("Argument --" + key + " fehlt.");
    }

    try {
        unsigned long value = std::stoul(it->second);
        if (value == 0 || value > std::numeric_limits<std::uint16_t>::max()) {
            throw std::out_of_range("Zylinderanzahl ausserhalb des gueltigen Bereichs.");
        }
        return static_cast<std::uint16_t>(value);
    } catch (const std::invalid_argument&) {
        throw std::invalid_argument("Argument --" + key + " muss eine Ganzzahl sein.");
    }
}

} // namespace cli

int runMotorCommand(Motor& motor, const std::vector<std::string>& args) {
    if (args.empty()) {
        throw std::invalid_argument("Fehlende Operation fuer Modul \"motor\".");
    }

    const std::string& operation = args[0];
    cli::ArgMap parameters = cli::parseNamedArgs(args, 1);

    if (operation == "hubverhaeltnis" || operation == "hub-bohrung") {
        double hub = cli::requireDouble(parameters, "hub");
        double bohrung = cli::requireDouble(parameters, "bohrung");
        double resultat = motor.hubBohrungsVerhaeltnis(hub, bohrung);
        console::printWithPrecision("Das Hub/Bohrungs-Verhaeltnis betraegt", resultat, "");
        return 0;
    }

    if (operation == "hub_aus_verhaeltnis") {
        double verhaeltnis = cli::requireDouble(parameters, "verhaeltnis");
        double bohrung = cli::requireDouble(parameters, "bohrung");
        double resultat = motor.hubAusVerhaeltnis(verhaeltnis, bohrung);
        console::printWithPrecision("Der Hub betraegt", resultat, "mm");
        return 0;
    }

    if (operation == "bohrung_aus_verhaeltnis") {
        double verhaeltnis = cli::requireDouble(parameters, "verhaeltnis");
        double hub = cli::requireDouble(parameters, "hub");
        double resultat = motor.bohrungAusVerhaeltnis(verhaeltnis, hub);
        console::printWithPrecision("Die Bohrung betraegt", resultat, "mm");
        return 0;
    }

    if (operation == "hubraum") {
        double bohrung = cli::requireDouble(parameters, "bohrung");
        double hub = cli::requireDouble(parameters, "hub");
        std::uint16_t zylinder = cli::requireUint16(parameters, "zylinder");
        double resultat = motor.hubraum(bohrung, hub, zylinder);
        console::printWithPrecision("Der Hubraum betraegt", resultat, "cm^3");
        return 0;
    }

    if (operation == "bohrung") {
        double hubraumWert = cli::requireDouble(parameters, "hubraum");
        double hub = cli::requireDouble(parameters, "hub");
        std::uint16_t zylinder = cli::requireUint16(parameters, "zylinder");
        double resultat = motor.bohrung(hubraumWert, hub, zylinder);
        console::printWithPrecision("Die Bohrung betraegt", resultat, "mm");
        return 0;
    }

    if (operation == "hub") {
        double hubraumWert = cli::requireDouble(parameters, "hubraum");
        double bohrung = cli::requireDouble(parameters, "bohrung");
        std::uint16_t zylinder = cli::requireUint16(parameters, "zylinder");
        double resultat = motor.hub(hubraumWert, bohrung, zylinder);
        console::printWithPrecision("Der Hub betraegt", resultat, "mm");
        return 0;
    }

    throw std::invalid_argument("Unbekannte Operation \"" + operation + "\" fuer Modul \"motor\".");
}

int runElektroCommand(Elektro& elektro, const std::vector<std::string>& args) {
    if (args.empty()) {
        throw std::invalid_argument("Fehlende Operation fuer Modul \"elektro\".");
    }

    const std::string& operation = args[0];
    cli::ArgMap parameters = cli::parseNamedArgs(args, 1);

    if (operation == "spannung") {
        double strom = cli::requireDouble(parameters, "strom");
        double widerstand = cli::requireDouble(parameters, "widerstand");
        double resultat = elektro.spannung(strom, widerstand);
        console::printWithPrecision("Die Spannung betraegt", resultat, "V");
        return 0;
    }

    if (operation == "strom") {
        double spannung = cli::requireDouble(parameters, "spannung");
        double widerstand = cli::requireDouble(parameters, "widerstand");
        double resultat = elektro.strom(spannung, widerstand);
        console::printWithPrecision("Der Strom betraegt", resultat, "A");
        return 0;
    }

    if (operation == "widerstand") {
        double spannung = cli::requireDouble(parameters, "spannung");
        double strom = cli::requireDouble(parameters, "strom");
        double resultat = elektro.widerstand(spannung, strom);
        console::printWithPrecision("Der Widerstand betraegt", resultat, "Ohm");
        return 0;
    }

    if (operation == "leistung") {
        double spannung = cli::requireDouble(parameters, "spannung");
        double strom = cli::requireDouble(parameters, "strom");
        double resultat = elektro.leistung(spannung, strom);
        console::printWithPrecision("Die Leistung betraegt", resultat, "W");
        return 0;
    }

    if (operation == "spannung_aus_leistung") {
        double leistung = cli::requireDouble(parameters, "leistung");
        double strom = cli::requireDouble(parameters, "strom");
        double resultat = elektro.spannungAusLeistung(leistung, strom);
        console::printWithPrecision("Die Spannung betraegt", resultat, "V");
        return 0;
    }

    if (operation == "strom_aus_leistung") {
        double leistung = cli::requireDouble(parameters, "leistung");
        double spannung = cli::requireDouble(parameters, "spannung");
        double resultat = elektro.stromAusLeistung(leistung, spannung);
        console::printWithPrecision("Der Strom betraegt", resultat, "A");
        return 0;
    }

    if (operation == "spannungsteiler_unbelastet") {
        double eingang = cli::requireDouble(parameters, "eingang");
        double rOben = cli::requireDouble(parameters, "r_oben");
        double rUnten = cli::requireDouble(parameters, "r_unten");
        double resultat = elektro.spannungsteilerUnbelastet(eingang, rOben, rUnten);
        console::printWithPrecision("Die Ausgangsspannung betraegt", resultat, "V");
        return 0;
    }

    if (operation == "spannungsteiler_belastet") {
        double eingang = cli::requireDouble(parameters, "eingang");
        double rOben = cli::requireDouble(parameters, "r_oben");
        double rUnten = cli::requireDouble(parameters, "r_unten");
        double last = cli::requireDouble(parameters, "last");
        double resultat = elektro.spannungsteilerBelastet(eingang, rOben, rUnten, last);
        console::printWithPrecision("Die belastete Ausgangsspannung betraegt", resultat, "V");
        return 0;
    }

    if (operation == "trafo_spannung") {
        double primaer = cli::requireDouble(parameters, "u1");
        double wicklungenPrimaer = cli::requireDouble(parameters, "n1");
        double wicklungenSekundaer = cli::requireDouble(parameters, "n2");
        double resultat = elektro.trafoSekundaerSpannung(primaer, wicklungenPrimaer, wicklungenSekundaer);
        console::printWithPrecision("Die Sekundaerspannung betraegt", resultat, "V");
        return 0;
    }

    if (operation == "trafo_strom") {
        double primaer = cli::requireDouble(parameters, "i1");
        double wicklungenPrimaer = cli::requireDouble(parameters, "n1");
        double wicklungenSekundaer = cli::requireDouble(parameters, "n2");
        double resultat = elektro.trafoSekundaerStrom(primaer, wicklungenPrimaer, wicklungenSekundaer);
        console::printWithPrecision("Der Sekundaerstrom betraegt", resultat, "A");
        return 0;
    }

    if (operation == "transistor_ic") {
        double basisstrom = cli::requireDouble(parameters, "ib");
        double beta = cli::requireDouble(parameters, "beta");
        double resultat = elektro.transistorKollektorstrom(basisstrom, beta);
        console::printWithPrecision("Der Kollektorstrom betraegt", resultat, "A");
        return 0;
    }

    if (operation == "transistor_ib") {
        double kollektorstrom = cli::requireDouble(parameters, "ic");
        double beta = cli::requireDouble(parameters, "beta");
        double resultat = elektro.transistorBasestrom(kollektorstrom, beta);
        console::printWithPrecision("Der Basestrom betraegt", resultat, "A");
        return 0;
    }

    if (operation == "transistor_rb") {
        double uV = cli::requireDouble(parameters, "u_v");
        double iB = cli::requireDouble(parameters, "ib");
        double uBE = cli::requireDouble(parameters, "u_be");
        double resultat = elektro.transistorBasiswiderstand(uV, iB, uBE);
        console::printWithPrecision("Der Basiswiderstand betraegt", resultat, "Ohm");
        return 0;
    }

    throw std::invalid_argument("Unbekannte Operation \"" + operation + "\" fuer Modul \"elektro\".");
}

int runBremsenCommand(Bremsen& bremsen, const std::vector<std::string>& args) {
    if (args.empty()) {
        throw std::invalid_argument("Fehlende Operation fuer Modul \"bremsen\".");
    }

    const std::string& operation = args[0];
    cli::ArgMap parameters = cli::parseNamedArgs(args, 1);

    if (operation == "kolbenkraft") {
        double druck = cli::requireDouble(parameters, "druck");
        double kolbenDurchmesser = cli::requireDouble(parameters, "kolben_durchmesser");
        std::uint16_t kolbenAnzahl = cli::requireUint16(parameters, "kolbenanzahl");
        double resultat = bremsen.kolbenkraft(druck, kolbenDurchmesser, kolbenAnzahl);
        console::printWithPrecision("Die Klemmkraft betraegt", resultat, "N");
        return 0;
    }

    if (operation == "druck_fuer_klemmkraft") {
        double klemmkraft = cli::requireDouble(parameters, "klemmkraft");
        double kolbenDurchmesser = cli::requireDouble(parameters, "kolben_durchmesser");
        std::uint16_t kolbenAnzahl = cli::requireUint16(parameters, "kolbenanzahl");
        double resultat = bremsen.druckFuerKlemmkraft(klemmkraft, kolbenDurchmesser, kolbenAnzahl);
        console::printWithPrecision("Der erforderliche Hydraulikdruck betraegt", resultat, "bar");
        return 0;
    }

    if (operation == "kolben_durchmesser_fuer_klemmkraft") {
        double klemmkraft = cli::requireDouble(parameters, "klemmkraft");
        double druck = cli::requireDouble(parameters, "druck");
        std::uint16_t kolbenAnzahl = cli::requireUint16(parameters, "kolbenanzahl");
        double resultat = bremsen.kolbenDurchmesserFuerKlemmkraft(klemmkraft, druck, kolbenAnzahl);
        console::printWithPrecision("Der erforderliche Kolbendurchmesser betraegt", resultat, "mm");
        return 0;
    }

    if (operation == "bremsmoment") {
        double klemmkraft = cli::requireDouble(parameters, "klemmkraft");
        double reibwert = cli::requireDouble(parameters, "reibwert");
        double radius = cli::requireDouble(parameters, "radius");
        double resultat = bremsen.bremsmomentScheibe(klemmkraft, reibwert, radius);
        console::printWithPrecision("Das Bremsmoment betraegt", resultat, "Nm");
        return 0;
    }

    if (operation == "klemmkraft_fuer_moment") {
        double moment = cli::requireDouble(parameters, "moment");
        double reibwert = cli::requireDouble(parameters, "reibwert");
        double radius = cli::requireDouble(parameters, "radius");
        double resultat = bremsen.klemmkraftFuerMoment(moment, reibwert, radius);
        console::printWithPrecision("Die erforderliche Klemmkraft betraegt", resultat, "N");
        return 0;
    }

    if (operation == "reibwert_fuer_moment") {
        double moment = cli::requireDouble(parameters, "moment");
        double klemmkraft = cli::requireDouble(parameters, "klemmkraft");
        double radius = cli::requireDouble(parameters, "radius");
        double resultat = bremsen.reibwertFuerMoment(moment, klemmkraft, radius);
        console::printWithPrecision("Der erforderliche Reibwert betraegt", resultat, "");
        return 0;
    }

    if (operation == "radius_fuer_moment") {
        double moment = cli::requireDouble(parameters, "moment");
        double klemmkraft = cli::requireDouble(parameters, "klemmkraft");
        double reibwert = cli::requireDouble(parameters, "reibwert");
        double resultat = bremsen.radiusFuerMoment(moment, klemmkraft, reibwert);
        console::printWithPrecision("Der erforderliche Scheibenradius betraegt", resultat, "mm");
        return 0;
    }

    if (operation == "druck_aus_pedalkraft") {
        double pedalkraft = cli::requireDouble(parameters, "pedalkraft");
        double pedalUebersetzung = cli::requireDouble(parameters, "pedaluebersetzung");
        double hbzDurchmesser = cli::requireDouble(parameters, "hbz_durchmesser");
        double verstaerkung = cli::requireDouble(parameters, "verstaerkung");
        double resultat = bremsen.druckAusPedalkraft(pedalkraft, pedalUebersetzung, hbzDurchmesser, verstaerkung);
        console::printWithPrecision("Der erzeugte Hydraulikdruck betraegt", resultat, "bar");
        return 0;
    }

    if (operation == "pedalkraft_fuer_druck") {
        double druck = cli::requireDouble(parameters, "druck");
        double pedalUebersetzung = cli::requireDouble(parameters, "pedaluebersetzung");
        double hbzDurchmesser = cli::requireDouble(parameters, "hbz_durchmesser");
        double verstaerkung = cli::requireDouble(parameters, "verstaerkung");
        double resultat = bremsen.pedalkraftFuerDruck(druck, pedalUebersetzung, hbzDurchmesser, verstaerkung);
        console::printWithPrecision("Die erforderliche Pedalkraft betraegt", resultat, "N");
        return 0;
    }

    if (operation == "pedaluebersetzung_fuer_druck") {
        double druck = cli::requireDouble(parameters, "druck");
        double pedalkraft = cli::requireDouble(parameters, "pedalkraft");
        double hbzDurchmesser = cli::requireDouble(parameters, "hbz_durchmesser");
        double verstaerkung = cli::requireDouble(parameters, "verstaerkung");
        double resultat = bremsen.pedalUebersetzungFuerDruck(druck, pedalkraft, hbzDurchmesser, verstaerkung);
        console::printWithPrecision("Die erforderliche Pedaluebersetzung betraegt", resultat, "");
        return 0;
    }

    if (operation == "verstaerkung_fuer_druck") {
        double druck = cli::requireDouble(parameters, "druck");
        double pedalkraft = cli::requireDouble(parameters, "pedalkraft");
        double pedalUebersetzung = cli::requireDouble(parameters, "pedaluebersetzung");
        double hbzDurchmesser = cli::requireDouble(parameters, "hbz_durchmesser");
        double resultat = bremsen.verstaerkungFuerDruck(druck, pedalkraft, pedalUebersetzung, hbzDurchmesser);
        console::printWithPrecision("Das erforderliche Bremskraftverstaerker-Verhaeltnis betraegt", resultat, "");
        return 0;
    }

    if (operation == "hbz_durchmesser_fuer_druck") {
        double druck = cli::requireDouble(parameters, "druck");
        double pedalkraft = cli::requireDouble(parameters, "pedalkraft");
        double pedalUebersetzung = cli::requireDouble(parameters, "pedaluebersetzung");
        double verstaerkung = cli::requireDouble(parameters, "verstaerkung");
        double resultat = bremsen.hbzDurchmesserFuerDruck(druck, pedalkraft, pedalUebersetzung, verstaerkung);
        console::printWithPrecision("Der erforderliche HBZ-Durchmesser betraegt", resultat, "mm");
        return 0;
    }

    throw std::invalid_argument("Unbekannte Operation \"" + operation + "\" fuer Modul \"bremsen\".");
}

int runCommandLine(const std::vector<std::string>& args) {
    if (args.empty()) {
        return 0;
    }

    Motor motor;
    Elektro elektro;
    Bremsen bremsen;

    const std::string& modul = args[0];
    std::vector<std::string> moduleArgs(args.begin() + 1, args.end());

    if (modul == "motor") {
        return runMotorCommand(motor, moduleArgs);
    }

    if (modul == "elektro") {
        return runElektroCommand(elektro, moduleArgs);
    }

    if (modul == "bremsen") {
        return runBremsenCommand(bremsen, moduleArgs);
    }

    throw std::invalid_argument("Unbekanntes Modul \"" + modul + "\".");
}

int main(int argc, char** argv) {
    std::signal(SIGINT, handleSignal);

    std::vector<std::string> arguments(argv + 1, argv + argc);
    if (!arguments.empty()) {
        const std::string& first = arguments[0];
        if (first == "-h" || first == "--help") {
            printUsage();
            return 0;
        }

        try {
            return runCommandLine(arguments);
        } catch (const std::exception& error) {
            std::cerr << "Fehler: " << error.what() << "\n";
            return 1;
        }
    }

    Motor motor;
    Elektro elektro;
    Bremsen bremsen;
    const std::vector<std::string> options = {
        "Motor",
        "Fahrwerk",
        "Bremsen",
        "Elektro",
        "Beenden"
    };

    bool keepRunning = true;
    while (keepRunning) {
        int selection = console::promptMenuSelection("Hauptmenu", options);

        switch (selection) {
        case 1:
            motor.motorMenu();
            break;
        case 2:
            notifyNotImplemented("Fahrwerk");
            break;
        case 3:
            bremsen.menu();
            break;
        case 4:
            elektro.menu();
            break;
        case 5:
            keepRunning = false;
            break;
        default:
            std::cout << "Ungueltige Auswahl!\n";
            break;
        }
    }

    std::cout << "Programm beendet.\n";
    return 0;
}
