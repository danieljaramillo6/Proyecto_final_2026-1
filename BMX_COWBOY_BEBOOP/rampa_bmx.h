#ifndef RAMPA_BMX_H
#define RAMPA_BMX_H
#include <QPainter>
#include <QPixmap>
#include "corredor_bmx.h"

class Rampa_bmx
{
private:
    float   x, y, ancho, alto;
    bool    usada;
    QPixmap sp_rampa;
public:
    Rampa_bmx();
    Rampa_bmx(float x, float y);
    Rampa_bmx(const Rampa_bmx& otro);
    Rampa_bmx& operator=(const Rampa_bmx& otro);
    bool arriba_rampa(float px, float py, float pancho, float palto);
    void actz(Corredor_bmx& corredor);
    void dibujar(QPainter& painter, float cam_x);
    void resetear();
    bool estaUsada() const;
};

#endif // RAMPA_BMX_H
