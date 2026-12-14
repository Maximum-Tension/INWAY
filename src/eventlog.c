/******************************************************************************\
# C - eventlog                                   #       Maximum Tension       #
################################################################################
#                                                #      -__            __-     #
# Teoman Deniz                                   #  :    :!1!-_    _-!1!:    : #
# maximum-tension.com                            #  ::                      :: #
#                                                #  :!:    : :: : :  :  ::::!: #
# +.....................++.....................+ #   :!:: :!:!1:!:!::1:::!!!:  #
# : C - Maximum Tension :: Create - 2026/12/14 : #   ::!::!!1001010!:!11!!::   #
# :---------------------::---------------------: #   :!1!!11000000000011!!:    #
# : License - GPL-3.0   :: Update - 2026/12/14 : #    ::::!!!1!!1!!!1!!!::     #
# +.....................++.....................+ #       ::::!::!:::!::::      #
\******************************************************************************/

/*
# EVENT VIEWER OPENS THE FILE WITH THE WORDS OF THE EVENTS AND WINDOWS KEEPS IT
# OPEN FOR A WHILE. IF THAT FILE WAS INWAY.EXE, AN UPDATE COULD NOT REPLACE IT.
# SO THE WORDS COME FROM A COPY, "INWAY-EVENTS.DLL" NEXT TO IT, WHICH NOTHING
# ELSE NEEDS: WHEN THE COPY IS IN USE IT STAYS AS IT IS.
*/

/* **************************** [v] INCLUDES [v] **************************** */
#include "inway.h"
/******* """""""""
 * #define _WIN32_WINNT
 * #define INWAY_WHO
 * #define WIN32_LEAN_AND_MEAN
 */
#include <windows.h>
/******* """""""""""
 * #define CP_UTF8
 * #define ERROR_SUCCESS
 * #define EVENTLOG_ERROR_TYPE
 * #define EVENTLOG_INFORMATION_TYPE
 * #define EVENTLOG_WARNING_TYPE
 * #define HKEY_LOCAL_MACHINE
 * #define INVALID_FILE_ATTRIBUTES
 * #define KEY_SET_VALUE
 * #define MAX_PATH
 * #define MOVEFILE_DELAY_UNTIL_REBOOT
 * #define REG_DWORD
 * #define REG_EXPAND_SZ
 * typedef	BYTE;
 * typedef	DWORD;
 * typedef	HANDLE;
 * typedef	HKEY;
 * typedef	WCHAR;
 * typedef	WORD;
 * BOOL		CopyFileW(LPCWSTR, LPCWSTR, BOOL);
 * BOOL		DeleteFileW(LPCWSTR);
 * BOOL		DeregisterEventSource(HANDLE);
 * DWORD	GetFileAttributesW(LPCWSTR);
 * PVOID	InterlockedCompareExchangePointer(PVOID volatile *, PVOID, PVOID);
 * LPWSTR	lstrcatW(LPWSTR, LPCWSTR);
 * LPWSTR	lstrcpynW(LPWSTR, LPCWSTR, int);
 * int		lstrlenW(LPCWSTR);
 * int		MultiByteToWideChar(UINT, DWORD, LPCCH, int, LPWSTR, int);
 * BOOL		MoveFileExW(LPCWSTR, LPCWSTR, DWORD);
 * LONG		RegCloseKey(HKEY);
 * LONG		RegCreateKeyExW(
 * 	HKEY,
 * 	LPCWSTR,
 * 	DWORD,
 * 	LPWSTR,
 * 	DWORD,
 * 	REGSAM,
 * 	LPSECURITY_ATTRIBUTES,
 * 	PHKEY,
 * 	LPDWORD
 * );
 * LONG		RegDeleteKeyW(HKEY, LPCWSTR);
 * HANDLE	RegisterEventSourceW(LPCWSTR, LPCWSTR);
 * LONG		RegSetValueExW(HKEY, LPCWSTR, DWORD, DWORD, const BYTE *, DWORD);
 * BOOL		ReportEventW(
 * 	HANDLE,
 * 	WORD,
 * 	WORD,
 * 	DWORD,
 * 	PSID,
 * 	WORD,
 * 	DWORD,
 * 	LPCWSTR *,
 * 	LPVOID
 * );
 */
