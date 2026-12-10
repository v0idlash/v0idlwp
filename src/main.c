#define UNICODE
#define _UNICODE
#include <windows.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

UINT WINAPI timeBeginPeriod(UINT uPeriod);
UINT WINAPI timeEndPeriod(UINT uPeriod);

#ifndef CP_UTF8
#define CP_UTF8 65001
#endif
#ifndef OFN_FILEMUSTEXIST
#define OFN_FILEMUSTEXIST 0x00001000
#define OFN_PATHMUSTEXIST 0x00000800
#define OFN_EXPLORER      0x00080000
#endif
#ifndef NIF_MESSAGE
#define NIF_MESSAGE 0x00000001
#define NIF_ICON    0x00000002
#define NIF_TIP     0x00000004
#endif
#ifndef NIM_ADD
#define NIM_ADD 0x00000000
#define NIM_DELETE 0x00000002
#endif

typedef struct _NOTIFYICONDATAW {
    DWORD cbSize; HWND hWnd; UINT uID; UINT uFlags; UINT uCallbackMessage; HICON hIcon;
    WCHAR szTip[128]; DWORD dwState; DWORD dwStateMask; WCHAR szInfo[256];
    union { UINT uTimeout; UINT uVersion; } DUMMYUNIONNAME;
    WCHAR szInfoTitle[64]; DWORD dwInfoFlags; GUID guidItem; HICON hBalloonIcon;
} NOTIFYICONDATAW;
static inline BOOL Shell_NotifyIconW(DWORD dwMessage, NOTIFYICONDATAW* lpData) {
    typedef BOOL (WINAPI *PFN)(DWORD, NOTIFYICONDATAW*);
    static PFN p=NULL; static int tried=0;
    if(!tried){ HMODULE h=LoadLibraryW(L"shell32.dll"); if(h) p=(PFN)GetProcAddress(h,"Shell_NotifyIconW"); tried=1; }
    return p ? p(dwMessage, lpData) : FALSE;
}
typedef struct tagOFNW {
    DWORD lStructSize; HWND hwndOwner; HINSTANCE hInstance; LPCWSTR lpstrFilter; LPWSTR lpstrCustomFilter;
    DWORD nMaxCustFilter; DWORD nFilterIndex; LPWSTR lpstrFile; DWORD nMaxFile; LPWSTR lpstrFileTitle;
    DWORD nMaxFileTitle; LPCWSTR lpstrInitialDir; LPCWSTR lpstrTitle; DWORD Flags; WORD nFileOffset; WORD nFileExtension;
    LPCWSTR lpstrDefExt; LPARAM lCustData; void* lpfnHook; LPCWSTR lpTemplateName; void* pvReserved; DWORD dwReserved; DWORD FlagsEx;
} OPENFILENAMEW;
static inline BOOL GetOpenFileNameW(OPENFILENAMEW* ofn) {
    typedef BOOL (WINAPI *PFN)(OPENFILENAMEW*);
    static PFN p=NULL; static int tried=0;
    if(!tried){ HMODULE h=LoadLibraryW(L"comdlg32.dll"); if(h) p=(PFN)GetProcAddress(h,"GetOpenFileNameW"); tried=1; }
    return p ? p(ofn) : FALSE;
}

#define APP_NAME L"v0idlwp"
#define WM_TRAY (WM_APP + 1)
#define ID_TRAY_SHOW 1001
#define ID_TRAY_PAUSE 1002
#define ID_TRAY_LOOP  1003
#define ID_TRAY_SOUND 1004
#define ID_TRAY_EXIT  1005
#define ID_BTN_IMPORT 1101
#define ID_BTN_START  1102
#define ID_BTN_STOP   1103
#define ID_TRACK_DARK 1104
#define ID_CHK_FULLRES 1105
#define ID_SLIDER_WIDTH 1106
#define ID_BTN_APPLY 1107
#define ID_CHK_AA 1108
#define ID_TRACK_SPEED 1109
#define ID_EDIT_DARK 1110
#define ID_EDIT_SPEED 1111
#define ID_EDIT_WIDTH 1112
#define ID_CHK_LOOP 1113
#define ID_CHK_SOUND 1114
#define ID_TAB_PLAY 1115
#define ID_TAB_DISP 1116
#define ID_CHK_AUTOSTART 1117
#define ID_TAB_ASCII 1118
#define ID_CHK_ASCII 1119
#define ID_TRACK_CELL 1120
#define ID_EDIT_CELL 1121
#define ID_CHK_ASCIICOLOR 1122
#define ID_CHK_ASCIIFULL 1123
#define ID_BTN_ASCIIFONT 1124

#ifndef TBM_SETPOS
#define TBM_SETPOS     (WM_USER+5)
#define TBM_GETPOS     (WM_USER)
#define TBM_SETRANGE   (WM_USER+6)
#define TBM_SETTICFREQ (WM_USER+20)
#endif
#ifndef TBS_AUTOTICKS
#define TBS_AUTOTICKS  0x0001
#endif
#ifndef WM_HSCROLL
#define WM_HSCROLL     0x0114
#endif
#ifndef BM_SETCHECK
#define BM_SETCHECK    0x00F1
#define BM_GETCHECK    0x00F0
#define BST_UNCHECKED  0x0000
#define BST_CHECKED    0x0001
#endif

typedef struct { WCHAR video_path[MAX_PATH]; BOOL loop; BOOL sound; BOOL paused; BOOL hidden; int darkness; BOOL fullres; int render_w; BOOL aa; int speed; BOOL autostart; BOOL ascii; int cell_h; BOOL ascii_full; BOOL ascii_color; int ascii_font; } Config;
static Config g_cfg = {0};
static volatile LONG g_darkness = 0;
static volatile LONG g_fullres = 0;
static volatile LONG g_aa = 0;
static volatile LONG g_render_w = 1256;
static volatile LONG g_speed = 100;
static volatile LONG g_ascii_en = 0;
static volatile LONG g_ascii_cell = 20;
static volatile LONG g_ascii_full = 0;
static volatile LONG g_ascii_color = 0;
static volatile LONG g_ascii_font = 0;
#define ASCII_CELL_MIN 2
#define ASCII_CELL_MAX 32
#define ASCII_CELL_HARD_MAX 256
#define ASCII_CELL_DEF 20
#define ASCII_FONT_COUNT 4
static const WCHAR *g_ascii_font_names[ASCII_FONT_COUNT] = { L"Consolas", L"Cascadia Mono", L"Courier New", L"Lucida Console" };
#define RENDER_W_MIN 256
#define RENDER_W_MAX 3840
#define RENDER_W_HARD_MAX 7680
#define RENDER_W_DEF 1920
#define SPEED_MIN 25
#define SPEED_MAX 200
#define SPEED_HARD_MAX 1000
#define SPEED_DEF 100
/* ---- theme ---- */
static COLORREF C_BG=RGB(22,24,30), C_PANEL=RGB(34,38,48), C_PANEL2=RGB(44,49,62), C_FIELD=RGB(17,19,25), C_TEXT=RGB(232,235,242), C_SUB=RGB(150,157,172), C_ACCENT=RGB(56,132,246), C_ACCENT2=RGB(38,99,196), C_BORDER=RGB(58,64,80);
static UINT g_dpi=96;
static int g_scale=100;
static int S(int v){ return MulDiv(v,g_scale,100); }
static HBRUSH g_bgBr=NULL, g_panelBr=NULL, g_panel2Br=NULL, g_fieldBr=NULL, g_accentBr=NULL, g_accent2Br=NULL, g_whiteBr=NULL;
static HPEN g_penBorder=NULL, g_penWhite=NULL, g_penAccent=NULL;
static HFONT g_font=NULL, g_fontBold=NULL, g_fontSmall=NULL;
static int g_tab=0;
static HWND g_strack=NULL, g_editDark=NULL, g_editSpeed=NULL, g_editWidth=NULL, g_editCell=NULL, g_celltrack=NULL, g_fontbtn=NULL;
static HWND g_path_edit=NULL;
static HWND g_pagePlay[16]; static int g_nPlay=0;
static HWND g_pageDisp[16]; static int g_nDisp=0;
static HWND g_pageAscii[16]; static int g_nAscii=0;
static void add_play(HWND h){ if(h && g_nPlay<16) g_pagePlay[g_nPlay++]=h; }
static void add_disp(HWND h){ if(h && g_nDisp<16) g_pageDisp[g_nDisp++]=h; }
static void add_ascii(HWND h){ if(h && g_nAscii<16) g_pageAscii[g_nAscii++]=h; }
static HWND g_hwnd=NULL, g_lbl=NULL, g_track=NULL, g_wtrack=NULL;
static NOTIFYICONDATAW g_nid; static HMENU g_tray_menu=NULL;
static HICON g_icon=NULL;
static HANDLE g_video_thread=NULL; static volatile LONG g_running=0, g_stop=0;
static HWND g_workerw=NULL, g_wall_hwnd=NULL;
static CRITICAL_SECTION g_cs;
static WCHAR g_orig_wallpaper[MAX_PATH] = {0}; static BOOL g_orig_wallpaper_saved=FALSE;

static void get_exe_dir(WCHAR *out, DWORD cap) { GetModuleFileNameW(NULL,out,cap); WCHAR *sl=wcsrchr(out,L'\\'); if(sl)*sl=0; else out[0]=0; }
static void log_line(const char *msg) {
    WCHAR p[MAX_PATH]; get_exe_dir(p,MAX_PATH); lstrcatW(p,L"\\v0idlwp.log");
    HANDLE f = CreateFileW(p, FILE_APPEND_DATA, FILE_SHARE_READ|FILE_SHARE_WRITE, NULL, OPEN_ALWAYS, FILE_ATTRIBUTE_NORMAL, NULL);
    if (f == INVALID_HANDLE_VALUE) f = CreateFileA("C:\\msys64\\tmp\\v0idlwp.log", FILE_APPEND_DATA, FILE_SHARE_READ|FILE_SHARE_WRITE, NULL, OPEN_ALWAYS, FILE_ATTRIBUTE_NORMAL, NULL);
    if (f == INVALID_HANDLE_VALUE) return;
    DWORD wr=0; const char *m = msg?msg:"(null)"; DWORD n=0; while(m[n]) n++;
    WriteFile(f,m,n,&wr,NULL); WriteFile(f,"\r\n",2,&wr,NULL); CloseHandle(f);
}
static void log_w(const char *prefix, const WCHAR *w) { char mb[512]; mb[0]=0; if(w) WideCharToMultiByte(CP_UTF8,0,w,-1,mb,sizeof(mb),NULL,NULL); char buf[700]; wsprintfA(buf,"%s%s",prefix?prefix:"",mb); log_line(buf); }
static void set_status(const WCHAR *txt) { if(g_lbl) SetWindowTextW(g_lbl, txt); log_w("STATUS: ", txt); }

static void get_cfg_path(WCHAR *out, DWORD cap) { get_exe_dir(out,cap); lstrcatW(out,L"\\config.ini"); }
/* Register/unregister the app in HKCU\...\Run. Launched with --autostart it
   stays in the tray (no window) and begins playback from the saved config. */
static void apply_autostart_registry(BOOL on){
    HKEY k=NULL;
    if(RegOpenKeyExW(HKEY_CURRENT_USER,L"Software\\Microsoft\\Windows\\CurrentVersion\\Run",0,KEY_SET_VALUE,&k)==ERROR_SUCCESS && k){
        if(on){
            WCHAR exe[MAX_PATH]; exe[0]=0; GetModuleFileNameW(NULL,exe,MAX_PATH);
            WCHAR cmd[MAX_PATH+32]; wsprintfW(cmd,L"\"%s\" --autostart",exe);
            RegSetValueExW(k,L"v0idlwp",0,REG_SZ,(const BYTE*)cmd,(DWORD)((lstrlenW(cmd)+1)*sizeof(WCHAR)));
        } else {
            RegDeleteValueW(k,L"v0idlwp");
        }
        RegCloseKey(k);
    }
}
static void load_config(void){ WCHAR p[MAX_PATH]; get_cfg_path(p,MAX_PATH); GetPrivateProfileStringW(L"v0idlwp",L"video",L"",g_cfg.video_path,MAX_PATH,p); g_cfg.loop=GetPrivateProfileIntW(L"v0idlwp",L"loop",1,p)!=0; g_cfg.sound=GetPrivateProfileIntW(L"v0idlwp",L"sound",0,p)!=0; g_cfg.darkness=GetPrivateProfileIntW(L"v0idlwp",L"darkness",0,p); if(g_cfg.darkness<0)g_cfg.darkness=0; if(g_cfg.darkness>100)g_cfg.darkness=100; g_darkness=g_cfg.darkness; g_cfg.fullres=GetPrivateProfileIntW(L"v0idlwp",L"fullres",0,p)!=0; g_fullres=g_cfg.fullres; g_cfg.render_w=GetPrivateProfileIntW(L"v0idlwp",L"render_w",RENDER_W_DEF,p); if(g_cfg.render_w<RENDER_W_MIN)g_cfg.render_w=RENDER_W_MIN; if(g_cfg.render_w>RENDER_W_HARD_MAX)g_cfg.render_w=RENDER_W_HARD_MAX; g_render_w=g_cfg.render_w; g_cfg.aa=GetPrivateProfileIntW(L"v0idlwp",L"aa",0,p)!=0; g_aa=g_cfg.aa; g_cfg.speed=GetPrivateProfileIntW(L"v0idlwp",L"speed",SPEED_DEF,p); if(g_cfg.speed<SPEED_MIN)g_cfg.speed=SPEED_MIN; if(g_cfg.speed>SPEED_HARD_MAX)g_cfg.speed=SPEED_HARD_MAX; g_speed=g_cfg.speed; g_cfg.autostart=GetPrivateProfileIntW(L"v0idlwp",L"autostart",0,p)!=0; apply_autostart_registry(g_cfg.autostart); g_cfg.ascii=GetPrivateProfileIntW(L"v0idlwp",L"ascii",0,p)!=0; g_ascii_en=g_cfg.ascii; g_cfg.cell_h=GetPrivateProfileIntW(L"v0idlwp",L"cell_h",ASCII_CELL_DEF,p); if(g_cfg.cell_h<ASCII_CELL_MIN)g_cfg.cell_h=ASCII_CELL_MIN; if(g_cfg.cell_h>ASCII_CELL_HARD_MAX)g_cfg.cell_h=ASCII_CELL_HARD_MAX; g_ascii_cell=g_cfg.cell_h; g_cfg.ascii_full=GetPrivateProfileIntW(L"v0idlwp",L"ascii_full",0,p)!=0; g_ascii_full=g_cfg.ascii_full; g_cfg.ascii_color=GetPrivateProfileIntW(L"v0idlwp",L"ascii_color",0,p)!=0; g_ascii_color=g_cfg.ascii_color; g_cfg.ascii_font=GetPrivateProfileIntW(L"v0idlwp",L"ascii_font",0,p); if(g_cfg.ascii_font<0||g_cfg.ascii_font>=ASCII_FONT_COUNT)g_cfg.ascii_font=0; g_ascii_font=g_cfg.ascii_font; g_cfg.paused=FALSE; g_cfg.hidden=FALSE; }
static void save_config(void){ WCHAR p[MAX_PATH]; get_cfg_path(p,MAX_PATH); WritePrivateProfileStringW(L"v0idlwp",L"video",g_cfg.video_path,p); WritePrivateProfileStringW(L"v0idlwp",L"loop",g_cfg.loop?L"1":L"0",p); WritePrivateProfileStringW(L"v0idlwp",L"sound",g_cfg.sound?L"1":L"0",p); WCHAR db[16]; wsprintfW(db,L"%d",g_cfg.darkness); WritePrivateProfileStringW(L"v0idlwp",L"darkness",db,p); WritePrivateProfileStringW(L"v0idlwp",L"fullres",g_cfg.fullres?L"1":L"0",p); WCHAR wb[16]; wsprintfW(wb,L"%d",g_cfg.render_w); WritePrivateProfileStringW(L"v0idlwp",L"render_w",wb,p); WritePrivateProfileStringW(L"v0idlwp",L"aa",g_cfg.aa?L"1":L"0",p); WCHAR sb[16]; wsprintfW(sb,L"%d",g_cfg.speed); WritePrivateProfileStringW(L"v0idlwp",L"speed",sb,p); WritePrivateProfileStringW(L"v0idlwp",L"autostart",g_cfg.autostart?L"1":L"0",p); apply_autostart_registry(g_cfg.autostart); WritePrivateProfileStringW(L"v0idlwp",L"ascii",g_cfg.ascii?L"1":L"0",p); WCHAR cb[16]; wsprintfW(cb,L"%d",g_cfg.cell_h); WritePrivateProfileStringW(L"v0idlwp",L"cell_h",cb,p); WritePrivateProfileStringW(L"v0idlwp",L"ascii_full",g_cfg.ascii_full?L"1":L"0",p); WritePrivateProfileStringW(L"v0idlwp",L"ascii_color",g_cfg.ascii_color?L"1":L"0",p); WCHAR fb[16]; wsprintfW(fb,L"%d",g_cfg.ascii_font); WritePrivateProfileStringW(L"v0idlwp",L"ascii_font",fb,p); }

