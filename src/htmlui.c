/******************************************************************************\
# C - htmlui                                     #       Maximum Tension       #
################################################################################
#                                                #      -__            __-     #
# Teoman Deniz                                   #  :    :!1!-_    _-!1!:    : #
# maximum-tension.com                            #  ::                      :: #
#                                                #  :!:    : :: : :  :  ::::!: #
# +.....................++.....................+ #   :!:: :!:!1:!:!::1:::!!!:  #
# : C - Maximum Tension :: Create - 2026/11/17 : #   ::!::!!1001010!:!11!!::   #
# :---------------------::---------------------: #   :!1!!11000000000011!!:    #
# : License - GPL-3.0   :: Update - 2026/12/09 : #    ::::!!!1!!1!!!1!!!::     #
# +.....................++.....................+ #       ::::!::!:::!::::      #
\******************************************************************************/

/*
# SHOWHTMLDIALOG() WRAPPERS FOR THE ACCEPT WINDOW AND THE SESSION BANNER. EACH
# DIALOG RUNS IN ITS OWN THREAD, SO THE CALLER CAN KEEP WATCHING THE SOCKET AND
# CLOSE THE DIALOG WHEN THE OTHER SIDE GIVES UP.
*/

/* **************************** [v] INCLUDES [v] **************************** */
#include "inway.h"
/******* """""""""
 * #define _WIN32_WINNT
 * #define COBJMACROS
 * #define INWAY_ASK_SECONDS
 * #define WIN32_LEAN_AND_MEAN
 */
#include <winsock2.h>
/******* """"""""""""
 * #define FD_SET(fd, set)
 * #define FD_ZERO(set)
 * #define INVALID_SOCKET
 * #define MSG_PEEK
 * #define SD_BOTH
 * typedef	fd_set;
 * typedef	SOCKET;
 * int		recv(SOCKET, char *, int, int);
 * int		select(int, fd_set *, fd_set *, fd_set *, const TIMEVAL *);
 * int		shutdown(SOCKET, int);
 */
