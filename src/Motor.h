#ifndef MOTOR_H
#define MOTOR_H

#include <stdint.h>

class Motor {
public:
    Motor();
    void hubBohrungsVH(double d, double s);
    double Kolbenflaeche(double d);
    void VH(double a, double h,uint16_t z);
    void Bohrung(double VH,double s, uint16_t z);
    void motorMenu();
    void hub(double VH, double d, uint16_t z);
};

#endif

// TODO ....
