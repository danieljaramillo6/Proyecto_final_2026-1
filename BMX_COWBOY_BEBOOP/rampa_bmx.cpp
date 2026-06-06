#include "rampa_bmx.h"

Rampa_bmx::Rampa_bmx() {}

Rampa_bmx::Rampa_bmx(float x, float y){
    this->x  = x;
    this->y  = y;
    ancho = 280;
    alto  = 200;
    usada    = false;
    sp_rampa = QPixmap(":/sprites_bmx/sprites/rampa_bmx.png");
}
Rampa_bmx::Rampa_bmx(const Rampa_bmx& otro)
    : x(otro.x), y(otro.y), ancho(otro.ancho),
    alto(otro.alto), usada(otro.usada), sp_rampa(otro.sp_rampa) {}

Rampa_bmx& Rampa_bmx::operator=(const Rampa_bmx& otro) {
    if(this == &otro) return *this;
    x        = otro.x;
    y        = otro.y;
    ancho    = otro.ancho;
    alto     = otro.alto;
    usada    = otro.usada;
    sp_rampa = otro.sp_rampa;
    return *this;
}

bool Rampa_bmx::arriba_rampa(float px, float py, float pancho, float palto){
    if(px + pancho > x && px < x + ancho && py + palto > y && py < y + alto){
        return true;
    }
    return false;
}

void Rampa_bmx::actz(Corredor_bmx& corredor){
    if(usada){

        return;
    }
    corredor.saltar();
    usada = true;
}

void Rampa_bmx::dibujar(QPainter& painter, float cam_x){
    float rx = x - cam_x;
    if(rx > 1400 || rx < -300) return;

    if(sp_rampa.isNull()){
        QPolygonF t;
        t << QPointF(rx, y+alto)
          << QPointF(rx+ancho, y+alto)
          << QPointF(rx+ancho, y);
        painter.setBrush(Qt::gray);
        painter.setPen(Qt::NoPen);
        painter.drawPolygon(t);
        return;
    }
    painter.drawPixmap(rx, y, ancho, alto, sp_rampa);
}

void Rampa_bmx::resetear()
{
    usada = false;
}
bool Rampa_bmx::estaUsada() const
{
    return usada;
}