#include <windows.h>
/******* """""""""""
 * #define CALLBACK
 * #define CREATE_ALWAYS
 * #define E_FAIL
 * #define FAILED(hr)
 * #define FALSE
 * #define FILE_ATTRIBUTE_TEMPORARY
 * #define FLASHW_ALL
 * #define FLASHW_TIMERNOFG
 * #define GENERIC_WRITE
 * #define HWND_TOPMOST
 * #define ICON_BIG
 * #define ICON_SMALL
 * #define IDYES
 * #define IMAGE_ICON
 * #define InterlockedExchange
 * #define INVALID_HANDLE_VALUE
 * #define LR_SHARED
 * #define MAKEINTRESOURCEW(i)
 * #define MAX_PATH
 * #define MB_ICONQUESTION
 * #define MB_SETFOREGROUND
 * #define MB_TOPMOST
 * #define MB_YESNO
 * #define SM_CXICON
 * #define SM_CXSMICON
 * #define SM_CYICON
 * #define SM_CYSMICON
 * #define STDAPICALLTYPE
 * #define SUCCEEDED(hr)
 * #define SWP_NOACTIVATE
 * #define SWP_NOMOVE
 * #define SWP_NOSIZE
 * #define SWP_SHOWWINDOW
 * #define TRUE
 * #define WAIT_OBJECT_0
 * #define WAIT_TIMEOUT
 * #define WINAPI
 * #define WM_CLOSE
 * #define WM_SETICON
 * typedef	BOOL;
 * typedef	DWORD;
 * typedef	FLASHWINFO;
 * typedef	HANDLE;
 * typedef	HGLOBAL;
 * typedef	HICON;
 * typedef	HMODULE;
 * typedef	HRESULT;
 * typedef	HRSRC;
 * typedef	HWND;
 * typedef	LONG;
 * typedef	LPARAM;
 * typedef	LPVOID;
 * typedef	WCHAR;
 * BOOL		CloseHandle(HANDLE);
 * HANDLE	CreateFileW(
 * 	LPCWSTR,
 * 	DWORD,
 * 	DWORD,
 * 	LPSECURITY_ATTRIBUTES,
 * 	DWORD,
 * 	DWORD,
 * 	HANDLE
 * );
 * HANDLE	CreateThread(
 * 	LPSECURITY_ATTRIBUTES,
 * 	SIZE_T,
 * 	LPTHREAD_START_ROUTINE,
 * 	LPVOID,
 * 	DWORD,
 * 	LPDWORD
 * );
 * BOOL		DeleteFileW(LPCWSTR);
 * BOOL		EnumThreadWindows(DWORD, WNDENUMPROC, LPARAM);
 * HRSRC	FindResourceW(HMODULE, LPCWSTR, LPCWSTR);
 * BOOL		FlashWindowEx(PFLASHWINFO);
 * BOOL		FreeLibrary(HMODULE);
 * int		GetClassNameW(HWND, LPWSTR, int);
 * DWORD	GetCurrentThreadId(void);
 * HWND		GetForegroundWindow(void);
 * DWORD	GetModuleFileNameW(HMODULE, LPWSTR, DWORD);
 * HMODULE	GetModuleHandleW(LPCWSTR);
 * FARPROC	GetProcAddress(HMODULE, LPCSTR);
 * int		GetSystemMetrics(int);
 * DWORD	GetTempPathW(DWORD, LPWSTR);
 * DWORD	GetTickCount(void);
 * BOOL		IsWindow(HWND);
 * HANDLE	LoadImageW(HINSTANCE, LPCWSTR, UINT, int, int, UINT);
 * HMODULE	LoadLibraryW(LPCWSTR);
 * HGLOBAL	LoadResource(HMODULE, HRSRC);
 * LPVOID	LockResource(HGLOBAL);
 * int		lstrcmpW(LPCWSTR, LPCWSTR);
 * LPWSTR	lstrcpynW(LPWSTR, LPCWSTR, int);
 * BOOL		MessageBeep(UINT);
 * int		MessageBoxW(HWND, LPCWSTR, LPCWSTR, UINT);
 * BOOL		PostMessageW(HWND, UINT, WPARAM, LPARAM);
 * BOOL		SetForegroundWindow(HWND);
 * BOOL		SetWindowPos(HWND, HWND, int, int, int, int, UINT);
 * DWORD	SizeofResource(HMODULE, HRSRC);
 * DWORD	WaitForSingleObject(HANDLE, DWORD);
 * BOOL		WriteFile(HANDLE, LPCVOID, DWORD, LPDWORD, LPOVERLAPPED);
 */
#include <ole2.h>
/******* """"""""
 * #define IMoniker_Release(This)
 * enum VARENUM;
 * typedef	IMoniker;
 * typedef	VARIANT;
 * HRESULT	OleInitialize(LPVOID);
 * void		OleUninitialize(void);
 * BSTR		SysAllocString(const OLECHAR *);
 * HRESULT	VariantClear(VARIANTARG *);
 * void		VariantInit(VARIANTARG *);
 */
#include <stdio.h>
/******* """""""""
 * int	swprintf(wchar_t *, size_t, const wchar_t *, ...);
 */
#include <stdlib.h>
/******* """"""""""
 * void	free(void *);
 */
#include <string.h>
/******* """"""""""
 * #define NULL
 * typedef	size_t;
 * void		*memset(void *, int, size_t);
 */
#include <time.h>
/******* """"""""
 * struct timeval;
 */
#include "text.h"
/******* """"""""
 * struct S_TEXT;
 * void		TEXT_ADD(struct S_TEXT *, const char *);
 * void		TEXT_ADDF(struct S_TEXT *, const char *, ...);
 * void		TEXT_FREE(struct S_TEXT *);
 * WCHAR	*UTF8_TO_WIDE(const char *);
 */
#include "lang.h"
/******* """"""""
 * enum E_STR;
 * const char	*LANG(enum E_STR);
 */
#include "net.h"
/******* """""""
 * int	SESSION_ACTIVE(void);
 */
