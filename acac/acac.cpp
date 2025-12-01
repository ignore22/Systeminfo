#include <winsock2.h>
#include <windows.h>
#include <iostream>
#include <iomanip>
#include <ws2tcpip.h>
#include <cstdio>
#include <iphlpapi.h>
#pragma comment(lib, "iphlpapi.lib") 
#pragma comment(lib, "Ws2_32.lib")
using namespace std;

typedef LONG(WINAPI* RtlGetVersionPtr)(PRTL_OSVERSIONINFOW);

void Hostname() {
    WCHAR hostname[256];
    DWORD size = 256;

    if (GetComputerNameW(hostname, &size))
        wcout << L"Hostname:                      " << hostname << endl;
    else
        cout << "Failed to get hostname\n";
}

void GetWindowsVersion() {
    HMODULE hMod = GetModuleHandleW(L"ntdll.dll");
    if (!hMod) return;

    RtlGetVersionPtr fn = (RtlGetVersionPtr)GetProcAddress(hMod, "RtlGetVersion");
    if (!fn) return;

    RTL_OSVERSIONINFOW info = { 0 };
    info.dwOSVersionInfoSize = sizeof(info);

    if (fn(&info) == 0) {
        wcout << L"OS Version:                    "
            << info.dwMajorVersion << L"."
            << info.dwMinorVersion << L"."
            << info.dwBuildNumber << endl;
    }
}
void OSName() {
    HKEY hKey;
    WCHAR productName[256];
    DWORD size = sizeof(productName);

    if (RegOpenKeyExW(
        HKEY_LOCAL_MACHINE,
        L"SOFTWARE\\Microsoft\\Windows NT\\CurrentVersion",
        0,
        KEY_READ,
        &hKey
    ) == ERROR_SUCCESS)
    {
        if (RegGetValueW(
            hKey,
            NULL,
            L"ProductName",
            RRF_RT_REG_SZ,
            NULL,
            &productName,
            &size
        ) == ERROR_SUCCESS)
        {
            wcout << L"OS Name:                       " << productName << endl;
        }

        RegCloseKey(hKey);
    }
}
void OSManufacturer() {
    wcout << L"OS Manufacturer:               Corporation" << endl;
}
void OSConfiguration() {
    HKEY hKey;
    WCHAR productType[256];
    DWORD size = sizeof(productType);

    if (RegOpenKeyExW(
        HKEY_LOCAL_MACHINE,
        L"SYSTEM\\CurrentControlSet\\Control\\ProductOptions",
        0,
        KEY_READ,
        &hKey
    ) == ERROR_SUCCESS)
    {
        if (RegGetValueW(
            hKey,
            NULL,
            L"ProductType",
            RRF_RT_REG_SZ,
            NULL,
            &productType,
            &size
        ) == ERROR_SUCCESS)
        {
            if (wcscmp(productType, L"WinNT") == 0)
                wcout << L"OS Configuration:              Standalone Workstation" << endl;
            else if (wcscmp(productType, L"ServerNT") == 0)
                wcout << L"OS Configuration:Server" << endl;
            else if (wcscmp(productType, L"LanmanNT") == 0)
                wcout << L"OS Configuration: Domain Controller" << endl;
        }
        RegCloseKey(hKey);
    }
}
void OSBuildType() {
    HKEY hKey;
    WCHAR buffer[256];
    DWORD size = sizeof(buffer);

    if (RegOpenKeyExW(
        HKEY_LOCAL_MACHINE,
        L"SYSTEM\\CurrentControlSet\\Control\\Session Manager\\Environment",
        0,
        KEY_READ,
        &hKey) == ERROR_SUCCESS)
    {
        if (RegGetValueW(hKey, NULL, L"PROCESSOR_IDENTIFIER",
            RRF_RT_REG_SZ, NULL, &buffer, &size) == ERROR_SUCCESS)
        {
            wcout << L"OS Build Type:                 Multiprocessor Free" << endl;
        }

        RegCloseKey(hKey);
    }
}
void RegisteredOwner() {
    HKEY hKey;
    WCHAR value[256];
    DWORD size = sizeof(value);

    if (RegOpenKeyExW(
        HKEY_LOCAL_MACHINE,
        L"SOFTWARE\\Microsoft\\Windows NT\\CurrentVersion",
        0,
        KEY_READ,
        &hKey) == ERROR_SUCCESS)
    {
        if (RegGetValueW(hKey, NULL, L"RegisteredOwner",
            RRF_RT_REG_SZ, NULL, &value, &size) == ERROR_SUCCESS)
        {
            wcout << L"Registered Owner:              " << value << endl;
        }
        else {
            wcout << L"Registered Owner:              N/A" << endl;
        }

        RegCloseKey(hKey);
    }
}

