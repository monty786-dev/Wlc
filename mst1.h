/* mst1.h - start panel: state, layout, painting */
static int g_stDragTile = -1;
static int g_stFilter, g_stScroll, g_stNvis, g_stVis[MAXAPPS + 200], g_stDirty = 1, g_stMenu, g_stW, g_stH;
static int g_stHotK, g_stHotI = -1;            /* hot kinds: 1 vbar button, 2 app row, 3 tile, 4 add, 5 filter, 6 user */
static wchar_t g_stSearch[64]; static HWND g_stEdit;
static RECT rVbar, rHead, rEdit, rAdd, rFilt, rApps, rTiles, rVb[7], rShuf;
static HBITMAP g_avBmp, g_bgBmp; static int g_avW, g_avH, g_bgW, g_bgH; static wchar_t g_avPath[MAX_PATH], g_bgPath[MAX_PATH];
static int g_tcx[MAXL], g_tcy[MAXL], g_ttx[MAXL], g_tty[MAXL], g_cell, g_stAnimOn;
#define TGAP 4
static const wchar_t *FILT_NAMES[7] = { L"All apps", L"Recent", L"Most used", L"Favourite", L"System", L"Control panel", L"Programs (grouped)" };
static int TilePx(void) { static const int px[8] = { 48, 60, 72, 84, 96, 110, 124, 140 }; int l = g.stTileLvl; if (l < 0) l = 0; if (l > 7) l = 7; return px[l]; }
static int StExtra(void) { return g_stSearch[0] ? 2 : 0; }                  /* "search the web" + "run in command prompt" rows */
static int PaneH(void) { return ScaleI(38); }

