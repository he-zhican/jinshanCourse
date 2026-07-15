// Connect.cpp: CConnect 的实现

#include "pch.h"
#include "connect.h"
#include <iostream>
#include <atlstr.h>
//#include <cwctype>   // iswalpha

// CConnect

namespace {
HRESULT HrGetResource(int nId,
    LPCTSTR lpType,
    LPVOID* ppvResourceData,
    DWORD* pdwSizeInBytes)
{
    HMODULE hModule = _AtlBaseModule.GetModuleInstance();
    if (!hModule)
        return E_UNEXPECTED;
    HRSRC hRsrc = FindResource(hModule, MAKEINTRESOURCE(nId), lpType);
    if (!hRsrc)
        return HRESULT_FROM_WIN32(GetLastError());
    HGLOBAL hGlobal = LoadResource(hModule, hRsrc);
    if (!hGlobal)
        return HRESULT_FROM_WIN32(GetLastError());
    *pdwSizeInBytes = SizeofResource(hModule, hRsrc);
    *ppvResourceData = LockResource(hGlobal);
    return S_OK;
}

BSTR GetXMLResource(int nId)
{
    LPVOID pResourceData = NULL;
    DWORD dwSizeInBytes = 0;
    HRESULT hr = HrGetResource(nId, TEXT("XML"),
        &pResourceData, &dwSizeInBytes);
    if (FAILED(hr))
        return NULL;
    // Assumes that the data is not stored in Unicode.
    CComBSTR cbstr(dwSizeInBytes, reinterpret_cast<LPCSTR>(pResourceData));
    return cbstr.Detach();
}

SAFEARRAY* GetOFSResource(int nId)
{
    LPVOID pResourceData = NULL;
    DWORD dwSizeInBytes = 0;
    if (FAILED(HrGetResource(nId, TEXT("OFS"),
        &pResourceData, &dwSizeInBytes)))
        return NULL;
    SAFEARRAY* psa;
    SAFEARRAYBOUND dim = { dwSizeInBytes, 0 };
    psa = SafeArrayCreate(VT_UI1, 1, &dim);
    if (psa == NULL)
        return NULL;
    BYTE* pSafeArrayData;
    SafeArrayAccessData(psa, (void**)&pSafeArrayData);
    memcpy((void*)pSafeArrayData, pResourceData, dwSizeInBytes);
    SafeArrayUnaccessData(psa);
    return psa;
}
} // End of anonymous namespace

// _IDTExtensibility2 Methods

STDMETHODIMP CConnect::OnConnection(LPDISPATCH Application, ext_ConnectMode ConnectMode, LPDISPATCH AddInInst, SAFEARRAY** custom)
{
    HRESULT hr = S_OK;
    // Word
    CComQIPtr<Word::_Application> spWordApp = Application;
    if (spWordApp) {
        m_spWordApp = spWordApp;
        return hr;
    }
    // Excel
    CComQIPtr<Excel::_Application> spExcelApp = Application;
    if (spExcelApp) {
        m_spExcelApp = spExcelApp;
        return hr;
    }
    // PowerPoint
    CComQIPtr<PowerPoint::_Application> spPptApp = Application;
    if (spPptApp) {
        m_spPptApp = spPptApp;
        return hr;
    }
    return S_OK;
}

inline STDMETHODIMP_(HRESULT __stdcall) CConnect::OnDisconnection(ext_DisconnectMode RemoveMode, SAFEARRAY** custom)
{
    return S_OK;
}

inline STDMETHODIMP_(HRESULT __stdcall) CConnect::OnAddInsUpdate(SAFEARRAY** custom)
{
	return S_OK;
}

inline STDMETHODIMP_(HRESULT __stdcall) CConnect::OnStartupComplete(SAFEARRAY** custom)
{
    return S_OK;
}

inline STDMETHODIMP_(HRESULT __stdcall) CConnect::OnBeginShutdown(SAFEARRAY** custom)
{
	return S_OK;
}

