// Converts FL Studio presets into .808 files in one folder. Never overwrites a different preset.
#pragma once
#include "import.h"   // before windows.h, which defines names this uses
#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <windows.h>
namespace rack {
struct Imported { std::vector<std::wstring> done; std::vector<std::string> failed; };
inline Imported importMany(const std::vector<std::wstring>& files, const std::wstring& dst) {
    Imported R; CreateDirectoryW(dst.c_str(), 0);
    auto u8 = [](const std::wstring& w) { int n = WideCharToMultiByte(CP_UTF8, 0, w.c_str(), (int)w.size(), 0, 0, 0, 0); std::string o(n, 0); WideCharToMultiByte(CP_UTF8, 0, w.c_str(), (int)w.size(), &o[0], n, 0, 0); return o; };
    auto rd = [](const std::wstring& p, Bytes& b) { HANDLE x = CreateFileW(p.c_str(), GENERIC_READ, FILE_SHARE_READ | FILE_SHARE_WRITE, 0, OPEN_EXISTING, 0, 0); if (x == INVALID_HANDLE_VALUE) return false; LARGE_INTEGER z; bool ok = GetFileSizeEx(x, &z) && z.QuadPart < (64 << 20); if (ok) { b.resize((size_t)z.QuadPart); DWORD g = 0; ok = b.empty() || (ReadFile(x, b.data(), (DWORD)b.size(), &g, 0) && g == b.size()); } CloseHandle(x); return ok; };
    for (auto& f : files) { size_t k = f.find_last_of(L"\\/"); std::wstring nm = k == std::wstring::npos ? f : f.substr(k + 1); size_t e = nm.rfind(L'.'); std::wstring ext = e == std::wstring::npos ? L"" : nm.substr(e); if (e != std::wstring::npos) nm = nm.substr(0, e);
        Bytes b, have; std::vector<Loaded> L; std::string er; if (_wcsicmp(ext.c_str(), L".fst") || !rd(f, b) || !importFL(b, u8(f), L, er) || L.empty()) { R.failed.push_back(u8(nm) + (er.empty() ? "" : " (" + er + ")")); continue; }
        importLevel(L[0]); L[0].model.name = u8(nm); if (L[0].model.name.size() > 200) L[0].model.name.resize(200); Bytes o = save(L[0].model); bool ok = false;
        for (int t = 1; t < 100 && !ok; t++) { std::wstring p = dst + L"\\" + nm + (t > 1 ? L" " + std::to_wstring(t) : L"") + L".808"; HANDLE x = CreateFileW(p.c_str(), GENERIC_WRITE, 0, 0, CREATE_NEW, 0, 0);
            if (x == INVALID_HANDLE_VALUE) { if (GetLastError() != ERROR_FILE_EXISTS) break; if (rd(p, have) && have == o) { ok = true; R.done.push_back(p); } continue; }
            DWORD w = 0; ok = WriteFile(x, o.data(), (DWORD)o.size(), &w, 0) && w == o.size(); CloseHandle(x); if (ok) R.done.push_back(p); else { DeleteFileW(p.c_str()); break; } }
        if (!ok) R.failed.push_back(u8(nm) + " (could not save it)"); }
    return R; }
}
