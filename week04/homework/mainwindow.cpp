#include "mainwindow.h"
#include "ui_mainwindow.h"
#include <QList>
#include <QDebug>
#include <QMouseEvent>

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{
    ui->setupUi(this);

    // 初始状态：根据宽度显示或隐藏历史记录
    if (width() > m_historyShowThreshold)
        ui->historyDockWidget->show();
    else
        ui->historyDockWidget->hide();

    bindSlotForButtons();
}

MainWindow::~MainWindow()
{
    delete ui;
}

void MainWindow::bindSlotForButtons()
{
    // 历史记录按钮
    connect(ui->toggleHistoryBtn, &QPushButton::clicked,
        this, [=]() {
            if (ui->historyDockWidget->isVisible()) {
                ui->historyDockWidget->hide();
                this->resize(this->width() - ui->historyDockWidget->width(), this->height());
            }
            else {
                this->resize(this->width() + ui->historyDockWidget->width(), this->height());
                ui->historyDockWidget->show();
            }
        });

    // 计算按钮
    QList<QPushButton*> buttons = ui->buttonWidget->findChildren<QPushButton*>();

    for (QPushButton* btn : buttons) {
        connect(btn, &QPushButton::clicked, this, [=]() {
            handleButtonClick(btn);
        });
    }

    // 清空历史记录按钮
    connect(ui->deleteHistoryBtn, &QPushButton::clicked,
        this, [=]() {
            QList<QWidget*> widgets = ui->historyContainer->findChildren<QWidget*>(QString("historyWidgetItem"));

            for (QWidget* widget : widgets) {
                ui->historyContainerLayout->removeWidget(widget);
                delete widget;
            }
        });
}

void MainWindow::keyPressEvent(QKeyEvent* event)
{
    QPushButton* btn = buttonForKey(event->key());
    if (!btn) {
        QMainWindow::keyPressEvent(event);
        return;
    }

    // 模拟发出 clicked() 信号
    btn->animateClick();
}

void MainWindow::resizeEvent(QResizeEvent* event)
{
    QMainWindow::resizeEvent(event);  // 先让布局、子控件正常处理

    int w = event->size().width();
    if (w > m_historyShowThreshold) {
        if (!ui->historyDockWidget->isVisible())
            ui->historyDockWidget->show();
    }
    else {
        if (ui->historyDockWidget->isVisible())
            ui->historyDockWidget->hide();
    }
}

bool MainWindow::eventFilter(QObject* watched, QEvent* event) {
    if (event->type() == QEvent::MouseButtonRelease) {
        if (QWidget* widget = qobject_cast<QWidget*>(watched)) {
            if (widget->objectName() == "historyWidgetItem") {
                // 找到里面的 QLabel
                QLabel* processLabel = widget->findChild<QLabel*>("calculateProcessLabel");
                QLabel* resultLabel = widget->findChild<QLabel*>("calculateResultLabel");
                if (processLabel && resultLabel) {
                    QString process = processLabel->text();
                    QString result = resultLabel->text();

                    // 去掉换行符（如果有 wrapByCount 的话）
                    process.replace("\n", "");

                    // 还原到计算界面
                    ui->numLineEdit->setText(result);
                    ui->calculateResLabel->setText(process);
                    m_calc.setCurrentInputText(result);
                }
                return true; // 表示事件处理完毕
            }
        }
    }
    return QMainWindow::eventFilter(watched, event);
}

QWidget* MainWindow::makeHistoryWidgetItem(QString& history)
{
    if (history.isEmpty())
        return nullptr;

    QString claculateProcess = history.split('\n')[0];
    QString calculateResult = history.split('\n')[1];

    QLabel* calculateProcessLabel = new QLabel();
    calculateProcessLabel->setObjectName("calculateProcessLabel");
    calculateProcessLabel->setAlignment(Qt::AlignRight);
    calculateProcessLabel->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Preferred);
    calculateProcessLabel->setText(  // 当计算过程超过一定长度时，自动换行
        [](const QString& s, int count) {
            QString out;
            for (int i = 0; i < s.length(); i += count) {
                out += s.mid(i, count);
                if (i + count < s.length())
                    out += '\n';
            }
            return out;
        }(claculateProcess, 30));

    QLabel* calculateResultLabel = new QLabel(calculateResult);
    calculateResultLabel->setObjectName("calculateResultLabel");
    calculateResultLabel->setAlignment(Qt::AlignRight);
    calculateResultLabel->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Preferred);

    QWidget* historyWidget = new QWidget();
    historyWidget->setObjectName("historyWidgetItem");
    historyWidget->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Preferred);
    QVBoxLayout* layout = new QVBoxLayout(historyWidget);
    layout->setSpacing(6);
    layout->addWidget(calculateProcessLabel, 0, Qt::AlignRight);
    layout->addWidget(calculateResultLabel, 0, Qt::AlignRight);

    historyWidget->installEventFilter(this);

    return historyWidget;
}

