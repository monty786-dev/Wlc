/* mcfg.h - Monty settings: table-driven ints, strings, lists, icon cache, app scan */
#include <time.h>
#define CFG_INTS(X) \
 X(tbPos,0,0,3) X(tbAlign,0,0,2) X(tbHeight,44,24,90) X(tbAutoW,0,0,1) X(tbIcon,24,12,48) X(tbTitles,1,0,1) \
 X(tbRound,0,0,1) X(tbDetach,0,0,40) X(tbUseCol,0,0,1) X(tbCol,0x302820,0,0xFFFFFF) X(tbOpacity,100,30,100) \
 X(tbUnder,1,0,1) X(tbUnderH,3,1,8) X(tbUnderAdapt,1,0,1) X(tbDivider,1,0,3) X(tbDay,0,0,1) X(tbClock,1,0,1) \
 X(tbDesk,1,0,1) X(tbTray,1,0,1) X(tbPreview,1,0,1) X(pvW,220,120,480) X(pvH,150,80,360) X(tbClassic,0,0,1) \
 X(hideWine,1,0,1) X(fsMode,1,0,3) X(fsApplies,2,0,2) X(autoStart,1,0,1) X(startDelay,0,0,60) \
 X(rvOn,1,0,1) X(rvAlways,0,0,1) X(rvCol,0xE0A030,0,0xFFFFFF) X(rvPos,0,0,3) X(rvAlign,1,0,2) \
 X(rvOpacity,70,0,100) X(rvH,4,2,24) X(rvW,160,20,1600) X(rvSecs,4,1,30) X(rvAnim,1,0,5) \
 X(stSize,1,0,4) X(stUseCol,0,0,1) X(stCol,0xE0A030,0,0xFFFFFF) X(stBarMode,0,0,2) X(stBarCol,0x2A2A2A,0,0xFFFFFF) \
 X(stBgMode,0,0,2) X(stBgCol,0x302820,0,0xFFFFFF) X(stOpacity,95,30,100) X(stTileCol,1,0,1) X(stTileAlpha,90,30,100) \
 X(stTileAnim,1,0,1) X(stTileLvl,2,0,7) X(showApps,1,0,1) X(showTiles,1,0,1) \
 X(curOn,0,0,1) X(curHide,0,0,1) X(curCol,0xFFFFFF,0,0xFFFFFF) X(curBorder,0x000000,0,0xFFFFFF) X(curSize,32,16,64) \
 X(kbOn,0,0,1) X(kbClick,1,0,1) X(kbDelay,150,0,2000) \
 X(wlOn,1,0,1) X(wlAlpha,100,30,100) X(wlAll,1,0,1) \
 X(pEffect,0,0,3) X(pBlur,40,0,100) X(pAccOn,0,0,1) X(pAcc,0xD77800,0,0xFFFFFF) X(pShine,30,0,100) X(pGloss,30,0,100) \
 X(pShadow,1,0,1) X(pRound,0,0,1) X(effTb,1,0,1) X(effSt,1,0,1) X(effPv,1,0,1) X(effWin,1,0,1) X(effInst,1,0,1) \
 X(pIcon,0,0,14) X(pMode,0,0,6) X(pTint,1,0,1) X(pFill,1,0,1) X(fontSize,12,8,24) X(uiScale,100,70,170) \
 X(dkOn,0,0,1) X(dkGrid,84,56,160) X(dkSnap,1,0,1) X(dkCorner,0,0,3) X(dkIcons,1,0,1) X(dkClock,1,0,1) X(dkApps,0,0,1) \
 X(dkWallMode,0,0,4) X(dkLock,0,0,1) X(dkBgCol,0x504030,0,0xFFFFFF) \
 X(tbZ,0,0,2) X(trayGrid,0,0,1) X(openSet,1,0,1) X(animOn,1,0,1) X(animSpeed,100,40,300) X(stAnim,1,0,5) X(tvOn,1,0,1) \
 X(stBarPos,0,0,3) X(stFirst,0,0,1) X(stSplit,0,0,2) X(winFade,1,0,1) \
 X(uiStyle,0,0,1) X(tbStart,1,0,1) X(tbSearch,0,0,1) X(srchW,180,100,520) X(tbPinsOn,1,0,1) X(tbRunsOn,1,0,1) X(tbDate,1,0,1) X(tbMulti,1,0,1) X(tbEdit,0,0,1) \
 X(sq0,0,0,7) X(sq1,1,0,7) X(sq2,2,0,7) X(sq3,3,0,7) X(sq4,4,0,7) X(sq5,5,0,7) X(sq6,6,0,7) X(sq7,7,0,7) \
 X(stBtnW,0,0,160) X(stBtnH,0,0,120) X(deskW,14,6,80) \
 X(ic0,0,0,0xFFFFFF) X(ic1,0,0,0xFFFFFF) X(ic2,0,0,0xFFFFFF) X(ic3,0,0,0xFFFFFF) X(ic4,0,0,0xFFFFFF) X(ic5,0,0,0xFFFFFF) \
 X(ic6,0,0,0xFFFFFF) X(ic7,0,0,0xFFFFFF) X(ic8,0,0,0xFFFFFF) X(ic9,0,0,0xFFFFFF) X(ic10,0,0,0xFFFFFF) X(ic11,0,0,0xFFFFFF) \
 X(vbOn0,1,0,1) X(vbOn1,1,0,1) X(vbOn2,1,0,1) X(vbOn3,1,0,1) X(vbOn4,1,0,1) X(vbOn5,1,0,1) X(vbOn6,1,0,1) \
 X(vbo0,0,0,6) X(vbo1,1,0,6) X(vbo2,2,0,6) X(vbo3,3,0,6) X(vbo4,4,0,6) X(vbo5,5,0,6) X(vbo6,6,0,6) \
 X(stUserOn,1,0,1) X(stSrchOn,1,0,1) X(stFiltOn,1,0,1) X(stAddOn,1,0,1) X(stShufOn,1,0,1) X(stUserPos,0,0,2) X(avSize,44,24,110) X(vbSize,52,36,96) X(stSplitPct,45,20,80) \
 X(stRight,0,0,1) X(stPaneTxt,0,0,0xFFFFFF) X(dkTileOn,0,0,1) X(dkTileAlpha,70,10,100) X(wcScroll,0,0,30) X(wcMenuH,0,0,40)

