/******************************************************************************\
# C - cursor                                     #       Maximum Tension       #
################################################################################
#                                                #      -__            __-     #
# Teoman Deniz                                   #  :    :!1!-_    _-!1!:    : #
# maximum-tension.com                            #  ::                      :: #
#                                                #  :!:    : :: : :  :  ::::!: #
# +.....................++.....................+ #   :!:: :!:!1:!:!::1:::!!!:  #
# : C - Maximum Tension :: Create - 2026/12/09 : #   ::!::!!1001010!:!11!!::   #
# :---------------------::---------------------: #   :!1!!11000000000011!!:    #
# : License - GPL-3.0   :: Update - 2026/12/09 : #    ::::!!!1!!1!!!1!!!::     #
# +.....................++.....................+ #       ::::!::!:::!::::      #
\******************************************************************************/

/*
# A SMALL WINDOW IN ITS OWN THREAD: CLICKS GO THROUGH IT, IT IS NEVER ACTIVE,
# IT IS LEFT OUT OF SCREEN CAPTURES (THE OTHER PC SEES ITS OWN MOUSE ALREADY)
# AND ONLY THE ARROW AND THE NAME ARE VISIBLE (A WINDOW REGION). A LOW LEVEL
# MOUSE HOOK SEES EVERY MOVE: THE ONES INWAY PLAYS FOR THE OTHER PC ARE MARKED
# "INJECTED", THE PERSON HERE MOVES THE MOUSE WITHOUT THAT MARK.
*/

/* **************************** [v] INCLUDES [v] **************************** */
#include "inway.h"
/******* """""""""
 * #define _WIN32_WINNT
 * #define WIN32_LEAN_AND_MEAN
 */
#include <windows.h>
/******* """""""""""
 * #define ALTERNATE
 * #define CALLBACK
 * #define ANTIALIASED_QUALITY
 * #define CLIP_DEFAULT_PRECIS
 * #define CP_UTF8
 * #define DEFAULT_CHARSET
 * #define DEFAULT_PITCH
 * #define FW_SEMIBOLD
 * #define HC_ACTION
 * #define HWND_TOPMOST
 * #define LLMHF_INJECTED
 * #define LOGPIXELSX
 * #define LWA_ALPHA
 * #define OUT_DEFAULT_PRECIS
 * #define PS_SOLID
 * #define RGB(r, g, b)
 * #define RGN_OR
 * #define SWP_NOACTIVATE
 * #define SWP_NOSIZE
 * #define SWP_SHOWWINDOW
 * #define TRANSPARENT
 * #define WAIT_OBJECT_0
 * #define WH_MOUSE_LL
 * #define WINAPI
 * #define WM_APP
 * #define WM_CLOSE
 * #define WM_DESTROY
 * #define WM_MOUSEMOVE
 * #define WM_PAINT
 * #define WS_EX_LAYERED
 * #define WS_EX_NOACTIVATE
 * #define WS_EX_TOOLWINDOW
 * #define WS_EX_TOPMOST
 * #define WS_EX_TRANSPARENT
 * #define WS_POPUP
 * typedef	HBRUSH;
 * typedef	HDC;
 * typedef	HFONT;
 * typedef	HGDIOBJ;
 * typedef	HHOOK;
 * typedef	HPEN;
 * typedef	HRGN;
 * typedef	MSG;
 * typedef	MSLLHOOKSTRUCT;
 * typedef	PAINTSTRUCT;
 * typedef	POINT;
 * typedef	RECT;
 * typedef	SIZE;
 * typedef	WNDCLASSW;
 * HDC		BeginPaint(HWND, LPPAINTSTRUCT);
 * LRESULT	CallNextHookEx(HHOOK, int, WPARAM, LPARAM);
 * BOOL		CloseHandle(HANDLE);
 * int		CombineRgn(HRGN, HRGN, HRGN, int);
 * HANDLE	CreateEventW(LPSECURITY_ATTRIBUTES, BOOL, BOOL, LPCWSTR);
 * HFONT	CreateFontW(
 * 	int,
 * 	int,
 * 	int,
 * 	int,
 * 	int,
 * 	DWORD,
 * 	DWORD,
 * 	DWORD,
 * 	DWORD,
 * 	DWORD,
 * 	DWORD,
 * 	DWORD,
 * 	DWORD,
 * 	LPCWSTR
 * );
 * HPEN		CreatePen(int, int, COLORREF);
 * HRGN		CreatePolygonRgn(const POINT *, int, int);
 * HRGN		CreateRoundRectRgn(int, int, int, int, int, int);
 * HBRUSH	CreateSolidBrush(COLORREF);
 * HANDLE	CreateThread(
 * 	LPSECURITY_ATTRIBUTES,
 * 	SIZE_T,
 * 	LPTHREAD_START_ROUTINE,
 * 	LPVOID,
 * 	DWORD,
 * 	LPDWORD
 * );
 * HWND		CreateWindowExW(
 * 	DWORD,
 * 	LPCWSTR,
 * 	LPCWSTR,
 * 	DWORD,
 * 	int,
 * 	int,
 * 	int,
 * 	int,
 * 	HWND,
 * 	HMENU,
 * 	HINSTANCE,
 * 	LPVOID
 * );
 * LRESULT	DefWindowProcW(HWND, UINT, WPARAM, LPARAM);
 * BOOL		DeleteObject(HGDIOBJ);
 * BOOL		DestroyWindow(HWND);
 * LRESULT	DispatchMessageW(const MSG *);
 * BOOL		EndPaint(HWND, const PAINTSTRUCT *);
 * int		FillRect(HDC, const RECT *, HBRUSH);
 * HDC		GetDC(HWND);
 * int		GetDeviceCaps(HDC, int);
 * BOOL		GetMessageW(LPMSG, HWND, UINT, UINT);
 * HMODULE	GetModuleHandleW(LPCWSTR);
 * BOOL		GetTextExtentPoint32W(HDC, LPCWSTR, int, LPSIZE);
 * int		lstrlenW(LPCWSTR);
 * int		MulDiv(int, int, int);
 * int		MultiByteToWideChar(UINT, DWORD, LPCCH, int, LPWSTR, int);
 * BOOL		Polygon(HDC, const POINT *, int);
 * BOOL		PostMessageW(HWND, UINT, WPARAM, LPARAM);
 * void		PostQuitMessage(int);
 * ATOM		RegisterClassW(const WNDCLASSW *);
 * int		ReleaseDC(HWND, HDC);
 * HGDIOBJ	SelectObject(HDC, HGDIOBJ);
 * BOOL		SetEvent(HANDLE);
 * BOOL		SetLayeredWindowAttributes(HWND, COLORREF, BYTE, DWORD);
 * int		SetBkMode(HDC, int);
 * COLORREF	SetTextColor(HDC, COLORREF);
 * BOOL		SetWindowDisplayAffinity(HWND, DWORD);
 * BOOL		SetWindowPos(HWND, HWND, int, int, int, int, UINT);
 * int		SetWindowRgn(HWND, HRGN, BOOL);
 * HHOOK	SetWindowsHookExW(int, HOOKPROC, HINSTANCE, DWORD);
 * BOOL		TextOutW(HDC, int, int, LPCWSTR, int);
 * BOOL		UnhookWindowsHookEx(HHOOK);
 * DWORD	WaitForSingleObject(HANDLE, DWORD);
 */
