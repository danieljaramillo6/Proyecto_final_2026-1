#include "jugadorbmx.h"
#include <QRandomGenerator>
#include <QPainter>

JugadorBMX::JugadorBMX()
{
    catalogo[0].nombre       = "SPIKE";
    catalogo[0].secuencia[0] = Qt::Key_H;
    catalogo[0].secuencia[1] = Qt::Key_J;
    catalogo[0].longitud     = 2;
    catalogo[0].puntos       = 100;

    catalogo[1].nombre       = "BEBOP";
    catalogo[1].secuencia[0] = Qt::Key_H;
    catalogo[1].secuencia[1] = Qt::Key_J;
    catalogo[1].secuencia[2] = Qt::Key_K;
    catalogo[1].longitud     = 3;
    catalogo[1].puntos       = 200;

    catalogo[2].nombre       = "SPACE COWBOY";
    catalogo[2].secuencia[0] = Qt::Key_H;
    catalogo[2].secuencia[1] = Qt::Key_J;
    catalogo[2].secuencia[2] = Qt::Key_K;
    catalogo[2].secuencia[3] = Qt::Key_L;
    catalogo[2].longitud     = 4;
    catalogo[2].puntos       = 400;

    indice           = 0;
    truco_activo     = 0;
    en_truco         = false;
    truco_completado = false;
    truco_hecho      = false;
    n_nitros         = 0;
    puntaje          = 0;
    frame_anim       = 0;
    frame_timer      = 0;
    en_rampa_anim    = false;
    fallo = false;

    sp_jugador      = QPixmap(":/sprites_bmx/sprites/jugador.png");
    sp_rampa_jug    = QPixmap(":/sprites_bmx/sprites/jugador_rampa.png");
    sp_truco1       = QPixmap(":/sprites_bmx/sprites/truco1.png");
    sp_truco2       = QPixmap(":/sprites_bmx/sprites/truco2.png");
    sp_truco3       = QPixmap(":/sprites_bmx/sprites/truco3.png");
    sp_penalizacion = QPixmap(":/sprites_bmx/sprites/penalizacion.png");
}

JugadorBMX::JugadorBMX(const JugadorBMX& otro) : Corredor_bmx(otro) {
    for(int i = 0; i < 3; i++) catalogo[i] = otro.catalogo[i];
    indice           = otro.indice;
    truco_activo     = otro.truco_activo;
    en_truco         = otro.en_truco;
    truco_completado = otro.truco_completado;
    truco_hecho      = otro.truco_hecho;
    fallo            = otro.fallo;
    n_nitros         = otro.n_nitros;
    puntaje          = otro.puntaje;
    sp_jugador       = otro.sp_jugador;
    sp_rampa_jug     = otro.sp_rampa_jug;
    sp_truco1        = otro.sp_truco1;
    sp_truco2        = otro.sp_truco2;
    sp_truco3        = otro.sp_truco3;
    sp_penalizacion  = otro.sp_penalizacion;
    frame_anim       = otro.frame_anim;
    frame_timer      = otro.frame_timer;
    en_rampa_anim    = otro.en_rampa_anim;
}

JugadorBMX& JugadorBMX::operator=(const JugadorBMX& otro) {
    if(this == &otro) return *this;
    Corredor_bmx::operator=(otro);
    for(int i = 0; i < 3; i++) catalogo[i] = otro.catalogo[i];
    indice           = otro.indice;
    truco_activo     = otro.truco_activo;
    en_truco         = otro.en_truco;
    truco_completado = otro.truco_completado;
    truco_hecho      = otro.truco_hecho;
    fallo            = otro.fallo;
    n_nitros         = otro.n_nitros;
    puntaje          = otro.puntaje;
    sp_jugador       = otro.sp_jugador;
    sp_rampa_jug     = otro.sp_rampa_jug;
    sp_truco1        = otro.sp_truco1;
    sp_truco2        = otro.sp_truco2;
    sp_truco3        = otro.sp_truco3;
    sp_penalizacion  = otro.sp_penalizacion;
    frame_anim       = otro.frame_anim;
    frame_timer      = otro.frame_timer;
    en_rampa_anim    = otro.en_rampa_anim;
    return *this;
}
void JugadorBMX::setEnRampa(bool r) {
    en_rampa_anim = r;
}

