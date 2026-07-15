## 总体概念

* **Office 对象模型（Object Model）**：Office 应用通过 COM（或自动化接口）暴露的层次化对象集合，开发者可通过这些对象读写文档、操作内容、监听事件。
* **宿主应用上下文**：Word、Excel、PowerPoint 均提供 Application 对象，代表当前进程实例，通过它可访问文档集合及全局设置。Add-in 可在 `OnConnection` 拿到 Application 指针，再进行 QueryInterface。
* **对象生命周期管理**：使用 COM 智能指针（如 CComPtr 或 VBA 中对象变量）时需注意引用计数。对 C++ COM Add-in，应避免泄漏或早期释放导致悬空指针。

---

## Word 文档内核结构

### 对象模型核心

* **Application**

  * 全局入口，可访问 `Documents` 集合、新建、打开文档。
  * 事件：`DocumentOpen`, `NewDocument`, `DocumentBeforeClose` 等。
* **Document**

  * 代表一个打开的文档。核心属性 `Content` 返回整个文档的 `Range` 对象。
  * `FullName`、`Path`、`Saved` 等管理文件保存与路径。
* **Range**

  * Word 最基础、最常用的文本操作单元。可以表示全文、段落、选区等。
  * `Range.Text` 获取或设置文本内容；还可通过 `Range.Fields`, `Range.Tables`, `Range.Paragraphs` 等进一步分类。
  * Range 操作往往生成新的 Range 对象或修改现有，注意对 COM 对象的引用管理。

### 文本与范围

* **段落 (Paragraph)**

  * 通过 `Document.Paragraphs` 或 `Range.Paragraphs` 访问。`Paragraph.Format` 决定缩进、行距等；`Range.InsertParagraphAfter`、`Range.InsertBefore` 等插入段落。
* **样式 (Style)**

  * 通过 `Document.Styles` 管理。可在 Range 上应用 `Range.Style = ActiveDocument.Styles("Heading 1")`。
* **字段 (Field)、域**

  * `Range.Fields` 列表，常用于页码、目录、引用等。可通过 `Field.Update` 保持同步。
* **查找/替换**

  * `Range.Find` 提供全文查找功能。
* **选择 (Selection)**

  * `Application.Selection` 代表用户当前选区，可将其视为 Range 操作目标。
---

## Excel 文档内核结构

### 对象模型核心

* **Application**

  * 入口，访问 `Workbooks` 集合，可通过 `Application.ActiveWorkbook`、`Application.Workbooks.Open` 等。
  * 事件：`WorkbookOpen`, `WorkbookBeforeClose`, `SheetChange`, `SheetCalculate` 等。
* **Workbook**

  * 表示一个工作簿文件，包含多个 Worksheet。核心属性 `Worksheets`、`Sheets` (`Sheets` 可含图表表单)。
  * `Workbook.Names` 管理命名区域。
* **Worksheet**

  * 单个工作表，核心属性 `Cells`, `UsedRange`, `Range`。
  * 可通过 `Worksheet.ChartObjects`, `Worksheet.ListObjects`（表格）、`Worksheet.PivotTables` 等进行扩展操作。
* **Range**

  * Excel 的基本单元或区域对象，可读取/写入值 (`Value` 或 `Value2`)、公式 (`Formula`)、格式 (`Interior.Color`, `Font` 等)。
  * `Range.Rows.Count`, `Range.Columns.Count` 获取行列大小。
  * `Range.SpecialCells` 能快速筛选常量、公式或空单元格。

---

## PowerPoint 文档内核结构

### 对象模型核心

* **Application**

  * 入口，访问 `Presentations` 集合，通过 `Application.Presentations.Open` 打开演示，或 `Application.Presentations` 查看当前所有演示。
  * 事件：`PresentationOpen`, `PresentationBeforeClose`, `SlideShowBegin`, `SlideShowNextSlide` 等。
* **Presentation**

  * 表示一个演示文稿文件，包含多个 Slide。核心属性 `Slides`、`Masters`、`PageSetup`。
  * `Presentation.SaveAs`, `Close` 等文件操作。
* **Slide**

  * 单张幻灯片，核心属性 `Shapes`、`Background`。
  * `Slide.Layout` 决定版式，可插入文本框、图片、图表等。
* **Shape**

  * 代表幻灯片上的元素，包括文本框、图片、表格、SmartArt、Chart 等。
  * 常用属性：`HasTextFrame`、`TextFrame.TextRange`、`Type`、`Fill`、`Line`、`Left/Top/Width/Height` 等。
* **ShapeRange**

  * 当对多个形状同时操作时使用。
* **FillFormat / ColorFormat**

  * 背景或形状填充，设置纯色、渐变、主题色等。

### 主题与母版

* **Slide Master / Theme**

  * 母版幻灯片定义全局主题、字体、配色方案。`Presentation.SlideMaster`、`Designs` 集合管理主题。
  * 在新插入幻灯片时，可指定母版或布局，继承主题设置。对背景设置时，通常使用 `Fill.ForeColor.ObjectThemeColor = msoThemeColorAccent1` 保持与演示整体主题一致。

---

## 共性与差异

* **共性**

  * 三者均通过 COM 对象模型暴露 Application → 文档集合 → 具体内容对象。
  * 文本或数据遍历核心循环：Word 用 Range.Characters/Range.Text，Excel 用 Range.Cells 或批量读写数组，PowerPoint 用 Slide.Shapes/TextFrame.TextRange。
  * 主题/样式管理：Word 有 Styles、Themes；Excel 有单元格格式、表格样式；PowerPoint 有 SlideMaster/Theme。

* **差异**

  * **Word**：内容连续性强，以 Range 为核心，文本操作最丰富；布局（页码、节、页眉页脚）复杂。
  * **Excel**：格网结构，数据和公式驱动，计算引擎关键；遍历大范围时应优化 COM 交互；图表/透视表为常见扩展。
  * **PowerPoint**：以幻灯片为单元，形状（Shape）多样，关注布局与呈现；主题和母版影响全局风格；多媒体、动画扩展。