static void save_original_wallpaper(void){ if(g_orig_wallpaper_saved) return; g_orig_wallpaper[0]=0; SystemParametersInfoW(0x0073,MAX_PATH,g_orig_wallpaper,0); g_orig_wallpaper_saved=TRUE; }
static void restore_original_wallpaper(void){ if(!g_orig_wallpaper_saved) return; SystemParametersInfoW(0x0014,0,g_orig_wallpaper[0]?g_orig_wallpaper:NULL,0x01|0x02); }

static LRESULT CALLBACK WallProc(HWND hwnd, UINT msg, WPARAM wParam, LPARAM lParam){
    if (msg==WM_ERASEBKGND) return 1;
    if (msg==WM_PAINT){ PAINTSTRUCT ps; HDC hdc=BeginPaint(hwnd,&ps); RECT rc; GetClientRect(hwnd,&rc); FillRect(hdc,&rc,(HBRUSH)GetStockObject(BLACK_BRUSH)); EndPaint(hwnd,&ps); return 0; }
    return DefWindowProcW(hwnd,msg,wParam,lParam);
}
static BOOL CALLBACK EnumWindowsProc(HWND hwnd, LPARAM lParam){ (void)lParam; HWND defview=FindWindowExW(hwnd,NULL,L"SHELLDLL_DefView",NULL); if(defview){ HWND w=FindWindowExW(NULL,hwnd,L"WorkerW",NULL); if(w) g_workerw=w; } return TRUE; }
static HWND get_workerw(void){ HWND progman=FindWindowW(L"Progman",NULL); if(!progman) return NULL; SendMessageTimeoutW(progman,0x052C,0,0,SMTO_NORMAL,1000,NULL); g_workerw=NULL; EnumWindows(EnumWindowsProc,0); if(!g_workerw) g_workerw=FindWindowExW(NULL,NULL,L"WorkerW",NULL); if(!g_workerw) g_workerw=progman; return g_workerw; }
static void destroy_wall_window(void){ if(g_wall_hwnd && IsWindow(g_wall_hwnd)) DestroyWindow(g_wall_hwnd); g_wall_hwnd=NULL; }
static void create_wall_window_gui(void){
    destroy_wall_window();
    HWND ww=get_workerw(); if(!ww){ log_line("no workerw"); set_status(L"Could not find desktop WorkerW."); return; }
    g_workerw=ww;
    static int reg=0; if(!reg){ WNDCLASSW wc; ZeroMemory(&wc,sizeof(wc)); wc.lpfnWndProc=WallProc; wc.hInstance=GetModuleHandleW(NULL); wc.lpszClassName=L"v0idlwp_wall"; wc.hCursor=LoadCursor(NULL,IDC_ARROW); wc.hbrBackground=(HBRUSH)GetStockObject(BLACK_BRUSH); RegisterClassW(&wc); reg=1; }
    int sw=GetSystemMetrics(SM_CXSCREEN), sh=GetSystemMetrics(SM_CYSCREEN);
    g_wall_hwnd=CreateWindowExW(0,L"v0idlwp_wall",L"",WS_CHILD|WS_VISIBLE,0,0,sw,sh,ww,NULL,GetModuleHandleW(NULL),NULL);
    if(!g_wall_hwnd){
        g_wall_hwnd=CreateWindowExW(0,L"v0idlwp_wall",L"",WS_POPUP|WS_VISIBLE,0,0,sw,sh,NULL,NULL,GetModuleHandleW(NULL),NULL);
        if(!g_wall_hwnd){ log_line("CreateWindowExW wall failed"); set_status(L"Failed to create wallpaper window."); return; }
        SetParent(g_wall_hwnd, g_workerw);
    }
    SetWindowPos(g_wall_hwnd, HWND_BOTTOM, 0,0,sw,sh, SWP_NOACTIVATE|SWP_SHOWWINDOW);
    ShowWindow(g_wall_hwnd, SW_SHOW); UpdateWindow(g_wall_hwnd);
    char m[128]; wsprintfA(m,"wall window created %dx%d",sw,sh); log_line(m);
}

static void tray_update(void){ if(!g_tray_menu) return; ModifyMenuW(g_tray_menu,ID_TRAY_PAUSE,MF_BYCOMMAND|MF_STRING,ID_TRAY_PAUSE,g_cfg.paused?L"Resume":L"Pause"); ModifyMenuW(g_tray_menu,ID_TRAY_SHOW,MF_BYCOMMAND|MF_STRING,ID_TRAY_SHOW,g_cfg.hidden?L"Show Wallpaper":L"Hide Wallpaper"); CheckMenuItem(g_tray_menu,ID_TRAY_LOOP,MF_BYCOMMAND|(g_cfg.loop?MF_CHECKED:MF_UNCHECKED)); CheckMenuItem(g_tray_menu,ID_TRAY_SOUND,MF_BYCOMMAND|(g_cfg.sound?MF_CHECKED:MF_UNCHECKED)); }
static void tray_add(HWND hwnd){ ZeroMemory(&g_nid,sizeof(g_nid)); g_nid.cbSize=sizeof(g_nid); g_nid.hWnd=hwnd; g_nid.uID=1; g_nid.uFlags=NIF_MESSAGE|NIF_TIP|NIF_ICON; g_nid.uCallbackMessage=WM_TRAY; g_nid.hIcon=g_icon?g_icon:LoadIconW(NULL,MAKEINTRESOURCEW(32512)); lstrcpynW(g_nid.szTip,L"v0idlwp - Video Wallpaper",128); Shell_NotifyIconW(NIM_ADD,&g_nid); }
static void tray_remove(void){ Shell_NotifyIconW(NIM_DELETE,&g_nid); }

static void hw_shutdown(void);
static void stop_video(void){ if(InterlockedCompareExchange(&g_running,0,0)==0 && !g_video_thread) return; InterlockedExchange(&g_stop,1); if(g_video_thread){ WaitForSingleObject(g_video_thread,8000); CloseHandle(g_video_thread); g_video_thread=NULL; } InterlockedExchange(&g_running,0); InterlockedExchange(&g_stop,0); hw_shutdown(); }

/* =================== Media Foundation =================== */
typedef long HRESULT;
#ifndef SUCCEEDED
#define SUCCEEDED(hr) ((HRESULT)(hr) >= 0)
#endif
#ifndef FAILED
#define FAILED(hr) ((HRESULT)(hr) < 0)
#endif
#ifndef S_OK
#define S_OK ((HRESULT)0)
#endif

typedef struct IMFAttributes IMFAttributes;
typedef struct IMFMediaType IMFMediaType;
typedef struct IMFSourceReader IMFSourceReader;
typedef struct IMFSample IMFSample;
typedef struct IMFMediaBuffer IMFMediaBuffer;

typedef struct IMFAttributesVtbl {
    HRESULT (__stdcall *QueryInterface)(IMFAttributes*, REFIID, void**);
    ULONG   (__stdcall *AddRef)(IMFAttributes*);
    ULONG   (__stdcall *Release)(IMFAttributes*);
    HRESULT (__stdcall *GetItem)(IMFAttributes*, const GUID*, void*);
    HRESULT (__stdcall *GetItemType)(IMFAttributes*, const GUID*, UINT*);
    HRESULT (__stdcall *CompareItem)(IMFAttributes*, const GUID*, const void*, BOOL*);
    HRESULT (__stdcall *Compare)(IMFAttributes*, IMFAttributes*, UINT, BOOL*);
    HRESULT (__stdcall *GetUINT32)(IMFAttributes*, const GUID*, unsigned int*);
    HRESULT (__stdcall *GetUINT64)(IMFAttributes*, const GUID*, unsigned __int64*);
    HRESULT (__stdcall *GetDouble)(IMFAttributes*, const GUID*, double*);
    HRESULT (__stdcall *GetGUID)(IMFAttributes*, const GUID*, GUID*);
    HRESULT (__stdcall *GetStringLength)(IMFAttributes*, const GUID*, unsigned int*);
    HRESULT (__stdcall *GetString)(IMFAttributes*, const GUID*, WCHAR*, unsigned int, unsigned int*);
    HRESULT (__stdcall *GetAllocatedString)(IMFAttributes*, const GUID*, WCHAR**, unsigned int*);
    HRESULT (__stdcall *GetBlobSize)(IMFAttributes*, const GUID*, unsigned int*);
    HRESULT (__stdcall *GetBlob)(IMFAttributes*, const GUID*, unsigned char*, unsigned int, unsigned int*);
    HRESULT (__stdcall *GetAllocatedBlob)(IMFAttributes*, const GUID*, unsigned char**, unsigned int*);
    HRESULT (__stdcall *GetUnknown)(IMFAttributes*, const GUID*, REFIID, void**);
    HRESULT (__stdcall *SetItem)(IMFAttributes*, const GUID*, const void*);
    HRESULT (__stdcall *DeleteItem)(IMFAttributes*, const GUID*);
    HRESULT (__stdcall *DeleteAllItems)(IMFAttributes*);
    HRESULT (__stdcall *SetUINT32)(IMFAttributes*, const GUID*, unsigned int);
    HRESULT (__stdcall *SetUINT64)(IMFAttributes*, const GUID*, unsigned __int64);
    HRESULT (__stdcall *SetDouble)(IMFAttributes*, const GUID*, double);
    HRESULT (__stdcall *SetGUID)(IMFAttributes*, const GUID*, const GUID*);
    HRESULT (__stdcall *SetString)(IMFAttributes*, const GUID*, const WCHAR*);
    HRESULT (__stdcall *SetBlob)(IMFAttributes*, const GUID*, const unsigned char*, unsigned int);
    HRESULT (__stdcall *SetUnknown)(IMFAttributes*, const GUID*, void*);
    HRESULT (__stdcall *LockStore)(IMFAttributes*);
    HRESULT (__stdcall *UnlockStore)(IMFAttributes*);
    HRESULT (__stdcall *GetCount)(IMFAttributes*, unsigned int*);
    HRESULT (__stdcall *GetItemByIndex)(IMFAttributes*, unsigned int, GUID*, void*);
    HRESULT (__stdcall *CopyAllItems)(IMFAttributes*, IMFAttributes*);
} IMFAttributesVtbl;
struct IMFAttributes { IMFAttributesVtbl *lpVtbl; };

typedef struct IMFMediaTypeVtbl {
    HRESULT (__stdcall *QueryInterface)(IMFMediaType*, REFIID, void**);
    ULONG   (__stdcall *AddRef)(IMFMediaType*);
    ULONG   (__stdcall *Release)(IMFMediaType*);
    HRESULT (__stdcall *GetItem)(IMFMediaType*, const GUID*, void*);
    HRESULT (__stdcall *GetItemType)(IMFMediaType*, const GUID*, UINT*);
    HRESULT (__stdcall *CompareItem)(IMFMediaType*, const GUID*, const void*, BOOL*);
    HRESULT (__stdcall *Compare)(IMFMediaType*, IMFAttributes*, UINT, BOOL*);
    HRESULT (__stdcall *GetUINT32)(IMFMediaType*, const GUID*, unsigned int*);
    HRESULT (__stdcall *GetUINT64)(IMFMediaType*, const GUID*, unsigned __int64*);
    HRESULT (__stdcall *GetDouble)(IMFMediaType*, const GUID*, double*);
    HRESULT (__stdcall *GetGUID)(IMFMediaType*, const GUID*, GUID*);
    HRESULT (__stdcall *GetStringLength)(IMFMediaType*, const GUID*, unsigned int*);
    HRESULT (__stdcall *GetString)(IMFMediaType*, const GUID*, WCHAR*, unsigned int, unsigned int*);
    HRESULT (__stdcall *GetAllocatedString)(IMFMediaType*, const GUID*, WCHAR**, unsigned int*);
    HRESULT (__stdcall *GetBlobSize)(IMFMediaType*, const GUID*, unsigned int*);
    HRESULT (__stdcall *GetBlob)(IMFMediaType*, const GUID*, unsigned char*, unsigned int, unsigned int*);
    HRESULT (__stdcall *GetAllocatedBlob)(IMFMediaType*, const GUID*, unsigned char**, unsigned int*);
    HRESULT (__stdcall *GetUnknown)(IMFMediaType*, const GUID*, REFIID, void**);
    HRESULT (__stdcall *SetItem)(IMFMediaType*, const GUID*, const void*);
    HRESULT (__stdcall *DeleteItem)(IMFMediaType*, const GUID*);
    HRESULT (__stdcall *DeleteAllItems)(IMFMediaType*);
    HRESULT (__stdcall *SetUINT32)(IMFMediaType*, const GUID*, unsigned int);
    HRESULT (__stdcall *SetUINT64)(IMFMediaType*, const GUID*, unsigned __int64);
    HRESULT (__stdcall *SetDouble)(IMFMediaType*, const GUID*, double);
    HRESULT (__stdcall *SetGUID)(IMFMediaType*, const GUID*, const GUID*);
    HRESULT (__stdcall *SetString)(IMFMediaType*, const GUID*, const WCHAR*);
    HRESULT (__stdcall *SetBlob)(IMFMediaType*, const GUID*, const unsigned char*, unsigned int);
    HRESULT (__stdcall *SetUnknown)(IMFMediaType*, const GUID*, void*);
    HRESULT (__stdcall *LockStore)(IMFMediaType*);
    HRESULT (__stdcall *UnlockStore)(IMFMediaType*);
    HRESULT (__stdcall *GetCount)(IMFMediaType*, unsigned int*);
    HRESULT (__stdcall *GetItemByIndex)(IMFMediaType*, unsigned int, GUID*, void*);
    HRESULT (__stdcall *CopyAllItems)(IMFMediaType*, IMFAttributes*);
    HRESULT (__stdcall *GetMajorType)(IMFMediaType*, GUID*);
    HRESULT (__stdcall *IsCompressedFormat)(IMFMediaType*, BOOL*);
    HRESULT (__stdcall *IsEqual)(IMFMediaType*, IMFMediaType*, DWORD*);
    HRESULT (__stdcall *GetRepresentation)(IMFMediaType*, GUID, void**);
    HRESULT (__stdcall *FreeRepresentation)(IMFMediaType*, GUID, void*);
} IMFMediaTypeVtbl;
struct IMFMediaType { IMFMediaTypeVtbl *lpVtbl; };

typedef struct IMFSourceReaderVtbl {
    HRESULT (__stdcall *QueryInterface)(IMFSourceReader*, REFIID, void**);
    ULONG   (__stdcall *AddRef)(IMFSourceReader*);
    ULONG   (__stdcall *Release)(IMFSourceReader*);
    HRESULT (__stdcall *GetStreamSelection)(IMFSourceReader*, DWORD, BOOL*);
    HRESULT (__stdcall *SetStreamSelection)(IMFSourceReader*, DWORD, BOOL);
    HRESULT (__stdcall *GetNativeMediaType)(IMFSourceReader*, DWORD, DWORD, IMFMediaType**);
    HRESULT (__stdcall *GetCurrentMediaType)(IMFSourceReader*, DWORD, IMFMediaType**);
    HRESULT (__stdcall *SetCurrentMediaType)(IMFSourceReader*, DWORD, DWORD*, IMFMediaType*);
    HRESULT (__stdcall *SetCurrentPosition)(IMFSourceReader*, REFGUID, const void*);
    HRESULT (__stdcall *ReadSample)(IMFSourceReader*, DWORD, DWORD, DWORD*, DWORD*, __int64*, IMFSample**);
    HRESULT (__stdcall *Flush)(IMFSourceReader*, DWORD);
    HRESULT (__stdcall *GetServiceForStream)(IMFSourceReader*, DWORD, REFGUID, REFIID, void**);
    HRESULT (__stdcall *GetPresentationAttribute)(IMFSourceReader*, DWORD, REFGUID, void*);
} IMFSourceReaderVtbl;
struct IMFSourceReader { IMFSourceReaderVtbl *lpVtbl; };