void MainWindow::handleButtonClick(const QPushButton* btn)
{
    if (btn == nullptr)
        return;
    QString name = btn->objectName();
    QString txt = btn->text();

    // 数字
    if (name.startsWith("num")) {
        m_calc.inputDigit(txt);
    }
    // 小数点
    else if (name == "pointBtn") {
        m_calc.inputDecimalPoint();
    }
    // 二元运算符
    else if (name == "addBtn" || name == "minusBtn" ||
        name == "multiplyBtn" || name == "divisionBtn") {
        m_calc.inputBinaryOperator(txt);
        QString history = m_calc.displayHistoryText();
        // 添加历史记录
        if (!history.isEmpty()) {
            ui->historyContainerLayout->insertWidget(0, makeHistoryWidgetItem(history));
        }
    }
    // 百分号
    else if (name == "percentBtn") {
        m_calc.inputPercent();
    }
    // 一元运算符
    else if (name == "negateBtn" || name == "squareBtn" ||
        name == "extractionBtn" || name == "divideOneBtn") {
        m_calc.inputUnaryOperator(name);
    }
    // 等号
    else if (name == "equalBtn") {
        m_calc.inputEqual();
        QString history = m_calc.displayHistoryText();
        // 添加历史记录
        if (!history.isEmpty()) {
            ui->historyContainerLayout->insertWidget(0, makeHistoryWidgetItem(history));
        }
    }
    // 清除
    else if (name == "CBtn") {
        m_calc.clear();
    }
    else if (name == "CEBtn") {
        m_calc.clearEntry();
    }
    // 退格
    else if (name == "backspaceBtn") {
        m_calc.inputBackspace();
    }

    // 更新显示
    ui->numLineEdit->setText(m_calc.displayCurrentText());
    ui->calculateResLabel->setText(m_calc.displayCalculateProcessText());
}

QPushButton* MainWindow::buttonForKey(int key)
{
    switch (key) {
        // 数字 0–9
    case Qt::Key_0: return ui->numZeroBtn;
    case Qt::Key_1: return ui->numOneBtn;
    case Qt::Key_2: return ui->numTwoBtn;
    case Qt::Key_3: return ui->numThreeBtn;
    case Qt::Key_4: return ui->numFourBtn;
    case Qt::Key_5: return ui->numFiveBtn;
    case Qt::Key_6: return ui->numSixBtn;
    case Qt::Key_7: return ui->numSevenBtn;
    case Qt::Key_8: return ui->numEightBtn;
    case Qt::Key_9: return ui->numNineBtn;

        // 小数点（'.' 或 ','）
    case Qt::Key_Period:
    case Qt::Key_Comma:
        return ui->pointBtn;

        // 二元运算符
    case Qt::Key_Plus:
    case Qt::Key_Equal:  // 加号在某些键盘上需要 Shift+'='
        return ui->addBtn;
    case Qt::Key_Minus:
        return ui->minusBtn;
    case Qt::Key_Asterisk:
        return ui->multiplyBtn;
    case Qt::Key_Slash:
        return ui->divisionBtn;

        // 等号（Enter/Return）
    case Qt::Key_Enter:
    case Qt::Key_Return:
        return ui->equalBtn;

        // 百分号（Shift+5）
    case Qt::Key_Percent:
        return ui->percentBtn;

        // 退格、清除、清除当前输入（Esc 键）
    case Qt::Key_Backspace:
        return ui->backspaceBtn;
    case Qt::Key_Delete:
        return ui->CBtn;
    case Qt::Key_Escape:
        return ui->CEBtn;

    default:
        return nullptr;
    }
}