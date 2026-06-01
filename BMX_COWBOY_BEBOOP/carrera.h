#ifndef CARRERA_H
#define CARRERA_H

#include <QWidget>
#include <QTimer>
#include <QPainter>
#include <QPixmap>
#include "corredor.h"
#include <QVector>
#include "obstaculo.h"
#include "barrera.h"
#include "bache.h"
#include "Acantilado.h"
#include "aceite.h"
#include "nitro.h"
#include "rampa.h"
#include "enemigo.h"
#include <QMediaPlayer>
#include <QAudioOutput>

namespace Ui {
class Carrera;
}

class Carrera : public QWidget
{
    Q_OBJECT
signals:
    void volver();
protected:
    void keyPressEvent(QKeyEvent* event) override;
    void keyReleaseEvent(QKeyEvent* event) override;
    void paintEvent(QPaintEvent* event) override;
    void pintarcont(QPainter &painter);

public:
    explicit Carrera(short dificultad,QWidget *parent = nullptr);
    ~Carrera();
    void agregarobs(short tipo,float x,float y);
    void agregarram(float x, float y);
    void dibujarPista(QPainter& painter);
    void dibujarnitros(QPainter& painter);
    void cargarMapa();
    void reiniciar();
    void actualizarfinal();

private slots:
    void on_pushButton_clicked();
    void onTimer();

    void on_boton_reiniciar_clicked();

private:
    QMediaPlayer* musica;
    QAudioOutput* musica_;

    QMediaPlayer* crahs_so;
    QAudioOutput* crash_ou;

    QMediaPlayer* nitro_so;
    QAudioOutput* nitro_ou;

    QPixmap sprite_pista;
    QPixmap n_nitro;
    QPixmap nitro_sprite;
    QPixmap linea_meta;
    QPixmap victory;
    QPixmap lose;

    Obstaculo* obstaculos[200];
    Rampa* rampas[50];
    QTimer* timer;
    Corredor jug;
    Enemigo enemigo;
    bool tecla_izq, tecla_der, tecla_up, tecla_dw,nitro;
    Ui::Carrera *ui;
    short n_obstaculos;
    short n_rampas;
    short x_meta;
    bool final;
    float inicio;
    bool actualizado;
};

#endif // CARRERA_H
