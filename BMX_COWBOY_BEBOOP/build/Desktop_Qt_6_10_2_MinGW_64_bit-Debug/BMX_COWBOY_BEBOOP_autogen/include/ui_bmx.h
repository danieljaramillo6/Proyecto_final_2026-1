/********************************************************************************
** Form generated from reading UI file 'bmx.ui'
**
** Created by: Qt User Interface Compiler version 6.10.2
**
** WARNING! All changes made in this file will be lost when recompiling UI file!
********************************************************************************/

#ifndef UI_BMX_H
#define UI_BMX_H

#include <QtCore/QVariant>
#include <QtWidgets/QApplication>
#include <QtWidgets/QPushButton>
#include <QtWidgets/QWidget>

QT_BEGIN_NAMESPACE

class Ui_BMX
{
public:
    QPushButton *pushButton;
    QPushButton *pushButton_2;

    void setupUi(QWidget *BMX)
    {
        if (BMX->objectName().isEmpty())
            BMX->setObjectName("BMX");
        BMX->resize(400, 300);
        pushButton = new QPushButton(BMX);
        pushButton->setObjectName("pushButton");
        pushButton->setGeometry(QRect(310, 0, 90, 29));
        pushButton_2 = new QPushButton(BMX);
        pushButton_2->setObjectName("pushButton_2");
        pushButton_2->setGeometry(QRect(210, 0, 90, 29));

        retranslateUi(BMX);

        QMetaObject::connectSlotsByName(BMX);
    } // setupUi

    void retranslateUi(QWidget *BMX)
    {
        BMX->setWindowTitle(QCoreApplication::translate("BMX", "Form", nullptr));
        pushButton->setText(QCoreApplication::translate("BMX", "volver", nullptr));
        pushButton_2->setText(QCoreApplication::translate("BMX", "reiniciar", nullptr));
    } // retranslateUi

};

namespace Ui {
    class BMX: public Ui_BMX {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_BMX_H