void JugadorBMX::pintar(QPainter& painter)
{
    float draw_x = getX() - getcam_x();
    float draw_y = getY();
    int w = 150;
    int h = 150;

    if(penalizado()){
        painter.drawPixmap(draw_x - 30, draw_y - h,
                           w + 60, h, sp_penalizacion);
        return;
    }

    if(en_rampa_anim){
        painter.drawPixmap(draw_x - 30, draw_y - h,
                           w, h, sp_rampa_jug, 0, 0, 443, 443);
        return;
    }

    if(getVolando()){
        QPixmap* sp = &sp_truco1;
        if(truco_activo == 1) sp = &sp_truco2;
        if(truco_activo == 2) sp = &sp_truco3;
        painter.drawPixmap(draw_x - 30, draw_y - h, w, h, *sp);
        return;
    }

    // Suelo
    frame_timer++;
    if(frame_timer >= 6){
        frame_timer = 0;
        frame_anim  = (frame_anim + 1) % 4;
    }

    int fw = 369, fh = 368;
    int fx, fy;
    if(getSalto() > 10){
        fx = 0;    // unico frame nitro
        fy = 368;  // segunda fila
    } else {
        fx = frame_anim * fw;
        fy = 0;
    }

    painter.drawPixmap(draw_x - 30, draw_y - h,
                       w, h, sp_jugador, fx, fy, fw, fh);
}

void JugadorBMX::hacerprueba(Qt::Key tecla)
{
    if(!en_truco) {
        return;
    }

    if(tecla == catalogo[truco_activo].secuencia[indice]){
        indice++;
        if(indice >= catalogo[truco_activo].longitud){
            sumarpuntos();
            n_nitros++;
            en_truco         = false;
            indice           = 0;
            truco_completado = true;
            truco_hecho      = true;
        }
    } else {
        en_truco         = false;
        indice           = 0;
        truco_completado = false;
        fallo            = true;
        bloquear(60);
    }
}

bool JugadorBMX::n_aciertos() {
    return indice > 0;
}

void JugadorBMX::sumarpuntos() {
    puntaje += catalogo[truco_activo].puntos;
}

void JugadorBMX::secuencia() {}

void JugadorBMX::cancelarTruco()
{
    if(en_truco && !truco_completado){
        fallo = true;
        bloquear(60);
    }
    en_truco         = false;
    indice           = 0;
    truco_completado = false;
    truco_hecho      = false;
}

void JugadorBMX::activarNitro()
{
    if(n_nitros > 0 && getSalto() < 13){
        n_nitros--;
        setSalto(getSalto() + 5);
    } else if(n_nitros > 0){
        n_nitros--;
    }
}

int  JugadorBMX::getPuntaje() const
{
    return puntaje;
}
int  JugadorBMX::getNitros() const
{
    return n_nitros;
}
int  JugadorBMX::getTrucoActivo() const
{
    return truco_activo;
}
int  JugadorBMX::getIndice() const
{
    return indice;
}
bool JugadorBMX::estaEnTruco() const
{
    return en_truco;
}
bool JugadorBMX::getTrucoHecho() const
{
    return truco_hecho;
}
void JugadorBMX::iniciarTruco()
{
    if(en_truco) return;
    truco_activo     = QRandomGenerator::global()->bounded(3);
    indice           = 0;
    en_truco         = true;
    truco_completado = false;
}
bool JugadorBMX::getTrucoCompletado() const { return truco_completado; }
bool JugadorBMX::getFallo()        const { return fallo;            }
void JugadorBMX::resetFallo()            { fallo = false;           }