typedef struct {
#define X(n,d,lo,hi) int n;
    CFG_INTS(X)
#undef X
} Cfg;
static Cfg g;
static wchar_t g_mini[MAX_PATH];
static wchar_t S_stbg[MAX_PATH], S_icon[12][MAX_PATH], S_dkTile[MAX_PATH];
static wchar_t S_theme[48] = L"Windows 10", S_user[48] = L"User", S_pic[MAX_PATH], S_font[32] = L"Segoe UI", S_wall[MAX_PATH],
               S_kbCmd[MAX_PATH], S_cur[8][MAX_PATH];

typedef struct { wchar_t p[MAX_PATH]; int w, h; COLORREF col; wchar_t label[40]; wchar_t ico[MAX_PATH]; } LItem;
enum { L_FAV, L_TILE, L_TB, L_TRAY, L_HIDE, L_RVX, L_KBX, L_DESK, L_PANE, L_COUNT };
#define MAXL 64
static LItem g_L[L_COUNT][MAXL];
static int g_nL[L_COUNT];
static const wchar_t *LNAME[L_COUNT] = { L"fav", L"tile", L"taskbar", L"tray", L"hide", L"revealx", L"kbdx", L"desk", L"pane" };

static int ScaleI(int v) { return v * g.uiScale / 100; }
static void CfgDefaults(void) {
#define X(n,d,lo,hi) g.n = d;
    CFG_INTS(X)
#undef X
}
static void CfgClamp(void) {
#define X(n,d,lo,hi) if (g.n < lo) g.n = lo; if (g.n > hi) g.n = hi;
    CFG_INTS(X)
#undef X
}
static int  MRd(const wchar_t *sec, const wchar_t *k, int d) { return (int)GetPrivateProfileIntW(sec, k, d, g_mini); }
static void MWr(const wchar_t *sec, const wchar_t *k, int v) { wchar_t b[24]; _snwprintf(b, 23, L"%d", v); b[23] = 0; WritePrivateProfileStringW(sec, k, b, g_mini); }
static void MWrS(const wchar_t *k, const wchar_t *v) { WritePrivateProfileStringW(L"str", k, v, g_mini); }

