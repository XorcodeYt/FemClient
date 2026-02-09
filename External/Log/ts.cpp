#include "ts.h"

void tslog::log(const std::string& status, const std::string& speech)
{

    HANDLE hConsole = GetStdHandle(STD_OUTPUT_HANDLE);
    int color = 7;  // Default (white)

    if (status == "SUCCESS") color = 10;  // Green
    else if (status == "WARN") color = 14;  // Yellow
    else if (status == "FAILED") color = 12;  // Red

     SetConsoleTextAttribute(hConsole, color);
    std::cout << "[" << status << "] ";

    SetConsoleTextAttribute(hConsole, 7); 
    std::cout << speech << std::endl;

}

void tslog::safeExit(bool continues)
{
    this->log("WARN", "Exiting....");

    while (continues) {
        int result = std::system("pgrep -f ");

        if (result != 0) {
            std::cout << "No subprocesses running. Exiting program.\n";
            continues = false;
            break;
        }

        std::this_thread::sleep_for(std::chrono::seconds(1));
    }
}

std::string ts::getMotherboardVendor()
{
    //std::string vendor = "Unknown";

    //HRESULT hres;
    //IWbemLocator* pLoc = NULL;
    //IWbemServices* pSvc = NULL;
    //IEnumWbemClassObject* pEnumerator = NULL;
    //IWbemClassObject* pclsObj = NULL;
    //ULONG uReturn = 0;

    //// Initialize COM
    //hres = CoInitializeEx(0, COINIT_MULTITHREADED);
    //if (FAILED(hres)) {
    //    return vendor;
    //}

    //// Initialize COM security
    //hres = CoInitializeSecurity(
    //    NULL,
    //    -1,
    //    NULL,
    //    NULL,
    //    RPC_C_AUTHN_LEVEL_DEFAULT,
    //    RPC_C_IMP_LEVEL_IMPERSONATE,
    //    NULL,
    //    EOAC_NONE,
    //    NULL
    //);
    //if (FAILED(hres)) {
    //    CoUninitialize();
    //    return vendor;
    //}

    //// Obtain the initial locator to WMI
    //hres = CoCreateInstance(
    //    CLSID_WbemLocator,
    //    0,
    //    CLSCTX_INPROC_SERVER,
    //    IID_IWbemLocator,
    //    (LPVOID*)&pLoc
    //);
    //if (FAILED(hres)) {
    //    CoUninitialize();
    //    return vendor;
    //}

    //// Connect to WMI through the IWbemLocator::ConnectServer method
    //hres = pLoc->ConnectServer(
    //    _bstr_t(L"ROOT\\CIMV2"),
    //    NULL,
    //    NULL,
    //    0,
    //    NULL,
    //    0,
    //    0,
    //    &pSvc
    //);
    //if (FAILED(hres)) {
    //    pLoc->Release();
    //    CoUninitialize();
    //    return vendor;
    //}

    //// Set the COM security levels on the proxy
    //hres = CoSetProxyBlanket(
    //    pSvc,
    //    RPC_C_AUTHN_WINNT,
    //    RPC_C_AUTHZ_NONE,
    //    NULL,
    //    RPC_C_AUTHN_LEVEL_CALL,
    //    RPC_C_IMP_LEVEL_IMPERSONATE,
    //    NULL,
    //    EOAC_NONE
    //);
    //if (FAILED(hres)) {
    //    pSvc->Release();
    //    pLoc->Release();
    //    CoUninitialize();
    //    return vendor;
    //}

    //// Use the IWbemServices pointer to make requests of WMI
    //hres = pSvc->ExecQuery(
    //    bstr_t("WQL"),
    //    bstr_t("SELECT * FROM Win32_BaseBoard"),
    //    WBEM_FLAG_FORWARD_ONLY | WBEM_FLAG_RETURN_IMMEDIATELY,
    //    NULL,
    //    &pEnumerator
    //);
    //if (FAILED(hres)) {
    //    pSvc->Release();
    //    pLoc->Release();
    //    CoUninitialize();
    //    return vendor;
    //}

    //// Get the data from the query
    //while (pEnumerator) {
    //    hres = pEnumerator->Next(WBEM_INFINITE, 1, &pclsObj, &uReturn);

    //    if (0 == uReturn) {
    //        break;
    //    }

    //    VARIANT vtProp;
    //    // Get the motherboard vendor property
    //    hres = pclsObj->Get(L"Manufacturer", 0, &vtProp, 0, 0);
    //    if (FAILED(hres)) {
    //        pclsObj->Release();
    //        continue;
    //    }
    //    vendor = _com_util::ConvertBSTRToString(vtProp.bstrVal);
    //    VariantClear(&vtProp);

    //    pclsObj->Release();
    //}

    //// Cleanup
    //pSvc->Release();
    //pLoc->Release();
    //pEnumerator->Release();
    //CoUninitialize();

    //return vendor;
}
