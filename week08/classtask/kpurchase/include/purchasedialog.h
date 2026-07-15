#ifndef PURCHASEDIALOG_H
#define PURCHASEDIALOG_H

#include <QDialog>
#include <QWidget>

class QLabel;
class QPushButton;

class PurchaseDialog : public QDialog {
public:
    explicit PurchaseDialog(QWidget* parent = nullptr);

private:
    QLabel* m_infoLabel = nullptr;
    QPushButton* m_purchaseBtn = nullptr;

    void initLayout();

private slots:
    void onPurchaseBtnClicked();
};

#endif // !PURCHASEDIALOG_H