#include "mainwindow.h"
#include "logindialog.h"
#include "purchasedialog.h"
#include "ui_mainwindow.h"
#include <QGraphicsDropShadowEffect>

MainWindow::MainWindow(QWidget* parent) : QMainWindow(parent), ui(new Ui::MainWindow) {
    ui->setupUi(this);

    connect(ui->loginBtn, &QPushButton::clicked, this, &MainWindow::onLoginBtnClicked);
    connect(ui->purchaseBtn, &QPushButton::clicked, this, &MainWindow::onPurchaseBtnClicked);
}

MainWindow::~MainWindow() {
    delete ui;
}

void MainWindow::onLoginBtnClicked() {
    LoginDialog* loginDialog = new LoginDialog(this);
    QGraphicsDropShadowEffect* shadow = new QGraphicsDropShadowEffect(loginDialog);
    shadow->setOffset(0, 0);     //设置阴影距离
    shadow->setColor(Qt::white); //设置阴影颜色
    shadow->setBlurRadius(20);
    initSetShadow(loginDialog, shadow);
    loginDialog->exec();
}

void MainWindow::onPurchaseBtnClicked() {
    PurchaseDialog* purchaseDialog = new PurchaseDialog();
    QGraphicsDropShadowEffect* shadow = new QGraphicsDropShadowEffect(purchaseDialog);
    shadow->setOffset(0, 0);   //设置阴影距离
    shadow->setColor(Qt::red); //设置阴影颜色
    shadow->setBlurRadius(20);
    initSetShadow(purchaseDialog, shadow);
    purchaseDialog->exec();
}

// 使用函数设置对话框的阴影
void MainWindow::initSetShadow(QDialog* dialog, QGraphicsDropShadowEffect* shadow) {
    dialog->setWindowFlags(Qt::Dialog | Qt::FramelessWindowHint | dialog->windowFlags());
    dialog->setAttribute(Qt::WA_TranslucentBackground, true);

    QWidget* widget = new QWidget(dialog);
    widget->setObjectName("widgetShadow");
    widget->setGraphicsEffect(shadow);                                             //设置阴影
    widget->setStyleSheet("#widgetShadow{background:#f5f5f5;border-radius:5px;}"); //设置一下样式表，否则子窗口也会跟着透明

    QSize s = dialog->size();
    widget->resize(s);
    dialog->resize(s.width() + 20, s.height() + 20);
    widget->move(10, 10);
    for (QWidget* w : dialog->findChildren<QWidget*>()) {
        if (w != widget) {
            if (w->parent() == dialog) {
                QRect r = w->geometry();
                w->setParent(widget);
                w->setGeometry(r);
            }
        }
    }
}