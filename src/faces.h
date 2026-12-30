// what each module is a remake of (empty: my own), and its place in the add menu
inline const char* LIKE[] = {"Fruity Blood Overdrive", "", "Fruity Soft Clipper", "", "", "", "", "", "", "", "Distructor speaker", "Fruity Parametric EQ 2", "", "", "", "", "Fruity Reeverb 2", "", "Effector gating", "Effector granulizer", "", "Fruity Compressor", "Soundgoodizer", "Fruity Stereo Enhancer", "Fruity WaveShaper", "Fruity Limiter", "Fruity Bass Boost", "Fruity Balance", "kHs Distortion", "CamelCrusher", "OTT", "Krush", "kHs Bitcrush", "Distructor distortion", "Distructor filter", "Distructor noise", "Distructor lo-fi", "Fruity Fast Dist", "Distructor soft clip", "Effector phaser", "Effector flanger", "Effector lo-fi", "Distructor chorus", "Distructor phaser filter", "Effector distortion", "Effector vowel", "Effector ring mod", "Effector filter", "Distructor folder", "Distructor warp", "FL mixer track EQ", "Fruity Chorus", "Fruity Flanger", "Fruity Squeeze", "iZotope Trash 2", "ShaperBox", "ValhallaFreqEcho", "", "Hardcore distortion pedal", "Hardcore compressor pedal", "Hardcore noise gate pedal", "Hardcore equalizer pedal", "Hardcore tube pedal", "Hardcore cabinet and EQ", "Hardcore chorus pedal", "ShaperBox DriveShaper", "ShaperBox LiquidShaper", "ShaperBox FilterShaper", "ShaperBox NoiseShaper", "Hardcore reverb pedal", "Fruity Phaser", "Fruity Multiband Compressor", "Fruity Limiter compressor", "Fruity Filter", "Gross Beat", "EQUO", "Maximus", "Transient Processor", "Fruity Stereo Shaper", "Fruity Delay 2", "Low Lifter", "Pitch Shifter", "ShaperBox CompressorShaper", "Fruity Vocoder and Vocodex", "Fruity Love Philter", "Fruity Love Philter", "Fruity Flangus", "Sausage Fattener", "", "Hyper Chorus", "SKAMGOODIZER", "Krush 2"};
inline const char* GROUPS[] = {"Distortion", "Compressor and loudness", "EQ and filter", "Noise and lo-fi", "Beat effects", "Chorus, flanger, phaser", "Delay and reverb", "Pitch and vocoder", "Volume and stereo", "Guitar pedals"};
inline const int GROUP[] = {0, 0, 0, 0, 0, 0, 3, 3, 2, 5, 0, 2, 7, 5, 5, 6, 6, 8, 4, 3, 7, 1, 1, 8, 0, 1, 2, 8, 0, 0, 1, 3, 3, 0, 2, 3, 3, 0, 0, 5, 5, 3, 5, 5, 0, 7, 7, 2, 0, 0, 2, 5, 5, 3, 0, 4, 7, 2, 9, 9, 9, 9, 9, 9, 9, 4, 4, 4, 4, 9, 5, 1, 1, 2, 4, 2, 1, 1, 8, 6, 2, 7, 4, 7, 2, 5, 5, 0, 0, 5, 1, 3};
// How each module is laid out: simplified takes on the units they stand for. One token per control, left to right:
// K big knob, k small knob (two stack in a column), s upright fader, b list, m buttons down the side, g letter grid, | divider with an optional caption,
// D screen: C in/out curve, W wave, F response, G level curve, E echoes, P movement over a bar, S speaker, L wobble (depth, speed)
inline int pidx(char c) { return c >= '0' && c <= '9' ? c - '0' : c - 'a' + 10; }
inline const char* face(int k) {
    switch (k) {
    case OVERDRIVE: return "K1 K2 K0 m5 K3 K4";              // band, color, preamp, x100, post filter, post gain in a line
    case FASTCLIP: return "K0 K1 m3 K2 DC:84";
    case FAST2: return "K0 K1 m2 E1 K3";                         // pre, threshold, A/B, post
    case SOFTCLIP: return "K0 K1 DC:120";                           // curve with threshold and post
    case ENDCLIP: return "DC:84 m0";
    case SHAPER: return "b0 k5 DC:84 K1 k2 k3 k4";
    case DISTORT: return "b0 b6 DC:84 K1 k2 k3 k4 k5 m7 m8";
    case FOLD: return "DC:84 K0 k1 k2"; case FOLD2: return "DC:84 K0 k1 k2 k3";
    case WARP: return "DC:84 K1 k0 k2 k3"; case WARP2: return "DC:84 K0 k1 k2 k3 k5 k6 b4";
    case NOISE: return "DW:84 K1 k0 k2 k3"; case STATIC: return "DW:84 K2 k0 k1 k3 k4 b5"; case FNOISE: return "DW:84 K0 K1 k3 k4 k5 b2";
    case CRUSH: case CRUSH2: case LOFI: return "DW:120 K0 K1"; case RESAMP: return "DW:120 K0 K1";
    case FILTER: return "DF:170 b0 K1 K2"; case SVF: return "DF:170 b0 b3 K1 K2"; case SWEEPF: return "DF:170 b0 k4 K1 K2 k3 k5 k6"; case BLENDF: return "DF:130 K0 K1 |mix s2 s3 s4 m5"; case STEEP: return "DF:170 K0";
    case CHORUS: return "DL32:84 K0 K3 K2 k1 k4 k5"; case CHORUS2: return "DL32:84 b6 k0 K3 K2 k1 k4 k5"; case CHORUS3: return "K0 K1 K2 |speeds K3 K4 K5 k6";
    case HCHOR: return "K0 K1 |motion K2 K3 k4 k5 |tone k8 k7 b6 ka K9"; case PCHOR: return "K1 K2 K0";
    case FLANGER: return "K1 K0 K2 K3"; case FLANGE2: return "DF:130 K0 K1"; case FLANGE3: return "K0 K1 K2 k3 k4 k5 k9 |feedback K6 |mix s8 s7";
    case STACK: return "K0 K1 K2 K3 |stereo k4 k5 |mix s6 s7"; case LIQUID: return "b0 m3 DF:130 K1 K2 k4 k5 |band k6 k7";
    case PHASER: return "K0 K1 K2 K3"; case PHASE2: return "DF:130 K0 K1"; case PHASE3: return "b0 b3 DF:130 K1 K2"; case PHASE4: return "K0 K1 K2 k3 k4 K5"; case SLOWPH: return "DF:130 K0 K1 K2 k3 k5 K4";
    case CAB: return "DS:84 DF:170 K0 k1 k2"; case AMPBOX: return "DS:84 b0 b1 |tone s2 s3 s4 s5 s6 s7 s8 s9 DF:110";
    case EQ7: return "DF:300 s0 s1 s2 s3 s4 s5 s6"; case BANK31: return "s0 s1 s2 s3 s4 s5 s6 s7 s8 s9 sa sb sc sd se sf sg sh si sj sk sl sm sn so sp sq sr ss st su"; case PEQ: return "K0 K1 K2 K3";
    case MIXOUT: return "DF:150 |level s2 s1 s0 |freq k5 k4 k3 |width k8 k7 k6 |out K9 ka";
    case RING: return "DW:84 K0 K1"; case RING2: return "DW:120 K0"; case SHIFTER: return "K0 K1 K2 |cuts k3 k4 DE:110";
    case ECHO: return "DE:150 K0 K1 K2"; case BOUNCE: return "K0 K1 k2 k3 K4 DE:110"; case ROOM: return "K0 K1 K2"; case PVERB: return "K0 K1 K2"; case GRAIN: return "DW:120 K0 K1";
    case AUTOPAN: return "DL10:120 K0 K1"; case CHOP: return "DP:150 K0 K1"; case GBEAT: return "DP:330 m0 m1"; case MOVER: return "DP:250 b0 K1 K2 k3"; case STEPS: return "DP:170 K2 m3 K4 K5 k0 k1"; case DUOSWEEP: return "DP:150 |low cut k0 k1 k2 |high cut k3 k4 k5 |time k6 k7";
    case VOWEL: return "DF:150 K0 K1 K2"; case VOWEL2: return "DF:150 K0 K1"; case VOCODE: return "b0 DF:170 K1 K2 s3 s4";
    case COMP: return "K0 K1 K4 K2 K3"; case PCOMP: return "K0 K1 K2 K3"; case RMSCOMP: return "K0 K1 K5 |shape k2 k3 k4 DG:84"; case PGATE: return "K2 K0 K1";
    case SBCOMP: return "DG:84 K0 K1 K6 |time k2 k3 k4 m5 |hear k7 k8 |band k9 ka"; case LIMIT: return "K0 K1 DG:84"; case TRANS: return "K0 K1 K2 DW:84";
    case MBCOMP: return "DG:120 |low s0 k5 k8 |mid s1 k6 k9 |high s2 k7 ka |split k3 k4"; case MAX3: return "DG:120 |low s0 s4 |mid s1 s5 |high s2 s6 |master s3 s7 |split k8 k9";
    case MULTI: return "K0 K1 |high s6 s9 |mid s5 s8 |low s4 s7 |gain k2 k3 ka kb";
    case MAXI: return "m0 K1"; case TRIMAX: return "g0 K1"; case FATTEN: return "K0 K1 K2"; case BOOST: return "K0 K1";
    case WIDTH: return "K0"; case LEVEL: return "K0 K1"; case SHAPEST: return "|matrix s0 s1 s2 s3 |phase K4 K5"; case KEEPLOW: return "K0 b1 DF:110";
    case CURVE: return "K0 DC:100 K1 K2"; case DRIVE2: return "DC:110 b0 b4 K1 k2 k3 k5";
    case CRUNCH: return "|distort K0 K1 |filter m2 K3 K4 |compress K5 |master K6"; case WRECK: return "K0 K1 K2 |lfo K3 k4 k5 k6"; case KRUSH2: return "K0 k1 k3 K2 K4 k5 k6 |lfo k7 k8 k9 ke |filter ba kd Kb Kc |comp kf mg";
    case BAND3: return "|low b0 k3 k6 s9 |mid b1 k4 k7 sa |high b2 k5 k8 sb |split kc kd DC:84"; case LOWDRV: return "b0 DC:84 K1 k2 k5 K6 |level s3 s4 |band k7 k8"; case LOWDIRT: return "DC:84 K0 K1"; case LOWPOLY: return "DW:84 K0 K1 |harmonics s2 s3 K4";
    case PDRIVE: return "K0 K1 K2 K3"; case PTUBE: return "K2 K0 K1"; case PITCH: return "DW:84 K0 K1"; case CHAIN: return "K0 DC:84 DF:150";
    default: return ""; } }
