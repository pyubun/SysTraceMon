// icon_extractor.cpp - Extract exe icons via SHGetFileInfo + GDI+, encode PNG as base64.
#include "icon_extractor.h"

#include <windows.h>
#include <shellapi.h>
#include <objbase.h>
#include <gdiplus.h>

#include <vector>
#include <algorithm>
#include <fstream>
#include <sstream>
#include <sys/stat.h>

namespace {

// Hex-encode a name into a pure-ASCII filename (avoids MinGW fopen issues with
// non-ASCII names such as "过程文档批量生成器.exe").
std::string hex_encode(const std::string& s) {
    static const char* d = "0123456789abcdef";
    std::string out;
    out.reserve(s.size() * 2);
    for (unsigned char c : s) { out += d[c >> 4]; out += d[c & 0xF]; }
    return out;
}

std::string hex_decode(const std::string& s) {
    auto val = [](char c) -> int {
        if (c >= '0' && c <= '9') return c - '0';
        if (c >= 'a' && c <= 'f') return c - 'a' + 10;
        if (c >= 'A' && c <= 'F') return c - 'A' + 10;
        return -1;
    };
    std::string out;
    for (size_t i = 0; i + 1 < s.size(); i += 2) {
        int hi = val(s[i]), lo = val(s[i+1]);
        if (hi < 0 || lo < 0) return "";
        out += static_cast<char>((hi << 4) | lo);
    }
    return out;
}

bool dir_exists(const std::string& p) {
    struct stat info;
    return stat(p.c_str(), &info) == 0 && (info.st_mode & S_IFDIR);
}

std::string base64_decode(const std::string& s) {
    auto val = [](char c) -> int {
        if (c >= 'A' && c <= 'Z') return c - 'A';
        if (c >= 'a' && c <= 'z') return c - 'a' + 26;
        if (c >= '0' && c <= '9') return c - '0' + 52;
        if (c == '+') return 62;
        if (c == '/') return 63;
        return -1;
    };
    std::string out;
    int buf = 0, bits = 0;
    for (char c : s) {
        if (c == '=') break;
        int v = val(c);
        if (v < 0) continue;
        buf = (buf << 6) | v;
        bits += 6;
        if (bits >= 8) { bits -= 8; out += static_cast<char>((buf >> bits) & 0xFF); }
    }
    return out;
}

// PNG encoder CLSID: {557CF406-1A04-11D3-9A73-0000F81EF32E}
static const CLSID CLSID_PNG = {0x557CF406, 0x1A04, 0x11D3, {0x9A,0x73,0x00,0x00,0xF8,0x1E,0xF3,0x2E}};

struct GdiplusInit {
    Gdiplus::GdiplusStartupInput input;
    ULONG_PTR token = 0;
    GdiplusInit()  { Gdiplus::GdiplusStartup(&token, &input, nullptr); }
    ~GdiplusInit() { if (token) Gdiplus::GdiplusShutdown(token); }
};

} // namespace

std::string IconCache::base64_encode(const unsigned char* data, size_t len) {
    static const char* tbl = "ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz0123456789+/";
    std::string out;
    out.reserve((len + 2) / 3 * 4);
    size_t i = 0;
    while (i + 3 <= len) {
        unsigned v = (data[i] << 16) | (data[i+1] << 8) | data[i+2];
        out += tbl[(v >> 18) & 0x3F];
        out += tbl[(v >> 12) & 0x3F];
        out += tbl[(v >> 6)  & 0x3F];
        out += tbl[v & 0x3F];
        i += 3;
    }
    size_t rem = len - i;
    if (rem == 1) {
        unsigned v = data[i] << 16;
        out += tbl[(v >> 18) & 0x3F];
        out += tbl[(v >> 12) & 0x3F];
        out += "==";
    } else if (rem == 2) {
        unsigned v = (data[i] << 16) | (data[i+1] << 8);
        out += tbl[(v >> 18) & 0x3F];
        out += tbl[(v >> 12) & 0x3F];
        out += tbl[(v >> 6)  & 0x3F];
        out += "=";
    }
    return out;
}

