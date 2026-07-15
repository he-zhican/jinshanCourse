// dllmain.h: 模块类的声明。

class COfficeAddinModule : public ATL::CAtlDllModuleT< COfficeAddinModule >
{
public :
	DECLARE_LIBID(LIBID_OfficeAddinLib)
	DECLARE_REGISTRY_APPID_RESOURCEID(IDR_OFFICEADDIN, "{8bfc6528-f582-42fb-917a-dd83f50831f9}")
};

extern class COfficeAddinModule _AtlModule;
