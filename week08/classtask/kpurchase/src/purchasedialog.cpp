#include "purchasedialog.h"
#include <QLabel>
#include <QPushButton>
#include <QVBoxLayout>

PurchaseDialog::PurchaseDialog(QWidget* parent) : QDialog(parent) {
    initLayout();
}

void PurchaseDialog::initLayout() {
    m_infoLabel = new QLabel(this);
    m_infoLabel->setText("this is a purchase dialog");
    m_purchaseBtn = new QPushButton(this);
    m_purchaseBtn->setText("purchase");

    connect(m_purchaseBtn, &QPushButton::clicked, this, &PurchaseDialog::onPurchaseBtnClicked);

    QVBoxLayout* vBox = new QVBoxLayout(this);
    vBox->addWidget(m_infoLabel);
    vBox->addWidget(m_purchaseBtn);
}

void PurchaseDialog::onPurchaseBtnClicked() {
    this->accept();
}