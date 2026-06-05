#include "mainwindow.h"
#include "./ui_mainwindow.h"
#include "carrera.h"
#include <QInputDialog>
#include "bmx.h"
#include <QApplication>

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{
    fondo=QPixmap(":/sprites/fondo.png");
    ui->setupUi(this);
}

MainWindow::~MainWindow()
{
    delete ui;
}

void MainWindow::on_pushButton_clicked()
{
    QStringList opciones = {"Fácil", "Medio", "Difícil"};
    bool ok;
    QString seleccion = QInputDialog::getItem(this, "Dificultad","Selecciona dificultad:", opciones, 1, false, &ok);
    if(!ok) return;
    if(seleccion == "Fácil")dificultad=1;
    else if(seleccion == "Medio")dificultad=2;
    else dificultad=3;

    Carrera* carrera = new Carrera(dificultad, nullptr); // ← nullptr en vez de this
    carrera->show();
    this->hide();
    connect(carrera, &Carrera::volver, this, [this, carrera](){
        carrera->deleteLater();
        this->show();
    });
}

void MainWindow::on_pushButton_2_clicked()
{
    BMX *b = new BMX();
    b->show();
    this->hide();
    connect(b, &BMX::volver, this, [this, b](){
        b->close();
        this->show();
    });
}

void MainWindow::paintEvent(QPaintEvent* event){
    QPainter painter(this);
    painter.drawPixmap(0, 0, width(), height(), fondo);

void MainWindow::on_pushButton_3_clicked()
{
    QApplication::quit();
65d68c31e294a89b598fcd8e270393ac7894d624
}