static void StSize(int *w, int *h) {
    RECT wa; GetWork(&wa);
    switch (g.stSize) { case 0: *w = ScaleI(320); *h = ScaleI(440); break; case 1: *w = ScaleI(380); *h = ScaleI(520); break; case 2: *w = ScaleI(520); *h = ScaleI(600); break;
                        case 3: *w = ScaleI(720); *h = ScaleI(640); break; default: *w = wa.right - wa.left; *h = wa.bottom - wa.top; }
    if (*w > wa.right - wa.left) *w = wa.right - wa.left; if (*h > wa.bottom - wa.top) *h = wa.bottom - wa.top;
}
static void StLayout(int w, int h) {
    int vb = ScaleI(g.vbSize), pad = 8, btn = vb - 8 < ScaleI(44) ? vb - 8 : ScaleI(44), i, s, y, ed = ScaleI(34), cl, ct, cr, cb, top, bl, br, bt, bb, bw, side, a1, topN = 0, botN = 0, hh, rowOn;
    switch (g.stBarPos) {
    case 1: SetRect(&rVbar, w - vb, 0, w, h); cl = 0; ct = 0; cr = w - vb; cb = h; break;
    case 2: SetRect(&rVbar, 0, 0, w, vb); cl = 0; ct = vb; cr = w; cb = h; break;
    case 3: SetRect(&rVbar, 0, h - vb, w, h); cl = 0; ct = 0; cr = w; cb = h - vb; break;
    default: SetRect(&rVbar, 0, 0, vb, h); cl = vb; ct = 0; cr = w; cb = h; break;
    }
    for (i = 0; i < 7; i++) SetRectEmpty(&rVb[i]);
    for (s = 0; s < 7; s++) {                                   /* slots 0-3 = start group, 4-6 = end group; the order is yours (drag in edit mode) */
        int id = (&g.vbo0)[s], fromEnd = (s >= 4), k;
        if (id < 0 || id > 6 || !(&g.vbOn0)[id]) continue;
        if (fromEnd) continue;
        k = topN++;
        if (g.stBarPos < 2) SetRect(&rVb[id], rVbar.left + 4, 6 + k * (btn + 2), rVbar.right - 4, 6 + k * (btn + 2) + btn);
        else SetRect(&rVb[id], 6 + k * (btn + 2), rVbar.top + 4, 6 + k * (btn + 2) + btn, rVbar.bottom - 4);
    }
    for (s = 6; s >= 4; s--) {
        int id = (&g.vbo0)[s], k;
        if (id < 0 || id > 6 || !(&g.vbOn0)[id]) continue;
        k = botN++;
        if (g.stBarPos < 2) SetRect(&rVb[id], rVbar.left + 4, h - 6 - btn - k * (btn + 2), rVbar.right - 4, h - 6 - k * (btn + 2));
        else SetRect(&rVb[id], w - 6 - btn - k * (btn + 2), rVbar.top + 4, w - 6 - k * (btn + 2), rVbar.bottom - 4);
    }
    hh = g.stUserOn ? ScaleI(g.avSize) : 0;
    SetRect(&rHead, cl + pad, ct + pad, cr - pad, ct + pad + hh);
    y = ct + pad + hh + (hh ? 6 : 0);
    SetRectEmpty(&rAdd); SetRectEmpty(&rFilt); SetRectEmpty(&rEdit);
    { int right = cr - pad;
      if (g.stAddOn) { SetRect(&rAdd, right - ed, y, right, y + ed); right -= ed + 4; }
      if (g.stFiltOn) { SetRect(&rFilt, right - ScaleI(100), y, right, y + ed); right -= ScaleI(100) + 4; }
      if (g.stSrchOn) SetRect(&rEdit, cl + pad, y, right, y + ed); }
    rowOn = g.stAddOn || g.stFiltOn || g.stSrchOn;
    top = y + (rowOn ? ed + 6 : 0); bl = cl + pad; br = cr - pad; bt = top; bb = cb - pad; bw = br - bl;
    SetRectEmpty(&rApps); SetRectEmpty(&rTiles); SetRectEmpty(&rShuf);
    if (g.showApps && g.showTiles) {
        side = (g.stSplit == 1) || (g.stSplit == 0 && bw >= ScaleI(470)); a1 = g.stFirst ? 0 : 1;       /* a1: apps come first */
        if (side) { int aw = bw * g.stSplitPct / 100, tw = bw - aw - 8;
            if (a1) { SetRect(&rApps, bl, bt, bl + aw, bb); SetRect(&rTiles, bl + aw + 8, bt, br, bb); }
            else { SetRect(&rTiles, bl, bt, bl + tw, bb); SetRect(&rApps, bl + tw + 8, bt, br, bb); }
        } else { int ah = (bb - bt) * g.stSplitPct / 100, th = (bb - bt) - ah - 6;
            if (a1) { SetRect(&rApps, bl, bt, br, bt + ah); SetRect(&rTiles, bl, bt + ah + 6, br, bb); }
            else { SetRect(&rTiles, bl, bt, br, bt + th); SetRect(&rApps, bl, bt + th + 6, br, bb); }
        }
    } else if (g.showApps) SetRect(&rApps, bl, bt, br, bb); else if (g.showTiles) SetRect(&rTiles, bl, bt, br, bb);
    if (rTiles.right > rTiles.left && !g.stRight && g.stShufOn) SetRect(&rShuf, rTiles.right - ScaleI(84), rTiles.top, rTiles.right, rTiles.top + ScaleI(22));
}
static int RowH(void) { return ScaleI(38); }

