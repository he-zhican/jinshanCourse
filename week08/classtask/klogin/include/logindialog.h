#ifndef LOGINDIALOG_H
#define LOGINDIALOG_H

#include <QDialog>
#include <QWidget>

class QLineEdit;
class QPushButton;

class LoginDialog : public QDialog {
public:
    explicit LoginDialog(QWidget* parent = nullptr);

private:
    QLineEdit* m_usernameInput = nullptr;
    QLineEdit* m_passwordInput = nullptr;
    QPushButton* m_loginBtn = nullptr;

    void initLayout();

private slots:
    void onLoginBtnClicked();
};

#endif // !LOGINDIALOG_H