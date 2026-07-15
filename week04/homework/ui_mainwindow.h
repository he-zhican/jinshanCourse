#ifndef UI_MAINWINDOW_H
#define UI_MAINWINDOW_H

#include <QtCore/QVariant>
#include <QtGui/QIcon>
#include <QtWidgets/QApplication>
#include <QtWidgets/QMainWindow>
#include <QtWidgets/QWidget>
#include <QtWidgets/QLabel>
#include <QtWidgets/QLineEdit>
#include <QtWidgets/QPushButton>
#include <QtWidgets/QGridLayout>
#include <QtWidgets/QVBoxLayout>
#include <QtWidgets/QDockWidget>
#include <QtWidgets/qscrollarea.h>

QT_BEGIN_NAMESPACE

class Ui_MainWindow {
public:
    QWidget* centralwidget;
    QVBoxLayout* mainLayout;
    // 调用历史记录按钮
    QPushButton* toggleHistoryBtn;
    QLabel* calculateResLabel;
    QLineEdit* numLineEdit;
    // Button 网格布局
    QWidget* buttonWidget;
    QGridLayout* gridLayout;
    // 历史记录组件
    QDockWidget* historyDockWidget;
    QScrollArea* historyScrollArea;
    QWidget* historyContainer;
    QVBoxLayout* historyContainerLayout;
    QLabel* historyLabel;
    QPushButton* deleteHistoryBtn;
    // 计算按钮
    QPushButton* divisionBtn;
    QPushButton* multiplyBtn;
    QPushButton* minusBtn;
    QPushButton* addBtn;
    QPushButton* percentBtn;
    QPushButton* extractionBtn;
    QPushButton* squareBtn;
    QPushButton* divideOneBtn;
    QPushButton* negateBtn;
    QPushButton* backspaceBtn;
    QPushButton* CEBtn;
    QPushButton* CBtn;
    QPushButton* equalBtn;
    QPushButton* pointBtn;
    QPushButton* numZeroBtn;
    QPushButton* numOneBtn;
    QPushButton* numTwoBtn;
    QPushButton* numThreeBtn;
    QPushButton* numFourBtn;
    QPushButton* numFiveBtn;
    QPushButton* numSixBtn;
    QPushButton* numSevenBtn;
    QPushButton* numEightBtn;
    QPushButton* numNineBtn;

    void setupUi(QMainWindow* MainWindow) {
        if (MainWindow->objectName().isEmpty())
            MainWindow->setObjectName("MainWindow");
        MainWindow->resize(325, 500);
        MainWindow->setMinimumSize(QSize(325, 500));
        QIcon icon(":/images/calculator.png");
        MainWindow->setWindowIcon(icon);

        // 中心布局
        centralwidget = new QWidget(MainWindow);
        centralwidget->setObjectName("centralwidget");
        MainWindow->setCentralWidget(centralwidget);

        // 主体垂直布局
        mainLayout = new QVBoxLayout(centralwidget);
        mainLayout->setContentsMargins(16, 0, 16, 16);
        mainLayout->setSpacing(12);

        // 历史记录按钮
        toggleHistoryBtn = new QPushButton(centralwidget);
        toggleHistoryBtn->setObjectName("toggleHistoryBtn");
        toggleHistoryBtn->setFixedSize(QSize(35, 35));
        toggleHistoryBtn->setIcon(QIcon(":/images/history.png"));
        mainLayout->addWidget(toggleHistoryBtn, 0, Qt::AlignRight);

        // 计算过程显示
        calculateResLabel = new QLabel(centralwidget);
        calculateResLabel->setObjectName("calculateResLabel");
        calculateResLabel->setMinimumHeight(50);
        calculateResLabel->setAlignment(Qt::AlignRight | Qt::AlignVCenter);
        calculateResLabel->setFont(QFont("Arial", 28));
        mainLayout->addWidget(calculateResLabel);

        // 当前输入显示
        numLineEdit = new QLineEdit(centralwidget);
        numLineEdit->setObjectName("numLineEdit");
        numLineEdit->setMinimumHeight(50);
        numLineEdit->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Minimum);
        numLineEdit->setFont(QFont("Arial", 32, QFont::Bold));
        numLineEdit->setAlignment(Qt::AlignRight | Qt::AlignVCenter);
        numLineEdit->setReadOnly(true);
        numLineEdit->setPlaceholderText("0");
        mainLayout->addWidget(numLineEdit);

        // 计算按钮网格布局
        buttonWidget = new QWidget(centralwidget);
        buttonWidget->setObjectName("buttonWidget");
        gridLayout = new QGridLayout(buttonWidget);
        gridLayout->setContentsMargins(0, 0, 0, 0);
        gridLayout->setSpacing(5);
        for (int c = 0; c < 4; ++c) gridLayout->setColumnStretch(c, 1);
        for (int r = 0; r < 6; ++r) gridLayout->setRowStretch(r, 1);