#include "htmlui.h"
/******* """"""""""
 * int	HTMLUI_ASK(SOCKET, const char *, const char *);
 * void	HTMLUI_BANNER_HIDE(void);
 * void	HTMLUI_BANNER_SHOW(const char *, SOCKET);
 * int	HTMLUI_NOTICE(const char *);
 */
#include "host.h"
/******* """"""""
 * volatile LONG	G_RUNNING;
 */
#include "cursor.h"
/******* """"""""""
 * void	CURSOR_TAG_START(const char *);
 * void	CURSOR_TAG_STOP(void);
 */
/* **************************** [^] INCLUDES [^] **************************** */

/* SHOWHTMLDIALOG() FROM MSHTML.DLL, LOADED WHEN NEEDED */
typedef HRESULT	(STDAPICALLTYPE *T_SHOW_HTML_DIALOG)(
	HWND PARENT,
	IMoniker *MONIKER,
	VARIANT *ARGUMENTS,
	WCHAR *OPTIONS,
	VARIANT *RESULT
);

struct	S_DIALOG
{
	const WCHAR	*PAGE; /* RESOURCE NAME, L"ACCEPT.HTM" */
	WCHAR		*ARGS; /* WINDOW.DIALOGARGUMENTS */
	const WCHAR	*OPTIONS; /* SIZE AND LOOK OF THE WINDOW */
	WCHAR		RESULT[32]; /* WINDOW.RETURNVALUE */
	HRESULT		HR;
	HANDLE		THREAD;
	DWORD		THREAD_ID;
};

static struct S_DIALOG	G__BANNER__;
static SOCKET			G__BANNER_SOCKET__ = INVALID_SOCKET;
static volatile LONG	G__BANNER_CLOSING__ = 0;

/* .,,,,. #==========================================================# .,,,,. */
/*  \\//  |                     RUNNING A DIALOG                     |  \\//  */
/*   \/   #==========================================================#   \/   */
/*
# THE PAGE IS TAKEN FROM INWAY'S OWN MEMORY AND OPENED FROM A SHORT LIVED
# FILE IN %TMP%. "RES://" WOULD READ THE EXE FILE FROM THE DISK INSTEAD, AND
# AN EXE PACKED WITH UPX HAS ITS RESOURCES COMPRESSED THERE. RETURNS 0 WHEN
# IT DID NOT WORK; THE CALLER THEN TRIES "RES://".
*/
static int
	PAGE_FILE(const WCHAR *PAGE, WCHAR *PATH)
{
	HRSRC	RESOURCE;
	HGLOBAL	DATA;
	HANDLE	FILE_HANDLE;
	WCHAR	DIR[MAX_PATH];
	DWORD	SIZE;
	DWORD	DONE;
	DWORD	LEN;
	int		OK;

	RESOURCE = FindResourceW(NULL, PAGE, MAKEINTRESOURCEW(23)); /* RT_HTML */

	if (RESOURCE)
		DATA = LoadResource(NULL, RESOURCE);
	else
		DATA = NULL;

	if (RESOURCE)
		SIZE = SizeofResource(NULL, RESOURCE);
	else
		SIZE = 0;

	if (!DATA || !SIZE)
		return (0);

	LEN = GetTempPathW(MAX_PATH - 64, DIR);

	if (!LEN || LEN >= MAX_PATH - 64)
		return (0);

	swprintf(
		PATH,
		MAX_PATH,
		L"%lsINWAY-%lu-%ls",
		DIR,
		(unsigned long)GetCurrentThreadId(),
		PAGE
	);
	FILE_HANDLE = CreateFileW(
		PATH,
		GENERIC_WRITE,
		0,
		NULL,
		CREATE_ALWAYS,
		FILE_ATTRIBUTE_TEMPORARY,
		NULL
	);

	if (FILE_HANDLE == INVALID_HANDLE_VALUE)
		return (0);

	OK = WriteFile(FILE_HANDLE, LockResource(DATA), SIZE, &DONE, NULL) &&
		DONE == SIZE;
	CloseHandle(FILE_HANDLE);

	if (!OK)
		DeleteFileW(PATH);

	return (OK);
}

