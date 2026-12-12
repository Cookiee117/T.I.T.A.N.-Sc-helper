/* T.I.T.A.N. launcher: runs runtime\python.exe -E -s -u -m flighthelper.launch MODE [args]
   from the folder this .exe is in. Build: x86_64-w64-mingw32-gcc -DMODE=\"live\" ...
   live/demo are built as GUI programs (-mwindows): no black console window. Python's output goes
   to %LOCALAPPDATA%\TITAN Flight Helper\logs\console.log, and a message box shows if it exits with an error.
   "--console" (or the TITAN Console.exe build, -DSHOWCON, no -mwindows) shows the console instead.
   motion is built as a console program (needs a visible window). */
#include <windows.h>
#include <stdio.h>
#ifndef MODE
#define MODE "live"
#endif
#ifdef SHOWCON
#define HIDE_DEFAULT 0
#else
#define HIDE_DEFAULT 1
#endif

static void show_tail(const wchar_t *log, DWORD code) {
    char buf[1400]; DWORD n = 0; wchar_t msg[2600], wide[1500];
    HANDLE h = CreateFileW(log, GENERIC_READ, FILE_SHARE_READ | FILE_SHARE_WRITE, NULL, OPEN_EXISTING, 0, NULL);
    if (h != INVALID_HANDLE_VALUE) {
        LARGE_INTEGER sz; if (GetFileSizeEx(h, &sz) && sz.QuadPart > (LONGLONG)sizeof buf) {
            LARGE_INTEGER p; p.QuadPart = sz.QuadPart - (LONGLONG)sizeof buf; SetFilePointerEx(h, p, NULL, FILE_BEGIN); }
        ReadFile(h, buf, sizeof buf - 1, &n, NULL); CloseHandle(h);
    }
    buf[n] = 0;
    int w = MultiByteToWideChar(CP_UTF8, 0, buf, -1, wide, 1499); if (w <= 0) wide[0] = 0;
    swprintf(msg, 2600, L"T.I.T.A.N. stopped with an error (code %lu).\n\nLast lines of the log:\n\n%ls\n\nFull log:\n%ls\n"
             L"(Setup > Problem report also includes it.)", code, wide, log);
    MessageBoxW(NULL, msg, L"T.I.T.A.N. Flight Helper", MB_ICONERROR);
}

int main(void) {
    wchar_t dir[MAX_PATH], py[MAX_PATH], app[MAX_PATH], cmd[4096], logdir[MAX_PATH], log[MAX_PATH], data[MAX_PATH];
    GetModuleFileNameW(NULL, dir, MAX_PATH);
    wchar_t *s = wcsrchr(dir, L'\\'); if (s) *s = 0;
    swprintf(py, MAX_PATH, L"%ls\\runtime\\python.exe", dir);
    swprintf(app, MAX_PATH, L"%ls\\runtime\\app", dir);
    if (GetFileAttributesW(py) == INVALID_FILE_ATTRIBUTES) {
        MessageBoxW(NULL, L"The runtime folder is missing. Unzip the whole folder, not only the .exe.",
                    L"T.I.T.A.N. Flight Helper", MB_ICONERROR);
        return 1;
    }
    /* pass our own arguments through (minus --console) */
    wchar_t *args = GetCommandLineW();
    if (*args == L'"') { args = wcschr(args + 1, L'"'); args = args ? args + 1 : L""; }
    else { while (*args && *args != L' ') args++; }
    wchar_t rest[3000]; wcsncpy(rest, args, 2999); rest[2999] = 0;
    int hide = HIDE_DEFAULT;
    wchar_t *c = wcsstr(rest, L" --console");
    if (c) { memmove(c, c + 10, (wcslen(c + 10) + 1) * sizeof(wchar_t)); hide = 0; }
    if (wcscmp(TEXT(MODE), L"motion") == 0) hide = 0;      /* asks for admin rights, keeps its window */

    swprintf(cmd, 4096, L"\"%ls\" -E -s -u -m flighthelper.launch " TEXT(MODE) L"%ls", py, rest);
    SetEnvironmentVariableW(L"TITAN_EXE_DIR", dir);
    SetEnvironmentVariableW(L"TITAN_HIDDEN", hide ? L"1" : L"0");
    STARTUPINFOW si = { sizeof si }; PROCESS_INFORMATION pi;
    DWORD flags = 0; HANDLE lh = INVALID_HANDLE_VALUE; BOOL inherit = FALSE;
    log[0] = 0;
    if (hide) {
        DWORD n = GetEnvironmentVariableW(L"LOCALAPPDATA", data, MAX_PATH);
        if (n == 0 || n >= MAX_PATH) wcscpy(data, dir);
        swprintf(logdir, MAX_PATH, L"%ls\\TITAN Flight Helper", data); CreateDirectoryW(logdir, NULL);
        swprintf(logdir, MAX_PATH, L"%ls\\TITAN Flight Helper\\logs", data); CreateDirectoryW(logdir, NULL);
        swprintf(log, MAX_PATH, L"%ls\\console.log", logdir);
        SECURITY_ATTRIBUTES sa = { sizeof sa, NULL, TRUE };
        lh = CreateFileW(log, GENERIC_WRITE, FILE_SHARE_READ | FILE_SHARE_WRITE, &sa, CREATE_ALWAYS, FILE_ATTRIBUTE_NORMAL, NULL);
        si.dwFlags = STARTF_USESTDHANDLES;
        si.hStdInput = INVALID_HANDLE_VALUE;
        si.hStdOutput = si.hStdError = lh;
        flags = CREATE_NO_WINDOW; inherit = (lh != INVALID_HANDLE_VALUE);
        if (!inherit) si.dwFlags = 0;
    }
#ifndef SHOWCON
    else if (wcscmp(TEXT(MODE), L"motion") != 0) flags = CREATE_NEW_CONSOLE;   /* GUI exe + --console */
#endif
    if (!CreateProcessW(py, cmd, NULL, NULL, inherit, flags, NULL, app, &si, &pi)) {
        MessageBoxW(NULL, L"Could not start the helper runtime.", L"T.I.T.A.N. Flight Helper", MB_ICONERROR);
        return 1;
    }
    if (lh != INVALID_HANDLE_VALUE) CloseHandle(lh);
    WaitForSingleObject(pi.hProcess, INFINITE);
    DWORD code = 0; GetExitCodeProcess(pi.hProcess, &code);
    if (hide && code != 0) show_tail(log, code);
    return (int)code;
}