static void LoadLists(void) {
    int l, i; wchar_t k[12], v[MAX_PATH * 2 + 120];
    for (l = 0; l < L_COUNT; l++) {
        g_nL[l] = 0;
        for (i = 0; i < MAXL; i++) {
            LItem *it = &g_L[l][g_nL[l]]; wchar_t *f[6], *p; int nf = 0;
            _snwprintf(k, 11, L"%d", i); k[11] = 0;
            GetPrivateProfileStringW(LNAME[l], k, L"", v, MAX_PATH * 2 + 120, g_mini);
            if (!v[0]) continue;
            memset(it, 0, sizeof *it); it->w = 2; it->h = 2;
            f[nf++] = v; for (p = v; *p && nf < 6; p++) if (*p == L'|') { *p = 0; f[nf++] = p + 1; }
            wcsncpy(it->p, f[0], MAX_PATH - 1);
            if (nf > 1) it->w = _wtoi(f[1]); if (nf > 2) it->h = _wtoi(f[2]); if (nf > 3) it->col = (COLORREF)_wtoi(f[3]);
            if (nf > 4) wcsncpy(it->label, f[4], 39); if (nf > 5) wcsncpy(it->ico, f[5], MAX_PATH - 1);
            if (it->w < 1 || it->w > 4) it->w = 2;
            if (it->h < 1 || it->h > 4) it->h = 2;
            g_nL[l]++;
        }
    }
}
static void SaveList(int l) {
    int i; wchar_t k[12], v[MAX_PATH * 2 + 120];
    WritePrivateProfileStringW(LNAME[l], NULL, NULL, g_mini);
    for (i = 0; i < g_nL[l]; i++) {
        _snwprintf(k, 11, L"%d", i); k[11] = 0;
        _snwprintf(v, MAX_PATH * 2 + 119, L"%ls|%d|%d|%lu|%ls|%ls", g_L[l][i].p, g_L[l][i].w, g_L[l][i].h, (unsigned long)g_L[l][i].col, g_L[l][i].label, g_L[l][i].ico); v[MAX_PATH * 2 + 119] = 0;
        WritePrivateProfileStringW(LNAME[l], k, v, g_mini);
    }
}
static int ListFind(int l, const wchar_t *p) { int i; for (i = 0; i < g_nL[l]; i++) if (!_wcsicmp(g_L[l][i].p, p)) return i; return -1; }
static BOOL ListAdd(int l, const wchar_t *p) {
    LItem *it;
    if (g_nL[l] >= MAXL || ListFind(l, p) >= 0) return FALSE;
    it = &g_L[l][g_nL[l]++]; memset(it, 0, sizeof *it);
    wcsncpy(it->p, p, MAX_PATH - 1); it->w = 2; it->h = 2; SaveList(l); return TRUE;
}
static void ListRemove(int l, int i) {
    int k; if (i < 0 || i >= g_nL[l]) return;
    for (k = i; k < g_nL[l] - 1; k++) g_L[l][k] = g_L[l][k + 1];
    g_nL[l]--; SaveList(l);
}

