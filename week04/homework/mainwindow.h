#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include "calculatorEngine.h"
#include <QPushButton>
#include <QKeyEvent>

QT_BEGIN_NAMESPACE
namespace Ui { class MainWindow; }
QT_END_NAMESPACE

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    MainWindow(QWidget *parent = nullptr);
    ~MainWindow();

    void handleButtonClick(const QPushButton* btn);
    QPushButton* buttonForKey(int key);
    void bindSlotForButtons();

protected:
    void keyPressEvent(QKeyEvent* event) override;
    void resizeEvent(QResizeEvent* event) override;
    bool eventFilter(QObject* watched, QEvent* event) override;

private:
    Ui::MainWindow *ui;
    CalculatorEngine m_calc;
    const int m_historyShowThreshold = 600;

    QWidget* makeHistoryWidgetItem(QString& history);
};
#endif // MAINWINDOW_H