typedef struct IMFSampleVtbl {
    HRESULT (__stdcall *QueryInterface)(IMFSample*, REFIID, void**);
    ULONG   (__stdcall *AddRef)(IMFSample*);
    ULONG   (__stdcall *Release)(IMFSample*);
    /* IMFAttributes (30) */
    HRESULT (__stdcall *GetItem)(IMFSample*, const GUID*, void*);
    HRESULT (__stdcall *GetItemType)(IMFSample*, const GUID*, UINT*);
    HRESULT (__stdcall *CompareItem)(IMFSample*, const GUID*, const void*, BOOL*);
    HRESULT (__stdcall *Compare)(IMFSample*, IMFAttributes*, UINT, BOOL*);
    HRESULT (__stdcall *GetUINT32)(IMFSample*, const GUID*, unsigned int*);
    HRESULT (__stdcall *GetUINT64)(IMFSample*, const GUID*, unsigned __int64*);
    HRESULT (__stdcall *GetDouble)(IMFSample*, const GUID*, double*);
    HRESULT (__stdcall *GetGUID)(IMFSample*, const GUID*, GUID*);
    HRESULT (__stdcall *GetStringLength)(IMFSample*, const GUID*, unsigned int*);
    HRESULT (__stdcall *GetString)(IMFSample*, const GUID*, WCHAR*, unsigned int, unsigned int*);
    HRESULT (__stdcall *GetAllocatedString)(IMFSample*, const GUID*, WCHAR**, unsigned int*);
    HRESULT (__stdcall *GetBlobSize)(IMFSample*, const GUID*, unsigned int*);
    HRESULT (__stdcall *GetBlob)(IMFSample*, const GUID*, unsigned char*, unsigned int, unsigned int*);
    HRESULT (__stdcall *GetAllocatedBlob)(IMFSample*, const GUID*, unsigned char**, unsigned int*);
    HRESULT (__stdcall *GetUnknown)(IMFSample*, const GUID*, REFIID, void**);
    HRESULT (__stdcall *SetItem)(IMFSample*, const GUID*, const void*);
    HRESULT (__stdcall *DeleteItem)(IMFSample*, const GUID*);
    HRESULT (__stdcall *DeleteAllItems)(IMFSample*);
    HRESULT (__stdcall *SetUINT32)(IMFSample*, const GUID*, unsigned int);
    HRESULT (__stdcall *SetUINT64)(IMFSample*, const GUID*, unsigned __int64);
    HRESULT (__stdcall *SetDouble)(IMFSample*, const GUID*, double);
    HRESULT (__stdcall *SetGUID)(IMFSample*, const GUID*, const GUID*);
    HRESULT (__stdcall *SetString)(IMFSample*, const GUID*, const WCHAR*);
    HRESULT (__stdcall *SetBlob)(IMFSample*, const GUID*, const unsigned char*, unsigned int);
    HRESULT (__stdcall *SetUnknown)(IMFSample*, const GUID*, void*);
    HRESULT (__stdcall *LockStore)(IMFSample*);
    HRESULT (__stdcall *UnlockStore)(IMFSample*);
    HRESULT (__stdcall *GetCount)(IMFSample*, unsigned int*);
    HRESULT (__stdcall *GetItemByIndex)(IMFSample*, unsigned int, GUID*, void*);
    HRESULT (__stdcall *CopyAllItems)(IMFSample*, IMFAttributes*);
    /* IMFSample (16) */
    HRESULT (__stdcall *GetSampleFlags)(IMFSample*, DWORD*);
    HRESULT (__stdcall *SetSampleFlags)(IMFSample*, DWORD);
    HRESULT (__stdcall *GetSampleTime)(IMFSample*, __int64*);
    HRESULT (__stdcall *SetSampleTime)(IMFSample*, __int64);
    HRESULT (__stdcall *GetSampleDuration)(IMFSample*, __int64*);
    HRESULT (__stdcall *SetSampleDuration)(IMFSample*, __int64);
    HRESULT (__stdcall *GetBufferCount)(IMFSample*, DWORD*);
    HRESULT (__stdcall *GetBufferByIndex)(IMFSample*, DWORD, IMFMediaBuffer**);
    HRESULT (__stdcall *ConvertToContiguousBuffer)(IMFSample*, IMFMediaBuffer**);
    HRESULT (__stdcall *AddBuffer)(IMFSample*, IMFMediaBuffer*);
    HRESULT (__stdcall *RemoveBufferByIndex)(IMFSample*, DWORD);
    HRESULT (__stdcall *RemoveAllBuffers)(IMFSample*);
    HRESULT (__stdcall *GetTotalLength)(IMFSample*, DWORD*);
    HRESULT (__stdcall *CopyToBuffer)(IMFSample*, IMFMediaBuffer*);
} IMFSampleVtbl;
struct IMFSample { IMFSampleVtbl *lpVtbl; };

typedef struct IMFMediaBufferVtbl {
    HRESULT (__stdcall *QueryInterface)(IMFMediaBuffer*, REFIID, void**);
    ULONG   (__stdcall *AddRef)(IMFMediaBuffer*);
    ULONG   (__stdcall *Release)(IMFMediaBuffer*);
    HRESULT (__stdcall *Lock)(IMFMediaBuffer*, BYTE**, DWORD*, DWORD*);
    HRESULT (__stdcall *Unlock)(IMFMediaBuffer*);
    HRESULT (__stdcall *GetCurrentLength)(IMFMediaBuffer*, DWORD*);
    HRESULT (__stdcall *SetCurrentLength)(IMFMediaBuffer*, DWORD);
    HRESULT (__stdcall *GetMaxLength)(IMFMediaBuffer*, DWORD*);
} IMFMediaBufferVtbl;
struct IMFMediaBuffer { IMFMediaBufferVtbl *lpVtbl; };

/* GUIDs */
static const GUID G_MT_MAJOR_TYPE  = {0x48eba18e,0xf8c9,0x4687,{0xbf,0x11,0x0a,0x74,0xc9,0xf9,0x6a,0x8f}};
static const GUID G_MT_SUBTYPE     = {0xf7e34c9a,0x42e8,0x4714,{0xb7,0x4b,0xcb,0x29,0xd7,0x2c,0x35,0xe5}};
static const GUID G_MT_FRAME_SIZE  = {0x1652c33d,0xd6b2,0x4012,{0xb8,0x34,0x72,0x03,0x08,0x49,0xa3,0x7d}};
static const GUID G_MT_DEFAULT_STRIDE = {0x644b4e48,0x1e02,0x4516,{0xb0,0xeb,0xc0,0x1c,0xa9,0xd4,0x9a,0xc6}};
static const GUID G_MediaType_Video = {0x73646976,0x0000,0x0010,{0x80,0x00,0x00,0xaa,0x00,0x38,0x9b,0x71}};
static const GUID G_RGB32  = {0x00000016,0x0000,0x0010,{0x80,0x00,0x00,0xaa,0x00,0x38,0x9b,0x71}};
static const GUID G_ARGB32 = {0x00000015,0x0000,0x0010,{0x80,0x00,0x00,0xaa,0x00,0x38,0x9b,0x71}};
static const GUID G_NV12   = {0x3231564e,0x0000,0x0010,{0x80,0x00,0x00,0xaa,0x00,0x38,0x9b,0x71}};
static const GUID G_YUY2   = {0x32595559,0x0000,0x0010,{0x80,0x00,0x00,0xaa,0x00,0x38,0x9b,0x71}};
static const GUID G_I420   = {0x30323449,0x0000,0x0010,{0x80,0x00,0x00,0xaa,0x00,0x38,0x9b,0x71}};
static const GUID G_YV12   = {0x32315659,0x0000,0x0010,{0x80,0x00,0x00,0xaa,0x00,0x38,0x9b,0x71}};
static const GUID G_UYVY   = {0x59565955,0x0000,0x0010,{0x80,0x00,0x00,0xaa,0x00,0x38,0x9b,0x71}};
static const GUID G_SRC_ENABLE_VIDEO_PROC = {0xfb394f3d,0xccf1,0x42ee,{0xbb,0xb3,0xf9,0xb8,0x45,0xd5,0x68,0x1d}};
static const GUID G_SRC_ENABLE_HW = {0xa634a91c,0x822b,0x41b9,{0xa4,0x94,0x4d,0xe4,0x64,0x36,0x12,0xb0}};
static const GUID G_D3D_OPTIONAL = {0x216479d9,0x3071,0x42ca,{0xbb,0x6c,0x4c,0x22,0x10,0x2e,0x1d,0x18}};
static const GUID G_SRC_D3D_MANAGER = {0xec822da2,0xe1e9,0x4b29,{0xa0,0xd8,0x56,0x3c,0x71,0x9f,0x52,0x69}};
static const GUID G_SRC_ENABLE_ADV_VP = {0x0f81da2c,0xb537,0x4672,{0xa8,0xb2,0xa6,0x81,0xb1,0x73,0x07,0xa3}};
static const GUID IID_IMFDXGIBuffer = {0xe7174ddb,0x33d6,0x4e9c,{0x98,0x4e,0x8d,0x36,0x4b,0x8a,0x30,0xf8}};
static const GUID IID_ID3D10Multithread = {0x9B7E4E00,0x342C,0x4106,{0xA1,0x9F,0x4F,0x27,0x04,0xF6,0x89,0xF0}};

/* minimal D3D11 COM shims (only method slots we touch) */
typedef struct ID3D11Device ID3D11Device;
struct ID3D11Device { void **v; };
typedef struct ID3D10Multithread ID3D10Multithread;
struct ID3D10Multithread { void **v; };
typedef struct IMFDXGIDeviceManager IMFDXGIDeviceManager;
struct IMFDXGIDeviceManager { void **v; };
typedef HRESULT (WINAPI *PFN_D3D11CreateDevice)(void*, int, HMODULE, UINT, const void*, UINT, UINT, ID3D11Device**, int*, void**);
typedef HRESULT (WINAPI *PFN_MFCreateDXGIDeviceManager)(UINT*, IMFDXGIDeviceManager**);
typedef HRESULT (__stdcall *PFN_QI)(void*, const GUID*, void**);
typedef ULONG   (__stdcall *PFN_REL)(void*);
typedef HRESULT (__stdcall *PFN_RESETDEV)(void*, void*, UINT);
static ID3D11Device *g_d3dDev=NULL;
static IMFDXGIDeviceManager *g_d3dMgr=NULL;
static void *g_d3dCtx=NULL;
static int g_d3dFl=0;

#define MF_FIRST_VIDEO_STREAM ((DWORD)0xFFFFFFFC)
#define MF_VERSION 0x00020070
#define MFSTARTUP_NOSOCKET 0x1

typedef HRESULT (WINAPI *PFN_MFStartup)(ULONG, DWORD);
typedef HRESULT (WINAPI *PFN_MFShutdown)(void);
typedef HRESULT (WINAPI *PFN_MFCreateAttributes)(IMFAttributes**, UINT);
typedef HRESULT (WINAPI *PFN_MFCreateMediaType)(IMFMediaType**);
typedef HRESULT (WINAPI *PFN_MFCreateSourceReaderFromURL)(LPCWSTR, IMFAttributes*, IMFSourceReader**);

static HMODULE g_mfplat=NULL, g_mfreadwrite=NULL;
static PFN_MFStartup pMFStartup=NULL;
static PFN_MFShutdown pMFShutdown=NULL;
static PFN_MFCreateAttributes pMFCreateAttributes=NULL;
static PFN_MFCreateMediaType pMFCreateMediaType=NULL;
static PFN_MFCreateSourceReaderFromURL pMFCreateSourceReaderFromURL=NULL;
static BOOL g_mf_started=FALSE;

static BOOL mf_load(void){
    if(pMFCreateSourceReaderFromURL) { if(!g_mf_started){ if(pMFStartup) pMFStartup(MF_VERSION, MFSTARTUP_NOSOCKET), g_mf_started=TRUE; } return TRUE; }
    g_mfplat = LoadLibraryW(L"mfplat.dll");
    g_mfreadwrite = LoadLibraryW(L"mfreadwrite.dll");
    if(!g_mfplat || !g_mfreadwrite){ log_line("MF dll load failed"); return FALSE; }
    pMFStartup = (PFN_MFStartup)GetProcAddress(g_mfplat,"MFStartup");
    pMFShutdown = (PFN_MFShutdown)GetProcAddress(g_mfplat,"MFShutdown");
    pMFCreateAttributes = (PFN_MFCreateAttributes)GetProcAddress(g_mfplat,"MFCreateAttributes");
    pMFCreateMediaType = (PFN_MFCreateMediaType)GetProcAddress(g_mfplat,"MFCreateMediaType");
    pMFCreateSourceReaderFromURL = (PFN_MFCreateSourceReaderFromURL)GetProcAddress(g_mfreadwrite,"MFCreateSourceReaderFromURL");
    if(!pMFStartup||!pMFCreateMediaType||!pMFCreateSourceReaderFromURL){ log_line("MF proc load failed"); return FALSE; }
    if(!g_mf_started){ HRESULT hr=pMFStartup(MF_VERSION,MFSTARTUP_NOSOCKET); if(FAILED(hr)){ char b[96]; wsprintfA(b,"MFStartup failed 0x%08lX",(unsigned long)hr); log_line(b); return FALSE; } g_mf_started=TRUE; log_line("MF started"); }
    return TRUE;
}
static void mf_shutdown(void){ if(g_mf_started && pMFShutdown){ pMFShutdown(); g_mf_started=FALSE; } }

/* ---- D3D11 / DXGI device manager for hardware decoding ---- */
static BOOL hw_init(void){
    HMODULE d3d=NULL;
    PFN_D3D11CreateDevice pCreate=NULL;
    PFN_MFCreateDXGIDeviceManager pMgr=NULL;
    UINT token=0;
    HRESULT hr;
    g_d3dDev=NULL; g_d3dMgr=NULL; g_d3dCtx=NULL; g_d3dFl=0;
    if(!g_mfplat) return FALSE;
    pMgr=(PFN_MFCreateDXGIDeviceManager)GetProcAddress(g_mfplat,"MFCreateDXGIDeviceManager");
    d3d=LoadLibraryW(L"d3d11.dll");
    if(d3d) pCreate=(PFN_D3D11CreateDevice)GetProcAddress(d3d,"D3D11CreateDevice");
    if(!pMgr||!pCreate){ log_line("hw: d3d11/MF device manager unavailable"); return FALSE; }
    /* VIDEO_SUPPORT | BGRA_SUPPORT. NOTE: do NOT enable multithread protection here -
       it deadlocks the Intel hardware decoder inside the source reader. */
    hr=pCreate(NULL,1,NULL,0x20|0x800,NULL,0,7,&g_d3dDev,&g_d3dFl,&g_d3dCtx);
    { char b[96]; wsprintfA(b,"hw: D3D11CreateDevice hr=0x%08lX fl=%d",(unsigned long)hr,g_d3dFl); log_line(b); }
    if(FAILED(hr)||!g_d3dDev){ g_d3dDev=NULL; g_d3dCtx=NULL; return FALSE; }
    /* REQUIRED for Media Foundation + D3D11: without this the driver tears the
       device down (DXGI_ERROR_DRIVER_INTERNAL_ERROR) on the first decoded sample.
       Must be set on the same thread that owns the device, before decode starts. */
    {   void *mt=NULL;
        HRESULT mq=((PFN_QI)(*(void***)g_d3dDev)[0])(g_d3dDev,&IID_ID3D10Multithread,&mt);
        if(SUCCEEDED(mq)&&mt){
            HRESULT mh=((HRESULT (__stdcall*)(void*,int))(*(void***)mt)[5])(mt,1);
            { char b[100]; wsprintfA(b,"hw: multithread protect hr=0x%08lX",(unsigned long)mh); log_line(b); }
            ((PFN_REL)(*(void***)mt)[2])(mt);
        } else log_line("hw: multithread interface unavailable");
    }
    hr=pMgr(&token,&g_d3dMgr);
    if(FAILED(hr)||!g_d3dMgr){ char b[96]; wsprintfA(b,"hw: MFCreateDXGIDeviceManager hr=0x%08lX",(unsigned long)hr); log_line(b); g_d3dMgr=NULL; return FALSE; }
    /* IMFDXGIDeviceManager vtable: 3 CloseDeviceHandle, 4 GetVideoService, 5 LockDevice,
       6 OpenDeviceHandle, 7 ResetDevice, 8 TestDevice, 9 UnlockDevice */
    hr=((PFN_RESETDEV)g_d3dMgr->v[7])(g_d3dMgr,g_d3dDev,token);
    if(FAILED(hr)){ char b[96]; wsprintfA(b,"hw: ResetDevice hr=0x%08lX",(unsigned long)hr); log_line(b); ((PFN_REL)g_d3dMgr->v[2])(g_d3dMgr); g_d3dMgr=NULL; return FALSE; }
    log_line("hw: D3D11 device manager ready (hardware decode)");
    return TRUE;
}
static void hw_shutdown(void){
    if(g_d3dMgr){ ((PFN_REL)g_d3dMgr->v[2])(g_d3dMgr); g_d3dMgr=NULL; }
    if(g_d3dCtx){ ((PFN_REL)(*(void***)g_d3dCtx)[2])(g_d3dCtx); g_d3dCtx=NULL; }
    if(g_d3dDev){ ((PFN_REL)g_d3dDev->v[2])(g_d3dDev); g_d3dDev=NULL; }
}

static inline void guid_to_str(const GUID*g,char*out){ wsprintfA(out,"%08lX-%04X-%04X-%02X%02X%02X%02X%02X%02X%02X%02X",(unsigned long)g->Data1,g->Data2,g->Data3,g->Data4[0],g->Data4[1],g->Data4[2],g->Data4[3],g->Data4[4],g->Data4[5],g->Data4[6],g->Data4[7]); }