static void PaneAdd(const wchar_t *path, const wchar_t *label) {
    LItem *it; if (g_nL[L_PANE] >= MAXL) return;
    it = &g_L[L_PANE][g_nL[L_PANE]++]; memset(it, 0, sizeof *it); wcsncpy(it->p, path, MAX_PATH - 1); wcsncpy(it->label, label, 39); it->w = it->h = 1;
}
static void PaneDefaults(void) {                          /* Windows 7 / Zorin style places, created once */
    wchar_t up[MAX_PATH], p[MAX_PATH]; DWORD n = GetEnvironmentVariableW(L"USERPROFILE", up, MAX_PATH); int i;
    static const wchar_t *dirs[4] = { L"Documents", L"Pictures", L"Music", L"Downloads" };
    if (n && n < MAX_PATH - 20) for (i = 0; i < 4; i++) { _snwprintf(p, MAX_PATH - 1, L"%ls\\%ls", up, dirs[i]); p[MAX_PATH - 1] = 0; if (GetFileAttributesW(p) != INVALID_FILE_ATTRIBUTES) PaneAdd(p, dirs[i]); }
    PaneAdd(L"C:\\", L"Computer"); PaneAdd(L"control.exe", L"Control Panel"); PaneAdd(L"taskmgr.exe", L"Task Manager");
    PaneAdd(L"monty:run", L"Run..."); PaneAdd(L"monty:settings", L"Settings"); PaneAdd(L"monty:power", L"Shut down");
    SaveList(L_PANE);
}
static void FixPerm(int *a, int n) {
    int i, seen[16], bad = 0; memset(seen, 0, sizeof seen);
    for (i = 0; i < n; i++) { if (a[i] < 0 || a[i] >= n || seen[a[i]]) bad = 1; else seen[a[i]] = 1; }
    if (bad) for (i = 0; i < n; i++) a[i] = i;
}
static void LoadCfg(void) {
    int i; wchar_t k[8];
    CfgDefaults();
#define X(n,d,lo,hi) g.n = MRd(L"cfg", L"" #n, d);
    CFG_INTS(X)
#undef X
    CfgClamp();
    GetPrivateProfileStringW(L"str", L"theme", L"Windows 10", S_theme, 48, g_mini);
    GetPrivateProfileStringW(L"str", L"user", L"User", S_user, 48, g_mini);
    GetPrivateProfileStringW(L"str", L"pic", L"", S_pic, MAX_PATH, g_mini);
    GetPrivateProfileStringW(L"str", L"font", L"Segoe UI", S_font, 32, g_mini);
    GetPrivateProfileStringW(L"str", L"wall", L"", S_wall, MAX_PATH, g_mini);
    GetPrivateProfileStringW(L"str", L"kbcmd", L"", S_kbCmd, MAX_PATH, g_mini);
    GetPrivateProfileStringW(L"str", L"stbg", L"", S_stbg, MAX_PATH, g_mini);
    GetPrivateProfileStringW(L"str", L"dktile", L"", S_dkTile, MAX_PATH, g_mini);
    for (i = 0; i < 12; i++) { _snwprintf(k, 7, L"ico%d", i); k[7] = 0; GetPrivateProfileStringW(L"str", k, L"", S_icon[i], MAX_PATH, g_mini); }
    for (i = 0; i < 8; i++) { _snwprintf(k, 7, L"cur%d", i); k[7] = 0; GetPrivateProfileStringW(L"str", k, L"", S_cur[i], MAX_PATH, g_mini); }
    LoadLists();
    FixPerm(&g.sq0, 8); FixPerm(&g.vbo0, 7);
    if (!MRd(L"app", L"paneInit", 0)) { PaneDefaults(); MWr(L"app", L"paneInit", 1); }
    for (i = 0; i < NSYS; i++) { wchar_t wk[8]; int v; _snwprintf(wk, 7, L"w%d", i); wk[7] = 0; v = MRd(L"wc", wk, 16777216); g_wcOn[i] = (v >= 0 && v <= 0xFFFFFF); g_wcOv[i] = (COLORREF)(v & 0xFFFFFF); }
    g_wcScroll = g.wcScroll; g_wcMenuH = g.wcMenuH;
}
static void SaveWc(void) {
    int i; for (i = 0; i < NSYS; i++) { wchar_t wk[8]; _snwprintf(wk, 7, L"w%d", i); wk[7] = 0; MWr(L"wc", wk, g_wcOn[i] ? (int)g_wcOv[i] : 16777216); }
}
static void SaveCfg(void) {
    int i; wchar_t k[8];
#define X(n,d,lo,hi) MWr(L"cfg", L"" #n, g.n);
    CFG_INTS(X)
#undef X
    MWrS(L"theme", S_theme); MWrS(L"user", S_user); MWrS(L"pic", S_pic); MWrS(L"font", S_font); MWrS(L"wall", S_wall); MWrS(L"kbcmd", S_kbCmd); MWrS(L"stbg", S_stbg); MWrS(L"dktile", S_dkTile);
    for (i = 0; i < 12; i++) { _snwprintf(k, 7, L"ico%d", i); k[7] = 0; MWrS(k, S_icon[i]); }
    for (i = 0; i < 8; i++) { _snwprintf(k, 7, L"cur%d", i); k[7] = 0; MWrS(k, S_cur[i]); }
    for (i = 0; i < L_COUNT; i++) SaveList(i);
    SaveWc();
}
static BOOL CfgBackup(void) { wchar_t b[MAX_PATH]; SaveCfg(); wcscpy(b, g_mini); wcscat(b, L".bak"); return CopyFileW(g_mini, b, FALSE); }
static BOOL CfgRestore(void) { wchar_t b[MAX_PATH]; wcscpy(b, g_mini); wcscat(b, L".bak"); if (!CopyFileW(b, g_mini, FALSE)) return FALSE; LoadCfg(); return TRUE; }
static void CfgReset(void) { DeleteFileW(g_mini); LoadCfg(); }

