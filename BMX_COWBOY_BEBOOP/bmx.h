#ifndef BMX_H
#define BMX_H

#include <QWidget>
#include <QTimer>
#include <QPainter>
#include <QPixmap>
#include <QFile>
#include <QTextStream>
#include <QVector>
#include <QMediaPlayer>
#include <QAudioOutput>
#include "jugadorbmx.h"
#include "rampa_bmx.h"

namespace Ui {
class BMX;
}

class BMX : public QWidget
{
    Q_OBJECT
signals:
    void volver();
protected:
    void keyPressEvent(QKeyEvent* event)   override;
    void keyReleaseEvent(QKeyEvent* event) override;
    void paintEvent(QPaintEvent* event)    override;
public:
    explicit BMX(QWidget *parent = nullptr);
    ~BMX();
    void agregarram(float x, float y);
    void dibujarPista(QPainter& painter);
    void dibujarHUD(QPainter& painter);
    void dibujarQTE(QPainter& painter);
    void dibujarFin(QPainter& painter);
    void guardarPuntaje();
    void cargarPuntajes();
private slots:
    void on_pushButton_clicked();
    void on_pushButton_2_clicked();
    void onTimer();
    void onSegundo();
private:
    Rampa_bmx*   rampas[80];
    QTimer*      timer;
    QTimer*      timer_seg;
    JugadorBMX   jug;
    QPixmap      sp_hangar;
    QPixmap      sp_final;
    QMediaPlayer* musica;
    QAudioOutput* musica_;
    QVector<int> mejores_puntajes;
    bool  tecla_izq;
    bool  tecla_der;
    short n_rampas;
    float   tiempo;
    bool  juego_activo;
    Ui::BMX *ui;
};

#endif // BMX_H