struct Cell { char t, d = 0; int p = -1, q = -1, x, y, w, h; std::string cap; };
inline std::vector<Cell> layout(int kind, int& width, bool io = true) {   // body coordinates; every control always gets a place
    std::vector<Cell> o; std::vector<bool> used(KINDS[kind].n, false); std::string s = face(kind); int x = 6, col = -1; const int H = 88; bool st = false, own = false;
    auto put = [&](char t, int p, char d, int q, int w, std::string cap) { Cell c; c.t = t; c.d = d; c.p = p; c.q = q; c.cap = cap; bool small = t == 'k' || t == 'b' || t == 'e'; c.w = w; if (small && st) { c.x = col; c.y = 44; c.h = 44; st = false; } else { c.x = x; c.y = 0; c.h = small ? 44 : H; if (small) { col = x; st = true; } else st = false; x += w; } if (p >= 0 && t != 'e' && t != 'E' && t != 'D' && p < (int)used.size()) used[p] = true; o.push_back(c); };
    for (size_t i = 0; i < s.size();) { size_t e = s.find(' ', i); if (e == std::string::npos) e = s.size(); std::string t = s.substr(i, e - i); i = e + 1; char c = t[0];
        if (c == '|') { put('|', -1, 0, -1, 7, t.substr(1)); continue; }
        if (c == 'D') { size_t z = t.find(':'); put('D', t[1] == 'L' ? pidx(t[2]) : -1, t[1], t[1] == 'L' ? pidx(t[3]) : -1, std::atoi(t.c_str() + z + 1) + 6, ""); continue; }
        if (c == 'E') { put('E', 1, 0, -1, 60, ""); own = true; continue; }
        int p = pidx(t[1]); if (p < 0 || p >= KINDS[kind].n || used[p]) continue; put(c, p, 0, -1, c == 'K' ? 60 : c == 's' ? (KINDS[kind].n > 20 ? 22 : kind == MULTI || kind == MAX3 || kind == LOWDRV ? 38 : 30) : c == 'm' ? 48 : c == 'g' ? 150 : c == 'b' ? 54 : 48, ""); }
    for (int p = 0; p < KINDS[kind].n; p++) if (!used[p]) put(KINDS[kind].p[p].steps ? 'b' : 'k', p, 0, -1, 48, "");
    if (io || !own) put('|', -1, 0, -1, 7, ""); if (io) { put('e', 0, 0, -1, 44, ""); put('e', 2, 0, -1, 44, ""); } if (!own) put('e', 1, 0, -1, 44, ""); width = std::max({x + 4, 150, 72 + (int)(7.2f * std::strlen(KINDS[kind].name))}); return o; }
