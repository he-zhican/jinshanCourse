Attribute VB_Name = "模块1"
Sub OnExcelCountNonEmpty()
    Dim ws As Worksheet
    Set ws = Application.ActiveSheet
    If ws Is Nothing Then
        MsgBox "未找到活动工作表。", vbExclamation
        Exit Sub
    End If
    Dim usedRng As Range
    On Error Resume Next
    Set usedRng = ws.UsedRange
    On Error GoTo 0
    If usedRng Is Nothing Then
        MsgBox "无法获取 UsedRange。", vbExclamation
        Exit Sub
    End If
    Dim cnt As Long, cell As Range
    cnt = 0
    For Each cell In usedRng.Cells
        If Not IsEmpty(cell.Value) Then
            If VarType(cell.Value) = vbString Then
                If Len(Trim$(cell.Value)) > 0 Then cnt = cnt + 1
            Else
                cnt = cnt + 1
            End If
        End If
    Next cell
    MsgBox "非空单元格数量：" & cnt, vbInformation
End Sub
Sub OnExcelGenerateChart()
    Dim sel As Range
    Set sel = Application.Selection
    If sel Is Nothing Or sel.Cells.Count = 0 Then
        MsgBox "请选择区域后再生成图表。", vbExclamation
        Exit Sub
    End If
    Dim ws As Worksheet
    Set ws = Application.ActiveSheet
    If ws Is Nothing Then Exit Sub
    Dim leftPos As Double, topPos As Double
    leftPos = sel.Column * ws.Cells(1, 1).Width + 10
    topPos = sel.Row * ws.Cells(1, 1).Height + 10
    Dim chtObj As ChartObject
    Set chtObj = ws.ChartObjects.Add(leftPos, topPos, 300, 200)
    Dim cht As Chart
    Set cht = chtObj.Chart
    On Error Resume Next
    cht.SetSourceData Source:=sel, PlotBy:=xlRows
    If Err.Number <> 0 Then
        MsgBox "设置数据源失败。", vbExclamation
        Err.Clear
    End If
    On Error GoTo 0
    cht.ChartType = xlColumnClustered
End Sub