#include <string.h>
/******* """"""""""
 * #define NULL
 * void	*memset(void *, int, size_t);
 * char	*strstr(const char *, const char *);
 */
#include "cursor.h"
/******* """"""""""
 * void	CURSOR_TAG_START(const char *);
 * void	CURSOR_TAG_STOP(void);
 */
/* **************************** [^] INCLUDES [^] **************************** */

#ifndef WDA_EXCLUDEFROMCAPTURE
#define WDA_EXCLUDEFROMCAPTURE 0X11 /* WINDOWS 10 2004 AND NEWER */
#endif /* !WDA_EXCLUDEFROMCAPTURE */

#define TAG_CLASS L"INWAY_CURSOR_TAG"
#define WM_TAG_MOVE (WM_APP + 1) /* THE OTHER PC MOVED THE MOUSE */
#define TAG_YELLOW RGB(0XF2, 0XC9, 0X4C)
#define TAG_DARK RGB(0X15, 0X18, 0X1E)

/* **************************** [v] GLOBALS [v] ***************************** */
static HANDLE			G__THREAD__ = NULL;
static HANDLE			G__READY__ = NULL;
static HWND				G__WINDOW__ = NULL;
static WCHAR			G__NAME__[64];
static HFONT			G__FONT__ = NULL;
static POINT			G__ARROW__[7]; /* THE ARROW, ITS TIP AT 0, 0 */
static RECT				G__PILL__; /* WHERE THE NAME IS */
static volatile LONG	G__X__ = 0;
static volatile LONG	G__Y__ = 0;
static volatile LONG	G__MOVE_WAITS__ = 0; /* A WM_TAG_MOVE IS ON ITS WAY */
/* **************************** [^] GLOBALS [^] ***************************** */