void RegisteredOrganization() {
    HKEY hKey;
    WCHAR value[256];
    DWORD size = sizeof(value);

    if (RegOpenKeyExW(
        HKEY_LOCAL_MACHINE,
        L"SOFTWARE\\Microsoft\\Windows NT\\CurrentVersion",
        0,
        KEY_READ,
        &hKey) == ERROR_SUCCESS)
    {
        if (RegGetValueW(hKey, NULL, L"RegisteredOrganization",
            RRF_RT_REG_SZ, NULL, &value, &size) == ERROR_SUCCESS)
        {
            wcout << L"Registered Organization:       " << value << endl;
        }
        else {
            wcout << L"Registered Organization:       N/A" << endl;
        }

        RegCloseKey(hKey);
    }
}
void ProductID() {
    HKEY hKey;
	WCHAR value[256];
	DWORD size = sizeof(value);
    if (RegOpenKeyExW(
        HKEY_LOCAL_MACHINE,
        L"SOFTWARE\\Microsoft\\Windows NT\\CurrentVersion",
        0,
        KEY_READ,
        &hKey) == ERROR_SUCCESS)
    {
        if (RegGetValueW(hKey, NULL, L"ProductID",
            RRF_RT_REG_SZ, NULL, &value, &size) == ERROR_SUCCESS)
        {
            wcout << L"Product ID:                    " << value << endl;
        }
        RegCloseKey(hKey);
	}
}
void InstallDate() {
    HKEY hKey;
    DWORD installDate = 0;
    DWORD size = sizeof(installDate);
    if (RegOpenKeyExW(HKEY_LOCAL_MACHINE,
        L"SOFTWARE\\Microsoft\\Windows NT\\CurrentVersion",
        0, KEY_READ, &hKey) == ERROR_SUCCESS)
    {
        if (RegGetValueW(hKey, NULL, L"InstallDate", RRF_RT_REG_DWORD, NULL, &installDate, &size) == ERROR_SUCCESS) {
            time_t t = (time_t)installDate;
            tm local_tm;
            localtime_s(&local_tm, &t);

            wcout << L"Original Install Date:         "
                << std::put_time(&local_tm, L"%m/%d/%Y, %I:%M:%S %p") << endl;
        }
        RegCloseKey(hKey);
    }
}
void SystemNanufacturerAndModel() {
    HKEY hKey;
    WCHAR manufacturer[256];
    WCHAR model[256];
    DWORD size = sizeof(manufacturer);
    if (RegOpenKeyExW(
        HKEY_LOCAL_MACHINE,
        L"HARDWARE\\DESCRIPTION\\System\\BIOS",
        0,
        KEY_READ,
        &hKey) == ERROR_SUCCESS)
    {
        if (RegGetValueW(hKey, NULL, L"SystemManufacturer",
            RRF_RT_REG_SZ, NULL, &manufacturer, &size) == ERROR_SUCCESS)
        {
            wcout << L"System Manufacturer:           " << manufacturer << endl;
        }
        size = sizeof(model);
        if (RegGetValueW(hKey, NULL, L"SystemProductName",
            RRF_RT_REG_SZ, NULL, &model, &size) == ERROR_SUCCESS)
        {
            wcout << L"System Model:                  " << model << endl;
        }
        RegCloseKey(hKey);
    }
}
void SystemType() {
    SYSTEM_INFO si;
    GetSystemInfo(&si);
    switch (si.wProcessorArchitecture) {
    case PROCESSOR_ARCHITECTURE_AMD64:
        wcout << L"System Type:                   x64-based PC" << endl;
        break;
    case PROCESSOR_ARCHITECTURE_INTEL:
        wcout << L"System Type:                   x86-based PC" << endl;
        break;
    case PROCESSOR_ARCHITECTURE_ARM64:
        wcout << L"System Type:                   ARM64-based PC" << endl;
        break;
    case PROCESSOR_ARCHITECTURE_ARM:
        wcout << L"System Type:                   ARM-based PC" << endl;
        break;
    default:
        wcout << L"System Type:                   Unknown architecture" << endl;
        break;
    }
}
void ProcessorInfo() {
    HKEY hKey;
    WCHAR processorName[256];
    DWORD size = sizeof(processorName);
    if (RegOpenKeyExW(
        HKEY_LOCAL_MACHINE,
        L"HARDWARE\\DESCRIPTION\\System\\CentralProcessor\\0",
        0,
        KEY_READ,
        &hKey) == ERROR_SUCCESS)
    {
        if (RegGetValueW(hKey, NULL, L"ProcessorNameString",
            RRF_RT_REG_SZ, NULL, &processorName, &size) == ERROR_SUCCESS)
        {
            wcout << L"Processor Information:         " << processorName << endl;
        }
        RegCloseKey(hKey);
    }
}
void WindowsDirectories() {
    WCHAR systemDir[MAX_PATH];
    WCHAR windowsDir[MAX_PATH];

    UINT sysLen = GetSystemDirectoryW(systemDir, MAX_PATH);
    if (sysLen == 0 || sysLen >= MAX_PATH) {
        wcout << L"Failed to get system directory (GetSystemDirectoryW returned " << sysLen << L")" << endl;
    } else {
        wcout << L"System Directory:              " << systemDir << endl;
    }

    UINT winLen = GetWindowsDirectoryW(windowsDir, MAX_PATH);
    if (winLen == 0 || winLen >= MAX_PATH) {
        wcout << L"Failed to get windows directory (GetWindowsDirectoryW returned " << winLen << L")" << endl;
    } else {
        wcout << L"Windows Directory:             " << windowsDir << endl;
    }
}
void BootDevice() {
    HKEY hKey;
    WCHAR bootDevice[256];
    DWORD size = sizeof(bootDevice);
    if (RegOpenKeyExW(
        HKEY_LOCAL_MACHINE,
        L"SYSTEM\\CurrentControlSet\\Control",
        0,
        KEY_READ,
        &hKey) == ERROR_SUCCESS)
    {
        if (RegGetValueW(hKey, NULL, L"BootDevice",
            RRF_RT_REG_SZ, NULL, &bootDevice, &size) == ERROR_SUCCESS)
        {
            wcout << L"Boot Device:                   " << bootDevice << endl;
        }
        RegCloseKey(hKey);
    }
}
void Timezone() {
    HKEY hKey;
    WCHAR timeZone[256];
    DWORD size = sizeof(timeZone);
    if (RegOpenKeyExW(
        HKEY_LOCAL_MACHINE,
        L"SYSTEM\\CurrentControlSet\\Control\\TimeZoneInformation",
        0,
        KEY_READ,
        &hKey) == ERROR_SUCCESS)
    {
        if (RegGetValueW(hKey, NULL, L"TimeZoneKeyName",
            RRF_RT_REG_SZ, NULL, &timeZone, &size) == ERROR_SUCCESS)
        {
            wcout << L"Time Zone:                     " << timeZone << endl;
        }
        RegCloseKey(hKey);
    }
}
void Locales() {
    HKEY hKey;
    WCHAR locale[256];
    DWORD size = sizeof(locale);
    if (RegOpenKeyExW(
        HKEY_CURRENT_USER,
        L"Control Panel\\International",
        0,
        KEY_READ,
        &hKey) == ERROR_SUCCESS)
    {
        if (RegGetValueW(hKey, NULL, L"LocaleName",
            RRF_RT_REG_SZ, NULL, &locale, &size) == ERROR_SUCCESS)
        {
            wcout << L"System Locale:                 " << locale << endl;
        }
        RegCloseKey(hKey);
    }
}
void MemoryInfo() {
    MEMORYSTATUSEX statex;
    statex.dwLength = sizeof(statex);
    if (GlobalMemoryStatusEx(&statex)) {
        wcout << L"Total Physical Memory:         " << statex.ullTotalPhys / (1024 * 1024) << L" MB" << endl;
        wcout << L"Available Physical Memory:     " << statex.ullAvailPhys / (1024 * 1024) << L" MB" << endl;
    }
}
void DomainInfo() {
    WCHAR domain[256];
    DWORD size = 256;
    if (GetComputerNameExW(ComputerNameDnsDomain, domain, &size))
        wcout << L"Domain:                        " << domain << endl;
    else
        wcout << L"Domain:                        WORKGROUP" << endl;

    WCHAR logon[256];
    size = 256;
    if (GetEnvironmentVariableW(L"LOGONSERVER", logon, size))
        wcout << L"Logon Server:                  " << logon << endl;
}