        // Button 工厂函数
        auto makeBtn = [&](const QString& name, const QString& text = QString(), const QIcon& ic = QIcon()) {
            QPushButton* b = new QPushButton(buttonWidget);
            b->setObjectName(name);
            if (!ic.isNull()) b->setIcon(ic);
            if (!text.isEmpty()) b->setText(text);
            b->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Expanding);
            return b;
        };

        // Row 0
        percentBtn = makeBtn("percentBtn", "%");
        CEBtn = makeBtn("CEBtn", "CE");
        CBtn = makeBtn("CBtn", "C");
        backspaceBtn = makeBtn("backspaceBtn", QString(), QIcon(":/images/shanchu.png"));
        gridLayout->addWidget(percentBtn, 0, 0);
        gridLayout->addWidget(CEBtn, 0, 1);
        gridLayout->addWidget(CBtn, 0, 2);
        gridLayout->addWidget(backspaceBtn, 0, 3);
        // Row 1
        divideOneBtn = makeBtn("divideOneBtn", "1/x");
        squareBtn = makeBtn("squareBtn", QString(), QIcon(":/images/pingfang.png"));
        extractionBtn = makeBtn("extractionBtn", QString(), QIcon(":/images/genhao.png"));
        divisionBtn = makeBtn("divisionBtn", QString::fromUtf8("\xC3\xB7"));
        gridLayout->addWidget(divideOneBtn, 1, 0);
        gridLayout->addWidget(squareBtn, 1, 1);
        gridLayout->addWidget(extractionBtn, 1, 2);
        gridLayout->addWidget(divisionBtn, 1, 3);
        // Row 2
        numSevenBtn = makeBtn("numSevenBtn", "7");
        numEightBtn = makeBtn("numEightBtn", "8");
        numNineBtn = makeBtn("numNineBtn", "9");
        multiplyBtn = makeBtn("multiplyBtn", QString::fromUtf8("\xC3\x97"));
        gridLayout->addWidget(numSevenBtn, 2, 0);
        gridLayout->addWidget(numEightBtn, 2, 1);
        gridLayout->addWidget(numNineBtn, 2, 2);
        gridLayout->addWidget(multiplyBtn, 2, 3);
        // Row 3
        numFourBtn = makeBtn("numFourBtn", "4");
        numFiveBtn = makeBtn("numFiveBtn", "5");
        numSixBtn = makeBtn("numSixBtn", "6");
        minusBtn = makeBtn("minusBtn", "-");
        gridLayout->addWidget(numFourBtn, 3, 0);
        gridLayout->addWidget(numFiveBtn, 3, 1);
        gridLayout->addWidget(numSixBtn, 3, 2);
        gridLayout->addWidget(minusBtn, 3, 3);
        // Row 4
        numOneBtn = makeBtn("numOneBtn", "1");
        numTwoBtn = makeBtn("numTwoBtn", "2");
        numThreeBtn = makeBtn("numThreeBtn", "3");
        addBtn = makeBtn("addBtn", "+");
        gridLayout->addWidget(numOneBtn, 4, 0);
        gridLayout->addWidget(numTwoBtn, 4, 1);
        gridLayout->addWidget(numThreeBtn, 4, 2);
        gridLayout->addWidget(addBtn, 4, 3);
        // Row 5
        negateBtn = makeBtn("negateBtn", "+/-");
        numZeroBtn = makeBtn("numZeroBtn", "0");
        pointBtn = makeBtn("pointBtn", ".");
        equalBtn = makeBtn("equalBtn", "=");
        gridLayout->addWidget(negateBtn, 5, 0);
        gridLayout->addWidget(numZeroBtn, 5, 1);
        gridLayout->addWidget(pointBtn, 5, 2);
        gridLayout->addWidget(equalBtn, 5, 3);

        mainLayout->addWidget(buttonWidget);

        // 历史记录 Dock
        historyDockWidget = new QDockWidget(MainWindow);
        historyDockWidget->setObjectName("historyDockWidget");
        historyDockWidget->setFixedWidth(350);
        historyDockWidget->setTitleBarWidget(new QWidget());

        // 滚动区域与容器
        historyScrollArea = new QScrollArea(historyDockWidget);
        historyScrollArea->setFrameShape(QFrame::NoFrame);
        historyScrollArea->setWidgetResizable(true);
        historyScrollArea->setObjectName("historyScrollArea");
        historyContainer = new QWidget();
        historyContainer->setObjectName("historyContainer");
        historyContainerLayout = new QVBoxLayout(historyContainer);
        historyContainerLayout->setContentsMargins(0, 0, 0, 0);
        historyContainerLayout->setSpacing(6);
        historyContainerLayout->addStretch();

        historyLabel = new QLabel("历史记录");
        historyLabel->setObjectName("historyLabel");
        deleteHistoryBtn = new QPushButton();
        deleteHistoryBtn->setObjectName("deleteHistoryBtn");
        deleteHistoryBtn->setIcon(QIcon(":/images/delete.png"));
        deleteHistoryBtn->setFixedSize(QSize(42, 42));

        // 外层容器用于包裹：历史记录标签、滚动区、底部删除按钮
        QWidget* historyWrapper = new QWidget(historyDockWidget);
        QVBoxLayout* historyWrapperLayout = new QVBoxLayout(historyWrapper);
        historyWrapperLayout->setContentsMargins(0, 0, 0, 0);
        historyWrapperLayout->setSpacing(6);
        historyWrapperLayout->addWidget(historyLabel, 0, Qt::AlignLeft);
        historyWrapperLayout->addWidget(historyScrollArea);
        historyWrapperLayout->addWidget(deleteHistoryBtn,0,Qt::AlignRight);

        historyScrollArea->setWidget(historyContainer);
        historyDockWidget->setWidget(historyWrapper);
        MainWindow->addDockWidget(Qt::RightDockWidgetArea, historyDockWidget);
        historyDockWidget->hide();

        // 为操作按钮设置class属性，方便在 qss 中设置样式
        for (auto op : { divisionBtn, multiplyBtn, minusBtn, addBtn,
                        percentBtn, extractionBtn, squareBtn, divideOneBtn }) {
            op->setProperty("class", "operator");
        }

        retranslateUi(MainWindow);
        QMetaObject::connectSlotsByName(MainWindow);
    }

    void retranslateUi(QMainWindow* MainWindow) {
        MainWindow->setWindowTitle(QCoreApplication::translate("MainWindow", "QT Calculator", nullptr));
    }
};

namespace Ui { class MainWindow : public Ui_MainWindow {}; }

QT_END_NAMESPACE

#endif // UI_MAINWINDOW_H