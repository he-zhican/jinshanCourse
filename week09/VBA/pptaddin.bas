Attribute VB_Name = "模块1"
Sub OnPptCountTextBoxes()
    Dim Pres As Presentation
    Set Pres = Application.ActivePresentation
    If Pres Is Nothing Then
        MsgBox "未找到活动演示文稿。", vbExclamation
        Exit Sub
    End If
    Dim total As Long: total = 0
    Dim sld As Slide, shp As Shape, txt As String
    For Each sld In Pres.Slides
        For Each shp In sld.Shapes
            If shp.HasTextFrame Then
                If shp.TextFrame.HasText Then
                    txt = shp.TextFrame.TextRange.Text
                    If Len(Trim$(txt)) > 0 Then total = total + 1
                End If
            End If
        Next shp
    Next sld
    MsgBox "非空文本框数量：" & total, vbInformation
End Sub
Sub OnPptInsertSlide()
    Dim Pres As Presentation
    Set Pres = Application.ActivePresentation
    If Pres Is Nothing Then
        MsgBox "未找到活动演示文稿。", vbExclamation
        Exit Sub
    End If
    Dim idx As Long
    idx = Pres.Slides.Count + 1
    Dim newSld As Slide
    Set newSld = Pres.Slides.Add(idx, ppLayoutBlank)
    With newSld.Background.Fill
        .Visible = msoTrue
        .Solid
        .ForeColor.ObjectThemeColor = msoThemeColorAccent1
    End With
End Sub