/* ONLY THE OTHER PC'S MOVES ARE "INJECTED": THE TAG GOES WHERE THEY WENT */
static LRESULT CALLBACK
	MOUSE_HOOK(int CODE, WPARAM WP, LPARAM LP)
{
	const MSLLHOOKSTRUCT	*M = (const MSLLHOOKSTRUCT *)LP;

	if (CODE == HC_ACTION && WP == WM_MOUSEMOVE && (M->flags & LLMHF_INJECTED))
	{
		InterlockedExchange(&G__X__, M->pt.x);
		InterlockedExchange(&G__Y__, M->pt.y);

		if (InterlockedExchange(&G__MOVE_WAITS__, 1) == 0)
			PostMessageW(G__WINDOW__, WM_TAG_MOVE, 0, 0);
	}

	return (CallNextHookEx(NULL, CODE, WP, LP));
}

static void
	PAINT(HWND WINDOW)
{
	PAINTSTRUCT	PS;
	HDC			DC;
	HBRUSH		YELLOW;
	HPEN		PEN;
	HGDIOBJ		OLD_PEN;
	HGDIOBJ		OLD_BRUSH;
	HGDIOBJ		OLD_FONT;
	RECT		ALL;

	DC = BeginPaint(WINDOW, &PS);
	YELLOW = CreateSolidBrush(TAG_YELLOW);
	PEN = CreatePen(PS_SOLID, 1, TAG_DARK);
	ALL = PS.rcPaint;
	FillRect(DC, &ALL, YELLOW);
	OLD_PEN = SelectObject(DC, PEN);
	OLD_BRUSH = SelectObject(DC, YELLOW);
	Polygon(DC, G__ARROW__, 7);
	OLD_FONT = SelectObject(DC, G__FONT__);
	SetBkMode(DC, TRANSPARENT);
	SetTextColor(DC, TAG_DARK);
	TextOutW(
		DC,
		G__PILL__.left + (G__PILL__.bottom - G__PILL__.top) / 2,
		G__PILL__.top + (G__PILL__.bottom - G__PILL__.top) / 8,
		G__NAME__,
		lstrlenW(G__NAME__)
	);
	SelectObject(DC, OLD_FONT);
	SelectObject(DC, OLD_BRUSH);
	SelectObject(DC, OLD_PEN);
	DeleteObject(PEN);
	DeleteObject(YELLOW);
	EndPaint(WINDOW, &PS);
}

static LRESULT CALLBACK
	TAG_PROC(HWND WINDOW, UINT MSG, WPARAM WP, LPARAM LP)
{
	switch (MSG)
	{
		case (WM_TAG_MOVE):
		{
			InterlockedExchange(&G__MOVE_WAITS__, 0);
			SetWindowPos(
				WINDOW,
				HWND_TOPMOST,
				G__X__,
				G__Y__,
				0,
				0,
				SWP_NOSIZE | SWP_NOACTIVATE | SWP_SHOWWINDOW
			);
		}
		return (0);
		case (WM_PAINT):
		{
			PAINT(WINDOW);
		}
		return (0);
		case (WM_CLOSE):
		{
			DestroyWindow(WINDOW);
		}
		return (0);
		case (WM_DESTROY):
		{
			PostQuitMessage(0);
		}
		return (0);
	}

	return (DefWindowProcW(WINDOW, MSG, WP, LP));
}