std::string IconCache::extract_png_base64(const std::string& full_path, const std::string& name) {
    static GdiplusInit gdi_init;  // one-time GDI+ init, process lifetime

    HICON hicon = nullptr;
    // Prefer ExtractIconEx on the real exe path: it reads the embedded icon
    // directly and is independent of shell file associations (works for node.exe,
    // python.exe, mysqld.exe etc. which SHGetFileInfo cannot resolve by name).
    if (!full_path.empty()) {
        ExtractIconExA(full_path.c_str(), 0, nullptr, &hicon, 1);
    }
    // Fall back to shell association by name/extension.
    if (!hicon) {
        SHFILEINFOA sfi = {};
        std::string target = full_path.empty() ? name : full_path;
        UINT flags = SHGFI_ICON | SHGFI_SMALLICON;
        if (full_path.empty()) flags |= SHGFI_USEFILEATTRIBUTES;
        SHGetFileInfoA(target.c_str(), FILE_ATTRIBUTE_NORMAL, &sfi, sizeof(sfi), flags);
        hicon = sfi.hIcon;
    }
    if (!hicon) return "";

    std::string result;
    Gdiplus::Bitmap* bmp = Gdiplus::Bitmap::FromHICON(hicon);
    if (bmp && bmp->GetWidth() > 0) {
        IStream* stream = nullptr;
        if (CreateStreamOnHGlobal(nullptr, TRUE, &stream) == S_OK) {
            if (bmp->Save(stream, &CLSID_PNG, nullptr) == Gdiplus::Ok) {
                HGLOBAL hglobal = nullptr;
                if (GetHGlobalFromStream(stream, &hglobal) == S_OK && hglobal) {
                    SIZE_T size = GlobalSize(hglobal);
                    void* mem = GlobalLock(hglobal);
                    if (mem && size > 0) {
                        result = "data:image/png;base64," +
                                 base64_encode(reinterpret_cast<const unsigned char*>(mem), size);
                    }
                    GlobalUnlock(hglobal);
                }
            }
            stream->Release();
        }
    }
    delete bmp;
    DestroyIcon(hicon);
    return result;
}

void IconCache::set_library_dir(const std::string& dir) {
    if (dir.empty()) return;
    {
        std::lock_guard<std::mutex> lock(mutex_);
        library_dir_ = dir;
    }
    // Create the icon library directory if needed.
    if (!dir_exists(dir)) CreateDirectoryA(dir.c_str(), nullptr);

    // Load existing icons: each file is <hex(name)>.png.
    WIN32_FIND_DATAA fd;
    std::string pattern = dir + "\\*.png";
    HANDLE h = FindFirstFileA(pattern.c_str(), &fd);
    if (h == INVALID_HANDLE_VALUE) return;
    do {
        if (fd.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY) continue;
        std::string fname = fd.cFileName;
        size_t dot = fname.find_last_of('.');
        if (dot == std::string::npos) continue;
        std::string name = hex_decode(fname.substr(0, dot));
        if (name.empty()) continue;
        std::ifstream in((dir + "\\" + fname).c_str(), std::ios::binary);
        if (!in) continue;
        std::stringstream ss;
        ss << in.rdbuf();
        std::string png = ss.str();
        if (png.empty()) continue;
        std::string uri = "data:image/png;base64," +
                          base64_encode(reinterpret_cast<const unsigned char*>(png.data()), png.size());
        std::lock_guard<std::mutex> lock(mutex_);
        if (cache_.size() < MAX_ICONS) cache_[name] = uri;
    } while (FindNextFileA(h, &fd));
    FindClose(h);
}

std::string IconCache::get_icon(const std::string& name, const std::string& full_path) {
    if (name.empty()) return "";
    std::string path = full_path;
    std::string libdir;
    {
        std::lock_guard<std::mutex> lock(mutex_);
        auto it = cache_.find(name);
        if (it != cache_.end()) return it->second;
        if (path.empty()) {
            auto pit = paths_.find(name);
            if (pit != paths_.end()) path = pit->second;
        }
        libdir = library_dir_;
    }

    std::string data = extract_png_base64(path, name);

    // Persist to the on-disk icon library so future runs load it directly.
    if (!data.empty() && !libdir.empty()) {
        std::string b64 = data.substr(data.find(',') + 1);
        std::string png = base64_decode(b64);
        if (!png.empty()) {
            std::string file = libdir + "\\" + hex_encode(name) + ".png";
            std::ofstream out(file.c_str(), std::ios::binary | std::ios::trunc);
            if (out) out.write(png.data(), png.size());
        }
    }

    std::lock_guard<std::mutex> lock(mutex_);
    // Bound memory: stop caching new icons once full (still return this one).
    if (cache_.size() < MAX_ICONS) cache_[name] = data;
    return data;
}

void IconCache::set_path(const std::string& name, const std::string& full_path) {
    if (name.empty() || full_path.empty()) return;
    std::lock_guard<std::mutex> lock(mutex_);
    if (paths_.size() >= MAX_PATHS) return;
    auto it = paths_.find(name);
    if (it == paths_.end() || it->second != full_path) paths_[name] = full_path;
}

size_t IconCache::size() const {
    std::lock_guard<std::mutex> lock(mutex_);
    return cache_.size();
}
