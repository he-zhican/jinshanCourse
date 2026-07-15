Attribute VB_Name = "模块1"
Sub OnWordCountWords()
    Dim doc As Document
    Set doc = Application.ActiveDocument
    If doc Is Nothing Then
        MsgBox "未找到活动文档。", vbExclamation
        Exit Sub
    End If
    
    Dim txt As String
    txt = doc.Content.text
    Dim lenText As Long: lenText = Len(txt)
    
    Dim countChinese As Long: countChinese = 0
    Dim countEnglish As Long: countEnglish = 0
    Dim countTotal As Long: countTotal = 0
    Dim inWord As Boolean: inWord = False
    
    Dim i As Long
    For i = 1 To lenText
        Dim ch As String
        ch = Mid$(txt, i, 1)
        
        ' 总字符统计：排除回车和换行；若需包含所有字符，可改为 countTotal = countTotal + 1
        If ch <> vbCr And ch <> vbLf Then
            countTotal = countTotal + 1
        End If
        
        ' 先判断中文（匹配常用汉字 U+4E00–U+9FA5）
        If ch Like "[一-龥]" Then
            countChinese = countChinese + 1
            inWord = False
        ' 再判断英文字母 a–z 或 A–Z
        ElseIf ch Like "[A-Za-z]" Then
            If Not inWord Then
                countEnglish = countEnglish + 1
                inWord = True
            End If
        Else
            inWord = False
        End If
    Next i
    
    MsgBox "中文字符: " & countChinese & " 个" & vbCrLf & _
           "英文单词: " & countEnglish & " 个" & vbCrLf & _
           "总字符: " & countTotal & " 个（非空）", _
           vbInformation, "字数与字符统计"
End Sub
Sub OnWordFormatSelection()
    Dim sel As Range
    Set sel = Application.Selection.Range
    If sel Is Nothing Or sel.text = "" Then
        MsgBox "请先选中文本。", vbExclamation
        Exit Sub
    End If
    With sel.ParagraphFormat
        .FirstLineIndent = Application.CentimetersToPoints(0.56)
        .LineSpacingRule = wdLineSpaceMultiple
        .LineSpacing = 1.5 * 12
    End With
    MsgBox "已格式化选区。", vbInformation
End Sub
