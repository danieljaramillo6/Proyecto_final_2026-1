/********************************************************************************
** Form generated from reading UI file 'carrera.ui'
**
** Created by: Qt User Interface Compiler version 6.10.2
**
** WARNING! All changes made in this file will be lost when recompiling UI file!
********************************************************************************/

#ifndef UI_CARRERA_H
#define UI_CARRERA_H

#include <QtCore/QVariant>
#include <QtWidgets/QApplication>
#include <QtWidgets/QLabel>
#include <QtWidgets/QPushButton>
#include <QtWidgets/QWidget>

QT_BEGIN_NAMESPACE

class Ui_Carrera
{
public:
    QPushButton *pushButton;
    QPushButton *boton_reiniciar;
    QLabel *jugpoints;
    QLabel *enemyp;

    void setupUi(QWidget *Carrera)
    {
        if (Carrera->objectName().isEmpty())
            Carrera->setObjectName("Carrera");
        Carrera->resize(1180, 604);
        pushButton = new QPushButton(Carrera);
        pushButton->setObjectName("pushButton");
        pushButton->setGeometry(QRect(990, 0, 93, 29));
        pushButton->setCursor(QCursor(Qt::CursorShape::BusyCursor));
        boton_reiniciar = new QPushButton(Carrera);
        boton_reiniciar->setObjectName("boton_reiniciar");
        boton_reiniciar->setGeometry(QRect(880, 0, 93, 29));
        jugpoints = new QLabel(Carrera);
        jugpoints->setObjectName("jugpoints");
        jugpoints->setGeometry(QRect(210, 10, 161, 20));
        QFont font;
        font.setPointSize(11);
        font.setBold(true);
        jugpoints->setFont(font);
        enemyp = new QLabel(Carrera);
        enemyp->setObjectName("enemyp");
        enemyp->setGeometry(QRect(410, 10, 161, 20));
        enemyp->setFont(font);

        retranslateUi(Carrera);

        QMetaObject::connectSlotsByName(Carrera);
    } // setupUi

    void retranslateUi(QWidget *Carrera)
    {
        Carrera->setWindowTitle(QCoreApplication::translate("Carrera", "Form", nullptr));
        pushButton->setText(QCoreApplication::translate("Carrera", "Salir", nullptr));
        boton_reiniciar->setText(QCoreApplication::translate("Carrera", "Reiniciar", nullptr));
        jugpoints->setText(QString());
        enemyp->setText(QString());
    } // retranslateUi

};

namespace Ui {
    class Carrera: public Ui_Carrera {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_CARRERA_H
