#include "calculatorengine.h"
#include <QDebug>

CalculatorEngine::CalculatorEngine(){
    clear();
}

CalculatorEngine::~CalculatorEngine()
{
}

void CalculatorEngine::inputDigit(const QString& digit) {
    if (m_currentInput == "0" || m_waitingForOperand) {
        m_currentInput = digit;
        m_waitingForOperand = false;
        if (!m_pendingOperator.isEmpty()) {
            m_calculateProcess.truncate(m_calculateProcess.indexOf(m_pendingOperator) + 1);
        }
        if (m_calculateProcess.contains("=")) {
            m_calculateProcess.clear();
        }
    }
    else {
        if (m_currentInput.size() >= MAX_INPUT_LENGTH)
            return;
        m_currentInput += digit;
    }
    m_isInputchanged = true;
}

void CalculatorEngine::inputDecimalPoint() {
    if (m_waitingForOperand) {
        m_currentInput = "0.";
        m_waitingForOperand = false;
        m_isInputchanged = true;
    }
    else if (!m_currentInput.contains(".")) {
        m_currentInput += ".";
        m_isInputchanged = true;
    }
}

void CalculatorEngine::inputBinaryOperator(const QString& binaryOp) {
    double operand = m_currentInput.toDouble();

    // 当待运算操作符不为空 且 输入改变时，执行计算，否则改变当前待运算操作符
    if (!m_pendingOperator.isEmpty() && m_isInputchanged) {
        if (!calculate(operand)) {
            clear();
            return;
        }
    }
    else if(m_isInputchanged){
        m_storedOperand = operand;
    }

    if ((m_calculateProcess.contains("negate") || 
        m_calculateProcess.contains("sqr") || 
        m_calculateProcess.contains("1/(") || 
        m_calculateProcess.contains(QString::fromUtf8("\xE2\x88\x9A"))) &&
        (m_pendingOperator.isEmpty() || !m_isInputchanged) && 
        !m_calculateProcess.contains("=")) {
        // 当计算过程中已经存在运算符时，先删除这个运算符，再添加新的运算符
        if (!m_pendingOperator.isEmpty())
            m_calculateProcess.chop(1);
        m_calculateProcess += binaryOp;
    }
    else {
        m_calculateProcess = QString::number(m_storedOperand) + binaryOp;
    }
    m_pendingOperator = binaryOp;
    m_waitingForOperand = true;
    m_isInputchanged = false;
}

void CalculatorEngine::inputEqual() {
    double operand = m_currentInput.toDouble();
    if (!calculate(operand)) {
        //clear();
        return;
    }
    // 如果操作符不是最后一位，直接添加等号，否则还要加入当前输入
    if (!m_calculateProcess.endsWith(m_pendingOperator)) {
        m_calculateProcess += "=";
    }
    else {
        if (m_currentInput.startsWith("-"))
            m_calculateProcess += "(" + m_currentInput + ")=";
        else
            m_calculateProcess += m_currentInput + "=";
    }

    m_currentInput = QString::number(m_storedOperand);
    m_pendingOperator.clear();
    m_waitingForOperand = true;
    m_isInputchanged = true;
}

void CalculatorEngine::inputPercent() {
    if (m_pendingOperator.isEmpty()) {
        clear();
        return;
    }
    double operand = m_currentInput.toDouble();
    if (m_pendingOperator == "+" || m_pendingOperator == "-")
    {
        operand = m_storedOperand * operand / 100.0;
    }
    else {
        operand /= 100.0;
    }

    if (!m_pendingOperator.isEmpty()) {
        m_calculateProcess.truncate(m_calculateProcess.indexOf(m_pendingOperator) + 1);
    }

    m_currentInput = QString::number(operand);
    m_calculateProcess += m_currentInput;
    m_waitingForOperand = true;
    m_isInputchanged = true;
}

void CalculatorEngine::inputBackspace() {
    if (m_waitingForOperand) return;
    m_currentInput.chop(1);
    if (m_currentInput.isEmpty())
        m_currentInput = "0";
    m_isInputchanged = true;
}