/* ---- icons of files / shortcuts (cached). .lnk files are parsed (target + icon location) without COM ---- */
typedef struct { wchar_t p[MAX_PATH]; HICON ic; } IcEnt;
static IcEnt g_ic[240]; static int g_nic;
static BOOL LnkResolve(const wchar_t *lnk, wchar_t *target, wchar_t *icon, int *idx) {
    HANDLE f = CreateFileW(lnk, GENERIC_READ, FILE_SHARE_READ, NULL, OPEN_EXISTING, FILE_ATTRIBUTE_NORMAL, NULL); BYTE *b; DWORD sz, rd = 0, flags, off; BOOL ok = FALSE;
    target[0] = icon[0] = 0; *idx = 0;
    if (f == INVALID_HANDLE_VALUE) return FALSE;
    sz = GetFileSize(f, NULL); if (sz < 0x4C || sz > 262144) { CloseHandle(f); return FALSE; }
    b = (BYTE *)malloc(sz + 4); if (!b) { CloseHandle(f); return FALSE; }
    if (!ReadFile(f, b, sz, &rd, NULL) || rd != sz || *(DWORD *)b != 0x4C) { free(b); CloseHandle(f); return FALSE; }
    CloseHandle(f); memset(b + sz, 0, 4);
    flags = *(DWORD *)(b + 0x14); off = 0x4C;
    if (flags & 1) { if (off + 2 > sz) goto done; off += 2 + *(WORD *)(b + off); }
    if ((flags & 2) && off + 0x1C <= sz) {                                  /* LinkInfo -> local base path (ANSI) */
        DWORD lis = *(DWORD *)(b + off), lif = *(DWORD *)(b + off + 8), lbo = *(DWORD *)(b + off + 16);
        if ((lif & 1) && lbo && off + lbo < sz) { MultiByteToWideChar(CP_ACP, 0, (const char *)(b + off + lbo), -1, target, MAX_PATH); ok = target[0] != 0; }
        if (lis > 0 && off + lis <= sz) off += lis; else goto done;
    }
    {   int k; for (k = 0; k < 5; k++) {                                     /* name, relative path, working dir, arguments, icon */
            static const DWORD bit[5] = { 4, 8, 16, 32, 64 }; WORD n; const BYTE *p;
            if (!(flags & bit[k])) continue;
            if (off + 2 > sz) goto done;
            n = *(WORD *)(b + off); p = b + off + 2; off += 2 + ((flags & 0x80) ? n * 2 : n);
            if (off > sz) goto done;
            if (k == 4 && n > 0 && n < MAX_PATH) { if (flags & 0x80) { memcpy(icon, p, n * 2); icon[n] = 0; } else MultiByteToWideChar(CP_ACP, 0, (const char *)p, n, icon, MAX_PATH - 1); }
        }
        if (icon[0] && off + 4 <= sz) {}
    }
done:
    free(b); return ok || icon[0];
}
static HICON ExeLargeIcon(const wchar_t *path, int idx) { HICON ic = NULL; if (ExtractIconExW(path, idx, &ic, NULL, 1) < 1) ic = NULL; return ic; }
static HICON PathIcon(const wchar_t *path) {
    int i, idx = 0; SHFILEINFOW fi; HICON ic = NULL; const wchar_t *dot = wcsrchr(path, L'.');
    for (i = 0; i < g_nic; i++) if (!_wcsicmp(g_ic[i].p, path)) return g_ic[i].ic;
    if (dot && !_wcsicmp(dot, L".lnk")) {
        wchar_t tg[MAX_PATH], ico[MAX_PATH];
        if (LnkResolve(path, tg, ico, &idx)) {
            if (ico[0]) ic = ExeLargeIcon(ico, 0);
            if (!ic && tg[0]) ic = ExeLargeIcon(tg, 0);
        }
    } else if (dot && (!_wcsicmp(dot, L".exe") || !_wcsicmp(dot, L".ico") || !_wcsicmp(dot, L".dll"))) ic = ExeLargeIcon(path, 0);
    if (!ic) { memset(&fi, 0, sizeof fi); if (SHGetFileInfoW(path, 0, &fi, sizeof fi, SHGFI_ICON | SHGFI_LARGEICON)) ic = fi.hIcon; }
    if (!ic) ic = LoadIconW(NULL, IDI_APPLICATION);
    if (g_nic >= 240) { for (i = 0; i < g_nic; i++) if (g_ic[i].ic) DestroyIcon(g_ic[i].ic); g_nic = 0; }
    wcsncpy(g_ic[g_nic].p, path, MAX_PATH - 1); g_ic[g_nic].p[MAX_PATH - 1] = 0; g_ic[g_nic].ic = ic; g_nic++;
    return ic;
}
static void BaseName(const wchar_t *path, wchar_t *out, int n) {
    const wchar_t *s = wcsrchr(path, L'\\'), *e; int len;
    s = s ? s + 1 : path; e = wcsrchr(s, L'.'); len = e ? (int)(e - s) : (int)wcslen(s);
    if (len >= n) len = n - 1; wcsncpy(out, s, len); out[len] = 0;
}
static void BumpUsage(const wchar_t *path) {
    wchar_t v[48], o[48]; int cnt = 0;
    GetPrivateProfileStringW(L"usage", path, L"", o, 48, g_mini);
    if (o[0]) cnt = _wtoi(o);
    _snwprintf(v, 47, L"%d|%ld", cnt + 1, (long)time(NULL)); v[47] = 0;
    WritePrivateProfileStringW(L"usage", path, v, g_mini);
}
static void LaunchPath(const wchar_t *path) {
    wchar_t dir[MAX_PATH], *s; HINSTANCE r;
    wcsncpy(dir, path, MAX_PATH - 1); dir[MAX_PATH - 1] = 0; s = wcsrchr(dir, L'\\'); if (s) *s = 0; else dir[0] = 0;
    r = ShellExecuteW(NULL, L"open", path, NULL, dir[0] ? dir : NULL, SW_SHOWNORMAL);
    if ((INT_PTR)r > 32) BumpUsage(path);
}

