#ifndef JUGADORBMX_H
#define JUGADORBMX_H
#include "corredor_bmx.h"
#include "truco.h"
#include <QPixmap>

class JugadorBMX : public Corredor_bmx
{
private:
    Truco   catalogo[3];
    int     indice;
    int     truco_activo;
    bool    en_truco;
    bool    truco_completado;
    bool    truco_hecho;
    bool    fallo;
    int     n_nitros;
    int     puntaje;

    QPixmap sp_jugador;
    QPixmap sp_rampa_jug;
    QPixmap sp_truco1;
    QPixmap sp_truco2;
    QPixmap sp_truco3;
    QPixmap sp_penalizacion;

    int  frame_anim;
    int  frame_timer;
    bool en_rampa_anim;

public:
    JugadorBMX();
    JugadorBMX(const JugadorBMX& otro);
    JugadorBMX& operator=(const JugadorBMX& otro);

    void pintar(QPainter& painter) override;
    void setEnRampa(bool r);

    void iniciarTruco();
    void hacerprueba(Qt::Key tecla);
    bool n_aciertos();
    void sumarpuntos();
    void secuencia();
    void cancelarTruco();
    void activarNitro();
    void resetFallo();

    int  getPuntaje()          const;
    int  getNitros()           const;
    int  getTrucoActivo()      const;
    int  getIndice()           const;
    bool estaEnTruco()         const;
    bool getTrucoHecho()       const;
    bool getTrucoCompletado()  const;
    bool getFallo()            const;
};

#endif // JUGADORBMX_H
