#include "bmx.h"
#include "ui_bmx.h"
#include <QKeyEvent>
#include <QPainter>
#include <QFile>
#include <QTextStream>
#include <algorithm>

BMX::BMX(QWidget *parent)
    : QWidget(parent)
    , ui(new Ui::BMX)
{
    ui->setupUi(this);
    setFixedSize(1200, 720);

    n_rampas     = 0;
    tiempo       = 90;
    juego_activo = true;
    tecla_der    = false;
    tecla_izq    = false;

    sp_hangar = QPixmap(":/sprites_bmx/sprites/hangar.png");
    sp_final  = QPixmap(":/sprites_bmx/sprites/final.png");

    cargarPuntajes();

    for(int i = 1; i <= 80; i++)
        agregarram(i * 2600, 380);

    timer = new QTimer(this);
    connect(timer, &QTimer::timeout, this, &BMX::onTimer);
    timer->start(16);

    timer_seg = new QTimer(this);
    connect(timer_seg, &QTimer::timeout, this, &BMX::onSegundo);
    timer_seg->start(1000);

    musica  = new QMediaPlayer(this);
    musica_ = new QAudioOutput(this);
    musica->setAudioOutput(musica_);
    musica->setSource(QUrl("qrc:/audio/The Spike Cry.mp3"));
    musica->setLoops(QMediaPlayer::Infinite);
    musica_->setVolume(0.5f);
    musica->play();
}

BMX::~BMX()
{
    for(int i = 0; i < n_rampas; i++) delete rampas[i];
    delete ui;
}

void BMX::onSegundo()
{
    if(!juego_activo) return;
    tiempo--;
    if(tiempo <= 0){
        tiempo       = 0;
        juego_activo = false;
        timer->stop();
        timer_seg->stop();
        guardarPuntaje();
        update();
    }
}

void BMX::onTimer()
{
    if(!juego_activo) return;

    jug.acelerar(tecla_der, tecla_izq);

    bool enrampa = false;
    for(int i = 0; i < n_rampas; i++){
        if(rampas[i]->arriba_rampa(jug.getX(), jug.getY(), 10, 15)){
            rampas[i]->actz(jug);
            enrampa = true;
            break;
        }
    }

    if(!enrampa) jug.estavolando(false);

    jug.setEnRampa(enrampa);
    jug.caer();

    if(jug.getVolando() && !jug.estaEnTruco() && !jug.getTrucoHecho())
        jug.iniciarTruco();

    if(!jug.getVolando()){
        if(jug.getTrucoCompletado()){
            tiempo += 0.5;
        } else if(jug.getFallo()){
            tiempo -= 5;
            if(tiempo < 0) tiempo = 0;
        }
        jug.resetFallo();
        jug.cancelarTruco();
        for(int i = 0; i < n_rampas; i++)
            rampas[i]->resetear();
    }

    jug.mover();
    update();
}

void BMX::paintEvent(QPaintEvent*)
{
    QPainter painter(this);
    dibujarPista(painter);

    for(int i = 0; i < n_rampas; i++)
        rampas[i]->dibujar(painter, jug.getcam_x());

    jug.pintar(painter);
    dibujarHUD(painter);

    if(jug.estaEnTruco())
        dibujarQTE(painter);

    if(!juego_activo)
        dibujarFin(painter);
}

void BMX::keyPressEvent(QKeyEvent* event)
{
    if(!juego_activo) return;

    if(event->key() == Qt::Key_A) tecla_izq = true;
    if(event->key() == Qt::Key_D) tecla_der = true;
    if(event->key() == Qt::Key_F) jug.activarNitro();

    Qt::Key k = static_cast<Qt::Key>(event->key());
    if(k == Qt::Key_H || k == Qt::Key_J || k == Qt::Key_K || k == Qt::Key_L)
        if(jug.estaEnTruco() && jug.getVolando()) jug.hacerprueba(k);
}

void BMX::keyReleaseEvent(QKeyEvent* event)
{
    if(event->key() == Qt::Key_A) tecla_izq = false;
    if(event->key() == Qt::Key_D) tecla_der = false;
}

void BMX::agregarram(float x, float y)
{
    if(n_rampas >= 50) return;
    rampas[n_rampas++] = new Rampa_bmx(x, y);
}

void BMX::guardarPuntaje()
{
    mejores_puntajes.append(jug.getPuntaje());
    std::sort(mejores_puntajes.begin(), mejores_puntajes.end(), std::greater<int>());
    if(mejores_puntajes.size() > 10)
        mejores_puntajes.resize(10);

    QFile archivo("puntajes.txt");
    if(archivo.open(QIODevice::WriteOnly | QIODevice::Text)){
        QTextStream out(&archivo);
        for(int p : mejores_puntajes)
            out << p << "\n";
        archivo.close();
    }
}

