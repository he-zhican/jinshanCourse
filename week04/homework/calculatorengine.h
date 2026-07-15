#ifndef _CALCULATOR_ENGINE_H_
#define _CALCULATOR_ENGINE_H_

#include <QList>

class CalculatorEngine {
public:
    CalculatorEngine();
    ~CalculatorEngine();

    void inputDigit(const QString& digit);  // 输入数字
    void inputDecimalPoint();  // 输入小数点
    void inputUnaryOperator(const QString& unaryOp); // 输入一元运算符（sqrt,√,negate,1/x）
    void inputBinaryOperator(const QString& binaryOp);  // 输入二元运算符（+,-,*,/）
    void inputEqual();
    void inputPercent();
    void inputBackspace();
    void clear();  // 清除全部
    void clearEntry();  // 清楚当前输入

    void setCurrentInputText(const QString& input);

    QString displayCurrentText() const;
    QString displayCalculateProcessText() const;
    QString displayHistoryText();
private:
    const size_t MAX_INPUT_LENGTH = 16;  // 输入的最大长度

    QString m_currentInput;        // 当前显示的数字
    QString m_pendingOperator;     // 当前等待运算的操作符（+ - * /）
    QString m_calculateProcess;    // 显示在lable上的运算过程
    double m_storedOperand;        // 暂存的运算数
    bool m_waitingForOperand;      // 是否等待新的操作数
    bool m_isInputchanged;         // 记录当前输入是否发生改变

    QString m_history;             // 历史记录

    bool calculate(double rightOperand);
};

#endif // _CALCULATOR_ENGINE_H_