/* fast clamp LUT (index range -1024..1023) */
#define CL_OFF 1024
static unsigned char g_cl[2048];
static unsigned char g_darklut[256];
static int g_darknum = 256; /* 256 = no darkening, 0 = full black */
/* YUV->RGB term LUTs (BT.601 limited range) */
static int g_yR[256], g_uR[256], g_uG[256], g_vG[256], g_vB[256];
static void build_yuv_lut(void){
    int i;
    for(i=0;i<256;i++){
        g_yR[i]=298*(i-16)+128;
        g_uR[i]=516*(i-128);
        g_uG[i]=-100*(i-128);
        g_vG[i]=-208*(i-128);
        g_vB[i]=409*(i-128);
    }
}
static void build_cl(int dk){
    int i;
    if(dk<0)dk=0; if(dk>100)dk=100;
    g_darknum = ((100-dk)*256)/100;
    for(i=0;i<2048;i++){ int v=i-CL_OFF; if(v<0)v=0; if(v>255)v=255; g_cl[i]=(unsigned char)((v*g_darknum)>>8); }
    for(i=0;i<256;i++){ g_darklut[i]=(unsigned char)((i*g_darknum)>>8); }
}
static void init_cl(void){ build_cl(0); build_yuv_lut(); }
static inline unsigned char cl8(int v){ if(v>1023)v=1023; else if(v<-1024)v=-1024; return g_cl[v+CL_OFF]; }

/* YUV BT.601 limited -> BGRA (top-down). uv_stride = chroma stride in bytes */
static void nv12_to_bgra(const unsigned char *y,const unsigned char *uv,int y_stride,int uv_stride,int w,int h,unsigned char *dst){
    int j,i;
    unsigned char *d=dst;
    for(j=0;j<h;j++){
        const unsigned char *py=y+(size_t)j*y_stride;
        const unsigned char *puv=uv+(size_t)(j>>1)*uv_stride;
        for(i=0;i<w;i+=2){
            int D=(int)puv[i] - 128;      /* U */
            int E=(int)puv[i+1] - 128;    /* V */
            int tR=409*E, tG=-100*D-208*E, tB=516*D;
            int C0=298*((int)py[i]-16)+128;
            d[0]=cl8((C0+tB)>>8); d[1]=cl8((C0+tG)>>8); d[2]=cl8((C0+tR)>>8); d[3]=255;
            if(i+1<w){
                int C1=298*((int)py[i+1]-16)+128;
                d[4]=cl8((C1+tB)>>8); d[5]=cl8((C1+tG)>>8); d[6]=cl8((C1+tR)>>8); d[7]=255;
            }
            d+=8;
        }
    }
}
static int *g_sx=NULL; static int g_sxow=0;
static void nv12_to_bgra_scaled(const unsigned char *y,const unsigned char *uv,int ys,int uvs,int sw,int sh,int ow,int oh,unsigned char *dst){
    int i,oy,ox;
    if(g_sxow!=ow){
        if(g_sx) free(g_sx);
        g_sx=(int*)malloc(sizeof(int)*(size_t)ow); g_sxow=ow;
        if(g_sx){ for(i=0;i<ow;i++) g_sx[i]=(int)(((long long)i*sw)/ow); }
    }
    for(oy=0;oy<oh;oy++){
        int sy=(int)(((long long)oy*sh)/oh);
        const unsigned char *py=y+(size_t)sy*ys;
        const unsigned char *puv=uv+(size_t)(sy>>1)*uvs;
        unsigned char *d=dst+(size_t)oy*(size_t)ow*4;
        const int *sx=g_sx;
        for(ox=0;ox<ow;ox++){
            int s_=sx?sx[ox]:(int)(((long long)ox*sw)/ow);
            int off=s_ & ~1;
            int Y=py[s_];
            int U=puv[off];
            int V=puv[off+1];
            int C=g_yR[Y];
            d[0]=cl8((C+g_uR[U])>>8); d[1]=cl8((C+g_uG[U]+g_vG[V])>>8); d[2]=cl8((C+g_vB[V])>>8); d[3]=255;
            d+=4;
        }
    }
}
/* Real area (box) averaging downscaler - averages the 4 block corners */
static int *g_aax0=NULL,*g_aaxc=NULL; static int g_aaxow=0,g_aaxsw=0;
static void nv12_to_bgra_aa(const unsigned char *y,const unsigned char *uv,int ys,int uvs,int sw,int sh,int ow,int oh,unsigned char *dst){
    int oy,ox;
    if(g_aaxow!=ow||g_aaxsw!=sw){
        if(g_aax0){ free(g_aax0); free(g_aaxc); g_aax0=NULL; g_aaxc=NULL; }
        g_aax0=(int*)malloc(sizeof(int)*(size_t)ow);
        g_aaxc=(int*)malloc(sizeof(int)*(size_t)ow);
        g_aaxow=ow; g_aaxsw=sw;
        if(g_aax0&&g_aaxc){ for(ox=0;ox<ow;ox++){ int sx0=(int)(((long long)ox*sw)/ow); int sx1=(int)(((long long)(ox+1)*sw)/ow); int sxb; if(sx1<=sx0)sx1=sx0+1; if(sx1>sw)sx1=sw; if(sx0>=sw)sx0=sw-1; sxb=sx1-1; if(sxb<sx0)sxb=sx0; g_aax0[ox]=sx0; g_aaxc[ox]=sxb; } }
    }
    for(oy=0;oy<oh;oy++){
        int sy0=(int)(((long long)oy*sh)/oh);
        int sy1=(int)(((long long)(oy+1)*sh)/oh); if(sy1<=sy0) sy1=sy0+1; if(sy1>sh) sy1=sh; if(sy0>=sh) sy0=sh-1;
        int syb=sy1-1; if(syb<sy0) syb=sy0;
        const unsigned char *rA=y+(size_t)sy0*ys;
        const unsigned char *rC=y+(size_t)syb*ys;
        const unsigned char *uA=uv+(size_t)(sy0>>1)*uvs;
        const unsigned char *uC=uv+(size_t)(syb>>1)*uvs;
        unsigned char *d=dst+(size_t)oy*(size_t)ow*4;
        for(ox=0;ox<ow;ox++){
            int sxA=g_aax0?g_aax0[ox]:(int)(((long long)ox*sw)/ow);
            int sxC=g_aaxc?g_aaxc[ox]:sxA;
            int Y=(rA[sxA]+rA[sxC]+rC[sxA]+rC[sxC])>>2;
            int cxA=(sxA>>1)*2, cxC=(sxC>>1)*2;
            int U=(uA[cxA]+uA[cxC]+uC[cxA]+uC[cxC])>>2;
            int V=(uA[cxA+1]+uA[cxC+1]+uC[cxA+1]+uC[cxC+1])>>2;
            int C=g_yR[Y];
            d[0]=cl8((C+g_uR[U])>>8); d[1]=cl8((C+g_uG[U]+g_vG[V])>>8); d[2]=cl8((C+g_vB[V])>>8); d[3]=255;
            d+=4;
        }
    }
}
/* ---- ASCII renderer ---- */
static const char ASCII_SHORT_RAMP[] = " .:-=+*#%$@";
static const char ASCII_FULL_RAMP[] = " `.-':,^_\"~><!;*\\/=+?rL()|cv7TzJsiYxl1CF}{[tnu]If32yjoZVS5kKwahePUE4XA69HbdqmpOGRDWMN#80%B$Q&g@";

static unsigned char *g_ascii_atlas = NULL;
static int g_ascii_atlas_len = 0, g_ascii_atlas_cw = 0, g_ascii_atlas_ch = 0;
static int g_ascii_atlas_font = -1, g_ascii_atlas_full = -1;

static void ascii_atlas_free(void) {
    if (g_ascii_atlas) { free(g_ascii_atlas); g_ascii_atlas = NULL; }
    g_ascii_atlas_len = 0; g_ascii_atlas_cw = 0; g_ascii_atlas_ch = 0;
    g_ascii_atlas_font = -1; g_ascii_atlas_full = -1;
}

static BOOL ascii_atlas_build(int cell_h, int font_idx, int full) {
    const char *ramp = full ? ASCII_FULL_RAMP : ASCII_SHORT_RAMP;
    int n = (int)strlen(ramp);
    if (n < 1 || cell_h < 1) return FALSE;
    if (font_idx < 0 || font_idx >= ASCII_FONT_COUNT) font_idx = 0;
    HDC screen = GetDC(NULL);
    if (!screen) return FALSE;
    HDC mem = CreateCompatibleDC(screen);
    if (!mem) { ReleaseDC(NULL, screen); return FALSE; }
    LOGFONTW lf; ZeroMemory(&lf, sizeof(lf));
    lf.lfHeight = -cell_h;
    lf.lfWeight = FW_NORMAL;
    lf.lfQuality = ANTIALIASED_QUALITY;
    lf.lfPitchAndFamily = FIXED_PITCH | FF_MODERN;
    lstrcpynW(lf.lfFaceName, g_ascii_font_names[font_idx], 32);
    HFONT font = CreateFontIndirectW(&lf);
    if (!font) { DeleteDC(mem); ReleaseDC(NULL, screen); return FALSE; }
    HGDIOBJ of = SelectObject(mem, font);
    TEXTMETRICW tm; ZeroMemory(&tm, sizeof(tm));
    GetTextMetricsW(mem, &tm);
    int cw = tm.tmAveCharWidth;
    if (cw < 2) cw = (cell_h + 1) / 2;
    if (cw < 2) cw = 2;
    if (cw > cell_h) cw = cell_h;
    int W = cw * n, H = cell_h;
    BITMAPINFO bmi; ZeroMemory(&bmi, sizeof(bmi));
    bmi.bmiHeader.biSize = sizeof(BITMAPINFOHEADER);
    bmi.bmiHeader.biWidth = W;
    bmi.bmiHeader.biHeight = -H;
    bmi.bmiHeader.biPlanes = 1;
    bmi.bmiHeader.biBitCount = 32;
    bmi.bmiHeader.biCompression = BI_RGB;
    void *bits = NULL;
    HBITMAP dib = CreateDIBSection(screen, &bmi, DIB_RGB_COLORS, &bits, NULL, 0);
    if (!dib || !bits) {
        SelectObject(mem, of); DeleteObject(font); DeleteDC(mem); ReleaseDC(NULL, screen);
        return FALSE;
    }
    HGDIOBJ od = SelectObject(mem, dib);
    RECT r; SetRect(&r, 0, 0, W, H);
    FillRect(mem, &r, (HBRUSH)GetStockObject(BLACK_BRUSH));
    SetBkMode(mem, TRANSPARENT);
    SetBkColor(mem, RGB(0, 0, 0));
    SetTextColor(mem, RGB(255, 255, 255));
    { int i; for (i = 0; i < n; i++) {
        WCHAR wc = (WCHAR)(unsigned char)ramp[i];
        TextOutW(mem, i * cw, 0, &wc, 1);
    } }
    GdiFlush();
    unsigned char *cov = (unsigned char*)malloc((size_t)W * (size_t)H);
    if (!cov) {
        SelectObject(mem, od); SelectObject(mem, of); DeleteObject(font);
        DeleteObject(dib); DeleteDC(mem); ReleaseDC(NULL, screen);
        return FALSE;
    }
    { int i; unsigned char *p = (unsigned char*)bits;
      for (i = 0; i < W * H; i++) cov[i] = p[i * 4]; }
    SelectObject(mem, od);
    SelectObject(mem, of);
    DeleteObject(font);
    DeleteObject(dib);
    DeleteDC(mem);
    ReleaseDC(NULL, screen);
    free(g_ascii_atlas);
    g_ascii_atlas = cov;
    g_ascii_atlas_len = n;
    g_ascii_atlas_cw = cw;
    g_ascii_atlas_ch = cell_h;
    g_ascii_atlas_font = font_idx;
    g_ascii_atlas_full = full;
    return TRUE;
}

static void ascii_render_nv12(const unsigned char *y, const unsigned char *uv,
                              int ys, int uvs, int sw, int sh, int ow, int oh,
                              unsigned char *dst) {
    int cell_px = (int)g_ascii_cell;
    if (cell_px < ASCII_CELL_MIN) cell_px = ASCII_CELL_MIN;
    if (cell_px > ASCII_CELL_HARD_MAX) cell_px = ASCII_CELL_HARD_MAX;
    /* cell_px is the character cell *width* in real screen pixels. Turn that
       into a target column count for the actual screen, then convert that
       count back into glyph pixels inside the render buffer (which is
       stretched to the screen when blitted). This keeps glyphs the same
       apparent size regardless of render width or source resolution. */
    int scrw = GetSystemMetrics(SM_CXSCREEN);
    if (scrw < 1) scrw = 1;
    int cols_target = scrw / cell_px;
    if (cols_target < 1) cols_target = 1;
    int cellw_buf = ow / cols_target;
    if (cellw_buf < 2) cellw_buf = 2;
    /* monospace glyph height is ~1.8x its advance width */
    int cellh = (cellw_buf * 9 + 4) / 5;
    if (cellh < 2) cellh = 2;
    if (cellh > 512) cellh = 512;
    int font = (int)g_ascii_font;
    if (font < 0 || font >= ASCII_FONT_COUNT) font = 0;
    int full = (int)g_ascii_full ? 1 : 0;
    if (!g_ascii_atlas || g_ascii_atlas_ch != cellh || g_ascii_atlas_font != font || g_ascii_atlas_full != full) {
        if (!ascii_atlas_build(cellh, font, full)) return;
    }
    int n = g_ascii_atlas_len;
    int cw = g_ascii_atlas_cw, chh = g_ascii_atlas_ch;
    int cols = ow / cw; if (cols < 1) cols = 1;
    int rows = oh / chh; if (rows < 1) rows = 1;
    int color = (int)g_ascii_color ? 1 : 0;
    int cx, cy;
    memset(dst, 0, (size_t)ow * (size_t)oh * 4);
    for (cy = 0; cy < rows; cy++) {
        int sy0 = (int)(((long long)cy * sh) / rows);
        int sy1 = (int)(((long long)(cy + 1) * sh) / rows);
        if (sy1 <= sy0) sy1 = sy0 + 1; if (sy1 > sh) sy1 = sh;
        for (cx = 0; cx < cols; cx++) {
            int sx0 = (int)(((long long)cx * sw) / cols);
            int sx1 = (int)(((long long)(cx + 1) * sw) / cols);
            if (sx1 <= sx0) sx1 = sx0 + 1; if (sx1 > sw) sx1 = sw;
            int Ysum = 0, Ycnt = 0, ix, iy;
            for (iy = 0; iy < 2; iy++) {
                int py = sy0 + (int)(((long long)(sy1 - sy0) * (2 * iy + 1)) / 4);
                if (py >= sh) py = sh - 1;
                for (ix = 0; ix < 2; ix++) {
                    int px = sx0 + (int)(((long long)(sx1 - sx0) * (2 * ix + 1)) / 4);
                    if (px >= sw) px = sw - 1;
                    Ysum += y[(size_t)py * ys + px]; Ycnt++;
                }
            }
            int Y = Ysum / Ycnt;
            int idx = (Y * (n - 1)) / 255;
            if (idx < 0) idx = 0; if (idx >= n) idx = n - 1;
            int cr = 255, cg = 255, cb = 255;
            if (color) {
                int sy = (sy0 + sy1) >> 1; if (sy >= sh) sy = sh - 1;
                int sx = (sx0 + sx1) >> 1; if (sx >= sw) sx = sw - 1;
                int ux = sx & ~1;
                int U = uv[(size_t)(sy >> 1) * uvs + ux];
                int V = uv[(size_t)(sy >> 1) * uvs + ux + 1];
                int C = g_yR[Y];
                cb = cl8((C + g_uR[U]) >> 8);
                cg = cl8((C + g_uG[U] + g_vG[V]) >> 8);
                cr = cl8((C + g_vB[V]) >> 8);
            }
            const unsigned char *cov = g_ascii_atlas + (size_t)idx * (size_t)cw * (size_t)chh;
            int gx = cx * cw, gy = cy * chh;
            int yy, xx;
            for (yy = 0; yy < chh && gy + yy < oh; yy++) {
                const unsigned char *cr_row = cov + (size_t)yy * cw;
                unsigned char *d = dst + ((size_t)(gy + yy) * (size_t)ow + gx) * 4;
                for (xx = 0; xx < cw && gx + xx < ow; xx++) {
                    unsigned int a = cr_row[xx];
                    if (a) {
                        d[xx * 4 + 0] = (unsigned char)((cb * a) >> 8);
                        d[xx * 4 + 1] = (unsigned char)((cg * a) >> 8);
                        d[xx * 4 + 2] = (unsigned char)((cr * a) >> 8);
                        d[xx * 4 + 3] = 255;
                    }
                }
            }
        }
    }
    if (g_darknum < 256) {
        size_t np = (size_t)ow * (size_t)oh, k;
        unsigned char *pp = dst;
        for (k = 0; k < np; k++) {
            pp[0] = g_darklut[pp[0]];
            pp[1] = g_darklut[pp[1]];
            pp[2] = g_darklut[pp[2]];
            pp += 4;
        }
    }
}