void CalculatorEngine::inputUnaryOperator(const QString& unaryOp)
{
    // 拦截不需要处理的输入
    if (m_currentInput == "0" || (unaryOp == "extractionBtn" && m_currentInput.contains("-"))) {
        return;
    }
    // 按钮名称 - 符号显示 映射表
    QMap <QString, QString> unaryOpMap = {
        {"negateBtn", "negate"},
        {"divideOneBtn", "1/"},
        {"squareBtn", "sqr"},
        {"extractionBtn", QString::fromUtf8("\xE2\x88\x9A")}
    };

    // 改变lable显示
    if (m_pendingOperator.isEmpty() && !(unaryOp == "negateBtn" && m_calculateProcess.isEmpty())) {
        m_calculateProcess = (m_calculateProcess.isEmpty() || m_calculateProcess.contains("=")) ? m_currentInput : m_calculateProcess;
        m_calculateProcess = unaryOpMap[unaryOp] + "(" + m_calculateProcess + ")";
    }
    else if (!m_pendingOperator.isEmpty()) {
        if (m_calculateProcess.endsWith(m_pendingOperator)) {
            m_calculateProcess += unaryOpMap[unaryOp] + "(" + m_currentInput + ")";
        }
        else {
            int opIndex = m_calculateProcess.indexOf(m_pendingOperator);
            QString rightOperand = m_calculateProcess.mid(opIndex + 1);
            QString newRightOperand = unaryOpMap[unaryOp] + "(" + rightOperand + ")";
            qDebug() << m_calculateProcess << " " << rightOperand;
            m_calculateProcess = m_calculateProcess.replace(opIndex + 1, rightOperand.size(), newRightOperand);
        }
    }
    // 实质计算过程，改变m_currentInput
    if (unaryOp == "negateBtn") {
        if (m_currentInput.startsWith('-'))
            m_currentInput.remove(0, 1);
        else 
            m_currentInput = "-" + m_currentInput;
    }
    else if (unaryOp == "divideOneBtn") {
        m_currentInput = QString::number(1 / m_currentInput.toDouble());
    }
    else if (unaryOp == "squareBtn") {
        m_currentInput = QString::number(m_currentInput.toDouble() * m_currentInput.toDouble());
    }
    else if (unaryOp == "extractionBtn") {
        m_currentInput = QString::number(sqrt(m_currentInput.toDouble()));
    }

    m_isInputchanged = true;
    m_waitingForOperand = true;
}

void CalculatorEngine::clear() {
    m_storedOperand = 0.0;
    m_pendingOperator.clear();
    m_calculateProcess.clear();
    m_currentInput = "0";
    m_waitingForOperand = true;
    m_isInputchanged = false;
}

void CalculatorEngine::clearEntry() {
    m_currentInput = "0";
    m_waitingForOperand = true;
    m_isInputchanged = true;
    if (!m_pendingOperator.isEmpty()) {
        m_calculateProcess.truncate(m_calculateProcess.indexOf(m_pendingOperator) + 1);
    }
    if (m_calculateProcess.contains("="))
        m_calculateProcess.clear();
}

void CalculatorEngine::setCurrentInputText(const QString& input)
{
    m_currentInput = input;
    m_waitingForOperand = true;
    m_isInputchanged = true;
}

QString CalculatorEngine::displayCurrentText() const {
    return m_currentInput;
}

QString CalculatorEngine::displayCalculateProcessText() const {
    return m_calculateProcess;
}

QString CalculatorEngine::displayHistoryText()
{
    QString history = m_history;
    m_history.clear();
    return history;
}

bool CalculatorEngine::calculate(double rightOperand) {
    if (m_pendingOperator == "+") {
        m_storedOperand += rightOperand;
    }
    else if (m_pendingOperator == "-") {
        m_storedOperand -= rightOperand;
    }
    else if (m_pendingOperator == "*" || m_pendingOperator == QString::fromUtf8("\xC3\x97")) {
        m_storedOperand *= rightOperand;
    }
    else if (m_pendingOperator == "/" || m_pendingOperator == QString::fromUtf8("\xC3\xB7")) {
        if (rightOperand == 0.0) return false;
        m_storedOperand /= rightOperand;
    }
    else {
        return false;
    }
    
    if(m_calculateProcess.endsWith(m_pendingOperator))
        m_history = m_calculateProcess + QString::number(rightOperand) + "=" + "\n";
    else
        m_history = m_calculateProcess + "=" + "\n";
    m_history += QString::number(m_storedOperand);

    return true;
}