// IRibbonExtensibility Methods
STDMETHODIMP_(HRESULT __stdcall) CConnect::GetCustomUI(BSTR RibbonID, BSTR* RibbonXml)
{
    if (!RibbonXml)
        return E_POINTER;
    // 根据不同的id加载不同的功能区
    // RibbonID 例如 "Microsoft.Word.Document"
    if (wcscmp(RibbonID, L"Microsoft.Word.Document") == 0) {
        *RibbonXml = GetXMLResource(IDR_XML1);
    } else if (wcscmp(RibbonID, L"Microsoft.PowerPoint.Presentation") == 0) {
        *RibbonXml = GetXMLResource(IDR_XML2);
    } else if (wcscmp(RibbonID, L"Microsoft.Excel.Workbook") == 0) {
        *RibbonXml = GetXMLResource(IDR_XML3);
    }
    return S_OK;
}

STDMETHODIMP_(HRESULT __stdcall) CConnect::onWordFormatButtonClicked(IDispatch* ribbon)
{
    CComPtr<Word::Selection> spSel;
    m_spWordApp->get_Selection(&spSel);
    if (spSel) {
        CComPtr<Word::_ParagraphFormat> spPF;
        spSel->get_ParagraphFormat(&spPF);
        if (spPF) {
            // 首行缩进 2 字符：Word API 以磅（points）为单位。
            // "2字符"因字体不同宽度不同，仅做近似：假设字符宽度约 20 磅，可根据需求调整。
            spPF->put_FirstLineIndent(28.0f); // 28 磅约等于 2 字符（需测试调整）
            // 行间距 1.5 倍：LineSpacingRule = wdLineSpaceMultiple; LineSpacing = 1.5 * 12 = 18 磅
            spPF->put_LineSpacingRule(Word::wdLineSpaceMultiple);
            spPF->put_LineSpacing(18.0f);
        }
    }
    return S_OK;
}

STDMETHODIMP_(HRESULT __stdcall) CConnect::onWordCountButtonClicked(IDispatch* ribbon)
{
    countWordsInActiveDocument();
    return S_OK;
}

STDMETHODIMP_(HRESULT __stdcall) CConnect::onPptInsertButtonClicked(IDispatch* ribbon)
{
    if (!m_spPptApp) return E_FAIL;

    // 获取活动演示文稿
    CComPtr<PowerPoint::_Presentation> spPres;
    HRESULT hr = m_spPptApp->get_ActivePresentation(&spPres);
    if (FAILED(hr) || !spPres) return E_FAIL;

    // 获取 Slides 集合并插入新幻灯片
    CComPtr<PowerPoint::Slides> spSlides;
    spPres->get_Slides(&spSlides);
    if (!spSlides) return E_FAIL;

    long count = 0;
    spSlides->get_Count(&count);

    CComPtr<PowerPoint::_Slide> spNewSlide;
    hr = spSlides->Add(count + 1, PowerPoint::PpSlideLayout::ppLayoutBlank, &spNewSlide);
    if (FAILED(hr) || !spNewSlide) return E_FAIL;

    // 取背景 ShapeRange
    CComPtr<PowerPoint::ShapeRange> spBg;
    hr = spNewSlide->get_Background(&spBg);
    if (FAILED(hr) || !spBg) return E_FAIL;

    // 取 FillFormat
    CComPtr<PowerPoint::FillFormat> spFill;
    hr = spBg->get_Fill(&spFill);
    if (FAILED(hr) || !spFill) return E_FAIL;

    // 确保填充可见 / 纯色
    // 设置 Visible = msoTrue
    spFill->put_Visible(Office::MsoTriState::msoTrue);
    // 设置 FillType 为纯色填充 (msoFillSolid)
    //spFill->Type = (Office::MsoFillType::msoFillSolid);

    // 设置背景色为主题色 Accent1
    CComPtr<PowerPoint::ColorFormat> spColor;
    hr = spFill->get_BackColor(&spColor);
    if (SUCCEEDED(hr) && spColor) {
        spColor->put_ObjectThemeColor(Office::MsoThemeColorIndex::msoThemeColorAccent1);
        // 可选：调整亮度、RGB 等
        // spColor->put_Brightness(0); 
    }

    return S_OK;
}

