#ifndef ACEITE_H
#define ACEITE_H
#include "obstaculo.h"

class Aceite:public Obstaculo
{
public:
    Aceite();
    Aceite(float x,float y);
    Aceite(const Aceite& otro);
    Aceite& operator=(const Aceite& otro);
    void dibujar(QPainter& painter,float cam_x);
    short colisiona(float px,float py,float pz,int pancho,int palto);
};

#endif // ACEITE_H