/* "Programs (grouped)": headers are stored as negative numbers in g_stVis (-(group+1)) */
static wchar_t g_gname[160][40]; static BYTE g_gopen[160]; static int g_ngrp;
static int GroupIdx(const wchar_t *n) {
    int i; for (i = 0; i < g_ngrp; i++) if (!_wcsicmp(g_gname[i], n)) return i;
    if (g_ngrp < 160) { wcsncpy(g_gname[g_ngrp], n, 39); g_gname[g_ngrp][39] = 0; g_gopen[g_ngrp] = 0; return g_ngrp++; }
    return 0;
}
static int CmpGrp(const void *a, const void *b) {
    const AppEnt *x = &g_apps[*(const int *)a], *y = &g_apps[*(const int *)b]; int c = _wcsicmp(x->group, y->group);
    return c ? c : _wcsicmp(x->name, y->name);
}
/* filter + search -> g_stVis */
static int g_cmpMode;
static int CmpVis(const void *a, const void *b) {
    const AppEnt *x = &g_apps[*(const int *)a], *y = &g_apps[*(const int *)b];
    if (g_cmpMode == 1) return (int)(y->last - x->last);
    if (g_cmpMode == 2) return y->cnt - x->cnt;
    return _wcsicmp(x->name, y->name);
}
static void StBuildVisible(void) {
    int i, k; wchar_t lo[64], nm[64]; g_stNvis = 0;
    for (i = 0; i < 64 && g_stSearch[i]; i++) lo[i] = (wchar_t)towlower(g_stSearch[i]); lo[i < 63 ? i : 63] = 0;
    if (g_stFilter == 3) {                                   /* favourites keep their own order */
        for (k = 0; k < g_nL[L_FAV]; k++) for (i = 0; i < g_napps; i++) if (!_wcsicmp(g_apps[i].path, g_L[L_FAV][k].p)) { g_stVis[g_stNvis++] = i; break; }
    } else {
        for (i = 0; i < g_napps; i++) {
            const AppEnt *a = &g_apps[i];
            if (ListFind(L_HIDE, a->path) >= 0) continue;
            if (g_stFilter == 1 && a->last == 0) continue;
            if (g_stFilter == 2 && a->cnt == 0) continue;
            if (g_stFilter == 4 && !(a->sys && !a->ctl)) continue;
            if (g_stFilter == 5 && !a->ctl) continue;
            g_stVis[g_stNvis++] = i;
        }
        g_cmpMode = g_stFilter; qsort(g_stVis, g_stNvis, sizeof(int), CmpVis);
    }
    if (lo[0]) {
        int n = 0;
        for (i = 0; i < g_stNvis; i++) { int j; const wchar_t *s = g_apps[g_stVis[i]].name; for (j = 0; s[j] && j < 63; j++) nm[j] = (wchar_t)towlower(s[j]); nm[j] = 0; if (wcsstr(nm, lo)) g_stVis[n++] = g_stVis[i]; }
        g_stNvis = n;
    }
    if (g_stFilter == 6) {
        static int tmp[MAXAPPS]; int n = g_stNvis, last = -1, i2; memcpy(tmp, g_stVis, (size_t)n * sizeof(int)); qsort(tmp, n, sizeof(int), CmpGrp); g_stNvis = 0;
        for (i2 = 0; i2 < n; i2++) {
            int gi = GroupIdx(g_apps[tmp[i2]].group);
            if (gi != last) { g_stVis[g_stNvis++] = -(gi + 1); last = gi; }
            if (g_gopen[gi] || g_stSearch[0]) g_stVis[g_stNvis++] = tmp[i2];
        }
    }
    if (g_stScroll > 0 && g_stScroll > (g_stNvis + StExtra()) * RowH()) g_stScroll = 0;
}
static void StReload(void) { ScanApps(); g_stDirty = 0; StBuildVisible(); }
static void StLoadImages(void) {
    if (wcscmp(g_avPath, S_pic) != 0) { wcscpy(g_avPath, S_pic); if (g_avBmp) { DeleteObject(g_avBmp); g_avBmp = NULL; } if (S_pic[0]) g_avBmp = LoadPngMax(S_pic, &g_avW, &g_avH, 256); }
    if (wcscmp(g_bgPath, S_stbg) != 0) { wcscpy(g_bgPath, S_stbg); if (g_bgBmp) { DeleteObject(g_bgBmp); g_bgBmp = NULL; } if (S_stbg[0]) g_bgBmp = LoadImgBig(S_stbg, &g_bgW, &g_bgH); }
}
/* draw a bitmap into rect: mode 0 crop(fill) 1 fit 2 stretch 3 center 4 tile */
static void DrawBmp(HDC dc, HBITMAP bm, int bw, int bh, const RECT *r, int mode) {
    HDC m = CreateCompatibleDC(dc); HBITMAP o; int dw = r->right - r->left, dh = r->bottom - r->top, sx = 0, sy = 0, sw = bw, sh = bh, x = r->left, y = r->top, w2 = dw, h2 = dh;
    if (!m || !bm || bw < 1 || bh < 1) { if (m) DeleteDC(m); return; }
    o = (HBITMAP)SelectObject(m, bm); SetStretchBltMode(dc, HALFTONE); SetBrushOrgEx(dc, 0, 0, NULL);
    if (mode == 0) { if (bw * dh > bh * dw) { sw = bh * dw / dh; sx = (bw - sw) / 2; } else { sh = bw * dh / dw; sy = (bh - sh) / 2; } }
    else if (mode == 1) { if (bw * dh > bh * dw) { h2 = dw * bh / bw; y += (dh - h2) / 2; } else { w2 = dh * bw / bh; x += (dw - w2) / 2; } }
    else if (mode == 3) { w2 = bw; h2 = bh; x += (dw - bw) / 2; y += (dh - bh) / 2; }
    if (mode == 4) { int tx, ty; for (ty = r->top; ty < r->bottom; ty += bh) for (tx = r->left; tx < r->right; tx += bw) BitBlt(dc, tx, ty, bw, bh, m, 0, 0, SRCCOPY); }
    else StretchBlt(dc, x, y, w2, h2, m, sx, sy, sw, sh, SRCCOPY);
    SelectObject(m, o); DeleteDC(m);
}
static COLORREF TileColor(const LItem *t) {
    const wchar_t *p; unsigned hs = 0; COLORREF c;
    if (!g.stTileCol) return P.tile;
    if (t->col) c = t->col; else { for (p = t->p; *p; p++) hs = hs * 31 + *p; c = Blend(RGB(60 + hs % 140, 60 + (hs >> 8) % 140, 60 + (hs >> 16) % 140), P.acc, 25); }
    return Blend(c, P.panel, 100 - g.stTileAlpha);
}
static void StTilesLayout(void) {
    static BYTE occ[24][64]; int cols, i, k, rr, cc, w, h, ok; int cw = rTiles.right - rTiles.left;
    g_cell = ScaleI(TilePx()) / 2; if (g_cell < 20) g_cell = 20;
    cols = (cw + TGAP) / (g_cell + TGAP); if (cols < 1) cols = 1; if (cols > 24) cols = 24;
    memset(occ, 0, sizeof occ);
    for (i = 0; i < g_nL[L_TILE]; i++) {
        int px = 0, py = 0, found = 0; w = g_L[L_TILE][i].w; h = g_L[L_TILE][i].h; if (w > cols) w = cols;
        for (rr = 0; rr < 60 && !found; rr++) for (cc = 0; cc + w <= cols && !found; cc++) {
            ok = 1; for (k = 0; k < w * h && ok; k++) if (rr + k / w >= 64 || occ[cc + k % w][rr + k / w]) ok = 0;
            if (ok) { for (k = 0; k < w * h; k++) occ[cc + k % w][rr + k / w] = 1; px = cc; py = rr; found = 1; }
        }
        g_ttx[i] = rTiles.left + px * (g_cell + TGAP); g_tty[i] = rTiles.top + py * (g_cell + TGAP) + ScaleI(24);
        if (i == g_stDragTile) continue;
        if (!g.stTileAnim || !g.animOn || g_tcx[i] == 0) { g_tcx[i] = g_ttx[i]; g_tcy[i] = g_tty[i]; }
    }
}
static void TileRect(int i, RECT *r) {
    int w = g_L[L_TILE][i].w, h = g_L[L_TILE][i].h;
    SetRect(r, g_tcx[i], g_tcy[i], g_tcx[i] + w * g_cell + (w - 1) * TGAP, g_tcy[i] + h * g_cell + (h - 1) * TGAP);
}