/* "res://C:\Program%20Files\INWAY\INWAY.exe/ACCEPT.HTM" */
static void
	PAGE_URL(const WCHAR *PAGE, WCHAR *V_OUT, size_t CAP)
{
	WCHAR	EXE[MAX_PATH];
	WCHAR	*P;
	size_t	N;

	GetModuleFileNameW(NULL, EXE, MAX_PATH);
	N = (size_t)swprintf(V_OUT, CAP, L"res://");

	for (P = EXE; *P && N + 4 < CAP; ++P)
	{
		if (*P == L' ' || *P == L'#' || *P == L'%')
			N += (size_t)swprintf(V_OUT + N, CAP - N, L"%%%02X", (unsigned)*P);
		else
			V_OUT[N++] = *P;
	}

	swprintf(V_OUT + N, CAP - N, L"/%ls", PAGE);
}

static DWORD WINAPI
	DIALOG_THREAD(LPVOID PARAMETER)
{
	struct S_DIALOG		*D;
	HMODULE				MSHTML;
	T_SHOW_HTML_DIALOG	SHOW;
	IMoniker			*MONIKER;
	VARIANT				V_IN;
	VARIANT				V_OUT;
	WCHAR				URL[MAX_PATH * 3 + 64];
	WCHAR				FILE_PATH[MAX_PATH];
	int					HAVE_FILE;

	D = (struct S_DIALOG *)PARAMETER;
	D->HR = E_FAIL;
	MONIKER = NULL;
	OleInitialize(NULL);
	MSHTML = LoadLibraryW(L"mshtml.dll");
	SHOW = NULL;

	if (MSHTML)
		SHOW = (T_SHOW_HTML_DIALOG)(void *)GetProcAddress(
			MSHTML,
			"ShowHTMLDialog"
		);

	HAVE_FILE = PAGE_FILE(D->PAGE, FILE_PATH);

	if (HAVE_FILE)
		lstrcpynW(URL, FILE_PATH, MAX_PATH);
	else
		PAGE_URL(D->PAGE, URL, sizeof(URL) / sizeof(URL[0]));

	if (SHOW && SUCCEEDED(CreateURLMoniker(NULL, URL, &MONIKER)))
	{
		VariantInit(&V_IN);
		VariantInit(&V_OUT);
		V_IN.vt = VT_BSTR;
		V_IN.bstrVal = SysAllocString(D->ARGS);
		D->HR = SHOW(NULL, MONIKER, &V_IN, (WCHAR *)D->OPTIONS, &V_OUT);

		if (SUCCEEDED(D->HR) && V_OUT.vt == VT_BSTR && V_OUT.bstrVal)
			lstrcpynW(D->RESULT, V_OUT.bstrVal, 32);

		VariantClear(&V_IN);
		VariantClear(&V_OUT);
		IMoniker_Release(MONIKER);
	}

	if (HAVE_FILE)
		DeleteFileW(FILE_PATH);

	if (MSHTML)
		FreeLibrary(MSHTML);

	OleUninitialize();
	return (0);
}

static BOOL CALLBACK
	FIND_PROC(HWND WINDOW, LPARAM PARAMETER)
{
	WCHAR	CLASS[64];

	if (
		GetClassNameW(WINDOW, CLASS, 64) &&
		lstrcmpW(CLASS, L"Internet Explorer_TridentDlgFrame") == 0
	)
	{
		*(HWND *)PARAMETER = WINDOW;
		return (FALSE);
	}

	return (TRUE);
}

/* THE DIALOG'S WINDOW, OR NULL WHEN IT IS NOT ON THE SCREEN (YET) */
static HWND
	DIALOG_WINDOW(const struct S_DIALOG *D)
{
	HWND	FOUND;

	FOUND = NULL;

	if (D->THREAD_ID)
		EnumThreadWindows(D->THREAD_ID, FIND_PROC, (LPARAM)&FOUND);

	return (FOUND);
}

