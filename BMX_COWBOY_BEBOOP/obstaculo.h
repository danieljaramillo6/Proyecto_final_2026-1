#ifndef OBSTACULO_H
#define OBSTACULO_H
#include <QPainter>
#include <QPixmap>
#include <QDebug>
class Obstaculo
{
protected:
    float x,y;
    int ancho,alto;
    bool vivo;
    QPixmap sprite;
public:
    Obstaculo();
    Obstaculo(float x, float y, int ancho, int alto, bool vivo = true);
    Obstaculo(const Obstaculo& otro);
    Obstaculo& operator=(const Obstaculo& otro);
    bool estavivo();
    void matar();
    void revivir();
    virtual void dibujar(QPainter& painter,float cam_x);
    virtual short colisiona(float x,float y,float z,int pancho,int palto);
    float getX();
    float getY();
    int getancho();
    int getAlto() const { return alto; }
};

#endif // OBSTACULO_H