#include <stdio.h>
/******* """""""""
 * int	snprintf(char *, size_t, const char *, ...);
 * int	swprintf(wchar_t *, size_t, const wchar_t *, ...);
 */
#include <string.h>
/******* """"""""""
 * #define NULL
 * char	*strstr(const char *, const char *);
 */
#include <stdint.h>
/******* """"""""""
 * typedef	uint32_t;
 */
#include "eventlog.h"
/******* """"""""""""
 * #define EV_BANNED
 * #define EV_DECLINED
 * #define EV_NOT_ALLOWED
 * #define EV_WRONG_CODE
 */
/* **************************** [^] INCLUDES [^] **************************** */

#define EVENT_KEY \
	L"SYSTEM\\CurrentControlSet\\Services\\EventLog\\Application\\INWAY"
#define EVENT_FILE L"INWAY-events.dll" /* A COPY OF INWAY.EXE, FOR ITS WORDS */

static HANDLE volatile	G__SOURCE__ = NULL; /* RegisterEventSourceW, ONCE */

/* .,,,,. #==========================================================# .,,,,. */
/*  \\//  |                     WRITING AN EVENT                     |  \\//  */
/*   \/   #==========================================================#   \/   */
static HANDLE
	EVENT_SOURCE(void)
{
	HANDLE	SOURCE;

	if (G__SOURCE__)
		return (G__SOURCE__);

	SOURCE = RegisterEventSourceW(NULL, L"INWAY");

	if (!SOURCE)
		return (NULL);

	/* TWO THREADS AT ONCE: ONE KEEPS ITS HANDLE, THE OTHER GIVES ITS BACK */
	if (
		InterlockedCompareExchangePointer(
			(PVOID volatile *)&G__SOURCE__,
			SOURCE,
			NULL
		) != NULL
	)
		DeregisterEventSource(SOURCE);

	return (G__SOURCE__);
}

static void
	TO_WIDE(const char *TEXT, WCHAR *OUTPUT, int CAP)
{
	if (!MultiByteToWideChar(CP_UTF8, 0, TEXT, -1, OUTPUT, CAP))
		OUTPUT[0] = L'\0';
}

/*
# WHO IS "2.253" OR "2.253 - LAPTOP-D746JUV9" (HOST.C): THE NAME IS WHAT COMES
# AFTER " - ". IP IS THE FULL ADDRESS IN HOST ORDER.
*/
void
	EVENT_LOG(int ID, uint32_t IP, const char *WHO, const char *DETAIL)
{
	HANDLE			SOURCE;
	const char		*NAME;
	char			ADDRESS[16];
	WCHAR			TEXTS[3][INWAY_WHO];
	const WCHAR		*LIST[3];
	WORD			TYPE;

	SOURCE = EVENT_SOURCE();

	if (!SOURCE)
		return ;

	snprintf(
		ADDRESS,
		sizeof(ADDRESS),
		"%u.%u.%u.%u",
		(unsigned)(IP >> 24),
		(unsigned)((IP >> 16) & 0XFF),
		(unsigned)((IP >> 8) & 0XFF),
		(unsigned)(IP & 0XFF)
	);
	NAME = NULL;

	if (WHO)
		NAME = strstr(WHO, " - ");

	if (NAME && NAME[3])
		NAME += 3;
	else
		NAME = "-";

	if (!DETAIL || !DETAIL[0])
		DETAIL = "-";

	TO_WIDE(ADDRESS, TEXTS[0], INWAY_WHO);
	TO_WIDE(NAME, TEXTS[1], INWAY_WHO);
	TO_WIDE(DETAIL, TEXTS[2], INWAY_WHO);
	LIST[0] = TEXTS[0];
	LIST[1] = TEXTS[1];
	LIST[2] = TEXTS[2];
	TYPE = EVENTLOG_INFORMATION_TYPE;

	if (
		ID == EV_WRONG_CODE ||
		ID == EV_BANNED ||
		ID == EV_DECLINED ||
		ID == EV_NOT_ALLOWED
	)
		TYPE = EVENTLOG_WARNING_TYPE;

	ReportEventW(SOURCE, TYPE, 0, (DWORD)ID, NULL, 3, 0, LIST, NULL);
}
/*   /\   #==========================================================#   /\   */
/*  //\\  |                     WRITING AN EVENT                     |  //\\  */
/* '""""' #==========================================================# '""""' */

