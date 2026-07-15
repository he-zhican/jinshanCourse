#ifndef UI_MAINWINDOW_H
#define UI_MAINWINDOW_H

#include <QtCore/QVariant>
#include <QtWidgets/QApplication>

#include <QHBoxLayout>
#include <QPushButton>

QT_BEGIN_NAMESPACE

class Ui_MainWindow {
public:
    QWidget* centerWidget;
    QPushButton* loginBtn;
    QPushButton* purchaseBtn;
    QHBoxLayout* hBox;

    void setupUi(QMainWindow* MainWindow) {
        if (MainWindow->objectName().isEmpty())
            MainWindow->setObjectName("MainWindow");
        MainWindow->resize(1050, 600);
        MainWindow->setMinimumSize(1050, 600);
        centerWidget = new QWidget(MainWindow);
        MainWindow->setCentralWidget(centerWidget);
        hBox = new QHBoxLayout(MainWindow);
        loginBtn = new QPushButton(MainWindow);
        loginBtn->setText("登录");
        purchaseBtn = new QPushButton(MainWindow);
        purchaseBtn->setText("购买");
        hBox->addWidget(loginBtn);
        hBox->addWidget(purchaseBtn);
        centerWidget->setLayout(hBox);
        retranslateUi(MainWindow);
        QMetaObject::connectSlotsByName(MainWindow);
    } // setupUi

    void retranslateUi(QMainWindow* MainWindow) {
        MainWindow->setWindowTitle(QCoreApplication::translate("ShadowDialog", "ShadowDialog", nullptr));
    } // retranslateUi
};

namespace Ui {
class MainWindow : public Ui_MainWindow {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_MAINWINDOW_H