// The sound going through a module right now: its spectrum and its wave, smoothed for drawing.
struct Seen { uint32_t w = 0; int still = 99; bool on = false; float pa = 0, pb = 0; std::vector<float> sa, sb, wa, wb;
    static const int PTS = 110, WV = 220;
    static void fft(std::vector<float>& re, std::vector<float>& im) { const int N = (int)re.size(); static const std::vector<float> tw = [] { std::vector<float> t(rack::Tap::N); for (int i = 0; i < rack::Tap::N / 2; i++) { t[2 * i] = std::cos(2 * PI * i / rack::Tap::N); t[2 * i + 1] = -std::sin(2 * PI * i / rack::Tap::N); } return t; }();
        for (int i = 1, j = 0; i < N; i++) { int b = N >> 1; for (; j & b; b >>= 1) j ^= b; j ^= b; if (i < j) { std::swap(re[i], re[j]); std::swap(im[i], im[j]); } }
        for (int l = 2; l <= N; l <<= 1) for (int i = 0; i < N; i += l) for (int k = 0; k < l / 2; k++) { int t = k * (N / l) * 2, a = i + k, b = a + l / 2; float x = re[b] * tw[t] - im[b] * tw[t + 1], y = re[b] * tw[t + 1] + im[b] * tw[t]; re[b] = re[a] - x; im[b] = im[a] - y; re[a] += x; im[a] += y; } }
    // true when there is something new to draw
    bool look(rack::Tap& t, float sr, bool spec) { const int N = rack::Tap::N; uint32_t n = t.w.load(std::memory_order_acquire); if (n == w) { if (still < 99) still++; if (still == 5 && on) { on = false; sa.clear(); sb.clear(); pa = pb = 0; return true; } return false; }
        w = n; still = 0; std::vector<float> a(N), b(N); for (int i = 0; i < N; i++) { a[i] = t.a[(n + i) & (N - 1)].load(std::memory_order_relaxed); b[i] = t.b[(n + i) & (N - 1)].load(std::memory_order_relaxed); if (!std::isfinite(a[i])) a[i] = 0; if (!std::isfinite(b[i])) b[i] = 0; }
        pa = pb = 0; for (int i = N - std::min(N, (int)(.045f * sr)); i < N; i++) { pa = std::max(pa, std::fabs(a[i])); pb = std::max(pb, std::fabs(b[i])); }
        const int L = std::min(N / 2, (int)(.04f * sr)); int s = N - L; for (int i = N - L; i > N - 2 * L + 1; i--) if (a[i - 1] < 0 && a[i] >= 0) { s = i; break; }   // start on a rising wave so it stands still
        wa.resize(WV); wb.resize(WV); for (int i = 0; i < WV; i++) { int j = std::min(N - 1, s + i * (L - 1) / (WV - 1)); wa[i] = a[j]; wb[i] = b[j]; }
        bool low = true; if (spec) { for (int i = 0; i < N; i++) { float h = .5f - .5f * std::cos(2 * PI * i / N); a[i] *= h; b[i] *= h; } fft(a, b); std::vector<float> A(N / 2), B(N / 2); for (int i = 1; i < N / 2; i++) { float x = a[i], y = b[i], u = a[N - i], v = b[N - i]; A[i] = std::sqrt((x + u) * (x + u) + (y - v) * (y - v)) * 2 / N; B[i] = std::sqrt((y + v) * (y + v) + (u - x) * (u - x)) * 2 / N; }
            if ((int)sa.size() != PTS) { sa.assign(PTS, -90); sb.assign(PTS, -90); }
            for (int i = 0; i < PTS; i++) { float f = 25 * std::pow(720.f, i / (PTS - 1.f)) / sr * N, r = std::pow(720.f, .5f / (PTS - 1)); int lo = (int)std::ceil(f / r), hi = (int)(f * r); auto val = [&](const std::vector<float>& q) { float m = 0; if (hi > lo) { for (int k = std::max(1, lo); k <= hi && k < N / 2; k++) m = std::max(m, q[k]); } else { int k = std::clamp((int)f, 0, N / 2 - 2); m = q[k] + (f - k) * (q[k + 1] - q[k]); } return 20 * std::log10(m + 1e-5f); };
                sa[i] = std::max(val(A), std::max(-90.f, sa[i] - 3)); sb[i] = std::max(val(B), std::max(-90.f, sb[i] - 3)); low &= sa[i] < -74 && sb[i] < -74; } }
        bool was = on; on = pa > 3e-4f || pb > 3e-4f || !low; return on || was; } };