static void yuy2_to_bgra(const unsigned char *src,int stride,int w,int h,unsigned char *dst){
    int j,i;
    for(j=0;j<h;j++){
        const unsigned char *s=src+(size_t)j*stride;
        unsigned char *d=dst+(size_t)j*(size_t)w*4;
        for(i=0;i+1<w;i+=2){
            int Y0=s[0],U=s[1],Y1=s[2],V=s[3]; s+=4;
            int D=U-128,E=V-128;
            int tR=409*E,tG=-100*D-208*E,tB=516*D;
            int C0=298*(Y0-16)+128, C1=298*(Y1-16)+128;
            d[0]=cl8((C0+tB)>>8); d[1]=cl8((C0+tG)>>8); d[2]=cl8((C0+tR)>>8); d[3]=255;
            d[4]=cl8((C1+tB)>>8); d[5]=cl8((C1+tG)>>8); d[6]=cl8((C1+tR)>>8); d[7]=255;
            d+=8;
        }
    }
}


static void uyvy_to_bgra(const unsigned char *src,int stride,int w,int h,unsigned char *dst){
    int j,i;
    for(j=0;j<h;j++){
        const unsigned char *s=src+(size_t)j*stride;
        unsigned char *d=dst+(size_t)j*(size_t)w*4;
        for(i=0;i+1<w;i+=2){
            int U=s[0],Y0=s[1],V=s[2],Y1=s[3]; s+=4;
            int D=U-128,E=V-128;
            int tR=409*E,tG=-100*D-208*E,tB=516*D;
            int C0=298*(Y0-16)+128, C1=298*(Y1-16)+128;
            d[0]=cl8((C0+tB)>>8); d[1]=cl8((C0+tG)>>8); d[2]=cl8((C0+tR)>>8); d[3]=255;
            d[4]=cl8((C1+tB)>>8); d[5]=cl8((C1+tG)>>8); d[6]=cl8((C1+tR)>>8); d[7]=255;
            d+=8;
        }
    }
}
static void yuv420p_to_bgra(const unsigned char *y,const unsigned char *u,const unsigned char *v,int ys,int uvs,int w,int h,unsigned char *dst){
    int j,i;
    for(j=0;j<h;j++){
        const unsigned char *py=y+(size_t)j*ys;
        const unsigned char *pu=u+(size_t)(j>>1)*uvs;
        const unsigned char *pv=v+(size_t)(j>>1)*uvs;
        unsigned char *d=dst+(size_t)j*(size_t)w*4;
        for(i=0;i<w;i+=2){
            int D=(int)pu[i>>1]-128;
            int E=(int)pv[i>>1]-128;
            int tR=409*E,tG=-100*D-208*E,tB=516*D;
            int C0=298*((int)py[i]-16)+128;
            d[0]=cl8((C0+tB)>>8); d[1]=cl8((C0+tG)>>8); d[2]=cl8((C0+tR)>>8); d[3]=255;
            if(i+1<w){
                int C1=298*((int)py[i+1]-16)+128;
                d[4]=cl8((C1+tB)>>8); d[5]=cl8((C1+tG)>>8); d[6]=cl8((C1+tR)>>8); d[7]=255;
            }
            d+=8;
        }
    }
}

#define KIND_RGB 1
#define KIND_NV12 2
#define KIND_YUY2 3
#define KIND_UYVY 4
#define KIND_I420 5
#define KIND_YV12 6
static int subtype_kind(const GUID *g){
    if(memcmp(g,&G_RGB32,sizeof(GUID))==0 || memcmp(g,&G_ARGB32,sizeof(GUID))==0) return KIND_RGB;
    if(memcmp(g,&G_NV12,sizeof(GUID))==0) return KIND_NV12;
    if(memcmp(g,&G_YUY2,sizeof(GUID))==0) return KIND_YUY2;
    if(memcmp(g,&G_UYVY,sizeof(GUID))==0) return KIND_UYVY;
    if(memcmp(g,&G_I420,sizeof(GUID))==0) return KIND_I420;
    if(memcmp(g,&G_YV12,sizeof(GUID))==0) return KIND_YV12;
    return 0;
}
static int mf_negotiate(IMFSourceReader *reader){
    const GUID *cand[7]; int n=0, i;
    cand[n++]=&G_NV12; cand[n++]=&G_I420; cand[n++]=&G_YV12; cand[n++]=&G_YUY2; cand[n++]=&G_UYVY; cand[n++]=&G_RGB32; cand[n++]=&G_ARGB32;
    for(i=0;i<n;i++){
        IMFMediaType *w=NULL;
        if(FAILED(pMFCreateMediaType(&w)) || !w) continue;
        w->lpVtbl->SetGUID(w,&G_MT_MAJOR_TYPE,&G_MediaType_Video);
        w->lpVtbl->SetGUID(w,&G_MT_SUBTYPE,cand[i]);
        HRESULT hr2 = reader->lpVtbl->SetCurrentMediaType(reader,MF_FIRST_VIDEO_STREAM,NULL,w);
        w->lpVtbl->Release(w);
        if(SUCCEEDED(hr2)){ char gs[64]; guid_to_str(cand[i],gs); char b[128]; wsprintfA(b,"negotiated -> %s",gs); log_line(b); return 1; }
    }
    return 0;
}
/* Ask the source reader for GPU-decoded, GPU-converted, GPU-scaled BGRA in system memory. */
static BOOL hw_set_output(IMFSourceReader *reader,int cw,int ch){
    IMFMediaType *w=NULL; HRESULT hr;
    if(!reader||cw<2||ch<2) return FALSE;
    if(FAILED(pMFCreateMediaType(&w)) || !w) return FALSE;
    w->lpVtbl->SetGUID(w,&G_MT_MAJOR_TYPE,&G_MediaType_Video);
    w->lpVtbl->SetGUID(w,&G_MT_SUBTYPE,&G_RGB32);
    w->lpVtbl->SetUINT64(w,&G_MT_FRAME_SIZE,((unsigned __int64)cw<<32)|(unsigned)ch);
    hr=reader->lpVtbl->SetCurrentMediaType(reader,MF_FIRST_VIDEO_STREAM,NULL,w);
    w->lpVtbl->Release(w);
    { char b[128]; wsprintfA(b,"hw: RGB32 %dx%d SetMediaType hr=0x%08lX",cw,ch,(unsigned long)hr); log_line(b); }
    return SUCCEEDED(hr);
}

static void blit_bgra(HWND target, const unsigned char *bgra, int w, int h, int topdown){
    if(!target||!bgra||w<=0||h<=0) return;
    HDC hdc=GetDC(target); if(!hdc) return;
    int sw=GetSystemMetrics(SM_CXSCREEN), sh=GetSystemMetrics(SM_CYSCREEN);
    if(g_wall_hwnd && IsWindow(g_wall_hwnd)){
        RECT rc; if(GetWindowRect(g_wall_hwnd,&rc)){ if((rc.right-rc.left)!=sw || (rc.bottom-rc.top)!=sh) SetWindowPos(g_wall_hwnd,HWND_BOTTOM,0,0,sw,sh,SWP_NOACTIVATE); }
    }
    BITMAPINFO bmi; ZeroMemory(&bmi,sizeof(bmi));
    bmi.bmiHeader.biSize=sizeof(BITMAPINFOHEADER);
    bmi.bmiHeader.biWidth=w;
    bmi.bmiHeader.biHeight= topdown ? -h : h;
    bmi.bmiHeader.biPlanes=1;
    bmi.bmiHeader.biBitCount=32;
    bmi.bmiHeader.biCompression=BI_RGB;
    SetStretchBltMode(hdc,COLORONCOLOR);
    StretchDIBits(hdc,0,0,sw,sh,0,0,w,h,bgra,&bmi,DIB_RGB_COLORS,SRCCOPY);
    ReleaseDC(target,hdc);
}

static void path_to_url(const WCHAR *path, WCHAR *out, DWORD cap){
    DWORD i=0; const WCHAR *pfx=L"file:///"; while(pfx[i] && i+1<cap){ out[i]=pfx[i]; i++; }
    DWORD j=0; while(path[j] && i+1<cap){ WCHAR c=path[j++]; if(c==L'\\')c=L'/'; out[i++]=c; }
    out[i]=0;
}

static DWORD WINAPI video_thread_proc(LPVOID p){
    (void)p;
    log_line("video thread start (MF-native)");
    InterlockedExchange(&g_running,1); InterlockedExchange(&g_stop,0);
    CoInitializeEx(NULL,0);
    init_cl();
    timeBeginPeriod(1);

    if(!mf_load()){ set_status(L"Media Foundation not available."); CoUninitialize(); InterlockedExchange(&g_running,0); return 0; }

    BOOL hw = hw_init();
    if(!hw) log_line("decode: software fallback (hardware unavailable)");

    WCHAR path[MAX_PATH]; WCHAR url[MAX_PATH*2];
    EnterCriticalSection(&g_cs); lstrcpynW(path,g_cfg.video_path,MAX_PATH); LeaveCriticalSection(&g_cs);
    path_to_url(path,url,MAX_PATH*2);

    IMFAttributes *attrs=NULL;
    if(pMFCreateAttributes) pMFCreateAttributes(&attrs,1);
    if(attrs){
        if(hw){
            HRESULT ha=attrs->lpVtbl->SetUINT32(attrs,&G_SRC_ENABLE_ADV_VP,1);
            HRESULT hm=attrs->lpVtbl->SetUnknown(attrs,&G_SRC_D3D_MANAGER,g_d3dMgr);
            attrs->lpVtbl->SetUINT32(attrs,&G_SRC_ENABLE_HW,1);
            char b[120]; wsprintfA(b,"hw: attr adv=0x%08lX mgr=0x%08lX (mgr=%p)",(unsigned long)ha,(unsigned long)hm,g_d3dMgr); log_line(b);
        } else {
            attrs->lpVtbl->SetUINT32(attrs,&G_SRC_ENABLE_HW,1);
        }
    }

    IMFSourceReader *reader=NULL;
    HRESULT hr = pMFCreateSourceReaderFromURL(url,attrs,&reader);
    if(FAILED(hr)){ hr = pMFCreateSourceReaderFromURL(path,attrs,&reader); }
    if(attrs){ attrs->lpVtbl->Release(attrs); attrs=NULL; }
    if(FAILED(hr) || !reader){
        char b[160]; wsprintfA(b,"create reader failed 0x%08lX",(unsigned long)hr); log_line(b);
        set_status(L"Failed to open video (Media Foundation).");
        CoUninitialize(); InterlockedExchange(&g_running,0); return 0;
    }

    /* read current (native) media type */
    IMFMediaType *mt=NULL; GUID sub={0}; unsigned __int64 fs=0; UINT32 strideU=0; int stride=0;
    unsigned int vw=0,vh=0; int kind=0;
    hr = reader->lpVtbl->GetCurrentMediaType(reader,MF_FIRST_VIDEO_STREAM,&mt);
    if(FAILED(hr) || !mt){
        char b[160]; wsprintfA(b,"GetCurrentMediaType failed 0x%08lX",(unsigned long)hr); log_line(b);
        set_status(L"Could not read video stream type.");
        reader->lpVtbl->Release(reader); CoUninitialize(); InterlockedExchange(&g_running,0); return 0;
    }
    mt->lpVtbl->GetGUID(mt,&G_MT_SUBTYPE,&sub);
    if(SUCCEEDED(mt->lpVtbl->GetUINT64(mt,&G_MT_FRAME_SIZE,&fs))){ vw=(unsigned int)(fs>>32); vh=(unsigned int)(fs & 0xFFFFFFFF); }
    if(SUCCEEDED(mt->lpVtbl->GetUINT32(mt,&G_MT_DEFAULT_STRIDE,&strideU))) stride=(int)strideU;
    { char gs[64]; guid_to_str(&sub,gs); char b[220]; wsprintfA(b,"native subtype=%s %ux%u stride=%d",gs,vw,vh,stride); log_line(b); }
    if(mt){ mt->lpVtbl->Release(mt); mt=NULL; }
    int natw=(int)vw, nath=(int)vh; BOOL hw_rgb=FALSE;
    if(hw && vw>=2 && vh>=2){ log_line("hw: hardware decode active (native NV12 -> CPU convert/scale)"); }
    kind = subtype_kind(&sub);
    if(kind==0){
        log_line("native unsupported; negotiating output format...");
        if(mf_negotiate(reader)){
            if(mt){ mt->lpVtbl->Release(mt); mt=NULL; }
            if(SUCCEEDED(reader->lpVtbl->GetCurrentMediaType(reader,MF_FIRST_VIDEO_STREAM,&mt)) && mt){
                mt->lpVtbl->GetGUID(mt,&G_MT_SUBTYPE,&sub);
                if(SUCCEEDED(mt->lpVtbl->GetUINT64(mt,&G_MT_FRAME_SIZE,&fs))){ vw=(unsigned int)(fs>>32); vh=(unsigned int)(fs & 0xFFFFFFFF); }
                strideU=0; if(SUCCEEDED(mt->lpVtbl->GetUINT32(mt,&G_MT_DEFAULT_STRIDE,&strideU))) stride=(int)strideU;
                kind = subtype_kind(&sub);
                { char gs[64]; guid_to_str(&sub,gs); char b[180]; wsprintfA(b,"post-negotiation subtype=%s %ux%u",gs,vw,vh); log_line(b); }
            }
        }
    }
    if(mt){ mt->lpVtbl->Release(mt); mt=NULL; }
    if(vw==0||vh==0){ log_line("no frame size"); set_status(L"Could not read video size."); reader->lpVtbl->Release(reader); CoUninitialize(); InterlockedExchange(&g_running,0); return 0; }
    if(kind==0){
        log_line("unsupported final subtype (decoder missing?)");
        set_status(L"Unsupported video format (codec missing?). See v0idlwp.log");
        reader->lpVtbl->Release(reader); CoUninitialize(); InterlockedExchange(&g_running,0); return 0;
    }

    /* buffers */
    int rgb_stride = stride; if(kind==KIND_RGB && rgb_stride==0) rgb_stride=(int)vw*4;
    if(hw_rgb) rgb_stride = -((int)vw*4);
    int y_stride = stride>0?stride:(int)vw;
    int yuy2_stride = stride>0?stride:(int)(vw*2);
    unsigned char *bgra=(unsigned char*)malloc((size_t)vw*(size_t)vh*4);
    if(!bgra){ set_status(L"Out of memory."); reader->lpVtbl->Release(reader); CoUninitialize(); InterlockedExchange(&g_running,0); return 0; }
    { char b[96]; wsprintfA(b,"source %ux%u (toggle sets render size)",vw,vh); log_line(b); }

    LARGE_INTEGER qpf; QueryPerformanceFrequency(&qpf);
    LARGE_INTEGER qpc_start; __int64 ts_start=0; int have_ts=0;
    int last_speed=-1;
    BOOL was_paused=FALSE; unsigned frames=0; int last_dk=-1; int hw_bad_w=-1;

    for(;;){
        if(InterlockedCompareExchange(&g_stop,0,0)!=0) break;
        BOOL paused,hidden,loop;
        EnterCriticalSection(&g_cs); paused=g_cfg.paused; hidden=g_cfg.hidden; loop=g_cfg.loop; LeaveCriticalSection(&g_cs);
        if(hidden){ if(!was_paused) was_paused=TRUE; Sleep(80); have_ts=0; continue; }
        if(paused){ if(!was_paused) was_paused=TRUE; Sleep(40); have_ts=0; continue; }
        if(was_paused){ was_paused=FALSE; have_ts=0; }
        { int dk=(int)g_darkness; if(dk!=last_dk){ build_cl(dk); last_dk=dk; } }
        if(hw_rgb){
            int tw=natw, th=nath;
            if(!g_fullres){ int rw=(int)g_render_w; if(rw<2)rw=2; if(rw<natw)tw=rw; }
            if(tw<2)tw=2; th=(int)(((long long)nath*tw)/(long long)natw); if(th<2)th=2;
            if((tw!=(int)vw || th!=(int)vh) && tw!=hw_bad_w){
                if(hw_set_output(reader,tw,th)){ vw=(unsigned)tw; vh=(unsigned)th; rgb_stride=-((int)vw*4); hw_bad_w=-1; have_ts=0; continue; }
                hw_bad_w=tw;
            }
        }

        DWORD aidx=0,flags=0; __int64 ts=0; IMFSample *sample=NULL;
        hr = reader->lpVtbl->ReadSample(reader,MF_FIRST_VIDEO_STREAM,0,&aidx,&flags,&ts,&sample);
        if(FAILED(hr)){ char b[128]; wsprintfA(b,"ReadSample failed 0x%08lX",(unsigned long)hr); log_line(b); break; }
        if(flags & 0x2){ /* MF_SOURCE_READERF_ENDOFSTREAM */
            if(sample){ sample->lpVtbl->Release(sample); sample=NULL; }
            if(loop){
                unsigned char pv[24]; ZeroMemory(pv,sizeof(pv)); *(unsigned short*)pv=20; *(__int64*)(pv+8)=0;
                GUID g={0};
                reader->lpVtbl->Flush(reader, 0xFFFFFFFE); /* MF_SOURCE_READER_ALL_STREAMS */
                if(FAILED(reader->lpVtbl->SetCurrentPosition(reader,&g,pv))){ log_line("loop seek failed"); break; }
                have_ts=0; continue;
            } else { Sleep(100); continue; }
        }
        if(!sample){ Sleep(1); continue; }

        /* Pace off the media timestamp. Re-anchor whenever speed changes so a
         * live speed change starts from the current frame instead of dumping
         * a catch-up burst; drop late frames so high speeds really speed up. */
        {
            int cur_speed=(int)g_speed;
            if(cur_speed<SPEED_MIN)cur_speed=SPEED_MIN;
            if(cur_speed>SPEED_HARD_MAX)cur_speed=SPEED_HARD_MAX;
            if(cur_speed!=last_speed){ last_speed=cur_speed; have_ts=0; }
            if(!have_ts){ ts_start=ts; QueryPerformanceCounter(&qpc_start); have_ts=1; }
            {
                LARGE_INTEGER now; QueryPerformanceCounter(&now);
                double rate=(double)cur_speed/100.0; if(rate<0.05) rate=0.05;
                __int64 target=qpc_start.QuadPart + (__int64)((((double)(ts-ts_start))*((double)qpf.QuadPart)/10000000.0)/rate);
                if(ts > ts_start && now.QuadPart - target > (qpf.QuadPart/1000)*40){
                    sample->lpVtbl->Release(sample); sample=NULL;
                    continue;
                }
            }
        }


        IMFMediaBuffer *buf=NULL;
        HRESULT cch=sample->lpVtbl->ConvertToContiguousBuffer(sample,&buf);
        if(SUCCEEDED(cch) && buf){
            BYTE *data=NULL; DWORD maxLen=0,curLen=0;
            HRESULT lh=buf->lpVtbl->Lock(buf,&data,&maxLen,&curLen);
            if(SUCCEEDED(lh) && data){
                if(kind==KIND_RGB){
                    int topdown = (rgb_stride<0);
                    if(g_darknum<256){
                        size_t np=(size_t)vw*(size_t)vh; size_t k2; unsigned char *pp=(unsigned char*)data;
                        for(k2=0;k2<np;k2++){ pp[0]=g_darklut[pp[0]]; pp[1]=g_darklut[pp[1]]; pp[2]=g_darklut[pp[2]]; pp+=4; }
                    }
                    blit_bgra(g_wall_hwnd?g_wall_hwnd:g_workerw,data,(int)vw,(int)vh, topdown);
                } else if(kind==KIND_NV12){
                    int ys = y_stride;
                    unsigned int ah = vh;
                    if(curLen>0 && vw>0 && vh>0){
                        /* The decoder may pad height/width to macroblock alignment
                           (e.g. 820x462 -> 832x464). Solve for the true stride using
                           the aligned height, otherwise chroma lands at the wrong
                           offset and the frame is corrupted. */
                        unsigned int ch2; int got=0;
                        for(ch2=vh; ch2<=vh+63; ch2++){
                            unsigned __int64 den=3ULL*ch2, num=2ULL*(unsigned __int64)curLen;
                            if(num % den == 0){ unsigned __int64 s=num/den;
                                if(s>=(unsigned __int64)vw && s<=(unsigned __int64)vw+8192){ ys=(int)s; ah=ch2; got=1; break; } }
                        }
                        if(!got){ int cand=(int)(((unsigned __int64)curLen*2)/(3*(unsigned __int64)vh)); if(cand>=(int)vw) ys=cand; }
                    }
                    if(ys < (int)vw) ys=(int)vw;
                    int cw=(int)vw, ch=(int)vh;
                    if(!g_fullres){ int tw=(int)g_render_w; if(tw<2) tw=2; if(tw<(int)vw){ cw=tw; ch=(int)(((long long)vh*tw)/(long long)vw); } }
                    if(cw<2) cw=2; if(ch<2) ch=2;
                    const unsigned char *uvp = data + (size_t)ys*(size_t)ah;
                    if(g_ascii_en) ascii_render_nv12(data,uvp,ys,ys,(int)vw,(int)vh,cw,ch,bgra);
                    else if(g_aa) nv12_to_bgra_aa(data,uvp,ys,ys,(int)vw,(int)vh,cw,ch,bgra);
                    else nv12_to_bgra_scaled(data,uvp,ys,ys,(int)vw,(int)vh,cw,ch,bgra);
                    blit_bgra(g_wall_hwnd?g_wall_hwnd:g_workerw,bgra,cw,ch,1);
                } else if(kind==KIND_YUY2){
                    int ys = yuy2_stride;
                    if(curLen>0 && vh>0){ int cand=(int)(curLen/(DWORD)vh); if(cand>=(int)vw*2) ys=cand; }
                    yuy2_to_bgra(data,ys,(int)vw,(int)vh,bgra);
                    blit_bgra(g_wall_hwnd?g_wall_hwnd:g_workerw,bgra,(int)vw,(int)vh,1);
                } else if(kind==KIND_UYVY){
                    int ys = yuy2_stride;
                    if(curLen>0 && vh>0){ int cand=(int)(curLen/(DWORD)vh); if(cand>=(int)vw*2) ys=cand; }
                    uyvy_to_bgra(data,ys,(int)vw,(int)vh,bgra);
                    blit_bgra(g_wall_hwnd?g_wall_hwnd:g_workerw,bgra,(int)vw,(int)vh,1);
                } else { /* I420 / YV12 planar */
                    int ys = y_stride;
                    if(curLen>0 && vh>0){ int cand=(int)(((unsigned __int64)curLen*2)/(3*(unsigned __int64)vh)); if(cand>=(int)vw) ys=cand; }
                    int uvs=(ys+1)/2;
                    const unsigned char *yy=data;
                    const unsigned char *u=data+(size_t)ys*vh;
                    const unsigned char *v=u+(size_t)uvs*((vh+1)/2);
                    if(kind==KIND_YV12){ const unsigned char *t=u; u=v; v=t; }
                    yuv420p_to_bgra(yy,u,v,ys,uvs,(int)vw,(int)vh,bgra);
                    blit_bgra(g_wall_hwnd?g_wall_hwnd:g_workerw,bgra,(int)vw,(int)vh,1);
                }
                frames++; if(frames==1) log_line("first frame rendered (MF-native)");
                buf->lpVtbl->Unlock(buf);
            }
            buf->lpVtbl->Release(buf); buf=NULL;
        }
        sample->lpVtbl->Release(sample); sample=NULL;

        if(!have_ts){ ts_start=ts; QueryPerformanceCounter(&qpc_start); have_ts=1; }
        {
            LARGE_INTEGER now; QueryPerformanceCounter(&now);
            double rate=(double)last_speed/100.0; if(rate<0.05) rate=0.05;
            __int64 target = qpc_start.QuadPart + (__int64)((((double)(ts - ts_start))*((double)qpf.QuadPart)/10000000.0)/rate);
            __int64 remain = target - now.QuadPart;
            if(remain>0){
                DWORD sm=(DWORD)(remain*1000/qpf.QuadPart);
                if(sm>1) Sleep(sm-1);
                for(;;){ LARGE_INTEGER n2; QueryPerformanceCounter(&n2); if(n2.QuadPart>=target) break; Sleep(0); }
            }
        }
    }

    free(bgra);
    reader->lpVtbl->Release(reader);
    timeEndPeriod(1);
    CoUninitialize();
    log_line("video thread end (MF-native)");
    InterlockedExchange(&g_running,0);
    return 0;
}