/* THE INWAY ICON IN THE TITLE AND THE TASKBAR, NOT MSHTML'S PLAIN PAGE */
static void
	SET_ICON(HWND WINDOW)
{
	HICON	BIG;
	HICON	SMALL;

	BIG = (HICON)LoadImageW(
		GetModuleHandleW(NULL),
		MAKEINTRESOURCEW(1),
		IMAGE_ICON,
		GetSystemMetrics(SM_CXICON),
		GetSystemMetrics(SM_CYICON),
		LR_SHARED
	);
	SMALL = (HICON)LoadImageW(
		GetModuleHandleW(NULL),
		MAKEINTRESOURCEW(1),
		IMAGE_ICON,
		GetSystemMetrics(SM_CXSMICON),
		GetSystemMetrics(SM_CYSMICON),
		LR_SHARED
	);

	if (BIG)
		PostMessageW(WINDOW, WM_SETICON, ICON_BIG, (LPARAM)BIG);

	if (SMALL)
		PostMessageW(WINDOW, WM_SETICON, ICON_SMALL, (LPARAM)SMALL);
}

/* 1 WHEN THE OTHER SIDE CLOSED THE CONNECTION WHILE WE WAIT */
int
	HTMLUI_PEER_GONE(SOCKET S)
{
	fd_set			READ;
	struct timeval	TV;
	char			PEEK;

	FD_ZERO(&READ);
	FD_SET(S, &READ);
	TV.tv_sec = 0;
	TV.tv_usec = 0;

	if (select(0, &READ, NULL, NULL, &TV) == 1)
		return (recv(S, &PEEK, 1, MSG_PEEK) <= 0);

	return (0);
}
/*   /\   #==========================================================#   /\   */
/*  //\\  |                     RUNNING A DIALOG                     |  //\\  */
/* '""""' #==========================================================# '""""' */

/* .,,,,. #==========================================================# .,,,,. */
/*  \\//  |                      ACCEPT WINDOW                       |  \\//  */
/*   \/   #==========================================================#   \/   */
static int
	ASK_FALLBACK(const char *TITLE, const char *BODY)
{
	struct S_TEXT	T = {0};
	WCHAR			*TEXT;
	int				ANSWER;

	TEXT_ADD(&T, TITLE);
	TEXT_ADD(&T, "\n\n");
	TEXT_ADD(&T, BODY);
	TEXT = UTF8_TO_WIDE(T.DATA);
	ANSWER = MessageBoxW(
		NULL,
		TEXT,
		L"INWAY",
		MB_YESNO | MB_ICONQUESTION | MB_TOPMOST | MB_SETFOREGROUND
	);
	free(TEXT);
	TEXT_FREE(&T);
	return (ANSWER == IDYES);
}

