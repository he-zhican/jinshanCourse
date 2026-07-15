// Connect.h: CConnect 的声明

#pragma once
#include "resource.h"       // 主符号



#include "OfficeAddin_i.h"


#if defined(_WIN32_WCE) && !defined(_CE_DCOM) && !defined(_CE_ALLOW_SINGLE_THREADED_OBJECTS_IN_MTA)
#error "Windows CE 平台(如不提供完全 DCOM 支持的 Windows Mobile 平台)上无法正确支持单线程 COM 对象。定义 _CE_ALLOW_SINGLE_THREADED_OBJECTS_IN_MTA 可强制 ATL 支持创建单线程 COM 对象实现并允许使用其单线程 COM 对象实现。rgs 文件中的线程模型已被设置为"Free"，原因是该模型是非 DCOM Windows CE 平台支持的唯一线程模型。"
#endif

using namespace ATL;

typedef IDispatchImpl<_IDTExtensibility2, &__uuidof(_IDTExtensibility2), &__uuidof(__AddInDesignerObjects), /* wMajor = */ 1>
IDTImpl;

typedef IDispatchImpl<IRibbonExtensibility, &__uuidof(IRibbonExtensibility), &__uuidof(__Office), /* wMajor = */ 2, /* wMinor = */ 5>
RibbonImpl;

typedef IDispatchImpl<IRibbonCallback, &__uuidof(IRibbonCallback)>
CallbackImpl;

// CConnect

class ATL_NO_VTABLE CConnect :
	public CComObjectRootEx<CComSingleThreadModel>,
	public CComCoClass<CConnect, &CLSID_Connect>,
	public IDispatchImpl<IConnect, &IID_IConnect, &LIBID_OfficeAddinLib, /*wMajor =*/ 1, /*wMinor =*/ 0>,
	//public IDispatchImpl<_IDTExtensibility2, &__uuidof(_IDTExtensibility2), &LIBID_AddInDesignerObjects, /* wMajor = */ 1, /* wMinor = */ 0>
	public IDTImpl,
	public RibbonImpl,
	public CallbackImpl
{
public:
	CConnect()
	{
	}

	DECLARE_REGISTRY_RESOURCEID(IDR_CONNECT)

	BEGIN_COM_MAP(CConnect)
		COM_INTERFACE_ENTRY2(IDispatch, IRibbonCallback)
		COM_INTERFACE_ENTRY(IConnect)
		COM_INTERFACE_ENTRY2(IDispatch, _IDTExtensibility2)
		COM_INTERFACE_ENTRY(_IDTExtensibility2)
		COM_INTERFACE_ENTRY(IRibbonExtensibility)
		COM_INTERFACE_ENTRY(IRibbonCallback)
	END_COM_MAP()
	
	DECLARE_PROTECT_FINAL_CONSTRUCT()

	HRESULT FinalConstruct()
	{
		return S_OK;
	}

	void FinalRelease()
	{
	}

public:
	// _IDTExtensibility2 Methods
	STDMETHOD(OnConnection)(LPDISPATCH Application, ext_ConnectMode ConnectMode, LPDISPATCH AddInInst, SAFEARRAY** custom);

	STDMETHOD(OnDisconnection)(ext_DisconnectMode RemoveMode, SAFEARRAY** custom);

	STDMETHOD(OnAddInsUpdate)(SAFEARRAY** custom);

	STDMETHOD(OnStartupComplete)(SAFEARRAY** custom);

	STDMETHOD(OnBeginShutdown)(SAFEARRAY** custom);

	// IRibbonExtensibility Methods
	STDMETHOD(GetCustomUI)(BSTR RibbonID, BSTR* RibbonXml);

	STDMETHOD(onWordFormatButtonClicked)(IDispatch* ribbon);
	STDMETHOD(onWordCountButtonClicked)(IDispatch* ribbon);
	STDMETHOD(onPptInsertButtonClicked)(IDispatch* ribbon);
	STDMETHOD(onPptCountButtonClicked)(IDispatch* ribbon);
	STDMETHOD(onExcelInsertButtonClicked)(IDispatch* ribbon);
	STDMETHOD(onExcelCountButtonClicked)(IDispatch* ribbon);
private:
	CComQIPtr<Word::_Application> m_spWordApp = nullptr;
	CComQIPtr<Excel::_Application> m_spExcelApp = nullptr;
	CComQIPtr<PowerPoint::_Application> m_spPptApp = nullptr;

	// word初始化功能：统计文档中的字符个数
	void countWordsInActiveDocument();
	// excel初始化功能：统计当前工作表中非空单元格的数量
	void countNonEmptyCells();
	// ppt初始化功能：统计当前幻灯片中非空文本框的数量
	void countNonEmptyTextBoxes();
};

OBJECT_ENTRY_AUTO(__uuidof(Connect), CConnect)