static void start_video(void){
    log_line("start_video (MF-native)");
    WCHAR pth[MAX_PATH]; EnterCriticalSection(&g_cs); lstrcpynW(pth,g_cfg.video_path,MAX_PATH); g_cfg.paused=FALSE; g_cfg.hidden=FALSE; LeaveCriticalSection(&g_cs);
    if(pth[0]==0){ set_status(L"Import a video first."); return; }
    DWORD attr=GetFileAttributesW(pth); if(attr==INVALID_FILE_ATTRIBUTES){ set_status(L"Video file not found."); return; }
    stop_video(); destroy_wall_window();
    EnterCriticalSection(&g_cs); g_cfg.paused=FALSE; g_cfg.hidden=FALSE; g_render_w=g_cfg.render_w; g_fullres=g_cfg.fullres; g_aa=g_cfg.aa; g_speed=g_cfg.speed; g_ascii_en=g_cfg.ascii; g_ascii_cell=g_cfg.cell_h; g_ascii_full=g_cfg.ascii_full; g_ascii_color=g_cfg.ascii_color; g_ascii_font=g_cfg.ascii_font; LeaveCriticalSection(&g_cs);
    save_original_wallpaper();
    create_wall_window_gui();
    tray_update();
    g_video_thread=CreateThread(NULL,0,video_thread_proc,NULL,0,NULL);
    if(!g_video_thread){ log_line("CreateThread failed"); set_status(L"Failed to start video thread."); }
}
static void hide_wallpaper(void){ EnterCriticalSection(&g_cs); g_cfg.hidden=TRUE; LeaveCriticalSection(&g_cs); stop_video(); destroy_wall_window(); restore_original_wallpaper(); tray_update(); set_status(L"Wallpaper hidden. Original restored."); }
static void show_wallpaper(void){ EnterCriticalSection(&g_cs); g_cfg.hidden=FALSE; LeaveCriticalSection(&g_cs); if(InterlockedCompareExchange(&g_running,0,0)==0) start_video(); else { save_original_wallpaper(); tray_update(); set_status(L"Wallpaper shown."); } }

static void do_import(HWND hwnd){
    WCHAR file[MAX_PATH]={0}; OPENFILENAMEW ofn; ZeroMemory(&ofn,sizeof(ofn)); ofn.lStructSize=sizeof(ofn); ofn.hwndOwner=hwnd;
    ofn.lpstrFilter=L"Video Files (*.mp4;*.mov;*.m4v)\0*.mp4;*.mov;*.m4v;*.avi;*.wmv;*.mkv\0All Files (*.*)\0*.*\0";
    ofn.lpstrFile=file; ofn.nMaxFile=MAX_PATH; ofn.Flags=OFN_FILEMUSTEXIST|OFN_PATHMUSTEXIST|OFN_EXPLORER; ofn.lpstrTitle=L"Select video";
    if(GetOpenFileNameW(&ofn)){ EnterCriticalSection(&g_cs); lstrcpynW(g_cfg.video_path,file,MAX_PATH); LeaveCriticalSection(&g_cs); SetWindowTextW(g_path_edit,g_cfg.video_path); save_config(); set_status(L"Video selected. Click Start."); }
}

static void on_tray_cmd(HWND hwnd, UINT cmd){
    switch(cmd){
    case ID_TRAY_SHOW: if(g_cfg.hidden) show_wallpaper(); else hide_wallpaper(); break;
    case ID_TRAY_PAUSE: { EnterCriticalSection(&g_cs); g_cfg.paused=!g_cfg.paused; BOOL p=g_cfg.paused; LeaveCriticalSection(&g_cs); tray_update(); set_status(p?L"Paused.":L"Resumed."); } break;
    case ID_TRAY_LOOP: { EnterCriticalSection(&g_cs); g_cfg.loop=!g_cfg.loop; LeaveCriticalSection(&g_cs); save_config(); tray_update(); } break;
    case ID_TRAY_SOUND: { EnterCriticalSection(&g_cs); g_cfg.sound=!g_cfg.sound; BOOL s=g_cfg.sound; LeaveCriticalSection(&g_cs); save_config(); tray_update(); set_status(s?L"Sound ON (visual build).":L"Sound OFF."); } break;
    case ID_TRAY_EXIT: DestroyWindow(hwnd); break;
    }
}

static LONG WINAPI crash_filter(EXCEPTION_POINTERS*ep){ char b[128]; wsprintfA(b,"CRASH 0x%08lX", ep&&ep->ExceptionRecord?ep->ExceptionRecord->ExceptionCode:0); log_line(b); return EXCEPTION_EXECUTE_HANDLER; }