int
	HTMLUI_ASK(SOCKET S, const char *WHO, const char *TO)
{
	struct S_DIALOG	D;
	struct S_TEXT	ARGS = {0};
	struct S_TEXT	TITLE = {0};
	const char		*BODY;
	int				ANSWER;
	FLASHWINFO		FLASH;
	DWORD			START;
	HWND			WINDOW;
	int				SHOWN;
	int				GONE;

	memset(&D, 0, sizeof(D));

	/*
	# THE PAGE PUTS THE NAME IN BOLD WHERE THE TITLE SAYS %s. "THROUGH THIS
	# PC" HAS TWO NAMES, SO THAT TITLE COMES WRITTEN OUT ALREADY.
	*/
	if (TO)
		TEXT_ADDF(&TITLE, LANG(STR_H_RELAY_TITLE), WHO, TO);
	else
		TEXT_ADDF(&TITLE, LANG(STR_H_TITLE), WHO);

	if (TO)
		BODY = LANG(STR_H_RELAY_TEXT);
	else
		BODY = LANG(STR_H_TEXT);

	TEXT_ADDF(
		&ARGS,
		"%s\n%s\n%s\n%s\n%s\n%s\n%d",
		WHO,
		TO ? TITLE.DATA : LANG(STR_H_TITLE),
		BODY,
		LANG(STR_H_ACCEPT),
		LANG(STR_H_CANCEL),
		LANG(STR_H_COUNTDOWN),
		INWAY_ASK_SECONDS
	);
	D.ARGS = UTF8_TO_WIDE(ARGS.DATA);
	TEXT_FREE(&ARGS);
	D.PAGE = L"ACCEPT.HTM";
	D.OPTIONS = L"dialogWidth:480px;dialogHeight:236px;center:yes;"
		L"resizable:no;scroll:no;status:no;help:no;";
	MessageBeep(MB_ICONQUESTION);
	START = GetTickCount();
	SHOWN = 0;
	GONE = 0;
	D.THREAD = CreateThread(
		NULL,
		0,
		DIALOG_THREAD,
		&D,
		0,
		&D.THREAD_ID
	);

	while (D.THREAD && WaitForSingleObject(D.THREAD, 250) == WAIT_TIMEOUT)
	{
		WINDOW = DIALOG_WINDOW(&D);

		if (WINDOW && !SHOWN)
		{
			SET_ICON(WINDOW);
			SetWindowPos(
				WINDOW,
				HWND_TOPMOST,
				0,
				0,
				0,
				0,
				SWP_NOMOVE | SWP_NOSIZE | SWP_SHOWWINDOW
			);
			SetForegroundWindow(WINDOW);
			memset(&FLASH, 0, sizeof(FLASH));
			FLASH.cbSize = sizeof(FLASH);
			FLASH.hwnd = WINDOW;
			FLASH.dwFlags = FLASHW_ALL | FLASHW_TIMERNOFG;
			FlashWindowEx(&FLASH);
			SHOWN = 1;
		}

		if (!GONE && S != INVALID_SOCKET && HTMLUI_PEER_GONE(S))
			GONE = 1;

		if (
			WINDOW &&
			(
				GONE ||
				GetTickCount() - START > (DWORD)(INWAY_ASK_SECONDS + 5) * 1000
			)
		)
			PostMessageW(WINDOW, WM_CLOSE, 0, 0);
	}

	if (D.THREAD)
		CloseHandle(D.THREAD);

	free(D.ARGS);

	if (GONE)
	{
		TEXT_FREE(&TITLE);
		return (-1);
	}

	if (!D.THREAD || FAILED(D.HR))
	{
		ANSWER = ASK_FALLBACK(TITLE.DATA, BODY); /* NO MSHTML */
		TEXT_FREE(&TITLE);
		return (ANSWER);
	}

	TEXT_FREE(&TITLE);
	return (lstrcmpW(D.RESULT, L"accept") == 0);
}
/*   /\   #==========================================================#   /\   */
/*  //\\  |                      ACCEPT WINDOW                       |  //\\  */
/* '""""' #==========================================================# '""""' */

/* .,,,,. #==========================================================# .,,,,. */
/*  \\//  |                      SESSION BANNER                      |  \\//  */
/*   \/   #==========================================================#   \/   */
static DWORD WINAPI
	BANNER_THREAD(LPVOID PARAMETER)
{
	(void)PARAMETER;
	DIALOG_THREAD(&G__BANNER__);

	/* DISCONNECT WAS CLICKED: END THE SESSION */
	if (!G__BANNER_CLOSING__ && lstrcmpW(G__BANNER__.RESULT, L"stop") == 0)
	{
		InterlockedExchange(&G_RUNNING, 0);
		shutdown(G__BANNER_SOCKET__, SD_BOTH);
	}

	return (0);
}

