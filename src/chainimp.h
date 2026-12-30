// Step lists for the effects that were measured against the real thing. Reads saved settings only.
struct Prog { std::vector<float> v; void op(float k, float a = 0, float b = 0, float c = 0, float d = 0, float e = 0, float f = 0) { for (float z : {k, a, b, c, d, e, f}) v.push_back(std::isfinite(z) ? z : 0); } void add(const std::vector<float>& o) { v.insert(v.end(), o.begin(), o.end()); } void gain(float d) { if (std::fabs(d) > .01f) op(2, d); } bool any() const { return !v.empty(); } };
inline float d20(float g) { return 20 * std::log10(std::max(g, 1e-4f)); }
// where a rebuilt effect came from, kept as its last step so the window can show the name. only ever add to the end
inline const char* const FROM[] = {"iZotope Trash 2", "iZotope Trash", "FabFilter Saturn 2", "FabFilter Pro-Q 4", "FabFilter Pro-Q 3", "Cymatics Diablo Lite", "Cymatics Diablo", "ValhallaFreqEcho", "BC Free Amp", "Subvert", "Cryogen", "Glitch2", "Effectrix", "FilterShaper", "Voxformer", "Powershaper", "Shumovick", "Tube-Tech", "Emergence", "FetSnap", "Fix Doubler", "Ozone 11 Imager", "Surge XT Effects", "Mobile Rack", "Love Philter", "Sausage Fattener"};
inline void nameIt(Unit& u, const std::string& n) { if (u.kind != CHAIN || u.ext.empty() || u.ext.size() % 7 || u.ext.size() > 190 * 7) return; for (int i = 0; i < (int)std::size(FROM); i++) { std::string f = FROM[i]; if (n.find(f) != std::string::npos || (f.size() > 8 && f.find(n) != std::string::npos && n.size() > 4) || (i == 9 + 2 && n == "Glitch 2")) { for (float v : {99.f, (float)i, 0.f, 0.f, 0.f, 0.f, 0.f}) u.ext.push_back(v); return; } } }
inline const char* cameFrom(const Unit& u) { size_t n = u.ext.size(); if (u.kind != CHAIN || n < 7 || n % 7 || u.ext[n - 7] != 99.f) return nullptr; int i = (int)u.ext[n - 6]; return i >= 0 && i < (int)std::size(FROM) ? FROM[i] : nullptr; }
inline Unit chainUnit(const Prog& p, int row) { Unit u(CHAIN, row); u.ext = p.v; return u; }
inline void shelves(Prog& P, float hz_, float units) { if (std::fabs(units) < .01f) return; P.op(1, Biquad::LS, hz_, 1, -4 * units); P.op(1, Biquad::HS, hz_, 1, 4 * units); }
inline void tones(Prog& P, const std::vector<float>& t, float mx) { P.op(4, 6); P.gain(d20(std::max(1 - mx, 1e-4f))); for (size_t i = 0; i + 6 <= t.size(); i += 6) P.op(19, t[i], t[i + 1], t[i + 2] * mx, t[i + 3] * mx, t[i + 4] * mx, t[i + 5] * mx); }
// multiband drive with fitted colours. F: the saved numbers. false when a colour was never measured
inline bool satChain(const std::vector<float>& F, Prog& P, bool& close) {
    int nb = std::clamp(toi(F[6]), 1, 6); auto g = [&](int b, int k) { return F[7 + 17 * b + k]; }; bool pan = false;
    for (int b = 0; b < nb; b++) { int s = toi(g(b, 3)); if (g(b, 13) > .5f && s != 5 && s != 17 && s != 18 && s != 19 && s != 1 && s != 2 && s != 6 && s != 14) return false; pan |= std::fabs(g(b, 12)) > .002f; if (g(b, 0) > .02f) close = true; }
    const bool ms = F[695] > .5f;
    auto xo = [&](int b) { return clampf(std::pow(2.f, clampf(g(b, 15), 4, 14.6f)), 20, 20000); };
    auto band = [&](int b) { int s = toi(g(b, 3)); float d = clampf(g(b, 4), 0, 1), m = clampf(g(b, 10) / 100, 0, 1); if (g(b, 13) < .5f) return; if (m < 1) P.op(4, 3); 
        if (g(b, 2) > .001f) P.op(8, clampf(g(b, 2), 0, 1), 2, 100);
        auto fit = [&](const std::vector<float>& o, float d0) { float dd = d - d0; if (std::fabs(dd) > .02f) { P.gain(36 * dd); close = true; } P.add(o); if (std::fabs(dd) > .02f) P.gain(-18 * dd); };
        switch (s) { case 17: P.op(13, 0, d); break; case 18: P.op(13, 1, d); break; case 19: P.op(13, 2, d); break; case 5: P.op(13, 3, d); break; case 2: fit(FC_t2, .4443f); close = true; break; case 6: fit(FC_t6, 0); close = true; break; case 14: fit(FC_lead0, 0); close = true; break; default: if (d < .1f) fit(FC_t1z, 0); else if (d < .35f) fit(FC_t1a, .1863f); else if (d < .75f) fit(FC_t1c, .5f); else fit(FC_t1b, 1); close = true; }
        static const float T[4][3] = {{Biquad::LS, 118, .4635f}, {Biquad::PK, 598, .332f}, {Biquad::HS, 2498, .558f}, {Biquad::HS, 6998, .707f}}; for (int k = 0; k < 4; k++) if (std::fabs(g(b, 6 + k)) > .02f) P.op(1, T[k][0], T[k][1], T[k][2], clampf(g(b, 6 + k), -24, 24));
        if (m < 1) { P.gain(d20(m)); P.op(6, 3, 1 - m); } P.gain(36 * clampf(g(b, 11), -1, 1)); float p = clampf(g(b, 12), -1, 1); if (std::fabs(p) > .002f) P.op(22, d20(1 - std::max(p, 0.f)), d20(1 + std::min(p, 0.f))); };
    P.gain(clampf(F[0], -36, 36)); if (pan && ms) P.op(14, .5f);
    if (nb == 1) band(0); else { P.op(4, 0); bool first = true; for (int b = 0; b < nb; b++) { P.op(5, 0); if (b < nb - 1) { P.op(10, xo(b)); P.op(4, 1); P.op(5, 0); P.op(9, xo(b)); } for (int k = b + 1; k < nb - 1; k++) P.op(11, xo(k)); if (g(b, 13) < .5f) P.op(2, -200); else band(b); if (!first) P.op(6, 2, 1); P.op(4, 2); first = false; if (b < nb - 1) { P.op(5, 1); P.op(4, 0); } } P.op(5, 2); }
    if (pan && ms) P.op(14, 1); P.gain(clampf(F[2], -36, 36)); return true;
}
// up, punch, clip; the untouched part comes in one sample later
inline void clipChain(Prog& P, float in, float out, float mix, float punch, float clip, bool hard, bool clipOn) {
    if (mix < 1) { P.op(4, 0); P.op(16, 3); P.op(4, 1); P.op(5, 0); } P.op(16, 2); P.gain(in); if (punch > 0) P.op(7, punch);
    if (clipOn) { if (!hard) P.op(3, 1, 12 * clip, 0, 2); else P.gain(12 * clip); P.op(3, 0, .0873f, -.0873f, 2); }
    if (mix < 1) { P.gain(d20(mix)); P.op(6, 1, 1 - mix); } P.gain(out);
}
inline void echoChain(Prog& P, float mix, float sh, float dl, float sy, float fb, float lc, float hc, float st) {
    static const float V[14] = {0, .05f, .1f, .15f, .2f, .25f, .3f, .4f, .5f, .6f, .7f, .8f, .9f, 1}, S[14] = {0, 1, 18, 70, 183, 386, 711, 1878, 4032, 7596, 13015, 20672, 30887, 44023}; float s = sh - .5f; (void)sy;
    P.op(4, 0); P.op(12, 32000 * std::pow(std::fabs(s), 5.f) * (s < 0 ? -1 : 1), table39(V, S, 14, clampf(dl, 0, 1)) / 44100, 1.51f * fb, (20 + 2980 * lc) * .965f, (50 + 14950 * hc) * 1.06f, st); P.gain(d20(mix) - .12f - std::max(0.f, hc - .5f)); P.op(6, 0, 1 - mix);
}
// four corner drive, body tones, moving low-pass, limiter
inline int trashChain(const std::string& j, Prog& P) {
    auto J = [&](const std::string& n, float d) { size_t i = j.find("\"" + n + "\""); if (i == std::string::npos) return d; size_t q = j.find("\"Value\" : ", i); if (q == std::string::npos) return d; const char* c = j.c_str() + q + 10; if (!std::strncmp(c, "true", 4)) return 1.f; if (!std::strncmp(c, "false", 5)) return 0.f; float v = std::strtof(c, nullptr); return std::isfinite(v) ? v : d; };
    int r = 1; const float gm = clampf(J("DryWet", 100) / 100, 0, 1), lo = J("LowMidCutoff", 20), hi = J("MidHighCutoff", 20000), at = J("ModulationEnvelopeAttack", 3), re = J("ModulationEnvelopeRelease", 30); if (J("Bypass", 0) > .5f) return 0;
    static const float EX[5] = {0, .25f, .5f, .742f, 1}, EY[5] = {0, .12f, .22f, .6f, 1}; const float E = table39(EX, EY, 5, clampf(J("ModulationEnvelopeAmount", 50) / 100, 0, 1)); P.gain(clampf(J("InputGain", 0), -36, 36)); if (gm < 1) P.op(4, 5);
    const char* NM[3] = {"Low band ", "Mid band ", "High band "}; const char* SO[3] = {"LowBandSolo", "MidBandSolo", "HighBandSolo"}; bool on[3] = {lo > 20.5f, true, hi < 19999}, solo = false; for (int b = 0; b < 3; b++) solo |= on[b] && J(SO[b], 0) > .5f; const bool multi = on[0] || on[2]; bool first = true; if (multi) P.op(4, 0);
    for (int b = 0; b < 3; b++) { if (!on[b]) continue; std::string B = NM[b]; auto g = [&](const char* n, float d) { return J(B + n, d); };
        if (multi) { P.op(5, 0); if (b == 0) P.op(9, lo); else { if (on[0]) P.op(10, lo); if (on[2]) P.op(b == 1 ? 9 : 10, hi); } if (solo && J(SO[b], 0) < .5f) P.op(2, -200); }
        auto dist = [&] { float mx = g("DistortionEnabled", 1) > .5f ? clampf(g("DistortionMix", 1), 0, 1) : 0; if (mx <= 0) return; auto M = [&](const char* n) { return std::clamp(toi(g(n, 0)), 0, 68); }; for (const char* n : {"DistortionBottomLeftStyle", "DistortionBottomRightStyle", "DistortionTopLeftStyle", "DistortionTopRightStyle"}) if (std::fabs(g(n, .5f) - .5f) > .02f) r = 2;
            float dm = g("DriveModulationAmount", 0); if (std::fabs(dm) > 1.001f) dm /= 100; dm *= .5f; bool bm = g("DistortionBlendModulationEnabled", 0) > .5f; P.op(4, 1); if (std::fabs(dm) > .001f || bm) P.op(21, std::fabs(dm) > .001f ? (std::fabs(dm * E) > 1e-4f ? dm * E * 4.25f : 1e-6f) : 0, at, re, g("DistortionBlendXModTarget", 0), g("DistortionBlendYModTarget", 0), bm ? 4 * E : 0);
            P.op(17, (float)(M("DistortionBottomLeftMode") + 128 * M("DistortionBottomRightMode")), (float)(M("DistortionTopLeftMode") + 128 * M("DistortionTopRightMode")), g("DistortionBlendX", .5f), g("DistortionBlendY", .5f), clampf(g("Drive", .5f), 0, 1) - .5f); shelves(P, g("DistortionTiltFrequency", 1000), g("DistortionTiltGain", 0)); P.gain(g("DistortionOutputGain", 0) + d20(mx)); if (mx < 1) P.op(6, 1, 1 - mx); };
        auto body = [&] { float mx = g("ConvolutionEnabled", 0) > .5f ? clampf(g("ConvolutionMix", 0), 0, 1) : 0; if (mx <= 0) return; uint32_t h = 2166136261u; for (const char* n : {"BottomLeftMode", "BottomRightMode", "TopLeftMode", "TopRightMode", "BlendX", "BlendY", "BottomLeftMicrophone", "BottomRightMicrophone", "TopLeftMicrophone", "TopRightMicrophone", "Separate", "Width"}) h = (h ^ (uint32_t)(int)std::floor(clampf(J(B + "Convolution" + n, 0), -1e5f, 1e5f) * 1000.f + .5f)) * 16777619u; for (auto& t : BODY3) if (t.key == h) { tones(P, t.t, mx); return; } r = 2; };
        if (g("ModuleOrder", 0) < .5f) { dist(); body(); } else { body(); dist(); }
        if (multi) { if (!first) P.op(6, 2, 1); P.op(4, 2); first = false; } }
    if (J("FilterEnabled", 0) > .5f) { float m = J("FilterCutoffModulationAmount", 0); P.op(18, J("FilterCutoff", 20000), J("FilterDrive", 0), clampf(m / 100, -1, 1) * E * 57600, at, re); if (J("FilterResonance", 0) > .02f) r = 2; }
    if (J("LimiterEnabled", 0) > .5f) P.op(20, -.1f); P.gain(clampf(J("OutputGain", 0), -36, 36)); if (gm < 1) { P.gain(d20(gm)); P.op(6, 5, 1 - gm); } return r;
}
// the older two stage version. o: saved numbers with the texts taken out, name: its body sound
inline bool trash2Chain(Rd o, const std::string& name, Prog& P) {
    if (o.n < 1500) return false; auto f = [&](size_t q) { return o.f(q); }; const bool multi = o.p[112] == 1;
    // behind the colour stages: band splits, compressor, gains, order of the sections, blend, two filters
    const int skip = o.i(730); const size_t E = 732 + (size_t)std::clamp(skip, 0, 4000); int ord[6] = {0, 1, 2, 3, 4, 5}; bool full = skip > 0 && skip < 4000 && E + 3210 < o.n && std::fabs(f(E + 14) - 5) < .01f;
    if (full) { int seen = 0; for (int i = 0; i < 6; i++) { int k = o.i(E + 533 + 4 * i); if (k < 0 || k > 5) k = 0; seen |= 1 << k; ord[i] = k; } if (seen != 63) for (int i = 0; i < 6; i++) ord[i] = i; }
    const float gm = full ? clampf(f(E + 520) / 100, 0, 1) : 1; if (gm < 1) P.op(4, 5); if (full) P.gain(clampf(f(E + 461), -40, 24));
    auto colour = [&](int id, float sty) { int k = id - 1; if (k == 17 || k > 50) { int b = -1; float e = 9; for (int q = 69; q < TRN; q++) if (TRB[q] == k && std::fabs(TRST[q - 69] - sty) < e) { e = std::fabs(TRST[q - 69] - sty); b = q; } if (b >= 0 && e < std::fabs(.5f - sty)) k = b; } return (float)std::clamp(k, 0, TRN - 1); };
    auto record = [&](size_t k) { for (int s = 0; s < 2; s++) { int id = std::clamp(o.i(k + 4 * s), 0, 69); auto g = [&](int q) { return f(k + q + 4 * s); }; float dr = clampf(g(11), -40, 40), mx = clampf(g(21) / 100, 0, 1), ou = clampf(g(29), -60, 40);
            float px[2] = {1, 1}, py[2] = {1, 1}; bool curve = false; if (!id && !s && k == 607) for (size_t q = 1374; q < 1380 && q + 60 < o.n; q++) if (!std::memcmp(o.p + q, "\x91\x88\xbd\xaf\x02\0\0\0", 8)) { int n = o.i(q + 8); if (n < 1 || n > 3) break; bool own = true; for (int z = 0; z < n && own; z++) own = o.i(q + 16 + 12 * z) != 4; size_t p = q + 16 + 12 * n; if (!own || p + 12 + 8 * (n + 1) > o.n || o.i(p) != n + 1) break; curve = true; for (int z = 1; z < n; z++) { px[z - 1] = clampf(o.f(p + 8 + 8 * z), 0, 1); py[z - 1] = clampf(o.f(p + 12 + 8 * z), -1, 1); } if (n == 2) { px[1] = 1; py[1] = 1; } }
            bool any = id || std::fabs(dr) > .01f || curve; if (any && mx > 0) { if (curve) { if (mx < 1) P.op(4, 1); P.op(3, 1, clampf(6 + dr, -12, 48), 0, 1, 0, 1); if (px[0] < 1) P.op(23, px[0], py[0], px[1], py[1]); P.gain(ou + d20(mx)); if (mx < 1) P.op(6, 1, 1 - mx); } else { if (mx < 1) P.op(4, 1); P.gain(dr); if (id) { float c = colour(id, clampf(g(37) / 10, 0, 1)); P.op(17, c + 128 * c, c + 128 * c, 0, 0, 0); } P.gain(ou + d20(mx)); if (mx < 1) P.op(6, 1, 1 - mx); } } else P.gain(any ? 0 : ou);
            if (o.p[k + 45 + s] == 1) { if (std::fabs(g(55)) > .1f) P.op(1, Biquad::HS, clampf(g(47), 20, 20000), .707f, clampf(g(55), -40, 24)); if (std::fabs(g(79)) > .1f) P.op(1, Biquad::LS, clampf(g(71), 20, 20000), .707f, clampf(g(79), -40, 24)); } } };
    auto bands = [&] { if (!multi) { record(607); return; } float X[3] = {200, 2000, 20000}; int nb = 3; if (full) { nb = std::clamp(o.i(E + 30), 1, 3) + 1; for (int b = 0; b < 3; b++) X[b] = clampf(f(E + 18 + 4 * b), 20, 20000); }
        P.op(4, 0); for (int b = 0; b < nb; b++) { P.op(5, 0); if (b < nb - 1) { P.op(10, X[b]); P.op(4, 2); P.op(5, 0); P.op(9, X[b]); for (int k = b + 1; k < nb - 1; k++) P.op(11, X[k]); } record(114 + 123 * b); if (b) P.op(6, 3, 1); P.op(4, 3); if (b < nb - 1) { P.op(5, 2); P.op(4, 0); } } P.op(5, 3); };
    // six points each. only the clean shapes: how the coloured ones sound is not written down anywhere
    auto filter = [&](size_t z) { if (!full || o.p[z + 2323]) return; for (int j = 0; j < 6; j++) { int t = o.i(z + 2600 + 4 * j); float h = clampf(f(z + 2408 + 4 * j), 10, 20000), g = clampf(f(z + 2432 + 4 * j), -40, 24), q = clampf(f(z + 2456 + 4 * j), .1f, 20); if (!o.p[z + 2324 + j] || o.i(z + 2703 + 4 * j) || t < 0 || t > 5 || t == 2) continue;
        if (t < 2) P.op(1, t ? Biquad::HP : Biquad::LP, h, std::max(q, .5f)); else if (std::fabs(g) > .1f) P.op(1, t == 3 ? Biquad::LS : t == 4 ? Biquad::HS : Biquad::PK, h, t == 5 ? q : clampf(q, .5f, 2), g); } };
    auto body = [&] { if (o.p[16] == 0 && !name.empty()) for (auto& t : BODY2) if (name == t.name) { float mx = clampf(f(25) / 100, 0, 1); if (mx <= 0) break; P.op(4, 1); P.gain(clampf(f(29), -40, 40)); tones(P, t.t, 1); P.gain(clampf(f(33), -40, 40) + d20(mx)); if (mx < 1) P.op(6, 1, 1 - mx); break; } };
    auto squash = [&] { if (!full || o.p[E + 251] || o.p[E + 257]) return; float mx = clampf(f(E + 264) / 100, 0, 1), ra = clampf(f(E + 292), 1, 30); if (mx <= 0) return; if (mx < 1) P.op(4, 1); if (ra > 1.01f) P.op(15, clampf(f(E + 305), -80, 0), ra, clampf(f(E + 288), .02f, 500), clampf(f(E + 296), 1, 5000), .1f); P.gain(clampf(f(E + 260), -40, 30) + d20(mx)); if (mx < 1) P.op(6, 1, 1 - mx); };
    // in beats: left out, its list of lengths is not known
    auto delay = [&] { if (!full || o.p[54] || o.p[79]) return; float wet = clampf(f(100), -60, 12), w = clampf(f(92), 0, 2), lo = f(84), hi = f(71); P.op(4, 4); P.op(27, clampf(f(55), .05f, 1900), clampf(f(96), 0, .95f), 1, 0); if (hi > 20 && hi < 19900) P.op(1, Biquad::LP, hi, clampf(f(75), .1f, 12)); if (lo > 20.5f && lo < 20000) P.op(1, Biquad::HP, lo, clampf(f(88), .1f, 12));
        if (std::fabs(w - 1) > .01f) { P.op(14, .5f); P.op(22, 0, d20(w)); P.op(14, 1); } P.gain(wet); P.op(6, 4, 1); };
    for (int k : ord) switch (k) { case 0: filter(E); break; case 1: bands(); break; case 2: filter(E + 477); break; case 3: body(); break; case 4: squash(); break; default: delay(); }
    if (full) P.gain(clampf(f(E + 477), -40, 24)); P.op(20, -.1f); if (gm < 1) { P.gain(d20(gm)); P.op(6, 5, 1 - gm); } return true;
}
// one equaliser band: 0 bell, 1 low shelf, 2 low cut, 3 high shelf, 4 high cut, 5 notch, 6 band pass, 7 tilt
inline int eqBand(Prog& P, float hz_, float g, float w, int t, int slope) {
    float q = .7071f * std::pow(1600.f, clampf(w, 0, 1) - .5f); hz_ = clampf(hz_, 10, 30000); g = clampf(g, -30, 30);
    if (t == 2 || t == 4) { static const int O[10] = {1, 1, 2, 3, 4, 5, 6, 8, 12, 16}; int n = O[std::clamp(slope, 0, 9)], ty = t == 2 ? Biquad::HP : Biquad::LP; if (n == 1) { P.op(1, ty, hz_ * (t == 2 ? .9f : 1.1f), .4f); return 2; } for (int i = 0; i < n / 2; i++) { float b = 1 / (2 * std::cos(PI * (2 * i + 1 + (n & 1)) / (2 * n))); P.op(1, ty, hz_, i == n / 2 - 1 ? b * q / .7071f : b); } if (n & 1) { P.op(1, ty, hz_, .45f); return 2; } return 1; }
    if (t == 5) { P.op(1, Biquad::NOTCH, hz_, q); return 2; } if (t == 6) { P.op(1, Biquad::BP, hz_, q); return 2; } if (t == 7) { P.op(1, Biquad::LS, hz_, .4f, -g / 2); P.op(1, Biquad::HS, hz_, .4f, g / 2); return 2; }
    if (std::fabs(g) > .02f) P.op(1, t == 1 ? Biquad::LS : t == 3 ? Biquad::HS : Biquad::PK, hz_, q, g); return 1;
}