/* ---------------- dark theme / custom controls ---------------- */
static void init_theme(void){
    g_bgBr=CreateSolidBrush(C_BG);
    g_panelBr=CreateSolidBrush(C_PANEL);
    g_panel2Br=CreateSolidBrush(C_PANEL2);
    g_fieldBr=CreateSolidBrush(C_FIELD);
    g_accentBr=CreateSolidBrush(C_ACCENT);
    g_accent2Br=CreateSolidBrush(C_ACCENT2);
    g_whiteBr=CreateSolidBrush(RGB(255,255,255));
    g_penBorder=CreatePen(PS_SOLID,1,C_BORDER);
    g_penWhite=CreatePen(PS_SOLID,2,RGB(255,255,255));
    g_penAccent=CreatePen(PS_SOLID,2,C_ACCENT);
    g_font=CreateFontW(-S(15),0,0,0,FW_NORMAL,0,0,0,DEFAULT_CHARSET,OUT_DEFAULT_PRECIS,CLIP_DEFAULT_PRECIS,CLEARTYPE_QUALITY,DEFAULT_PITCH,L"Segoe UI");
    g_fontBold=CreateFontW(-S(16),0,0,0,FW_BOLD,0,0,0,DEFAULT_CHARSET,OUT_DEFAULT_PRECIS,CLIP_DEFAULT_PRECIS,CLEARTYPE_QUALITY,DEFAULT_PITCH,L"Segoe UI");
    g_fontSmall=CreateFontW(-S(12),0,0,0,FW_NORMAL,0,0,0,DEFAULT_CHARSET,OUT_DEFAULT_PRECIS,CLIP_DEFAULT_PRECIS,CLEARTYPE_QUALITY,DEFAULT_PITCH,L"Segoe UI");
}
static void enable_dark(HWND h){
    HMODULE ux=LoadLibraryW(L"uxtheme.dll");
    if(ux){
        typedef int (WINAPI *PFN_SPM)(int);
        typedef BOOL (WINAPI *PFN_ADW)(HWND,BOOL);
        PFN_SPM spm=(PFN_SPM)GetProcAddress(ux,(LPCSTR)135);
        PFN_ADW adw=(PFN_ADW)GetProcAddress(ux,(LPCSTR)133);
        if(spm) spm(2); /* ForceDark */
        if(adw && h) adw(h,TRUE);
    }
    if(h){
        HMODULE dwm=LoadLibraryW(L"dwmapi.dll");
        if(dwm){ typedef long (WINAPI *PFN_DWM)(HWND,DWORD,const void*,DWORD); PFN_DWM f=(PFN_DWM)GetProcAddress(dwm,"DwmSetWindowAttribute"); if(f){ BOOL v=TRUE; f(h,20,&v,sizeof(v)); } }
    }
}
static void enable_dpi(void){
    HMODULE u=GetModuleHandleW(L"user32.dll");
    if(u){ typedef BOOL (WINAPI *PFN_SPDA)(void); PFN_SPDA f=(PFN_SPDA)GetProcAddress(u,"SetProcessDPIAware"); if(f) f(); }
    { HDC dc=GetDC(NULL); if(dc){ int d=GetDeviceCaps(dc,LOGPIXELSY); if(d>0) g_dpi=(UINT)d; ReleaseDC(NULL,dc); } }
    g_scale=MulDiv((int)g_dpi,100,96); if(g_scale<100) g_scale=100;
}
static HWND mkstat(HWND p,const WCHAR*t,int x,int y,int w,int h,int bold){ HWND c=CreateWindowW(L"STATIC",t,WS_CHILD|WS_VISIBLE,S(x),S(y),S(w),S(h),p,NULL,NULL,NULL); if(c) SendMessageW(c,WM_SETFONT,(WPARAM)(bold?g_fontBold:g_font),TRUE); return c; }
static HWND mkbtn(HWND p,const WCHAR*t,int id,int x,int y,int w,int h){ HWND c=CreateWindowW(L"BUTTON",t,WS_CHILD|WS_VISIBLE|BS_OWNERDRAW,S(x),S(y),S(w),S(h),p,(HMENU)(INT_PTR)id,NULL,NULL); if(c) SendMessageW(c,WM_SETFONT,(WPARAM)g_font,TRUE); return c; }
static HWND mkcheck(HWND p,const WCHAR*t,int id,int x,int y,int w,int h){ HWND c=CreateWindowW(L"BUTTON",t,WS_CHILD|WS_VISIBLE|BS_OWNERDRAW,S(x),S(y),S(w),S(h),p,(HMENU)(INT_PTR)id,NULL,NULL); if(c) SendMessageW(c,WM_SETFONT,(WPARAM)g_font,TRUE); return c; }
/* Edit boxes commit on Enter as well as on focus loss / clicking elsewhere. */
static WNDPROC g_editOldProc = NULL;
static LRESULT CALLBACK edit_proc(HWND h,UINT msg,WPARAM wp,LPARAM lp){
    if(msg==WM_KEYDOWN && wp==VK_RETURN){
        int id=GetDlgCtrlID(h);
        SendMessageW(GetParent(h),WM_COMMAND,MAKEWPARAM(id,0x0200),(LPARAM)h);
        SetFocus(GetParent(h));
        return 0;
    }
    if(msg==WM_CHAR && wp==VK_RETURN) return 0;
    return CallWindowProcW(g_editOldProc,h,msg,wp,lp);
}
static HWND mkedit(HWND p,int id,int x,int y,int w,int h,const WCHAR*t){ HWND c=CreateWindowExW(WS_EX_CLIENTEDGE,L"EDIT",t,WS_CHILD|WS_VISIBLE|ES_AUTOHSCROLL|ES_RIGHT|ES_NUMBER,S(x),S(y),S(w),S(h),p,(HMENU)(INT_PTR)id,NULL,NULL); if(c){ SendMessageW(c,WM_SETFONT,(WPARAM)g_font,TRUE); if(!g_editOldProc) g_editOldProc=(WNDPROC)SetWindowLongPtrW(c,GWLP_WNDPROC,(LONG_PTR)edit_proc); else SetWindowLongPtrW(c,GWLP_WNDPROC,(LONG_PTR)edit_proc); } return c; }
static HWND mktrack(HWND p,int id,int x,int y,int w,int h,int lo,int hi,int pos){ HWND c=CreateWindowExW(0,L"V0Slider",L"",WS_CHILD|WS_VISIBLE,S(x),S(y),S(w),S(h),p,(HMENU)(INT_PTR)id,GetModuleHandleW(NULL),NULL); if(c){ SendMessageW(c,TBM_SETRANGE,TRUE,MAKELONG(lo,hi)); SendMessageW(c,TBM_SETPOS,TRUE,(LPARAM)pos); } return c; }
static void set_edit_int(HWND e,int v){ if(e){ WCHAR b[16]; wsprintfW(b,L"%d",v); SetWindowTextW(e,b); } }
static int parse_int_w(const WCHAR*s){ int n=0; while(*s==L' ')s++; while(*s>=L'0'&&*s<=L'9'){ n=n*10+(*s-L'0'); s++; } return n; }
static void set_page(HWND hwnd,int t){ int i; g_tab=t; for(i=0;i<g_nPlay;i++) ShowWindow(g_pagePlay[i], t==0?SW_SHOW:SW_HIDE); for(i=0;i<g_nDisp;i++) ShowWindow(g_pageDisp[i], t==1?SW_SHOW:SW_HIDE); for(i=0;i<g_nAscii;i++) ShowWindow(g_pageAscii[i], t==2?SW_SHOW:SW_HIDE); if(hwnd) InvalidateRect(hwnd,NULL,TRUE); }
static void draw_button_item(DRAWITEMSTRUCT*di){
    HDC dc=di->hDC; RECT r=di->rcItem; int id=(int)di->CtlID;
    FillRect(dc,&r,g_bgBr);
    int primary=(id==ID_BTN_START||id==ID_BTN_APPLY);
    int tab=(id==ID_TAB_PLAY||id==ID_TAB_DISP||id==ID_TAB_ASCII);
    HBRUSH fill; COLORREF txt=C_TEXT;
    if(tab){ int active=(id==ID_TAB_PLAY&&g_tab==0)||(id==ID_TAB_DISP&&g_tab==1)||(id==ID_TAB_ASCII&&g_tab==2); fill=active?g_accentBr:g_panelBr; txt=active?RGB(255,255,255):C_SUB; }
    else if(primary){ fill=(di->itemState&ODS_SELECTED)?g_accent2Br:g_accentBr; txt=RGB(255,255,255); }
    else { fill=(di->itemState&ODS_SELECTED)?g_panel2Br:g_panelBr; txt=C_TEXT; }
    HGDIOBJ ob=SelectObject(dc,fill); HGDIOBJ op=SelectObject(dc,g_penBorder);
    RoundRect(dc,r.left,r.top,r.right,r.bottom,S(12),S(12));
    SelectObject(dc,op); SelectObject(dc,ob);
    { WCHAR buf[128]; buf[0]=0; GetWindowTextW((HWND)di->hwndItem,buf,128); SetBkMode(dc,TRANSPARENT); SetTextColor(dc,txt); DrawTextW(dc,buf,-1,&r,DT_CENTER|DT_VCENTER|DT_SINGLELINE); }
}
static void draw_check_item(DRAWITEMSTRUCT*di){
    HDC dc=di->hDC; RECT r=di->rcItem; int id=(int)di->CtlID;
    FillRect(dc,&r,g_bgBr);
    int chk = (id==ID_CHK_FULLRES)?g_cfg.fullres:(id==ID_CHK_AA)?g_cfg.aa:(id==ID_CHK_LOOP)?g_cfg.loop:(id==ID_CHK_SOUND)?g_cfg.sound:(id==ID_CHK_AUTOSTART)?g_cfg.autostart:(id==ID_CHK_ASCII)?g_cfg.ascii:(id==ID_CHK_ASCIICOLOR)?g_cfg.ascii_color:(id==ID_CHK_ASCIIFULL)?g_cfg.ascii_full:0;
    int bs=S(18); int by=r.top+((r.bottom-r.top)-bs)/2; int bx=r.left;
    HGDIOBJ ob=SelectObject(dc, chk?g_accentBr:g_fieldBr); HGDIOBJ op=SelectObject(dc,g_penBorder);
    RoundRect(dc,bx,by,bx+bs,by+bs,S(6),S(6));
    SelectObject(dc,op);
    if(chk){ HGDIOBJ opa=SelectObject(dc,g_penWhite); MoveToEx(dc,bx+S(4),by+S(9),NULL); LineTo(dc,bx+S(7),by+S(13)); LineTo(dc,bx+S(14),by+S(5)); SelectObject(dc,opa); }
    SelectObject(dc,ob);
    { WCHAR buf[160]; buf[0]=0; GetWindowTextW((HWND)di->hwndItem,buf,160); SetBkMode(dc,TRANSPARENT); SetTextColor(dc,C_TEXT); { RECT tr=r; tr.left=bx+bs+S(10); DrawTextW(dc,buf,-1,&tr,DT_LEFT|DT_VCENTER|DT_SINGLELINE); } }
}
/* ---- custom modern slider control ---- */
typedef struct { int lo,hi,pos; BOOL drag; } V0SL;
static LRESULT CALLBACK slider_proc(HWND h,UINT msg,WPARAM wp,LPARAM lp);
static void register_slider(HINSTANCE inst){
    static int done=0; if(done) return; done=1;
    WNDCLASSW wc; ZeroMemory(&wc,sizeof(wc));
    wc.lpfnWndProc=slider_proc; wc.hInstance=inst; wc.lpszClassName=L"V0Slider";
    wc.hCursor=LoadCursorW(NULL,IDC_HAND); wc.hbrBackground=NULL;
    RegisterClassW(&wc);
}
static int slider_pos_from_x(HWND h,int x){
    V0SL*s=(V0SL*)GetWindowLongPtrW(h,GWLP_USERDATA);
    RECT rc; GetClientRect(h,&rc);
    int r=S(9), span=rc.right-2*r, range;
    if(span<1) span=1;
    if(!s) return 0;
    range=s->hi-s->lo; if(range<1) return s->lo;
    { int rel=x-r; if(rel<0)rel=0; if(rel>span)rel=span; return s->lo+(int)(((long long)rel*range)/span); }
}
static void slider_notify(HWND h,V0SL*s){ SendMessageW(GetParent(h),WM_HSCROLL,MAKEWPARAM(SB_THUMBTRACK,s->pos),(LPARAM)h); }
static void slider_paint(HWND h){
    V0SL*s=(V0SL*)GetWindowLongPtrW(h,GWLP_USERDATA);
    PAINTSTRUCT ps; HDC dc=BeginPaint(h,&ps);
    RECT rc; GetClientRect(h,&rc);
    FillRect(dc,&rc,g_bgBr);
    if(s){
        int w=rc.right, hgt=rc.bottom, r=S(9), cy=hgt/2, th=S(6), top=cy-(th/2);
        int span=w-2*r; if(span<1)span=1;
        int range=s->hi-s->lo; if(range<1)range=1;
        int tx=r+(int)(((long long)(s->pos-s->lo)*span)/range);
        HGDIOBJ op=SelectObject(dc,GetStockObject(NULL_PEN));
        { HGDIOBJ ob=SelectObject(dc,g_panel2Br); RoundRect(dc,r,top,w-r,top+th,th,th); SelectObject(dc,ob); }
        if(tx>r+1){ int xr=tx; if(xr>w-r)xr=w-r; HGDIOBJ ob=SelectObject(dc,g_accentBr); RoundRect(dc,r,top,xr,top+th,th,th); SelectObject(dc,ob); }
        SelectObject(dc,op);
        { int tr=S(8); HGDIOBJ ob=SelectObject(dc,g_whiteBr); HGDIOBJ opa=SelectObject(dc,g_penAccent); Ellipse(dc,tx-tr,cy-tr,tx+tr,cy+tr); SelectObject(dc,opa); SelectObject(dc,ob); }
    }
    EndPaint(h,&ps);
}
static LRESULT CALLBACK slider_proc(HWND h,UINT msg,WPARAM wp,LPARAM lp){
    V0SL*s=(V0SL*)GetWindowLongPtrW(h,GWLP_USERDATA);
    switch(msg){
    case WM_CREATE:
        s=(V0SL*)malloc(sizeof(V0SL));
        if(s){ s->lo=0; s->hi=100; s->pos=0; s->drag=FALSE; SetWindowLongPtrW(h,GWLP_USERDATA,(LONG_PTR)s); }
        return 0;
    case WM_DESTROY:
        if(s) free(s); SetWindowLongPtrW(h,GWLP_USERDATA,0); return 0;
    case WM_ERASEBKGND: return 1;
    case WM_PAINT: slider_paint(h); return 0;
    case TBM_SETRANGE:
        if(s){ int a=(int)(short)LOWORD(lp), b=(int)(short)HIWORD(lp); if(a>b){int t=a;a=b;b=t;} s->lo=a; s->hi=b; if(s->pos<a)s->pos=a; if(s->pos>b)s->pos=b; InvalidateRect(h,NULL,TRUE); } return 0;
    case TBM_SETPOS:
        if(s){ int p=(int)lp; if(p<s->lo)p=s->lo; if(p>s->hi)p=s->hi; if(p!=s->pos){ s->pos=p; InvalidateRect(h,NULL,TRUE); } } return 0;
    case TBM_GETPOS: return s?s->pos:0;
    case WM_LBUTTONDOWN:
        if(s){ SetFocus(h); SetCapture(h); s->drag=TRUE; { int p=slider_pos_from_x(h,(int)(short)LOWORD(lp)); if(p!=s->pos) s->pos=p; } InvalidateRect(h,NULL,FALSE); slider_notify(h,s); }
        return 0;
    case WM_MOUSEMOVE:
        if(s && s->drag){ int p=slider_pos_from_x(h,(int)(short)LOWORD(lp)); if(p!=s->pos){ s->pos=p; InvalidateRect(h,NULL,FALSE); slider_notify(h,s); } }
        return 0;
    case WM_LBUTTONUP:
        if(s && s->drag){ s->drag=FALSE; } ReleaseCapture(); return 0;
    case WM_SETFOCUS: case WM_KILLFOCUS: InvalidateRect(h,NULL,FALSE); return 0;
    default: return DefWindowProcW(h,msg,wp,lp);
    }
}
static void commit_edit(HWND edit,int id){
    WCHAR b[32]; b[0]=0; GetWindowTextW(edit,b,32);
    int v=parse_int_w(b);
    if(id==ID_EDIT_DARK){ if(v<0)v=0; if(v>100)v=100; SendMessageW(g_track,TBM_SETPOS,TRUE,v); g_cfg.darkness=v; g_darkness=v; }
    else if(id==ID_EDIT_SPEED){ if(v<SPEED_MIN)v=SPEED_MIN; if(v>SPEED_HARD_MAX)v=SPEED_HARD_MAX; SendMessageW(g_strack,TBM_SETPOS,TRUE,v); EnterCriticalSection(&g_cs); g_cfg.speed=v; g_speed=v; LeaveCriticalSection(&g_cs); save_config(); }
    else if(id==ID_EDIT_WIDTH){ if(v<RENDER_W_MIN)v=RENDER_W_MIN; if(v>RENDER_W_HARD_MAX)v=RENDER_W_HARD_MAX; SendMessageW(g_wtrack,TBM_SETPOS,TRUE,v); EnterCriticalSection(&g_cs); g_cfg.render_w=v; LeaveCriticalSection(&g_cs); if(InterlockedCompareExchange(&g_running,0,0)!=0) g_render_w=v; save_config(); }
    else if(id==ID_EDIT_CELL){ if(v<ASCII_CELL_MIN)v=ASCII_CELL_MIN; if(v>ASCII_CELL_HARD_MAX)v=ASCII_CELL_HARD_MAX; SendMessageW(g_celltrack,TBM_SETPOS,TRUE,v); EnterCriticalSection(&g_cs); g_cfg.cell_h=v; g_ascii_cell=v; LeaveCriticalSection(&g_cs); save_config(); }
    set_edit_int(edit,v);
}

static void commit_all_edits(void){
    if(g_editDark) commit_edit(g_editDark,ID_EDIT_DARK);
    if(g_editSpeed) commit_edit(g_editSpeed,ID_EDIT_SPEED);
    if(g_editWidth) commit_edit(g_editWidth,ID_EDIT_WIDTH);
    if(g_editCell) commit_edit(g_editCell,ID_EDIT_CELL);
}