void
	HTMLUI_BANNER_SHOW(const char *WHO, SOCKET S)
{
	struct S_TEXT	ARGS = {0};
	HWND			PREVIOUS;
	HWND			WINDOW;
	int				I;

	HTMLUI_BANNER_HIDE();
	PREVIOUS = GetForegroundWindow();
	memset(&G__BANNER__, 0, sizeof(G__BANNER__));
	TEXT_ADDF(
		&ARGS,
		"%s\n%s\n%s",
		WHO,
		LANG(STR_STATUS_CONTROLLING),
		LANG(STR_H_DISCONNECT)
	);
	G__BANNER__.ARGS = UTF8_TO_WIDE(ARGS.DATA);
	TEXT_FREE(&ARGS);
	G__BANNER__.PAGE = L"BANNER.HTM";
	G__BANNER__.OPTIONS = L"dialogWidth:420px;dialogHeight:74px;center:no;"
		L"resizable:no;scroll:no;status:no;help:no;";
	G__BANNER_SOCKET__ = S;
	InterlockedExchange(&G__BANNER_CLOSING__, 0);
	G__BANNER__.THREAD = CreateThread(
		NULL,
		0,
		BANNER_THREAD,
		NULL,
		0,
		&G__BANNER__.THREAD_ID
	);

	if (!G__BANNER__.THREAD)
		return ;

	/* ON TOP OF EVERYTHING, BUT GIVE THE KEYBOARD BACK TO THE OLD WINDOW */
	for (I = 0; I < 60; ++I)
	{
		WINDOW = DIALOG_WINDOW(&G__BANNER__);

		if (WINDOW)
		{
			SET_ICON(WINDOW);
			SetWindowPos(
				WINDOW,
				HWND_TOPMOST,
				0,
				0,
				0,
				0,
				SWP_NOMOVE | SWP_NOSIZE | SWP_NOACTIVATE
			);

			if (PREVIOUS && IsWindow(PREVIOUS))
				SetForegroundWindow(PREVIOUS);

			break ;
		}

		if (WaitForSingleObject(G__BANNER__.THREAD, 50) == WAIT_OBJECT_0)
			break ;
	}
}

void
	HTMLUI_BANNER_HIDE(void)
{
	HWND	WINDOW;
	int		I;

	if (!G__BANNER__.THREAD)
		return ;

	InterlockedExchange(&G__BANNER_CLOSING__, 1);

	for (I = 0; I < 50; ++I)
	{
		WINDOW = DIALOG_WINDOW(&G__BANNER__);

		if (WINDOW)
			PostMessageW(WINDOW, WM_CLOSE, 0, 0);

		if (WaitForSingleObject(G__BANNER__.THREAD, 100) == WAIT_OBJECT_0)
			break ;
	}

	if (WaitForSingleObject(G__BANNER__.THREAD, 0) != WAIT_OBJECT_0)
		return ; /* STILL BUSY: LEAVE ITS MEMORY ALONE */

	CloseHandle(G__BANNER__.THREAD);
	free(G__BANNER__.ARGS);
	memset(&G__BANNER__, 0, sizeof(G__BANNER__));
	G__BANNER_SOCKET__ = INVALID_SOCKET;
}

/*
# "INWAY.EXE -NOTICE 2.253": THE FULL SERVER STARTS THIS AS THE PERSON SIGNED
# IN, TO SHOW THE SAME BANNER WITH THAT PERSON'S RIGHTS. THE SERVER CLOSES IT
# WHEN THE SESSION ENDS; IT ALSO CLOSES ITSELF WHEN NOBODY IS CONNECTED ANY
# MORE. 1 = DISCONNECT WAS CLICKED.
*/
int
	HTMLUI_NOTICE(const char *WHO)
{
	int	STOPPED;
	int	QUIET;

	HTMLUI_BANNER_SHOW(WHO, INVALID_SOCKET);

	if (!G__BANNER__.THREAD)
		return (0);

	CURSOR_TAG_START(WHO); /* THE OTHER PC'S MOUSE, WITH ITS NAME */
	QUIET = 0;

	while (WaitForSingleObject(G__BANNER__.THREAD, 2000) == WAIT_TIMEOUT)
	{
		if (SESSION_ACTIVE())
			QUIET = 0;
		else
			QUIET = QUIET + 1;

		if (QUIET >= 2)
		{
			CURSOR_TAG_STOP();
			HTMLUI_BANNER_HIDE();
			return (0);
		}
	}

	STOPPED = !G__BANNER_CLOSING__ &&
		lstrcmpW(G__BANNER__.RESULT, L"stop") == 0;
	CURSOR_TAG_STOP();
	HTMLUI_BANNER_HIDE();
	return (STOPPED);
}
/*   /\   #==========================================================#   /\   */
/*  //\\  |                      SESSION BANNER                      |  //\\  */
/* '""""' #==========================================================# '""""' */
