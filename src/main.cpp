#include <iostream>
#include <limits>
#include <cstdint>
#include <csignal>
#include "Motor.h"
//
using namespace std;

Motor* myMotor = nullptr; 

void signalHandler(int signal) {
    if (myMotor != nullptr) {
        delete myMotor;
        myMotor = nullptr;
    }
    cout << "\nProgramm wurde beendet.\n" ;
    exit(signal);
}
void machwas(){
    cout << "work in progres!";
}

int main() {
    signal(SIGINT, signalHandler); 
    
    int hauptmenuAuswahl;

    while (true) {
        cout << "Hauptmenu\n";
        cout << "1. Motor\n";
        cout << "2. Fahrwerk\n";
        cout << "3. Bremsen\n";
        cout << "4. Elektro\n";
        cout << "5. Beenden\n";
        cout << "Bitte Auswahl treffen: ";

        if (!(cin >> hauptmenuAuswahl)) {
            cout << "Ungueltige Auswahl!\n";
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            continue;
        }

        switch (hauptmenuAuswahl) {
            case 1:
                if (myMotor == nullptr)
                    myMotor = new Motor();
                myMotor->motorMenu();
                break;
            case 2:
                machwas();
                break;
            case 3:
                machwas();
                break;
            case 4:
                machwas();
                break;
            case 5:
                if (myMotor != nullptr) {
                    delete myMotor;
                    myMotor = nullptr;
                }
                cout << "Programm beendet.\n";
                return 0;
            default:
                cout << "Ungueltige Auswahl!\n";
                break;
        }

        cout << "\n";
    }

    return 0;
}