static LRESULT CALLBACK WndProc(HWND hwnd, UINT msg, WPARAM wParam, LPARAM lParam){
    switch(msg){
    case WM_CREATE: {
        g_hwnd=hwnd;
        mkbtn(hwnd,L"Playback",ID_TAB_PLAY,16,14,130,36);
        mkbtn(hwnd,L"Display",ID_TAB_DISP,156,14,130,36);
        mkbtn(hwnd,L"ASCII",ID_TAB_ASCII,296,14,130,36);

        /* Playback page */
        add_play(mkstat(hwnd,L"VIDEO FILE",20,64,300,18,0));
        g_path_edit=CreateWindowExW(WS_EX_CLIENTEDGE,L"EDIT",g_cfg.video_path,WS_CHILD|WS_VISIBLE|ES_AUTOHSCROLL|ES_READONLY,S(20),S(84),S(360),S(28),hwnd,NULL,NULL,NULL);
        if(g_path_edit) SendMessageW(g_path_edit,WM_SETFONT,(WPARAM)g_font,TRUE);
        add_play(g_path_edit);
        add_play(mkbtn(hwnd,L"Import",ID_BTN_IMPORT,392,84,120,28));
        add_play(mkbtn(hwnd,L"Start",ID_BTN_START,20,128,120,38));
        add_play(mkbtn(hwnd,L"Stop",ID_BTN_STOP,152,128,140,38));
        add_play(mkstat(hwnd,L"PLAYBACK SPEED",20,188,300,18,0));
        g_strack=mktrack(hwnd,ID_TRACK_SPEED,20,210,420,34,SPEED_MIN,SPEED_MAX,g_cfg.speed); add_play(g_strack);
        g_editSpeed=mkedit(hwnd,ID_EDIT_SPEED,452,212,64,28,L""); add_play(g_editSpeed); set_edit_int(g_editSpeed,g_cfg.speed);
        add_play(mkstat(hwnd,L"%",524,216,20,20,0));
        add_play(mkcheck(hwnd,L"Loop",ID_CHK_LOOP,20,262,150,26));
        add_play(mkcheck(hwnd,L"Sound",ID_CHK_SOUND,210,262,180,26));
        add_play(mkcheck(hwnd,L"Start with Windows (background, auto-play)",ID_CHK_AUTOSTART,20,296,470,26));

        /* Display page */
        add_disp(mkstat(hwnd,L"DARKNESS",20,64,300,18,0));
        g_track=mktrack(hwnd,ID_TRACK_DARK,20,84,420,34,0,100,g_cfg.darkness); add_disp(g_track);
        g_editDark=mkedit(hwnd,ID_EDIT_DARK,452,86,64,28,L""); add_disp(g_editDark); set_edit_int(g_editDark,g_cfg.darkness);
        add_disp(mkstat(hwnd,L"%",524,90,20,20,0));
        add_disp(mkstat(hwnd,L"RENDER WIDTH",20,144,300,18,0));
        g_wtrack=mktrack(hwnd,ID_SLIDER_WIDTH,20,164,420,34,RENDER_W_MIN,RENDER_W_MAX,g_cfg.render_w); add_disp(g_wtrack);
        g_editWidth=mkedit(hwnd,ID_EDIT_WIDTH,452,166,64,28,L""); add_disp(g_editWidth); set_edit_int(g_editWidth,g_cfg.render_w);
        add_disp(mkstat(hwnd,L"px",524,170,20,20,0));
        add_disp(mkcheck(hwnd,L"Render at full resolution (no downscale)",ID_CHK_FULLRES,20,214,470,26));
        add_disp(mkcheck(hwnd,L"Antialiasing (area averaging)",ID_CHK_AA,20,246,470,26));
        add_disp(mkbtn(hwnd,L"Apply / Refresh",ID_BTN_APPLY,20,286,180,38));

        /* ASCII page */
        add_ascii(mkcheck(hwnd,L"Enable ASCII renderer (instead of video)",ID_CHK_ASCII,20,64,470,26));
        add_ascii(mkstat(hwnd,L"CHAR WIDTH (2-32 px)",20,104,300,18,0));
        g_celltrack=mktrack(hwnd,ID_TRACK_CELL,20,124,420,34,ASCII_CELL_MIN,ASCII_CELL_MAX,g_cfg.cell_h); add_ascii(g_celltrack);
        g_editCell=mkedit(hwnd,ID_EDIT_CELL,452,126,64,28,L""); add_ascii(g_editCell); set_edit_int(g_editCell,g_cfg.cell_h);
        add_ascii(mkstat(hwnd,L"px",524,130,20,20,0));
        add_ascii(mkcheck(hwnd,L"Polychrome (tint glyphs with video colors)",ID_CHK_ASCIICOLOR,20,172,470,26));
        add_ascii(mkcheck(hwnd,L"Full ASCII ramp (letters/digits, 95 chars)",ID_CHK_ASCIIFULL,20,204,470,26));
        add_ascii(mkstat(hwnd,L"Short ramp:   .:-=+*#%$@",20,236,470,18,0));
        add_ascii(mkstat(hwnd,L"ASCII FONT",20,258,300,18,0));
        { WCHAR fb[64]; wsprintfW(fb,L"Font: %s",g_ascii_font_names[g_cfg.ascii_font]); g_fontbtn=mkbtn(hwnd,fb,ID_BTN_ASCIIFONT,20,280,300,34); add_ascii(g_fontbtn); }
        add_ascii(mkstat(hwnd,L"ASCII applies to NV12 sources (H.264/H.265). Changes apply live.",20,322,600,34,0));

        /* always visible */
        g_lbl=mkstat(hwnd,L"Ready. Import a video then Start.",20,362,600,60,0);
        mkstat(hwnd,L"Right-click the tray icon for quick controls.",20,505,600,18,0);

        g_tray_menu=CreatePopupMenu();
        AppendMenuW(g_tray_menu,MF_STRING,ID_TRAY_SHOW,L"Hide Wallpaper");
        AppendMenuW(g_tray_menu,MF_STRING,ID_TRAY_PAUSE,L"Pause");
        AppendMenuW(g_tray_menu,MF_SEPARATOR,0,NULL);
        AppendMenuW(g_tray_menu,MF_STRING|(g_cfg.loop?MF_CHECKED:0),ID_TRAY_LOOP,L"Loop");
        AppendMenuW(g_tray_menu,MF_STRING|(g_cfg.sound?MF_CHECKED:0),ID_TRAY_SOUND,L"Sound");
        AppendMenuW(g_tray_menu,MF_SEPARATOR,0,NULL);
        AppendMenuW(g_tray_menu,MF_STRING,ID_TRAY_EXIT,L"Exit");
        tray_add(hwnd);
        set_page(hwnd,0);
        log_line("GUI created");
        return 0;
    }
    case WM_CTLCOLORSTATIC:
    case WM_CTLCOLORBTN: {
        HDC dc=(HDC)wParam; SetTextColor(dc,C_TEXT); SetBkColor(dc,C_BG); return (LRESULT)g_bgBr;
    }
    case WM_CTLCOLOREDIT: {
        HDC dc=(HDC)wParam; SetTextColor(dc,C_TEXT); SetBkColor(dc,C_FIELD); return (LRESULT)g_fieldBr;
    }
    case WM_DRAWITEM: {
        DRAWITEMSTRUCT*di=(DRAWITEMSTRUCT*)lParam; if(!di) return 0;
        {
        int id=(int)di->CtlID;
        if(id==ID_TAB_PLAY||id==ID_TAB_DISP||id==ID_TAB_ASCII||id==ID_BTN_IMPORT||id==ID_BTN_START||id==ID_BTN_STOP||id==ID_BTN_APPLY||id==ID_BTN_ASCIIFONT) draw_button_item(di);
        else if(id==ID_CHK_FULLRES||id==ID_CHK_AA||id==ID_CHK_LOOP||id==ID_CHK_SOUND||id==ID_CHK_AUTOSTART||id==ID_CHK_ASCII||id==ID_CHK_ASCIICOLOR||id==ID_CHK_ASCIIFULL) draw_check_item(di);
        }
        return TRUE;
    }
    case WM_COMMAND:
        switch(LOWORD(wParam)){
        case ID_BTN_IMPORT: do_import(hwnd); break;
        case ID_BTN_START: show_wallpaper(); break;
        case ID_BTN_STOP: stop_video(); destroy_wall_window(); hide_wallpaper(); break;
        case ID_TAB_PLAY: set_page(hwnd,0); break;
        case ID_TAB_DISP: set_page(hwnd,1); break;
        case ID_TAB_ASCII: set_page(hwnd,2); break;
        case ID_CHK_FULLRES: { EnterCriticalSection(&g_cs); g_cfg.fullres=!g_cfg.fullres; g_fullres=g_cfg.fullres; LeaveCriticalSection(&g_cs); save_config(); InvalidateRect((HWND)lParam,NULL,TRUE); set_status(g_cfg.fullres?L"Full resolution (may stutter on 4K).":L"Downscaled for smooth playback."); } break;
        case ID_CHK_AA: { EnterCriticalSection(&g_cs); g_cfg.aa=!g_cfg.aa; g_aa=g_cfg.aa; LeaveCriticalSection(&g_cs); save_config(); InvalidateRect((HWND)lParam,NULL,TRUE); set_status(g_cfg.aa?L"Antialiasing on (area averaging).":L"Antialiasing off."); } break;
        case ID_CHK_LOOP: { EnterCriticalSection(&g_cs); g_cfg.loop=!g_cfg.loop; LeaveCriticalSection(&g_cs); save_config(); InvalidateRect((HWND)lParam,NULL,TRUE); tray_update(); } break;
        case ID_CHK_SOUND: { EnterCriticalSection(&g_cs); g_cfg.sound=!g_cfg.sound; LeaveCriticalSection(&g_cs); save_config(); InvalidateRect((HWND)lParam,NULL,TRUE); tray_update(); set_status(L"Sound is not implemented in this build."); } break;
        case ID_CHK_AUTOSTART: { EnterCriticalSection(&g_cs); g_cfg.autostart=!g_cfg.autostart; LeaveCriticalSection(&g_cs); save_config(); InvalidateRect((HWND)lParam,NULL,TRUE); set_status(g_cfg.autostart?L"Auto start on: launches hidden at login and plays the saved video.":L"Auto start off."); } break;
        case ID_BTN_APPLY: {
            commit_edit(g_editWidth, ID_EDIT_WIDTH);
            int pos = g_cfg.render_w;
            EnterCriticalSection(&g_cs); g_cfg.render_w=pos; LeaveCriticalSection(&g_cs);
            set_edit_int(g_editWidth,pos); save_config();
            if(InterlockedCompareExchange(&g_running,0,0)!=0){ g_render_w=pos; { WCHAR m[64]; wsprintfW(m,L"Downscale applied: %d px.",pos); set_status(m); } }
            else { WCHAR m[64]; wsprintfW(m,L"Saved %d px. Applies when you press Start.",pos); set_status(m); }
        } break;
        case ID_EDIT_DARK: if(HIWORD(wParam)==0x0200) commit_edit(g_editDark,ID_EDIT_DARK); break;
        case ID_EDIT_SPEED: if(HIWORD(wParam)==0x0200) commit_edit(g_editSpeed,ID_EDIT_SPEED); break;
        case ID_EDIT_WIDTH: if(HIWORD(wParam)==0x0200) commit_edit(g_editWidth,ID_EDIT_WIDTH); break;
        case ID_EDIT_CELL: if(HIWORD(wParam)==0x0200) commit_edit(g_editCell,ID_EDIT_CELL); break;
        case ID_CHK_ASCII: { EnterCriticalSection(&g_cs); g_cfg.ascii=!g_cfg.ascii; g_ascii_en=g_cfg.ascii; LeaveCriticalSection(&g_cs); save_config(); InvalidateRect((HWND)lParam,NULL,TRUE); set_status(g_cfg.ascii?L"ASCII rendering on.":L"Normal video rendering."); } break;
        case ID_CHK_ASCIICOLOR: { EnterCriticalSection(&g_cs); g_cfg.ascii_color=!g_cfg.ascii_color; g_ascii_color=g_cfg.ascii_color; LeaveCriticalSection(&g_cs); save_config(); InvalidateRect((HWND)lParam,NULL,TRUE); } break;
        case ID_CHK_ASCIIFULL: { EnterCriticalSection(&g_cs); g_cfg.ascii_full=!g_cfg.ascii_full; g_ascii_full=g_cfg.ascii_full; LeaveCriticalSection(&g_cs); save_config(); InvalidateRect((HWND)lParam,NULL,TRUE); } break;
        case ID_BTN_ASCIIFONT: { WCHAR fb[64]; EnterCriticalSection(&g_cs); g_cfg.ascii_font=(g_cfg.ascii_font+1)%ASCII_FONT_COUNT; g_ascii_font=g_cfg.ascii_font; LeaveCriticalSection(&g_cs); wsprintfW(fb,L"Font: %s",g_ascii_font_names[g_cfg.ascii_font]); SetWindowTextW(g_fontbtn,fb); InvalidateRect(g_fontbtn,NULL,TRUE); save_config(); } break;
        default: on_tray_cmd(hwnd, LOWORD(wParam)); break;
        }
        return 0;
    case WM_LBUTTONDOWN:
        /* Clicking anywhere in the window background commits typed values. */
        commit_all_edits();
        SetFocus(hwnd);
        return 0;
    case WM_HSCROLL:
        if((HWND)lParam==g_track){
            int pos=(int)SendMessageW(g_track,TBM_GETPOS,0,0); if(pos<0)pos=0; if(pos>100)pos=100;
            g_cfg.darkness=pos; g_darkness=pos; set_edit_int(g_editDark,pos);
        } else if((HWND)lParam==g_strack){
            int pos=(int)SendMessageW(g_strack,TBM_GETPOS,0,0); if(pos<SPEED_MIN)pos=SPEED_MIN; if(pos>SPEED_MAX)pos=SPEED_MAX;
            g_cfg.speed=pos; g_speed=pos; set_edit_int(g_editSpeed,pos);
        } else if((HWND)lParam==g_wtrack){
            int pos=(int)SendMessageW(g_wtrack,TBM_GETPOS,0,0); g_cfg.render_w=pos; set_edit_int(g_editWidth,pos);
        } else if((HWND)lParam==g_celltrack){
            int pos=(int)SendMessageW(g_celltrack,TBM_GETPOS,0,0); if(pos<ASCII_CELL_MIN)pos=ASCII_CELL_MIN; if(pos>ASCII_CELL_MAX)pos=ASCII_CELL_MAX;
            EnterCriticalSection(&g_cs); g_cfg.cell_h=pos; g_ascii_cell=pos; LeaveCriticalSection(&g_cs);
            set_edit_int(g_editCell,pos);
            if(GetKeyState(VK_LBUTTON)>=0) save_config();
        }
        return 0;
    case WM_TRAY:
        if(lParam==WM_RBUTTONUP || lParam==WM_CONTEXTMENU){ POINT pt; GetCursorPos(&pt); SetForegroundWindow(hwnd); tray_update(); TrackPopupMenu(g_tray_menu,TPM_RIGHTBUTTON,pt.x,pt.y,0,hwnd,NULL); PostMessageW(hwnd,WM_NULL,0,0); }
        else if(lParam==WM_LBUTTONDBLCLK){ ShowWindow(hwnd,SW_SHOW); SetForegroundWindow(hwnd); }
        return 0;
    case WM_CLOSE: ShowWindow(hwnd,SW_HIDE); return 0;
    case WM_DESTROY:
        stop_video(); destroy_wall_window(); restore_original_wallpaper(); save_config(); tray_remove(); if(g_tray_menu){ DestroyMenu(g_tray_menu); g_tray_menu=NULL; } PostQuitMessage(0); return 0;
    default: return DefWindowProcW(hwnd,msg,wParam,lParam);
    }
}

int WINAPI WinMain(HINSTANCE hInst,HINSTANCE hPrev,LPSTR lpCmdLine,int nShowCmd){
    (void)hPrev;

    /* Single instance: a second launch just surfaces the running window
     * (unless it is the silent --autostart relaunch, which exits quietly). */
    {
        HANDLE single = CreateMutexW(NULL, FALSE, L"Local\\v0idlwp_single_instance");
        if (single && GetLastError()==ERROR_ALREADY_EXISTS) {
            int boot = (lpCmdLine && strstr(lpCmdLine,"--autostart")!=NULL);
            HWND other = FindWindowW(APP_NAME, NULL);
            if (other && !boot) { ShowWindow(other, SW_SHOW); SetForegroundWindow(other); }
            return 0;
        }
    }

    SetUnhandledExceptionFilter(crash_filter);
    InitializeCriticalSection(&g_cs);
    log_line("=== v0idlwp start (MF-native) ===");
    load_config();
    enable_dpi();
    init_theme();
    register_slider(hInst);
    enable_dark(NULL);
    HMODULE selfMod = GetModuleHandleW(NULL);
    g_icon = (HICON)LoadImageW(selfMod, MAKEINTRESOURCEW(1), IMAGE_ICON,
                               GetSystemMetrics(SM_CXICON), GetSystemMetrics(SM_CYICON), 0);
    HICON iconSmall = (HICON)LoadImageW(selfMod, MAKEINTRESOURCEW(1), IMAGE_ICON,
                                        GetSystemMetrics(SM_CXSMICON), GetSystemMetrics(SM_CYSMICON), 0);
    if(!g_icon) g_icon = LoadIconW(NULL,MAKEINTRESOURCEW(32512));
    if(!iconSmall) iconSmall = g_icon;
    WNDCLASSW wc; ZeroMemory(&wc,sizeof(wc)); wc.lpfnWndProc=WndProc; wc.hInstance=hInst; wc.lpszClassName=APP_NAME; wc.hCursor=LoadCursor(NULL,IDC_ARROW); wc.hbrBackground=g_bgBr; wc.hIcon=g_icon; RegisterClassW(&wc);
    { RECT rc; SetRect(&rc,0,0,S(640),S(560)); AdjustWindowRect(&rc,WS_OVERLAPPED|WS_CAPTION|WS_SYSMENU|WS_MINIMIZEBOX,FALSE);
      g_hwnd=CreateWindowExW(0,APP_NAME,L"v0idlwp - Video Wallpaper",WS_OVERLAPPED|WS_CAPTION|WS_SYSMENU|WS_MINIMIZEBOX,CW_USEDEFAULT,CW_USEDEFAULT,rc.right-rc.left,rc.bottom-rc.top,NULL,NULL,hInst,NULL); }
    if(!g_hwnd){ log_line("CreateWindow failed"); return 1; }
    SendMessageW(g_hwnd, WM_SETICON, ICON_BIG, (LPARAM)g_icon);
    SendMessageW(g_hwnd, WM_SETICON, ICON_SMALL, (LPARAM)iconSmall);
    enable_dark(g_hwnd);
    {   int boot = (lpCmdLine && strstr(lpCmdLine,"--autostart")!=NULL);
        if(boot){
            ShowWindow(g_hwnd,SW_HIDE);
            if(g_cfg.autostart && g_cfg.video_path[0]) show_wallpaper();
            log_line("autostart: running in tray (no window)");
        } else {
            ShowWindow(g_hwnd,nShowCmd); UpdateWindow(g_hwnd);
        }
    }
    MSG msg; while(GetMessageW(&msg,NULL,0,0)>0){ TranslateMessage(&msg); DispatchMessageW(&msg); }
    save_config(); mf_shutdown(); DeleteCriticalSection(&g_cs); log_line("exit"); return (int)msg.wParam;
}