/* ---- installed app scan (Start Menu .lnk files + system tools) ---- */
typedef struct { wchar_t name[64]; wchar_t group[40]; wchar_t path[MAX_PATH]; BYTE sys, ctl; int cnt; long last; } AppEnt;
#define MAXAPPS 900
static AppEnt g_apps[MAXAPPS]; static int g_napps;
static void AddApp(const wchar_t *path, BYTE sys, BYTE ctl, const wchar_t *grp) {
    AppEnt *a; wchar_t o[48]; int i;
    if (g_napps >= MAXAPPS) return;
    for (i = 0; i < g_napps; i++) if (!_wcsicmp(g_apps[i].path, path)) return;
    a = &g_apps[g_napps++]; memset(a, 0, sizeof *a);
    wcsncpy(a->path, path, MAX_PATH - 1); BaseName(path, a->name, 64); a->sys = sys; a->ctl = ctl; wcsncpy(a->group, grp && grp[0] ? grp : L"Programs", 39);
    GetPrivateProfileStringW(L"usage", path, L"", o, 48, g_mini);
    if (o[0]) { wchar_t *bar = wcschr(o, L'|'); a->cnt = _wtoi(o); if (bar) a->last = _wtol(bar + 1); }
}
static void ScanDir(const wchar_t *dir, int depth, const wchar_t *grp) {
    WIN32_FIND_DATAW fd; wchar_t pat[MAX_PATH], p[MAX_PATH]; HANDLE h;
    if (depth > 3) return;
    _snwprintf(pat, MAX_PATH - 1, L"%ls\\*", dir); pat[MAX_PATH - 1] = 0;
    h = FindFirstFileW(pat, &fd);
    if (h == INVALID_HANDLE_VALUE) return;
    do {
        size_t n;
        if (fd.cFileName[0] == L'.') continue;
        _snwprintf(p, MAX_PATH - 1, L"%ls\\%ls", dir, fd.cFileName); p[MAX_PATH - 1] = 0;
        if (fd.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY) ScanDir(p, depth + 1, depth == 0 ? fd.cFileName : grp);
        else { n = wcslen(fd.cFileName); if (n > 4 && (!_wcsicmp(fd.cFileName + n - 4, L".lnk") || !_wcsicmp(fd.cFileName + n - 4, L".exe"))) AddApp(p, 0, 0, grp); }
    } while (FindNextFileW(h, &fd));
    FindClose(h);
}
static BOOL JunkExe(const wchar_t *n) {
    static const wchar_t *bad[] = { L"unins", L"setup", L"update", L"crash", L"helper", L"redist", L"vcredist", L"dxsetup", L"install", L"report" };
    wchar_t lo[64]; int i; for (i = 0; n[i] && i < 63; i++) lo[i] = (wchar_t)towlower(n[i]); lo[i] = 0;
    for (i = 0; i < (int)(sizeof bad / sizeof bad[0]); i++) if (wcsstr(lo, bad[i])) return TRUE;
    return FALSE;
}
static void ScanPFDir(const wchar_t *dir, const wchar_t *grp, int depth) {
    WIN32_FIND_DATAW fd; wchar_t pat[MAX_PATH], p[MAX_PATH]; HANDLE h;
    _snwprintf(pat, MAX_PATH - 1, L"%ls\\*", dir); pat[MAX_PATH - 1] = 0; h = FindFirstFileW(pat, &fd);
    if (h == INVALID_HANDLE_VALUE) return;
    do {
        size_t n = wcslen(fd.cFileName);
        if (fd.cFileName[0] == L'.') continue;
        _snwprintf(p, MAX_PATH - 1, L"%ls\\%ls", dir, fd.cFileName); p[MAX_PATH - 1] = 0;
        if (fd.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY) { if (depth < 2) ScanPFDir(p, grp, depth + 1); }
        else if (n > 4 && !_wcsicmp(fd.cFileName + n - 4, L".exe") && !JunkExe(fd.cFileName)) AddApp(p, 0, 0, grp);
    } while (FindNextFileW(h, &fd) && g_napps < MAXAPPS - 20);
    FindClose(h);
}
static void ScanPF(void) {                                   /* "Program Files": one group per installed program folder */
    static const wchar_t *envs[2] = { L"ProgramFiles", L"ProgramFiles(x86)" }; int e;
    for (e = 0; e < 2; e++) {
        wchar_t root[MAX_PATH], pat[MAX_PATH], sub2[MAX_PATH]; WIN32_FIND_DATAW fd; HANDLE h; DWORD n = GetEnvironmentVariableW(envs[e], root, MAX_PATH);
        if (!n || n >= MAX_PATH - 8) continue;
        _snwprintf(pat, MAX_PATH - 1, L"%ls\\*", root); pat[MAX_PATH - 1] = 0; h = FindFirstFileW(pat, &fd);
        if (h == INVALID_HANDLE_VALUE) continue;
        do {
            if (!(fd.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY) || fd.cFileName[0] == L'.') continue;
            if (!_wcsicmp(fd.cFileName, L"Common Files") || !_wcsicmp(fd.cFileName, L"Internet Explorer") || !_wcsnicmp(fd.cFileName, L"Windows", 7) || !_wcsicmp(fd.cFileName, L"Wine")) continue;
            _snwprintf(sub2, MAX_PATH - 1, L"%ls\\%ls", root, fd.cFileName); sub2[MAX_PATH - 1] = 0; ScanPFDir(sub2, fd.cFileName, 0);
        } while (FindNextFileW(h, &fd) && g_napps < MAXAPPS - 20);
        FindClose(h);
    }
}
static int CmpApp(const void *a, const void *b) { return _wcsicmp(((const AppEnt *)a)->name, ((const AppEnt *)b)->name); }
static void ScanApps(void) {
    wchar_t d[MAX_PATH], w[MAX_PATH], p[MAX_PATH]; DWORD n; int i;
    static const wchar_t *sysx[] = { L"notepad.exe", L"wordpad.exe", L"calc.exe", L"cmd.exe", L"explorer.exe", L"taskmgr.exe", L"mspaint.exe", L"write.exe" };
    static const wchar_t *ctlx[] = { L"control.exe", L"winecfg.exe", L"regedit.exe", L"msiexec.exe", L"uninstaller.exe", L"wineboot.exe" };
    g_napps = 0;
    n = GetEnvironmentVariableW(L"ProgramData", d, MAX_PATH);
    if (n && n < MAX_PATH - 40) { wcscat(d, L"\\Microsoft\\Windows\\Start Menu\\Programs"); ScanDir(d, 0, L"Programs"); }
    n = GetEnvironmentVariableW(L"APPDATA", d, MAX_PATH);
    if (n && n < MAX_PATH - 40) { wcscat(d, L"\\Microsoft\\Windows\\Start Menu\\Programs"); ScanDir(d, 0, L"Programs"); }
    n = GetEnvironmentVariableW(L"USERPROFILE", d, MAX_PATH);
    if (n && n < MAX_PATH - 40) { wcscat(d, L"\\Desktop"); ScanDir(d, 2, L"Desktop"); }
    GetWindowsDirectoryW(w, MAX_PATH);
    for (i = 0; i < 8; i++) { _snwprintf(p, MAX_PATH - 1, L"%ls\\system32\\%ls", w, sysx[i]); p[MAX_PATH - 1] = 0; if (GetFileAttributesW(p) != INVALID_FILE_ATTRIBUTES) AddApp(p, 1, 0, L"System"); }
    for (i = 0; i < 6; i++) { _snwprintf(p, MAX_PATH - 1, L"%ls\\system32\\%ls", w, ctlx[i]); p[MAX_PATH - 1] = 0; if (GetFileAttributesW(p) != INVALID_FILE_ATTRIBUTES) AddApp(p, 1, 1, L"Control Panel"); }
    ScanPF();
    for (i = 0; i < g_nL[L_FAV]; i++) AddApp(g_L[L_FAV][i].p, 0, 0, L"Favourites");
    qsort(g_apps, g_napps, sizeof(AppEnt), CmpApp);
}
