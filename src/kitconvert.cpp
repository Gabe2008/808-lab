// Tool: converts many FL mixer presets to .808 files. usage: kitconvert list.txt   (each line: source<TAB>destination)
#include "import.h"
#include <filesystem>
#include <fstream>
#include <iostream>
using namespace rack; namespace fs = std::filesystem;
static fs::path U8(const std::string& p) { return fs::path(std::u8string(p.begin(), p.end())); }
int main(int, char** v) { std::ifstream l(v[1], std::ios::binary); std::string p; int n = 0, bad = 0, full = 0, stand = 0, left = 0, err = 0, warned = 0; std::map<std::string, int> lo; while (std::getline(l, p)) { size_t t = p.find('\t'); if (t == std::string::npos) continue; std::string d = p.substr(t + 1); p = p.substr(0, t); std::ifstream f(U8(p), std::ios::binary); Bytes b((std::istreambuf_iterator<char>(f)), {}); std::vector<Loaded> L; std::string e; if (!importFL(b, p, L, e)) { err++; std::cout << "SKIP\t" << d << "\t" << e << "\n"; continue; } Model& m = L[0].model; importLevel(L[0]); auto nm = U8(d).stem().u8string(); m.name = std::string(nm.begin(), nm.end()); if (m.name.size() > 200) m.name.resize(200);
    float a[4096], c[4096]; Engine en(m, 44100); double ph = 0, s = 0; bool ok = true; for (int k = 0; k < 12; k++) { for (int i = 0; i < 4096; i++) { ph += 55 / 44100.; a[i] = c[i] = .5f * std::sin(2 * PI * (float)(ph - std::floor(ph))); } float* io[2] = {a, c}; en.process(io, 4096, Macros{}); for (float q : a) { ok &= std::isfinite(q) && std::fabs(q) <= 1.001f; s += q * q; } } s = std::sqrt(s / 49152); if (!ok) { bad++; std::cout << "BAD\t" << d << "\n"; continue; } if (s < .01) std::cout << "QUIET\t" << d << "\t" << s << "\n";
    bool S = L[0].note.find("Stand") != std::string::npos, O = L[0].note.find("Left") != std::string::npos; stand += S; left += O; full += !S && !O; if (O) { std::string q = L[0].note.substr(L[0].note.find("Left out: ") + 10); if (!q.empty()) q.pop_back(); size_t i = 0; while (i < q.size()) { size_t j = q.find(", ", i); if (j == std::string::npos) j = q.size(); lo[q.substr(i, j - i)]++; i = j + 2; } }
    if (!m.note.empty()) std::cout << "NOTE\t" << d << "\t" << m.note << "\n"; warned += !m.note.empty() && m.note[0] == '!';
    fs::create_directories(U8(d).parent_path()); Bytes z = save(m); std::ofstream o(U8(d), std::ios::binary); o.write((char*)z.data(), z.size()); n += o.good(); }
  std::cout << "STAT\twritten " << n << " unstable " << bad << " skipped " << err << " all-read " << full << " stand-in " << stand << " left-out " << left << " warned " << warned << "\n"; for (auto& q : lo) std::cout << "LEFT\t" << q.second << "\t" << q.first << "\n"; }