void BMX::cargarPuntajes()
{
    mejores_puntajes.clear();
    QFile archivo("puntajes.txt");
    if(archivo.open(QIODevice::ReadOnly | QIODevice::Text)){
        QTextStream in(&archivo);
        while(!in.atEnd()){
            QString linea = in.readLine();
            if(!linea.isEmpty())
                mejores_puntajes.append(linea.toInt());
        }
        archivo.close();
    }
}

void BMX::dibujarPista(QPainter& painter)
{
    if(sp_hangar.isNull()){
        painter.fillRect(0, 0, width(), height(), Qt::black);
        return;
    }
    int tw     = sp_hangar.width();
    int offset = (int)jug.getcam_x() % tw;
    for(int px = -offset; px < width() + tw; px += tw)
        painter.drawPixmap(px, 0, tw, height(), sp_hangar);
}

void BMX::dibujarHUD(QPainter& painter)
{
    painter.fillRect(0, 0, width(), 45, QColor(0, 0, 0, 180));

    QFont f("Arial", 14, QFont::Bold);
    painter.setFont(f);

    painter.setPen(QColor(80, 220, 255));
    painter.drawText(20, 30, "PUNTOS: " + QString::number(jug.getPuntaje()));

    QColor colorTiempo = (tiempo <= 10) ? QColor(255, 80, 80) : Qt::white;
    painter.setPen(colorTiempo);
    painter.drawText(450, 30, QString("TIEMPO: %1").arg(tiempo));

    painter.setPen(QColor(255, 200, 0));
    painter.drawText(900, 30, "NITROS: " + QString::number(jug.getNitros()));
}

void BMX::dibujarQTE(QPainter& painter)
{
    QString nombres[3]    = {"SPIKE", "BEBOP", "SPACE COWBOY"};
    int     longitudes[3] = {2, 3, 4};
    QString teclas[3][4]  = {
        {"H","J","",""},
        {"H","J","K",""},
        {"H","J","K","L"}
    };

    int t = jug.getTrucoActivo();

    QFont fNombre("Arial", 18, QFont::Bold);
    painter.setFont(fNombre);
    painter.setPen(QColor(255, 220, 0));
    painter.drawText(QRect(0, 55, width(), 30), Qt::AlignCenter, nombres[t]);

    int n      = longitudes[t];
    int boxW   = 50;
    int gap    = 10;
    int startX = (width() - (n * boxW + (n-1) * gap)) / 2;
    int startY = 90;

    QFont fKey("Arial", 18, QFont::Bold);
    painter.setFont(fKey);

    for(int i = 0; i < n; i++){
        int bx = startX + i * (boxW + gap);
        QColor bg = (i < jug.getIndice()) ? QColor(40, 160, 70) :
                        (i == jug.getIndice()) ? QColor(255, 200, 0) :
                        QColor(50, 50, 70);
        painter.setBrush(bg);
        painter.setPen(Qt::white);
        painter.drawRoundedRect(bx, startY, boxW, boxW, 6, 6);
        painter.setPen(i < jug.getIndice() ? Qt::white : QColor(20,20,20));
        painter.drawText(QRect(bx, startY, boxW, boxW),
                         Qt::AlignCenter, teclas[t][i]);
    }
}

void BMX::dibujarFin(QPainter& painter)
{
    painter.fillRect(0, 0, width(), height(), QColor(0, 0, 0, 200));

    QFont fBig("Arial", 36, QFont::Bold);
    painter.setFont(fBig);
    painter.setPen(QColor(255, 215, 0));
    painter.drawText(QRect(0, 50, width(), 80),
                     Qt::AlignCenter, "GAME OVER");

    QFont fMed("Arial", 18, QFont::Bold);
    painter.setFont(fMed);
    painter.setPen(Qt::white);

    painter.drawText(QRect(0, 140, width(), 40), Qt::AlignCenter,
                     "PUNTOS: " + QString::number(jug.getPuntaje()));
    painter.drawText(QRect(0, 185, width(), 40), Qt::AlignCenter,
                     "NITROS RESTANTES: " + QString::number(jug.getNitros()));

    painter.setPen(QColor(255, 215, 0));
    QFont fTop("Arial", 16, QFont::Bold);
    painter.setFont(fTop);
    painter.drawText(QRect(0, 240, width(), 35), Qt::AlignCenter, "TOP 10");

    painter.setPen(Qt::white);
    QFont fLista("Arial", 14);
    painter.setFont(fLista);
    for(int i = 0; i < mejores_puntajes.size(); i++){
        QString linea = QString("%1. %2 pts").arg(i+1).arg(mejores_puntajes[i]);
        painter.drawText(QRect(0, 280 + i * 30, width(), 28),
                         Qt::AlignCenter, linea);
    }
}

void BMX::on_pushButton_clicked()
{
    musica->stop();
    emit volver();
}
void BMX::on_pushButton_2_clicked()
{
    musica->stop();
    BMX* nuevo = new BMX();
    nuevo->show();
    this->close();
}