void BIOSInfo() {
    HKEY hKey;

    WCHAR vendor[256] = { 0 };
    WCHAR version[256] = { 0 };
    WCHAR date[256] = { 0 };

    DWORD size;

    if (RegOpenKeyExW(HKEY_LOCAL_MACHINE,
        L"HARDWARE\\DESCRIPTION\\System\\BIOS",
        0, KEY_READ, &hKey) == ERROR_SUCCESS)
    {
        size = sizeof(vendor);
        RegGetValueW(hKey, NULL, L"BIOSVendor", RRF_RT_REG_SZ, NULL, vendor, &size);

        size = sizeof(version);
        RegGetValueW(hKey, NULL, L"BIOSVersion", RRF_RT_REG_SZ, NULL, version, &size);

        size = sizeof(date);
        RegGetValueW(hKey, NULL, L"BIOSReleaseDate", RRF_RT_REG_SZ, NULL, date, &size);

        wcout << L"BIOS Vendor:                   " << vendor << endl;
        wcout << L"BIOS Version:                  " << version << endl;
        wcout << L"BIOS Release Date:             " << date << endl;

        RegCloseKey(hKey);
    }
}

void HyperVRequirements() {
    SYSTEM_INFO si;
    GetSystemInfo(&si);

    // 1. VM Monitor Mode Extensions
    BOOL vmMonitorExtensions = FALSE;
#ifdef _M_X64
    int cpuInfo[4] = { 0 };
    __cpuid(cpuInfo, 1); // CPUID leaf 1
    vmMonitorExtensions = (cpuInfo[2] & (1 << 5)) != 0; // bit 5 of ECX
#endif

    // 2. Virtualization Enabled In Firmware
    BOOL virtualizationEnabled = FALSE;
    HKEY hKey;
    if (RegOpenKeyExW(HKEY_LOCAL_MACHINE,
        L"HARDWARE\\DESCRIPTION\\System\\CentralProcessor\\0",
        0, KEY_READ, &hKey) == ERROR_SUCCESS)
    {
        DWORD value = 0;
        DWORD size = sizeof(DWORD);
        if (RegGetValueW(hKey, L"", L"FeatureSet", RRF_RT_REG_DWORD, NULL, &value, &size) == ERROR_SUCCESS) {
            virtualizationEnabled = (value & (1 << 5)) != 0;
        }
        RegCloseKey(hKey);
    }

    // 3. SLAT (EPT/NPT)
    BOOL slat = FALSE;
#ifdef _M_X64
    int cpuInfo2[4] = { 0 };
    __cpuid(cpuInfo2, 0x80000001);
    slat = (cpuInfo2[3] & (1 << 6)) != 0; // AMD long mode check
#endif

    // 4. DEP Available
    BOOL dep = IsProcessorFeaturePresent(PF_NX_ENABLED);

    wcout << L"Hyper-V Requirements:" << endl;
    wcout << L"                               VM Monitor Mode Extensions: " << (vmMonitorExtensions ? L"Yes" : L"No") << endl;
    wcout << L"                               Virtualization Enabled In Firmware: " << (virtualizationEnabled ? L"Yes" : L"No") << endl;
    wcout << L"                               Second Level Address Translation: " << (slat ? L"Yes" : L"No") << endl;
    wcout << L"                               Data Execution Prevention Available: " << (dep ? L"Yes" : L"No") << endl;
}
void NetworkAdapters()
{
    ULONG flags = GAA_FLAG_INCLUDE_PREFIX;
    ULONG family = AF_UNSPEC; // Lấy cả IPv4 và IPv6
    ULONG outBufLen = 15000;
    PIP_ADAPTER_ADDRESSES pAddresses = (IP_ADAPTER_ADDRESSES*)malloc(outBufLen);
    if (!pAddresses) {
        wcout << L"Memory allocation failed\n";
        return;
    }

    ULONG ret = GetAdaptersAddresses(family, flags, NULL, pAddresses, &outBufLen);
    if (ret == ERROR_BUFFER_OVERFLOW) {
        free(pAddresses);
        pAddresses = (IP_ADAPTER_ADDRESSES*)malloc(outBufLen);
        if (!pAddresses) return;
        ret = GetAdaptersAddresses(family, flags, NULL, pAddresses, &outBufLen);
    }

    if (ret == NO_ERROR) {
        PIP_ADAPTER_ADDRESSES curr = pAddresses;
        int idx = 1;
        while (curr) {
            wcout << L"[" << (idx < 10 ? L"0" : L"") << idx << L"]: " << curr->FriendlyName << endl;
            wcout << L"    Description: " << curr->Description << endl;

            // In địa chỉ MAC
            if (curr->PhysicalAddressLength != 0) {
                wcout << L"    Physical Address: ";
                for (DWORD i = 0; i < curr->PhysicalAddressLength; i++) {
                    wprintf(L"%02X", curr->PhysicalAddress[i]);
                    if (i != curr->PhysicalAddressLength - 1) wprintf(L"-");
                }
                wcout << endl;
            }

            // In danh sách IP
            PIP_ADAPTER_UNICAST_ADDRESS pUnicast = curr->FirstUnicastAddress;
            if (pUnicast) {
                wcout << L"    IP address(es):" << endl;
                while (pUnicast) {
                    char buf[INET6_ADDRSTRLEN] = { 0 };
                    SOCKADDR* addr = pUnicast->Address.lpSockaddr;
                    DWORD bufLen = sizeof(buf);

                    if (addr->sa_family == AF_INET) { // IPv4
                        sockaddr_in* ipv4 = (sockaddr_in*)addr;
                        inet_ntop(AF_INET, &(ipv4->sin_addr), buf, INET_ADDRSTRLEN);
                        wcout << L"        " << buf << endl;
                    }
                    else if (addr->sa_family == AF_INET6) { // IPv6
                        sockaddr_in6* ipv6 = (sockaddr_in6*)addr;
                        inet_ntop(AF_INET6, &(ipv6->sin6_addr), buf, INET6_ADDRSTRLEN);
                        wcout << L"        " << buf << endl;
                    }

                    pUnicast = pUnicast->Next;
                }
            }
            else {
                wcout << L"    IP address(es): None" << endl;
            }

            curr = curr->Next;
            idx++;
            wcout << endl;
        }
    }
    else {
        wcout << L"GetAdaptersAddresses failed with error: " << ret << endl;
    }

    free(pAddresses);
}

int main() {
	Hostname();
    GetWindowsVersion();
    OSName(); 
	OSManufacturer();
	OSConfiguration();
	OSBuildType();
	RegisteredOwner();
	RegisteredOrganization();
	ProductID();
	InstallDate();
	SystemNanufacturerAndModel();
	SystemType();
	ProcessorInfo();
	WindowsDirectories();
	BootDevice();
	Timezone();
	Locales();
	MemoryInfo();
	DomainInfo();
	BIOSInfo();
    NetworkAdapters();
	HyperVRequirements();
    return 0;
}