static void PaneRect(int i, RECT *r) { SetRect(r, rTiles.left, rTiles.top + ScaleI(26) + i * PaneH(), rTiles.right, rTiles.top + ScaleI(26) + (i + 1) * PaneH()); }
static void DrawPaneIcon(HDC dc, const LItem *it, const RECT *r, COLORREF col) {
    RECT q = *r; q.left = r->left + 4; q.right = q.left + PaneH() - 4;
    if (it->ico[0]) { Img *im = ImgGet(it->ico); if (im) { DrawImgBig(dc, im, &q); return; } }
    if (!wcsncmp(it->p, L"monty:", 6)) { int k = !wcscmp(it->p, L"monty:settings") ? UI_SETTINGS : (!wcscmp(it->p, L"monty:run") ? UI_RUN : UI_POWER); DrawUiIcon(dc, k, &q, col); return; }
    DrawIc(dc, PathIcon(it->p), (q.left + q.right) / 2, (q.top + q.bottom) / 2, ScaleI(24));
}

static void StPaint(HDC dc, int w, int h) {
    RECT all, r, q; int i, rh = RowH(), rows, vis0; COLORREF pt = P.panelTxt, pd = P.panelDim; wchar_t buf[120];
    static const int vk[7] = { UI_LIST, UI_TILES, UI_PROGRAMS, UI_SYSTEM, UI_RUN, UI_SETTINGS, UI_POWER };
    SetRect(&all, 0, 0, w, h); StLoadImages(); StLayout(w, h); rows = g_stNvis + StExtra();
    if (g.stBgMode == 2 && g_bgBmp) DrawBmp(dc, g_bgBmp, g_bgW, g_bgH, &all, 0);
    else if (g.stBgMode == 1) FillRectC(dc, 0, 0, w, h, (COLORREF)g.stBgCol);
    else PaintSurface(dc, &all, P.panel, Blend(P.panel, K_, 8), g.effSt);
    if (g.stBgMode != 0) pt = Lum(g.stBgMode == 1 ? (COLORREF)g.stBgCol : P.panel) < 140 ? W_ : K_;
    if (g.stBarMode == 0) PaintSurface(dc, &rVbar, P.barA, P.barB, g.effSt);
    else if (g.stBarMode == 1) FillRectC(dc, rVbar.left, rVbar.top, rVbar.right, rVbar.bottom, (COLORREF)g.stBarCol);
    else FillRectC(dc, rVbar.left, rVbar.top, rVbar.right, rVbar.bottom, Blend(P.panel, K_, 25));
    SelectObject(dc, g_fTb);
    for (i = 0; i < 7; i++) {
        COLORREF c = g.stBarMode == 1 ? (Lum((COLORREF)g.stBarCol) < 140 ? W_ : K_) : P.txt; BOOL on = (i == 0 && g.showApps) || (i == 1 && g.showTiles);
        if (IsRectEmpty(&rVb[i])) continue;
        if (g_stHotK == 1 && g_stHotI == i) RRect(dc, &rVb[i], ScaleI(8), P.btnHot, P.btnHot); else if (on) RRect(dc, &rVb[i], ScaleI(8), P.btn, P.btn);
        DrawUiIcon(dc, vk[i], &rVb[i], c);
        if (g.tbEdit) { HBRUSH eb = CreateSolidBrush(P.acc); FrameRect(dc, &rVb[i], eb); DeleteObject(eb); }
    }
    if (g.stUserOn && rHead.bottom > rHead.top) {                      /* profile picture + name (position selectable) */
        int d = rHead.bottom - rHead.top, pos = g.stUserPos; RECT av, nm;
        if (pos == 2) { SetRect(&av, rHead.right - d, rHead.top, rHead.right, rHead.bottom); SetRect(&nm, rHead.left, rHead.top, av.left - 10, rHead.bottom); }
        else if (pos == 1) { int cx = (rHead.left + rHead.right) / 2; SetRect(&av, cx - d - 4, rHead.top, cx - 4, rHead.bottom); SetRect(&nm, cx + 4, rHead.top, rHead.right, rHead.bottom); }
        else { SetRect(&av, rHead.left, rHead.top, rHead.left + d, rHead.bottom); SetRect(&nm, av.right + 10, rHead.top, rHead.right, rHead.bottom); }
        if (g_avBmp) { HRGN rg = CreateEllipticRgn(av.left, av.top, av.right, av.bottom); SelectClipRgn(dc, rg); DrawBmp(dc, g_avBmp, g_avW, g_avH, &av, 0); SelectClipRgn(dc, NULL); if (rg) DeleteObject(rg); }
        else { Disc(dc, (av.left + av.right) / 2, (av.top + av.bottom) / 2, d / 2 - 1, P.acc, P.acc); q = av; buf[0] = S_user[0] ? S_user[0] : L'U'; buf[1] = 0; SelectObject(dc, g_fTbB); Txt(dc, buf, &q, DT_SINGLELINE | DT_VCENTER | DT_CENTER, P.accTxt); SelectObject(dc, g_fTb); }
        SelectObject(dc, g_fTbB); Txt(dc, S_user, &nm, DT_SINGLELINE | DT_VCENTER | DT_END_ELLIPSIS | (pos == 2 ? DT_RIGHT : 0), pt); SelectObject(dc, g_fTb);
    }
    if (!IsRectEmpty(&rAdd)) { RRect(dc, &rAdd, ScaleI(8), P.acc, P.acc); DrawUiIcon(dc, UI_ADD, &rAdd, P.accTxt); }
    if (!IsRectEmpty(&rFilt)) { RRect(dc, &rFilt, ScaleI(8), Blend(P.panel, pt, 12), Blend(P.panel, pt, 25)); q = rFilt; InflateRect(&q, -6, 0); Txt(dc, FILT_NAMES[g_stFilter], &q, DT_SINGLELINE | DT_VCENTER | DT_CENTER | DT_END_ELLIPSIS, pt); }
    /* app list / grouped programs / search results */
    if (rApps.right > rApps.left) {
        HRGN rg = CreateRectRgn(rApps.left, rApps.top, rApps.right, rApps.bottom); SelectClipRgn(dc, rg);
        vis0 = g_stScroll / rh;
        for (i = vis0; i < rows; i++) {
            int y = rApps.top + i * rh - g_stScroll;
            if (y > rApps.bottom) break;
            SetRect(&r, rApps.left, y, rApps.right, y + rh);
            if (g_stHotK == 2 && g_stHotI == i) RRect(dc, &r, ScaleI(6), Blend(P.panel, pt, 14), Blend(P.panel, pt, 14));
            if (i >= g_stNvis) {                                         /* nothing found? search the web / command prompt */
                _snwprintf(buf, 119, i == g_stNvis ? L"Search the web for \"%ls\"" : L"Run \"%ls\" in Command Prompt", g_stSearch); buf[119] = 0;
                q = r; q.left += 4; q.right = q.left + rh; DrawUiIcon(dc, i == g_stNvis ? UI_SEARCH : UI_RUN, &q, P.acc);
                q = r; q.left += ScaleI(38); Txt(dc, buf, &q, DT_SINGLELINE | DT_VCENTER | DT_END_ELLIPSIS, pt);
            } else if (g_stVis[i] < 0) {                                 /* group header */
                int gi = -g_stVis[i] - 1; q = r; q.left += 6; q.right = q.left + 14;
                if (g_gopen[gi] || g_stSearch[0]) Arrow(dc, (q.left + q.right) / 2, (q.top + q.bottom) / 2, 0, pt); else Txt(dc, L">", &q, DT_SINGLELINE | DT_VCENTER | DT_CENTER, pt);
                q = r; q.left += 26; SelectObject(dc, g_fTbB); Txt(dc, g_gname[gi], &q, DT_SINGLELINE | DT_VCENTER | DT_END_ELLIPSIS, pt); SelectObject(dc, g_fTb);
            } else {
                const AppEnt *a = &g_apps[g_stVis[i]]; int ind = (g_stFilter == 6) ? ScaleI(16) : 0;
                DrawIc(dc, PathIcon(a->path), r.left + ind + ScaleI(18), (r.top + r.bottom) / 2, ScaleI(26));
                q = r; q.left += ind + ScaleI(38); Txt(dc, a->name, &q, DT_SINGLELINE | DT_VCENTER | DT_END_ELLIPSIS, pt);
            }
        }
        if (rows == 0) { q = rApps; q.top += 10; Txt(dc, L"No apps here. Tap + to add one.", &q, DT_CENTER | DT_WORDBREAK, pd); }
        SelectClipRgn(dc, NULL); if (rg) DeleteObject(rg);
    }
    /* right pane (Windows 7 / Zorin style) or pinned tiles */
    if (rTiles.right > rTiles.left) {
        COLORREF ptx = g.stPaneTxt ? (COLORREF)g.stPaneTxt : pt;
        q = rTiles; q.bottom = q.top + ScaleI(22); SelectObject(dc, g_fTbB); Txt(dc, g.stRight ? L"Places" : L"Pinned", &q, DT_SINGLELINE | DT_VCENTER, pt); SelectObject(dc, g_fTb);
        if (g.stRight) {
            for (i = 0; i < g_nL[L_PANE]; i++) {
                const LItem *it = &g_L[L_PANE][i]; PaneRect(i, &r); if (r.bottom > rTiles.bottom) break;
                if (g_stHotK == 9 && g_stHotI == i) RRect(dc, &r, ScaleI(6), Blend(P.panel, ptx, 16), Blend(P.panel, ptx, 16));
                DrawPaneIcon(dc, it, &r, ptx);
                q = r; q.left += PaneH() + 4; if (it->label[0]) wcsncpy(buf, it->label, 39); else BaseName(it->p, buf, 40); buf[39] = 0;
                Txt(dc, buf, &q, DT_SINGLELINE | DT_VCENTER | DT_END_ELLIPSIS, ptx);
            }
        } else {
            if (!IsRectEmpty(&rShuf)) { RRect(dc, &rShuf, ScaleI(8), (g_stHotK == 8) ? P.acc : Blend(P.panel, pt, 14), Blend(P.panel, pt, 25)); q = rShuf; Txt(dc, L"Shuffle", &q, DT_SINGLELINE | DT_VCENTER | DT_CENTER, (g_stHotK == 8) ? P.accTxt : pt); }
            StTilesLayout();
            for (i = 0; i < g_nL[L_TILE]; i++) {
                int sz; TileRect(i, &r);
                RRect(dc, &r, ScaleI(g.pRound ? 14 : 4), TileColor(&g_L[L_TILE][i]), TileColor(&g_L[L_TILE][i]));
                if (g_stHotK == 3 && g_stHotI == i) { HBRUSH b = CreateSolidBrush(P.acc); FrameRect(dc, &r, b); DeleteObject(b); FillRectC(dc, r.right - 12, r.bottom - 12, r.right - 3, r.bottom - 3, Blend(P.acc, W_, 30)); }
                sz = MinI(r.right - r.left, r.bottom - r.top) / 2; if (sz > ScaleI(48)) sz = ScaleI(48);
                if (g_L[L_TILE][i].ico[0]) { Img *im = ImgGet(g_L[L_TILE][i].ico); if (im) { RECT ic = r; ic.bottom -= ScaleI(8); DrawImgBig(dc, im, &ic); goto tilelabel; } }
                DrawIc(dc, PathIcon(g_L[L_TILE][i].p), (r.left + r.right) / 2, (r.top + r.bottom) / 2 - ScaleI(6), sz);
tilelabel:
                if (r.right - r.left >= g_cell * 2) { if (g_L[L_TILE][i].label[0]) wcsncpy(buf, g_L[L_TILE][i].label, 39); else BaseName(g_L[L_TILE][i].p, buf, 80); buf[79] = 0; q = r; q.top = q.bottom - ScaleI(20); q.left += 4; q.right -= 4; Txt(dc, buf, &q, DT_SINGLELINE | DT_VCENTER | DT_CENTER | DT_END_ELLIPSIS, Lum(TileColor(&g_L[L_TILE][i])) < 140 ? W_ : K_); }
            }
        }
    }
    if (g.pShadow) EdgeShadow(dc, &all);
}