/*
# SIZES FOR THIS SCREEN'S DPI: THE CLASSIC ARROW, AND A ROUND ENDED LABEL AT
# ITS BOTTOM RIGHT. THE WINDOW IS JUST BIG ENOUGH FOR BOTH; THE REGION CUTS
# AWAY EVERYTHING ELSE.
*/
static HWND
	MAKE_WINDOW(void)
{
	static const POINT	ARROW[7] = {
		{0, 0}, {0, 17}, {4, 13}, {7, 20}, {10, 19}, {7, 12}, {12, 12}
	};
	WNDCLASSW			WC;
	HWND				WINDOW;
	HDC					SCREEN;
	HGDIOBJ				OLD_FONT;
	HRGN				SHAPE;
	HRGN				PILL;
	SIZE				TEXT;
	int					DPI;
	int					I;

	SCREEN = GetDC(NULL);
	DPI = GetDeviceCaps(SCREEN, LOGPIXELSX);

	if (DPI <= 0)
		DPI = 96;

	for (I = 0; I < 7; ++I)
	{
		G__ARROW__[I].x = MulDiv(ARROW[I].x, DPI, 96);
		G__ARROW__[I].y = MulDiv(ARROW[I].y, DPI, 96);
	}

	G__FONT__ = CreateFontW(
		-MulDiv(12, DPI, 96),
		0,
		0,
		0,
		FW_SEMIBOLD,
		0,
		0,
		0,
		DEFAULT_CHARSET,
		OUT_DEFAULT_PRECIS,
		CLIP_DEFAULT_PRECIS,
		ANTIALIASED_QUALITY,
		DEFAULT_PITCH,
		L"Segoe UI"
	);
	OLD_FONT = SelectObject(SCREEN, G__FONT__);
	memset(&TEXT, 0, sizeof(TEXT));
	GetTextExtentPoint32W(SCREEN, G__NAME__, lstrlenW(G__NAME__), &TEXT);
	SelectObject(SCREEN, OLD_FONT);
	ReleaseDC(NULL, SCREEN);
	G__PILL__.left = MulDiv(12, DPI, 96);
	G__PILL__.top = MulDiv(20, DPI, 96);
	G__PILL__.bottom = G__PILL__.top + TEXT.cy + TEXT.cy / 4;
	G__PILL__.right = G__PILL__.left + TEXT.cx +
		(G__PILL__.bottom - G__PILL__.top);
	memset(&WC, 0, sizeof(WC));
	WC.lpfnWndProc = TAG_PROC;
	WC.hInstance = GetModuleHandleW(NULL);
	WC.lpszClassName = TAG_CLASS;
	RegisterClassW(&WC);
	WINDOW = CreateWindowExW(
		WS_EX_LAYERED |
		WS_EX_TRANSPARENT |
		WS_EX_TOPMOST |
		WS_EX_TOOLWINDOW |
		WS_EX_NOACTIVATE,
		TAG_CLASS,
		L"",
		WS_POPUP,
		0,
		0,
		G__PILL__.right + 1,
		G__PILL__.bottom + 1,
		NULL,
		NULL,
		GetModuleHandleW(NULL),
		NULL
	);

	if (!WINDOW)
		return (NULL);

	SetLayeredWindowAttributes(WINDOW, 0, 235, LWA_ALPHA);
	SetWindowDisplayAffinity(WINDOW, WDA_EXCLUDEFROMCAPTURE);
	SHAPE = CreatePolygonRgn(G__ARROW__, 7, ALTERNATE);
	PILL = CreateRoundRectRgn(
		G__PILL__.left,
		G__PILL__.top,
		G__PILL__.right + 1,
		G__PILL__.bottom + 1,
		G__PILL__.bottom - G__PILL__.top,
		G__PILL__.bottom - G__PILL__.top
	);
	CombineRgn(SHAPE, SHAPE, PILL, RGN_OR);
	DeleteObject(PILL);
	SetWindowRgn(WINDOW, SHAPE, FALSE); /* THE WINDOW OWNS SHAPE NOW */
	return (WINDOW);
}

static DWORD WINAPI
	TAG_THREAD(LPVOID PARAMETER)
{
	HHOOK	HOOK;
	MSG		M;

	(void)PARAMETER;
	G__WINDOW__ = MAKE_WINDOW();
	HOOK = NULL;

	if (G__WINDOW__)
		HOOK = SetWindowsHookExW(
			WH_MOUSE_LL,
			MOUSE_HOOK,
			GetModuleHandleW(NULL),
			0
		);

	SetEvent(G__READY__);

	if (G__WINDOW__)
	{
		while (GetMessageW(&M, NULL, 0, 0) > 0)
			DispatchMessageW(&M);
	}

	if (HOOK)
		UnhookWindowsHookEx(HOOK);

	if (G__FONT__)
		DeleteObject(G__FONT__);

	G__FONT__ = NULL;
	G__WINDOW__ = NULL;
	return (0);
}

void
	CURSOR_TAG_START(const char *WHO)
{
	const char	*NAME;

	if (G__THREAD__)
		return ;

	/* "2.253 - LAPTOP-D746JUV9": THE NAME SAYS MORE THAN THE ADDRESS */
	NAME = strstr(WHO, " - ");

	if (NAME)
		NAME = NAME + 3;
	else
		NAME = WHO;

	G__NAME__[0] = L'\0';
	MultiByteToWideChar(CP_UTF8, 0, NAME, -1, G__NAME__, 63);
	G__NAME__[63] = L'\0';
	G__READY__ = CreateEventW(NULL, TRUE, FALSE, NULL);

	if (!G__READY__)
		return ;

	G__THREAD__ = CreateThread(NULL, 0, TAG_THREAD, NULL, 0, NULL);

	if (G__THREAD__)
		WaitForSingleObject(G__READY__, 3000);
	else
	{
		CloseHandle(G__READY__);
		G__READY__ = NULL;
	}
}

void
	CURSOR_TAG_STOP(void)
{
	if (!G__THREAD__)
		return ;

	if (G__WINDOW__)
		PostMessageW(G__WINDOW__, WM_CLOSE, 0, 0);

	/* STILL BUSY AFTER 3 SECONDS: ITS EVENT STAYS, THE THREAD MAY SET IT */
	if (WaitForSingleObject(G__THREAD__, 3000) != WAIT_OBJECT_0)
		return ;

	CloseHandle(G__THREAD__);
	CloseHandle(G__READY__);
	G__THREAD__ = NULL;
	G__READY__ = NULL;
}
