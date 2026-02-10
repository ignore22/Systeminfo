#include <windows.h>
#include <winternl.h>

typedef int (WINAPI* pMessageBoxA)(
    HWND,
    LPCSTR,
    LPCSTR,
    UINT
);

#ifdef _WIN64
#define PEB_OFFSET 0x60
#else
#define PEB_OFFSET 0x30
#endif


// Lấy PEB
PPEB GetPEB()
{
#ifdef _WIN64
    return (PPEB)__readgsqword(PEB_OFFSET);
#else
    return (PPEB)__readfsdword(PEB_OFFSET);
#endif
}


// Lấy base DLL từ PEB theo tên
HMODULE GetModuleBase(const wchar_t* dllName)
{
    PPEB peb = GetPEB();

    PPEB_LDR_DATA ldr = peb->Ldr;
    PLIST_ENTRY list = &ldr->InMemoryOrderModuleList;

    for (PLIST_ENTRY p = list->Flink; p != list; p = p->Flink)
    {
        PLDR_DATA_TABLE_ENTRY entry =
            CONTAINING_RECORD(p, LDR_DATA_TABLE_ENTRY, InMemoryOrderLinks);

        if (_wcsicmp(entry->BaseDllName.Buffer, dllName) == 0)
        {
            return (HMODULE)entry->DllBase;
        }
    }

    return NULL;
}


// Resolve function từ export table
FARPROC GetProcByParse(HMODULE mod, const char* name)
{
    BYTE* base = (BYTE*)mod;

    IMAGE_DOS_HEADER* dos = (IMAGE_DOS_HEADER*)base;
    IMAGE_NT_HEADERS* nt =
        (IMAGE_NT_HEADERS*)(base + dos->e_lfanew);

    IMAGE_DATA_DIRECTORY dir =
        nt->OptionalHeader.DataDirectory[IMAGE_DIRECTORY_ENTRY_EXPORT];

    IMAGE_EXPORT_DIRECTORY* exp =
        (IMAGE_EXPORT_DIRECTORY*)(base + dir.VirtualAddress);

    DWORD* names = (DWORD*)(base + exp->AddressOfNames);
    WORD* ords = (WORD*)(base + exp->AddressOfNameOrdinals);
    DWORD* funcs = (DWORD*)(base + exp->AddressOfFunctions);

    for (DWORD i = 0; i < exp->NumberOfNames; i++)
    {
        char* fname = (char*)(base + names[i]);

        if (lstrcmpA(fname, name) == 0)
        {
            WORD ord = ords[i];
            DWORD rva = funcs[ord];

            return (FARPROC)(base + rva);
        }
    }

    return NULL;
}


// ====================== MAIN ======================

int main()
{
    // Lấy base user32.dll (đã load sẵn trong process GUI)
    HMODULE user32 = GetModuleBase(L"user32.dll");

    if (!user32)
        return 0;

    // Lấy MessageBoxA thủ công
    pMessageBoxA MyMessageBoxA =
        (pMessageBoxA)GetProcByParse(user32, "MessageBoxA");

    if (!MyMessageBoxA)
        return 0;

    // Gọi trực tiếp
    MyMessageBoxA(
        NULL,
        "Manual Resolve OK",
        "No API",
        MB_OK | MB_ICONINFORMATION
    );

    return 0;
}