/* .,,,,. #==========================================================# .,,,,. */
/*  \\//  |                 TELLING WINDOWS ABOUT IT                 |  \\//  */
/*   \/   #==========================================================#   \/   */
/* "C:\PROGRAM FILES\INWAY\INWAY.EXE" -> "C:\PROGRAM FILES\INWAY\<NAME>" */
static int
	NEXT_TO(const WCHAR *EXE, const WCHAR *NAME, WCHAR *OUTPUT)
{
	int	SLASH;
	int	I;

	SLASH = -1;

	for (I = 0; EXE[I]; ++I)
	{
		if (EXE[I] == L'\\')
			SLASH = I;
	}

	if (SLASH < 0 || SLASH + 1 + lstrlenW(NAME) >= MAX_PATH)
		return (0);

	lstrcpynW(OUTPUT, EXE, SLASH + 2); /* UP TO AND WITH THE "\" */
	lstrcatW(OUTPUT, NAME);
	return (1);
}

/*
# THE SERVICE, EVERY TIME IT STARTS (ALSO AFTER AN UPDATE): A FRESH COPY OF
# ITS EXE AS INWAY-EVENTS.DLL WHEN IT IS NOT IN USE, AND THE SOURCE "INWAY" IN
# THE APPLICATION LOG POINTING TO IT. NEEDS ADMIN OR SYSTEM RIGHTS.
*/
void
	EVENT_SOURCE_SETUP(const WCHAR *EXE)
{
	WCHAR	COPY[MAX_PATH];
	HKEY	KEY;
	DWORD	TYPES;

	if (!NEXT_TO(EXE, EVENT_FILE, COPY))
		return ;

	CopyFileW(EXE, COPY, FALSE); /* IN USE: THE OLD COPY HAS THE SAME WORDS */

	if (
		RegCreateKeyExW(
			HKEY_LOCAL_MACHINE,
			EVENT_KEY,
			0,
			NULL,
			0,
			KEY_SET_VALUE,
			NULL,
			&KEY,
			NULL
		) != ERROR_SUCCESS
	)
		return ;

	TYPES = EVENTLOG_ERROR_TYPE |
		EVENTLOG_WARNING_TYPE |
		EVENTLOG_INFORMATION_TYPE;
	RegSetValueExW(
		KEY,
		L"TypesSupported",
		0,
		REG_DWORD,
		(const BYTE *)&TYPES,
		sizeof(TYPES)
	);

	if (GetFileAttributesW(COPY) != INVALID_FILE_ATTRIBUTES)
		RegSetValueExW(
			KEY,
			L"EventMessageFile",
			0,
			REG_EXPAND_SZ,
			(const BYTE *)COPY,
			(DWORD)(((size_t)lstrlenW(COPY) + 1) * sizeof(WCHAR))
		);

	RegCloseKey(KEY);
}

/*
# -UNINSTALL: THE SOURCE AND THE COPY GO. THE EVENTS ALREADY WRITTEN STAY IN
# THE LOG; EVENT VIEWER THEN ONLY SHOWS THEIR THREE TEXTS.
*/
void
	EVENT_SOURCE_REMOVE(const WCHAR *DIR)
{
	WCHAR	COPY[MAX_PATH];

	RegDeleteKeyW(HKEY_LOCAL_MACHINE, EVENT_KEY);

	if (lstrlenW(DIR) + 1 + lstrlenW(EVENT_FILE) >= MAX_PATH)
		return ;

	swprintf(COPY, MAX_PATH, L"%ls\\%ls", DIR, EVENT_FILE);

	if (
		GetFileAttributesW(COPY) != INVALID_FILE_ATTRIBUTES &&
		!DeleteFileW(COPY)
	)
		MoveFileExW(COPY, NULL, MOVEFILE_DELAY_UNTIL_REBOOT);
}
/*   /\   #==========================================================#   /\   */
/*  //\\  |                 TELLING WINDOWS ABOUT IT                 |  //\\  */
/* '""""' #==========================================================# '""""' */