STDMETHODIMP_(HRESULT __stdcall) CConnect::onPptCountButtonClicked(IDispatch* ribbon)
{
    countNonEmptyTextBoxes();
    return S_OK;
}

STDMETHODIMP_(HRESULT __stdcall) CConnect::onExcelInsertButtonClicked(IDispatch* ribbon)
{
    // 检查 Excel 应用实例是否已连接
    if (!m_spExcelApp) {
        return E_FAIL;
    }

    Excel::_WorksheetPtr spWorksheet = m_spExcelApp->ActiveSheet;
    if (!spWorksheet) {
        ::MessageBoxW(NULL, L"无法获取活动工作表", L"错误", MB_OK | MB_ICONERROR);
        return E_FAIL;
    }

    Excel::RangePtr spSelection = m_spExcelApp->Selection;
    if (!spSelection) {
        ::MessageBoxW(NULL, L"请先选中数据区域", L"提示", MB_OK | MB_ICONWARNING);
        return E_FAIL;
    }

    // 获取 Charts 集合
    Excel::ChartObjectsPtr spChartObjects = spWorksheet->ChartObjects();
    if (!spChartObjects) {
        ::MessageBoxW(NULL, L"无法获取 ChartObjects", L"错误", MB_OK | MB_ICONERROR);
        return E_FAIL;
    }

    // 在默认位置插入一个图表对象
    Excel::ChartObjectPtr spChartObject = spChartObjects->Add(100, 50, 400, 300);
    if (!spChartObject) {
        ::MessageBoxW(NULL, L"无法插入图表对象", L"错误", MB_OK | MB_ICONERROR);
        return E_FAIL;
    }

    Excel::_ChartPtr spChart = spChartObject->Chart;
    if (!spChart) {
        ::MessageBoxW(NULL, L"无法获取图表", L"错误", MB_OK | MB_ICONERROR);
        return E_FAIL;
    }

    // 设置图表数据源为选中区域
    spChart->SetSourceData(spSelection, Excel::xlColumns);

    // 设置图表类型（例如柱状图）
    spChart->ChartType = Excel::xlColumnClustered;

    ::MessageBoxW(NULL, L"已插入图表", L"提示", MB_OK | MB_ICONINFORMATION);
    return S_OK;
}

STDMETHODIMP_(HRESULT __stdcall) CConnect::onExcelCountButtonClicked(IDispatch* ribbon)
{
    countNonEmptyCells();
    return S_OK;
}

void CConnect::countWordsInActiveDocument()
{
    if (!m_spWordApp) return;
    CComPtr<Word::_Document> spDoc;
    HRESULT hr = m_spWordApp->get_ActiveDocument(&spDoc);
    if (SUCCEEDED(hr) && spDoc) {
        // 获取 Content Range
        CComPtr<Word::Range> spRange;
        hr = spDoc->get_Content(&spRange);
        if (FAILED(hr) || !spRange) return;

        // 获取全文文本
        CComBSTR bstrText;
        hr = spRange->get_Text(&bstrText);
        if (FAILED(hr)) return;

        std::wstring text(bstrText, SysStringLen(bstrText));
        size_t countChinese = 0;
        size_t countEnglishWords = 0;
        size_t countTotalChars = 0;
        bool inWord = false;
        for (size_t i = 0; i < text.size(); ++i) {
            wchar_t ch = text[i];
            // 先判断是否可计入“总字符”：这里示例不计普通空白（可按需改为计空格）
            if (!iswspace(ch)) {
                countTotalChars++;
            }
            // 判断中文
            if ((ch >= 0x4E00 && ch <= 0x9FFF) || (ch >= 0x3400 && ch <= 0x4DBF)) {
                countChinese++;
                inWord = false;
            }
            else if (iswalpha(ch)) {
                if (!inWord) {
                    countEnglishWords++;
                    inWord = true;
                }
            }
            else {
                inWord = false;
            }
        }
        // 弹出显示
        CString msg;
        msg.Format(
            L"当前文档：总字符（非空白） %zu 个, 中文字符 %zu 个，英文单词 %zu 个。",
            countTotalChars, countChinese, countEnglishWords);
        MessageBox(NULL, msg, L"字数统计", MB_OK);
    }
}

