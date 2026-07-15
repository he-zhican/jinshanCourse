# 计算器设计思路

## 实现效果
![](images/QTcalculator.png)

## 一、类和文件的设计
- **MainWindow**：程序主窗口类，主要用来进行与UI的交互，为计算按钮的点击信号绑定槽函数，并处理键盘事件和窗口`resize`事件。
- **CalculateEngine**：计算器引擎类，负责计算器核心功能的处理，负责运算和更新显示的文本。
- **ui_mainwindow.h**：主界面UI设计类，负责整个程序的UI设计，因为通过designer来画ui不方便，遂使用手写`ui_mainwindow.h`的方式来实现UI界面。
- **style.qss**：全局样式文件，负责程序的全局样式设计，通过`main.cpp`进行加载。
- **resource.qrc**：负责加载静态资源，加载图片资源文件和`.qss`样式文件。

## 二、实现细节
### 1、全局的UI设计，搭好大致的框架
- MainWindow (QMainWindow)
  - centralwidget (QWidget) //计算器主体，位于主窗口左边
    - mainLayout (QVBoxLayout)
      - toggleHistoryBtn (QPushButton)
      - calculateResLabel (QLabel)
      - numLineEdit (QLineEdit)
      - buttonWidget (QWidget)
        - gridLayout (QGridLayout)
          - percentBtn (QPushButton)
          - CEBtn (QPushButton)
          - ...
  - historyDockWidget (QDockWidget)  //显示历史记录，位于主窗口右边
    - historyWrapper (QWidget)
      - historyWrapperLayout (QVBoxLayout)
        - historyLabel (QLabel)
        - historyScrollArea (QScrollArea)
          - historyContainer (QWidget)
            - historyContainerLayout (QVBoxLayout)
              - [动态添加的历史项...]
              - Stretch
        - deleteHistoryBtn (QPushButton)

---

### 2、计算器核心功能实现
- 成员变量说明

    | 变量名 | 类型 | 说明 |
    |--------|------|------|
    | `MAX_INPUT_LENGTH` | `size_t` | 限制输入最大长度为16 |
    | `m_currentInput` | `QString` | 当前输入的数字字符串 |
    | `m_pendingOperator` | `QString` | 当前等待计算的二元操作符 |
    | `m_calculateProcess` | `QString` | 用于显示的计算过程（用于Label展示） |
    | `m_storedOperand` | `double` | 存储的操作数 |
    | `m_waitingForOperand` | `bool` | 是否正在等待新的操作数输入 |
    | `m_isInputchanged` | `bool` | 当前输入是否已改变 |
    | `m_history` | `QString` | 历史记录字符串 |

---

- 核心功能设计

- 输入相关

  - `inputDigit(const QString& digit)`：输入数字字符，更新当前显示输入。
  - `inputDecimalPoint()`：处理小数点输入，避免重复输入小数点。
  - `inputBackspace()`：删除当前输入的最后一位数字。
  - `clear()`：清除所有状态，重置计算器。
  - `clearEntry()`：仅清除当前输入，保留计算过程和运算符。
---
- 运算相关

  1. 一元运算符处理

  - `inputUnaryOperator(const QString& unaryOp)`：
    - 支持的操作包括：取反 `negate`、倒数 `1/x`、平方根 `√`、平方 `sqrt`
    - 同时更新过程字符串与当前输入结果。

  2. 二元运算符处理

  - `inputBinaryOperator(const QString& binaryOp)`：
    - 支持加、减、乘、除
    - 如果已有待处理的操作符且当前输入已更改，则先进行计算再更新操作符；
    - 更新操作过程字符串 `m_calculateProcess`。

  3. 等号与百分号运算

  - `inputEqual()`：
    - 对当前表达式进行运算，更新显示值与历史记录。
  - `inputPercent()`：
    - 百分号仅在已有运算符时有效，根据运算符不同处理百分比逻辑：
      - 加减：百分比是基于 `m_storedOperand` 计算的；
      - 乘除：直接除以 100。
---
 - 显示与设置接口

    - `setCurrentInputText(const QString&)`：手动设置当前输入，当用户点击某条历史记录时使用
    - `displayCurrentText()`：获取当前显示输入。
    - `displayCalculateProcessText()`：获取当前运算过程。
    - `displayHistoryText()`：获取历史记录并清空。

---

- 核心计算方法

  - `bool calculate(double rightOperand)`

  - 执行二元操作：

  - 判断 `m_pendingOperator` 类型进行具体操作（加减乘除）；
  - 更新 `m_storedOperand` 与历史记录；
  - 特别处理除以 0 的情况，返回 `false` 表示失败。

---

- 特殊处理与细节

- **输入状态控制**：使用 `m_waitingForOperand` 判断是否为新的输入阶段；
- **输入变更标志**：通过 `m_isInputchanged` 记录当前输入是否被修改，仅用在切换运算符的时候，例如当用户输入一个数字和运算符之后，此时若再输入一个新的二元运算符，应该修改当前运算符，而不是进行运算；
- **Label 显示与逻辑分离**：通过 `m_calculateProcess` 与 `m_currentInput` 分别维护计算过程与当前输入；
- **兼容 Unicode 运算符**：例如支持乘号 `×`（`\xC3\x97`）与除号 `÷`（`\xC3\xB7`）。

---

### 3、MainWindow 类设计思路

- UI 控件交互逻辑

  1. 初始化界面逻辑

  - 使用 `setupUi()` 初始化 UI 控件
  - 根据当前窗口宽度决定是否显示历史记录区域（`historyDockWidget`）

  2. 绑定所有按钮的槽函数

  - 使用 `findChildren<QPushButton*>()` 找到所有按钮并统一绑定
  - 特别绑定了**切换历史记录面板按钮**和**清空历史记录按钮**的槽函数

---

- 按钮功能实现

    通过 `handleButtonClick()` 方法统一处理所有按钮点击逻辑，按钮点击后，会更新：
  - `ui->numLineEdit`：当前输入显示框
  - `ui->calculateResLabel`：计算过程显示框
  - 若涉及计算操作，调用 `makeHistoryWidgetItem()` 生成历史记录项添加到 `historyContainerLayout` 中

---

- 键盘事件支持：重写 `keyPressEvent()` ：

  - 将 `Qt::Key_0 ~ Key_9`、`+ - * /`、`.`、Enter 等按键与按钮对象映射
  - 模拟按钮点击：`btn->animateClick();`

---

- 窗口大小自适应逻辑：重写 `resizeEvent()`：
  - 窗口宽度大于阈值则自动显示历史记录面板，否则隐藏

---

- 历史记录点击回显功能：重写 `eventFilter()`：
  - 拦截 `MouseButtonRelease` 事件
  - 判断是否点击了历史记录条目（`objectName == "historyWidgetItem"`）
  - 若是，则将历史记录的结果还原到输入框和过程显示框中

---

- 动态生成历史记录条目：函数：`makeHistoryWidgetItem(QString& history)`：

  - 使用传入字符串构造 QLabel 显示过程和结果
  - 长运算过程支持自动换行（每 30 个字符换一行）
  - 使用 `QVBoxLayout` 垂直布局
  - 安装事件过滤器支持点击事件