// What the screens show is measured by running the module itself on a short test sound.
struct Scopes { std::map<uint64_t, std::vector<float>> m;
    const std::vector<float>& get(const rack::Unit& u0, char d) {
        uint64_t h = 1469598103934665603ull; auto ad = [&](const void* q, size_t n) { for (size_t i = 0; i < n; i++) h = (h ^ ((const uint8_t*)q)[i]) * 1099511628211ull; }; ad(&u0.kind, 4); ad(u0.p, sizeof u0.p); ad(&u0.mix, 12); if (!u0.ext.empty()) ad(u0.ext.data(), 4 * u0.ext.size()); ad(&d, 1); auto it = m.find(h); if (it != m.end()) return it->second; if (m.size() > 240) m.clear(); auto& o = m[h];
        Model mo; rack::Unit u = u0; u.row = 0; u.on = 1; mo.units.push_back(u); const float sr = 44100; auto en = std::make_unique<Engine>(mo, sr); Macros q; q.clip = 0; double pos = 0; auto run = [&](std::vector<float>& a) { std::vector<float> b = a; for (size_t i = 0; i < a.size(); i += 256) { float* x[2] = {&a[i], &b[i]}; q.ppq = d == 'P' ? pos / sr * 140 / 60 : -1; en->process(x, (int)std::min<size_t>(256, a.size() - i), q); pos += 256; } };
        if (d == 'C' || d == 'W') { const int P = 441, W = 12 * P; std::vector<float> a(W + 2 * P); for (size_t i = 0; i < a.size(); i++) a[i] = (d == 'W' ? .6f : 1.f) * std::sin(2 * PI * i / P) * std::min(1.f, i / 1500.f); run(a); if (d == 'W') { for (int i = 0; i < 220; i++) o.push_back(a[W + i * 4]); } else for (int i = 0; i <= 100; i++) { float x = i / 50.f - 1, ph = std::asin(clampf(x, -1, 1)) / (2 * PI) * P; o.push_back(a[W + P + (int)std::lround(ph)]); } }
        else if (d == 'F') { const int N = 8192; std::vector<float> a(N, 0.f); a[64] = .1f; run(a); for (int i = 0; i < 110; i++) { double f = 25 * std::pow(720., i / 109.), w = 2 * 3.14159265358979 * f / sr, c = 2 * std::cos(w), s1 = 0, s2 = 0; for (float v : a) { double s0 = v + c * s1 - s2; s2 = s1; s1 = s0; } o.push_back((float)(10 * std::log10((s1 * s1 + s2 * s2 - c * s1 * s2) / .01 + 1e-9))); } }
        else if (d == 'G') { for (int l = 0; l < 11; l++) { float A = db(-50 + 5.f * l); std::vector<float> a(5292); for (size_t i = 0; i < a.size(); i++) a[i] = A * std::sin(2 * PI * 125 * i / sr); run(a); double e = 0; for (size_t i = 3528; i < a.size(); i++) e += a[i] * a[i]; o.push_back((float)(10 * std::log10(e / 1764 * 2 + 1e-7))); } }
        else if (d == 'E') { std::vector<float> a(44100, 0.f); for (int i = 0; i < 220; i++) a[i + 400] = .7f * std::sin(2 * PI * i / 44); run(a); for (int i = 0; i < 100; i++) { float p = 0; for (int j = 0; j < 441; j++) p = std::max(p, std::fabs(a[i * 441 + j])); o.push_back(p); } }
        else if (d == 'P') { std::vector<float> a(75600); for (size_t i = 0; i < a.size(); i++) a[i] = .4f * (float)(2 * std::fmod(i * 110. / sr, 1.) - 1); run(a); for (int i = 0; i < 168; i++) { double e = 0; for (int j = 0; j < 450; j++) e += a[i * 450 + j] * a[i * 450 + j]; o.push_back((float)std::sqrt(e / 450 * 3) / .4f); } }
        for (float& f : o) if (!std::isfinite(f)) f = 0; return o; } };
