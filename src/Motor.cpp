#include <iostream>
#include <limits>
#include <iomanip>
#include <cmath>
#include "Motor.h"
#include <stdint.h>

using namespace std;
const double PI = 3.14159265358979323846;

Motor::Motor(){}

void Motor::hubBohrungsVH(double s, double d) {
    if (d == 0) {
        cout << "Division durch Null ist nicht moeglich.\n";
    }
    else {
        double ergebnis = s / d;
        cout << "\n" << ergebnis << "\n";
    }
}

double Motor::Kolbenflaeche(double d) {
    if (d == 0){
        cout << "Division durch Null ist nicht moeglich.\n";
        return 0;
    }
    else {
        double r = d / 2;
        return PI * r * r;
    }
}

void Motor::VH(double a, double h, uint16_t z) {
    if (a > 0 && h > 0 && z > 0) {
        double ergebnis = (a * h * z) / 1000;
        cout << "\nDer Hubraum betraegt " << fixed << setprecision(4) << ergebnis << " Kubikzentimeter (cm³).\n";
    }
    else {
        cout << "Fehler eine Variable war Null oder negativ.\n";
    }
}

void Motor::Bohrung(double VH, double s, uint16_t z) {
    if (VH > 0 && s > 0 && z > 0) {
        double ergebnis = sqrt((4 * VH * 1000) / (PI * s * z));
        cout << "\nDie Bohrung betraegt " << fixed << setprecision(4) << ergebnis << " mm.\n";
    }
    else {
        cout << "Fehler eine Variable war Null oder negativ.\n";
    }
}

void Motor::hub(double VH, double d, uint16_t z){
     if (VH > 0 && d > 0 && z > 0){
        double ergebnis = (4 * 1000 * VH)/(PI * d * d *z );
        cout << "\n Der Hub beträgt " << fixed << setprecision(4) << ergebnis << "mm.\n";
     } 
     else{
                cout << "Fehler eine Variable war Null oder negativ.\n";
     }

}
void Motor::motorMenu() {
    int motorMenuAuswahl;

    while (true) {
        cout << "\n Motor-Menu\n";
        cout << "1.Hub/Bohrungs-verhaeltnis\n";
        cout << "2.Hubraum\n";
        cout << "3. Zurück zum Hauptmenu\n";
        cout << "Bitte Auswahl treffen: ";

        if (!(cin >> motorMenuAuswahl)) {
            cout << "Ungueltige Auswahl!\n";
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n'); // lösche vom eigabestream
            continue;
        }

        switch (motorMenuAuswahl) {
        case 1:
        {
            double s, d;
            cout << "\n Bitte geben Sie den Zylinderdurchmesser in mm ein: ";
            cin >> s;
            cout << "Bitte geben Sie den Hub in mm ein: ";
            cin >> d;
            this->hubBohrungsVH(s, d);
            break;
        }
case 2:
            cout << "\n1.VH\n";
            cout << "2.Vh\n";
            cout << "3.Bohrung(d)\n";
            cout << "4 Hub(s)\n";
            cout << "5. Zurueck zum Hauptmenu\n";
            cout << "Bitte Auswahl treffen: ";
            if (!(cin >> motorMenuAuswahl)) {
                cout << "Ungueltige Auswahl!\n";
                cin.clear();
                cin.ignore(numeric_limits<streamsize>::max(), '\n'); // igabestream lösche
                continue;
            }
            switch (motorMenuAuswahl)
            {
            case 1:
            {
                double d,h;
                uint16_t z;
                cout << "\nBitte geben Sie den Zylinderdurchmesser in mm ein: ";
                cin >> d;
                double flaeche = this->Kolbenflaeche(d);
                if (d !=0) {
                    cout << "Bitte geben sie den hub in mm ein: ";
                    cin >> h;
                    cout << "Bitte Zylinedr anzahl angeben: ";
                    cin >> z;
                    this->VH(flaeche, h, z);

                }
                break;
            }

            case 2:
            {
                double d, h;
                cout << "\nBitte geben Sie den Zylinderdurchmesser in mm ein: ";
                cin >> d;
                double flaeche = Kolbenflaeche(d);
                if (d != 0) {
                    cout << "Bitte geben sie den hub in mm ein: ";
                    cin >> h;
                    this->VH(flaeche, h, (uint16_t)1);
                }
            }
            case 3:
            {
                double VH, s;
                uint16_t t;
                cout << "\nbitte geben sie den Hubraum in cm³ ein:";
                cin >> VH;
                cout << "bitte geben sie den Hub in mm ein:";
                cin >> s;
                cout << "Bitte geben Sie die zylinderanzahl an:";
                cin >> t;
                this->Bohrung(VH,s,t);
                break;

            }
            case 4:
            {
                double VH, d;
                uint16_t z;
                cout << "\nbitte geben sie den Hubraum in cm³ ein:";
                cin >> VH;
                cout << "bitte geben sie die Bohrung in mm ein:";
                cin >> d;
                cout << "Bitte geben Sie die zylinderanzahl an:";
                cin >> z;
                this->hub(VH,d,z);
                break;

            }
            case 5:
                return;
            default:
                break;
            }
            break;
        case 3:
            cout << "Zurück zum Hauptmenu.\n";
            return;
        default:
            cout << "Ungueltige Auswahl!\n";
        }

        cout << "\n";
    }
}    