void CConnect::countNonEmptyCells()
{
    if (!m_spExcelApp) return;
    
    Excel::_WorkbookPtr spWorkbook = m_spExcelApp->ActiveWorkbook;
    if (!spWorkbook) {
        ::MessageBoxW(NULL, L"无法获取活动工作簿", L"错误", MB_OK | MB_ICONERROR);
        return;
    }

    Excel::_WorksheetPtr spWorksheet = m_spExcelApp->ActiveSheet;
    if (!spWorksheet) {
        ::MessageBoxW(NULL, L"无法获取活动工作表", L"错误", MB_OK | MB_ICONERROR);
        return;
    }

    Excel::RangePtr spUsedRange = spWorksheet->UsedRange;
    if (!spUsedRange) {
        ::MessageBoxW(NULL, L"无法获取UsedRange", L"错误", MB_OK | MB_ICONERROR);
        return;
    }

    long rowCount = spUsedRange->Rows->Count;
    long colCount = spUsedRange->Columns->Count;
    int nonEmptyCount = 0;

    for (long i = 1; i <= rowCount; ++i) {
        for (long j = 1; j <= colCount; ++j) {
            Excel::RangePtr spCell = spUsedRange->Cells->Item[i][j];
            VARIANT vtValue = spCell->Value2;
            if (vtValue.vt != VT_EMPTY && vtValue.vt != VT_NULL) {
                if (vtValue.vt == VT_BSTR && SysStringLen(vtValue.bstrVal) == 0) {
                    // 空字符串
                } else {
                    ++nonEmptyCount;
                }
            }
            VariantClear(&vtValue);
        }
    }

    wchar_t szMsg[128];
    swprintf_s(szMsg, L"非空单元格数量：%d", nonEmptyCount);
    ::MessageBoxW(NULL, szMsg, L"统计结果", MB_OK | MB_ICONINFORMATION);
}

void CConnect::countNonEmptyTextBoxes() 
{
    if (!m_spPptApp) return;

    CComPtr<PowerPoint::_Presentation> spPres;
    m_spPptApp->get_ActivePresentation(&spPres);
    if (!spPres) return;

    long slideCount = 0;
    CComPtr<PowerPoint::Slides> spPresSlides;
    spPres->get_Slides(&spPresSlides);
    spPresSlides->get_Count(&slideCount);

    long totalCount = 0;
    for (long i = 1; i <= slideCount; ++i) 
    {
        CComPtr<PowerPoint::_Slide> spSlide;
        spPresSlides->Item(CComVariant(i), &spSlide);
        if (!spSlide) continue;

        CComPtr<PowerPoint::Shapes> spShapes;
        spSlide->get_Shapes(&spShapes);
        int shapeCount = 0;
        spShapes->get_Count(&shapeCount);

        for (long j = 1; j <= shapeCount; ++j) 
        {
            CComPtr<PowerPoint::Shape> spShape;
            spShapes->Item(CComVariant(j), &spShape);
            if (!spShape) continue;
            // 判断是否文本框：Type 或 HasTextFrame & TextFrame.HasText
            CComPtr<PowerPoint::TextFrame> spTF;
            spShape->get_TextFrame(&spTF);
            if (spTF) 
            {
                //VARIANT_BOOL hasText = VARIANT_FALSE;
                Office::MsoTriState hasText;
                spTF->get_HasText(&hasText);
                if (hasText == VARIANT_TRUE) 
                {
                    totalCount++;
                }
            }
        }
    }

    CString msg;
    msg.Format(L"当前演示文稿所有幻灯片中的非空文本框数量：%d", totalCount);
    MessageBox(NULL, msg, L"统计结果", MB_OK);
}
