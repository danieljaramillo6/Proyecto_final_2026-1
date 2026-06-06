#include "corredor_bmx.h"

Corredor_bmx::Corredor_bmx() {
    x          = 30;
    y          = 560;
    vel        = 2.0;
    velmax     = 16;
    vel_y      = 0;
    gravedad   = 0.2;
    salto      = 8;
    piso       = 560;
    cam_x      = 0;
    volando    = false;
    imprimible = true;
    f_bloq     = 0;
}
Corredor_bmx::Corredor_bmx(const Corredor_bmx& otro)
    : x(otro.x), y(otro.y), vel(otro.vel), velmax(otro.velmax),
    vel_y(otro.vel_y), gravedad(otro.gravedad), salto(otro.salto),
    volando(otro.volando), cam_x(otro.cam_x),
    imprimible(otro.imprimible), f_bloq(otro.f_bloq), piso(otro.piso) {}

Corredor_bmx& Corredor_bmx::operator=(const Corredor_bmx& otro) {
    if(this == &otro) return *this;
    x          = otro.x;
    y          = otro.y;
    vel        = otro.vel;
    velmax     = otro.velmax;
    vel_y      = otro.vel_y;
    gravedad   = otro.gravedad;
    salto      = otro.salto;
    volando    = otro.volando;
    cam_x      = otro.cam_x;
    imprimible = otro.imprimible;
    f_bloq     = otro.f_bloq;
    piso       = otro.piso;
    return *this;
}

void Corredor_bmx::mover(){
    if(f_bloq > 0){
        f_bloq--;
        return;
    }
    imprimible = true;
    x     += vel;
    cam_x += vel;
}

void Corredor_bmx::pintar(QPainter& painter)
{
    if(!imprimible) return;
    painter.setBrush(Qt::green);
    painter.setPen(Qt::NoPen);
    painter.drawRect(x - cam_x, y, 10, 15);
}

void Corredor_bmx::caer(){
    if(volando){
        vel_y += gravedad;
        y     += vel_y;
        if(y >= piso){
            y       = piso;
            vel_y   = 0;
            volando = false;
            salto   = 10;
        }
    }
}

void Corredor_bmx::saltar(){
    if(!volando){
        vel_y   = -salto;
        volando = true;
    }
}

void Corredor_bmx::intobj(short act, float x_){
    switch(act){
    case 5:
        salto += 3;
        break;
    default:
        break;
    }
}

void Corredor_bmx::acelerar(bool der, bool iz){
    if(!der && !iz){
        if(!volando){
            vel = vel * 0.987;
            if(vel < 1.0) vel = 1.0;
        }
    }
    else if(der && !iz){
        vel = vel * 1.2;
        if(vel > velmax){

            vel = velmax;
        }
        else if(vel == 0) {
            vel = 0.5;
        }
    }
    else if(iz && !volando){
        vel = vel * 0.9;
        if(vel < 0.5){

            vel = 0;
        }
    }
}

void Corredor_bmx::estavolando(bool colision){
    if(colision) volando = false;
}

void Corredor_bmx::bloquear(short frames){
    f_bloq = frames;
}
void Corredor_bmx::setvelmax(float nueva){
    velmax  = nueva;
}
void Corredor_bmx::setSalto(float nuevo) {
    salto   = nuevo;
}
float Corredor_bmx::getcam_x()
{
    return cam_x;
}
float Corredor_bmx::getX()
{
    return x;
}
float Corredor_bmx::getY()
{
    return y;
}
float Corredor_bmx::getSalto()
{
    return salto;
}
float Corredor_bmx::getVel()
{
    return vel;
}
bool  Corredor_bmx::getVolando() const
{
    return volando;
}
bool  Corredor_bmx::penalizado() const
{
    return f_bloq > 0;
}
