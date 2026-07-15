#include "logindialog.h"
#include <QHBoxLayout>
#include <QLineEdit>
#include <QPushButton>
#include <QVBoxLayout>

LoginDialog::LoginDialog(QWidget* parent) : QDialog(parent) {
    initLayout();
}

void LoginDialog::initLayout() {
    m_usernameInput = new QLineEdit(this);
    m_passwordInput = new QLineEdit(this);
    m_loginBtn = new QPushButton(this);
    m_loginBtn->setText("login");

    connect(m_loginBtn, &QPushButton::clicked, this, &LoginDialog::onLoginBtnClicked);

    auto vBox = new QVBoxLayout(this);

    vBox->addWidget(m_usernameInput);
    vBox->addWidget(m_passwordInput);
    vBox->addWidget(m_loginBtn);

    this->setLayout(vBox);
}

void LoginDialog::onLoginBtnClicked() {
    this->accept();
}