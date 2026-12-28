/******************************************************************************\
# C - main                                       #       Maximum Tension       #
################################################################################
#                                                #      -__            __-     #
# Teoman Deniz                                   #  :    :!1!-_    _-!1!:    : #
# maximum-tension.com                            #  ::                      :: #
#                                                #  :!:    : :: : :  :  ::::!: #
# +.....................++.....................+ #   :!:: :!:!1:!:!::1:::!!!:  #
# : C - Maximum Tension :: Create - 2026/11/17 : #   ::!::!!1001010!:!11!!::   #
# :---------------------::---------------------: #   :!1!!11000000000011!!:    #
# : License - GPL-3.0   :: Update - 2026/12/28 : #    ::::!!!1!!1!!!1!!!::     #
# +.....................++.....................+ #       ::::!::!:::!::::      #
\******************************************************************************/

/*
# INWAY: A SMALL REMOTE DESKTOP FOR WINDOWS PCS ON THE SAME LOCAL NETWORK. ONE
# EXE IS BOTH SIDES. OPENED NORMALLY IT SHARES THIS PC (ADDRESS AND CODE ON THE
# SCREEN) AND ASKS RIGHT AWAY FOR THE ADDRESS OF ANOTHER PC TO CONTROL. -C
# CONNECTS ONCE AND EXITS WHEN THAT SESSION ENDS.
# THIS FILE READS THE COMMAND LINE, PICKS THE MODE AND DRAWS THE MAIN SCREEN.
# EVERYTHING ELSE LIVES IN THE MODULES INCLUDED BELOW.
*/

/* **************************** [v] INCLUDES [v] **************************** */
#include "inway.h"
/******* """""""""
 * #define _WIN32_WINNT
 * #define INWAY_MAX_HOPS
 * #define INWAY_WHO
 * #define WIN32_LEAN_AND_MEAN
 * enum E_RESULT;
 */
#include <winsock2.h>
/******* """"""""""""
 * #define INVALID_SOCKET
 * typedef	WSADATA;
 * int		WSACleanup(void);
 * int		WSAStartup(WORD, LPWSADATA);
 */
#include <windows.h>
/******* """""""""""
 * #define CREATE_NO_WINDOW
 * #define FALSE
 * #define MAKEWORD(a, b)
 * #define SW_SHOW
 * #define WINAPI
 * typedef	BOOL;
 * typedef	DWORD;
 * enum _COMPUTER_NAME_FORMAT;
 * typedef	HANDLE;
 * typedef	HMODULE;
 * typedef	PROCESS_INFORMATION;
 * typedef	PUCHAR;
 * typedef	STARTUPINFOW;
 * typedef	WCHAR;
 * BOOL		CloseHandle(HANDLE);
 * BOOL		CreateProcessW(
 * 	LPCWSTR,
 * 	LPWSTR,
 * 	LPSECURITY_ATTRIBUTES,
 * 	LPSECURITY_ATTRIBUTES,
 * 	BOOL,
 * 	DWORD,
 * 	LPVOID,
 * 	LPCWSTR,
 * 	LPSTARTUPINFOW,
 * 	LPPROCESS_INFORMATION
 * );
 * void		EnterCriticalSection(LPCRITICAL_SECTION);
 * LPWSTR	GetCommandLineW(void);
 * BOOL		GetComputerNameA(LPSTR, LPDWORD);
 * BOOL		GetComputerNameExA(COMPUTER_NAME_FORMAT, LPSTR, LPDWORD);
 * DWORD	GetConsoleProcessList(LPDWORD, DWORD);
 * HWND		GetConsoleWindow(void);
 * DWORD	GetCurrentProcessId(void);
 * HMODULE	GetModuleHandleW(LPCWSTR);
 * FARPROC	GetProcAddress(HMODULE, LPCSTR);
 * DWORD	GetTickCount(void);
 * void		LeaveCriticalSection(LPCRITICAL_SECTION);
 * int		lstrlenW(LPCWSTR);
 * BOOL		SetProcessDPIAware(void);
 * BOOL		ShowWindow(HWND, int);
 */
#include <bcrypt.h>
/******* """"""""""
 * #define BCRYPT_USE_SYSTEM_PREFERRED_RNG
 * NTSTATUS	BCryptGenRandom(BCRYPT_ALG_HANDLE, PUCHAR, ULONG, ULONG);
 */
#include <stdio.h>
/******* """""""""
 * int	snprintf(char *, size_t, const char *, ...);
 * int	swprintf(wchar_t *, size_t, const wchar_t *, ...);
 */
#include <stdlib.h>
/******* """"""""""
 * int	atoi(const char *);
 * void	free(void *);
 * void	*malloc(size_t);
 * int	rand(void);
 * void	srand(unsigned int);
 */
#include <string.h>
/******* """"""""""
 * #define NULL
 * typedef	size_t;
 * int		_stricmp(const char *, const char *);
 * void		*memset(void *, int, size_t);
 * char		*strcat(char *, const char *);
 * size_t	strlen(const char *);
 * size_t	strspn(const char *, const char *);
 */
#include <stdint.h>
/******* """"""""""
 * typedef	uint32_t;
 */
#include <time.h>
/******* """"""""
 * time_t	time(time_t *);
 */
#include "version.h"
/******* """""""""""
 * #define INWAY_BITS_TEXT
 * #define INWAY_VERSION_TEXT
 */
#include "text.h"
/******* """"""""
 * struct S_TEXT;
 * void	TEXT_ADD(struct S_TEXT *, const char *);
 * void	TEXT_ADDF(struct S_TEXT *, const char *, ...);
 * void	TEXT_FREE(struct S_TEXT *);
 */
#include "lang.h"
/******* """"""""
 * enum E_STR;
 * const char	*LANG(enum E_STR);
 * void			LANG_INIT(const char *);
 */
#include "console.h"
/******* """""""""""
 * #define BOX_INNER
 * CRITICAL_SECTION	G_CONSOLE_LOCK;
 * char				G_HOST_STATUS[64];
 * void				ASK(const char *, char *, size_t);
 * void				BOX(
 * 	struct S_TEXT *,
 * 	const char *,
 * 	const char * const *,
 * 	int,
 * 	const char *,
 * 	int
 * );
 * const char		*CLEAR_SCREEN(void);
 * void				CONSOLE_INIT(void);
 * void				CONSOLE_SETUP(void);
 * void				SAY(const char *);
 * void				SAYF(const char *, ...);
 * const char		*SYM(const char *, const char *);
 * int				VISIBLE_LENGTH(const char *);
 */
#include "net.h"
/******* """""""
 * uint32_t	G_MY_IP;
 * int		ADDRESS_NAME(const char *, char *, size_t);
 * int		ALLOW_PARSE(const char *, uint32_t *, uint32_t *, int);
 * void		IP_FULL(uint32_t, char *, size_t);
 * int		NAME_OTHER_ADDRESS(const char *, uint32_t, uint32_t *);
 * void		CODE_TEXT(int, char *, size_t);
 * void		IP_SHORT(uint32_t, char *, size_t);
 * int		PARSE_ADDRESS(const char *, uint32_t *);
 * uint32_t	PICK_LOCAL_IP(void);
 */
#include "htmlui.h"
/******* """"""""""
 * int	HTMLUI_ASK(SOCKET, const char *, const char *);
 * int	HTMLUI_NOTICE(const char *);
 */
#include "host.h"
/******* """"""""
 * int		G_CODE;
 * SOCKET	G_LISTEN;
 * int		HOST_SET_ALLOW(const char *);
 * void		HOST_START(void);
 * int		HOST_TAKE_OVER(const char *);
 */
#include "viewer.h"
/******* """"""""""
 * DWORD			G_BAN_SECONDS;
 * uint32_t			G_SEEN_IP;
 * int				G_HIDE_CONSOLE;
 * volatile LONG	G_QUIT;
 * struct S_HOP;
 * enum E_RESULT	VIEWER_CONNECT(uint32_t, int32_t, const char *);
 * enum E_RESULT	VIEWER_CONNECT_VIA(
 * 	uint32_t,
 * 	const struct S_HOP *,
 * 	int,
 * 	int *
 * );
 * void				VIEWER_INIT(void);
 */
#include "service.h"
/******* """""""""""
 * #define SVC_COPY_FAILED
 * #define SVC_CREATE_FAILED
 * #define SVC_DECLINED
 * #define SVC_DONE
 * #define SVC_DONE_USER
 * #define SVC_NO_PERMISSION
 * #define SVC_NO_SCM
 * #define SVC_NOT_STARTED
 * char	G_SVC_CODE[8];
 * int	G_SVC_RUNNING;
 * int	SERVICE_EXISTS(void);
 * int	SERVICE_INSTALL(const char *, int, const char *);
 * int	SERVICE_INSTALL_USER(const char *, int, const char *);
 * int	SERVICE_IS_ADMIN(void);
 * int	SERVICE_LOAD_SECRET(char *, size_t, char *, size_t);
 * void	SERVICE_READ_INFO(void);
 * int	SERVICE_RELAUNCH_AS_ADMIN(const char *);
 * int	SERVICE_REMOVE_OLD(void);
 * int	SERVICE_RUN(const char *, int);
 * int	SERVICE_RUN_USER(const char *, int);
 * int	SERVICE_SWAP(void);
 * int	SERVICE_UNINSTALL(void);
 * int	SERVICE_UNINSTALL_USER(void);
 * int	SERVICE_WORKER(void);
 */
#include "vfiles.h"
/******* """"""""""
 * int	VF_INIT(void);
 */
#include "update.h"
/******* """"""""""
 * void	UPDATE_CHECK(void);
 * void	UPDATE_FINISH(void);
 */
#include "cliphelp.h"
/******* """"""""""""
 * int	HELPER_MAIN(const char *, const char *, const char *);
 */
/* **************************** [^] INCLUDES [^] **************************** */

struct	S_OPTIONS
{
	char	ADDRESS[64]; /* -C */
	char	CONNECT_CODE[8]; /* -C ADDRESS [CODE] */
	char	CODE[8]; /* -P */
	char	LANGUAGE[8]; /* -LANG */
	char	SERVE[48]; /* -SERVE PIPE: THE ADMIN COPY OF ONE SESSION */
	char	NOTICE[INWAY_WHO]; /* -NOTICE 2.253: THE FULL SERVER'S BANNER */
	char	ASK[INWAY_WHO]; /* -ASK 2.253: THE FULL SERVER'S ACCEPT WINDOW */
	char	TO[64]; /* -ASK 2.253 -TO 2.98: TO GO THROUGH THIS PC */
	char	NEXT[INWAY_MAX_HOPS][64]; /* -C A B C: THE PCS AFTER A */
	char	NEXT_CODE[INWAY_MAX_HOPS][8];
	char	ALLOW[256]; /* -ALLOW 192.168.1.10,192.168.2.0/24 */
	char	CLIP[3][INWAY_WHO]; /* -CLIP PORT SECRET WHO: SERVICE'S HELPER */
	int		NEXT_COUNT;
	int		CONNECT;
	int		INSTALL;
	int		UNINSTALL;
	int		REMOVE_OLD;
	int		SERVICE;
	int		WORKER;
	int		NO_UPDATE;
	int		UPDATE_FINISH;
	int		QUIET; /* THE HIDDEN ADMIN COPY: NO QUESTIONS */
	int		SERVICE_SWAP; /* A SERVER UPDATING ITSELF */
	int		BACKGROUND; /* THE NORMAL-RIGHTS SERVER */
	int		HIDDEN; /* ALREADY STARTED AGAIN WITHOUT A WINDOW */
	int		HELPER; /* -CLIP */
	int		KEEP_CODE; /* -INSTALL: ONLY THE ADMIN COPY CAN READ THE CODE */
	int		HELP;
};

/* .,,,,. #==========================================================# .,,,,. */
/*  \\//  |                         START UP                         |  \\//  */
/*   \/   #==========================================================#   \/   */
static void
	DPI_AWARE(void)
{
	typedef BOOL	(WINAPI *T_SET_CONTEXT)(HANDLE CONTEXT);
	HMODULE			USER;
	T_SET_CONTEXT	SET;

	USER = GetModuleHandleW(L"user32.dll");

	if (USER)
		SET = (T_SET_CONTEXT)(void *)GetProcAddress(
			USER,
			"SetProcessDpiAwarenessContext"
		);
	else
		SET = NULL;

	if (!SET || !SET((HANDLE)-4)) /* -4 = PER MONITOR AWARE V2 */
		SetProcessDPIAware();
}

/* A RANDOM CODE FROM 100000 TO 999999 */
static int
	RANDOM_CODE(void)
{
	uint32_t	R;

	if (
		BCryptGenRandom(
			NULL,
			(PUCHAR)&R,
			sizeof(R),
			BCRYPT_USE_SYSTEM_PREFERRED_RNG
		)
	)
	{
		srand((unsigned)time(NULL) ^ GetTickCount() ^ GetCurrentProcessId());
		R = ((uint32_t)rand() << 15) | (uint32_t)rand();
	}

	return ((int)(R % 900000) + 100000);
}

/*
# THE NORMAL-RIGHTS SERVER STARTS FROM THE "RUN" KEY, AND WINDOWS GIVES IT A
# TEXT WINDOW. IT STARTS ITSELF AGAIN WITHOUT ONE AND THIS COPY ENDS.
*/
static int
	RESTART_HIDDEN(void)
{
	STARTUPINFOW		SI;
	PROCESS_INFORMATION	PI;
	WCHAR				*COMMAND;
	size_t				CHARS;

	CHARS = (size_t)lstrlenW(GetCommandLineW()) + 16;
	COMMAND = (WCHAR *)malloc(CHARS * sizeof(WCHAR));

	if (!COMMAND)
		return (1);

	swprintf(COMMAND, CHARS, L"%ls -hidden", GetCommandLineW());
	memset(&SI, 0, sizeof(SI));
	SI.cb = sizeof(SI);

	if (
		CreateProcessW(
			NULL,
			COMMAND,
			NULL,
			NULL,
			FALSE,
			CREATE_NO_WINDOW,
			NULL,
			NULL,
			&SI,
			&PI
		)
	)
	{
		CloseHandle(PI.hThread);
		CloseHandle(PI.hProcess);
	}

	free(COMMAND);
	return (0);
}

/* READS "948248" OR "948 248" (TWO WORDS) AFTER ARGV[*I] */
static void
	TAKE_CODE(int ARGC, char **ARGV, int *I, char *OUTPUT)
{
	size_t	LEN;
	size_t	K;
	char	*A;

	LEN = 0;
	OUTPUT[0] = '\0';

	while (*I + 1 < ARGC && LEN < 6)
	{
		A = ARGV[*I + 1];

		if (
			!A[0] ||
			strspn(A, "0123456789") != strlen(A) ||
			LEN + strlen(A) > 6
		)
			break ;

		for (K = 0; A[K]; ++K)
			OUTPUT[LEN++] = A[K];

		OUTPUT[LEN] = '\0';
		++*I;
	}
}

static int
	IS_OPTION(const char *ARG, const char *NAME)
{
	if (ARG[0] == '/' || (ARG[0] == '-' && ARG[1] == '-'))
		++ARG;

	return (ARG[0] == '-' && _stricmp(ARG + 1, NAME) == 0);
}

static void
	READ_OPTIONS(
		int ARGC,
		char **ARGV,
		struct S_OPTIONS *O,
		struct S_TEXT *ERRORS
	)
{
	int	I;

	memset(O, 0, sizeof(*O));

	for (I = 1; I < ARGC; ++I)
	{
		if (IS_OPTION(ARGV[I], "p"))
		{
			TAKE_CODE(ARGC, ARGV, &I, O->CODE);

			if (strlen(O->CODE) != 6 || atoi(O->CODE) == 0)
			{
				TEXT_ADDF(ERRORS, "  {r}%s{0}\n", LANG(STR_E_P));
				O->CODE[0] = '\0';
			}
		}
		else if (IS_OPTION(ARGV[I], "c"))
		{
			if (I + 1 >= ARGC)
			{
				TEXT_ADDF(ERRORS, "  {r}%s{0}\n", LANG(STR_E_C));
				continue ;
			}

			O->CONNECT = 1;
			snprintf(O->ADDRESS, sizeof(O->ADDRESS), "%s", ARGV[++I]);
			TAKE_CODE(ARGC, ARGV, &I, O->CONNECT_CODE);

			/* -C A [CODE] B [CODE]: B IS REACHED THROUGH A (MORE CAN FOLLOW) */
			while (
				I + 1 < ARGC &&
				O->NEXT_COUNT < INWAY_MAX_HOPS &&
				ARGV[I + 1][0] != '-' &&
				ARGV[I + 1][0] != '/'
			)
			{
				snprintf(
					O->NEXT[O->NEXT_COUNT],
					sizeof(O->NEXT[0]),
					"%s",
					ARGV[++I]
				);
				TAKE_CODE(ARGC, ARGV, &I, O->NEXT_CODE[O->NEXT_COUNT]);
				++O->NEXT_COUNT;
			}
		}
		else if (IS_OPTION(ARGV[I], "lang") && I + 1 < ARGC)
			snprintf(O->LANGUAGE, sizeof(O->LANGUAGE), "%s", ARGV[++I]);
		else if (IS_OPTION(ARGV[I], "install"))
			O->INSTALL = 1;
		else if (IS_OPTION(ARGV[I], "uninstall"))
			O->UNINSTALL = 1;
		else if (IS_OPTION(ARGV[I], "removeold"))
			O->REMOVE_OLD = 1;
		else if (IS_OPTION(ARGV[I], "service"))
			O->SERVICE = 1;
		else if (IS_OPTION(ARGV[I], "worker"))
			O->WORKER = 1;
		else if (IS_OPTION(ARGV[I], "noupdate"))
			O->NO_UPDATE = 1;
		else if (IS_OPTION(ARGV[I], "service-swap"))
			O->SERVICE_SWAP = 1;
		else if (IS_OPTION(ARGV[I], "quiet"))
			O->QUIET = 1;
		else if (IS_OPTION(ARGV[I], "serve") && I + 1 < ARGC)
			snprintf(O->SERVE, sizeof(O->SERVE), "%s", ARGV[++I]);
		else if (IS_OPTION(ARGV[I], "notice") && I + 1 < ARGC)
			snprintf(O->NOTICE, sizeof(O->NOTICE), "%s", ARGV[++I]);
		else if (IS_OPTION(ARGV[I], "ask") && I + 1 < ARGC)
			snprintf(O->ASK, sizeof(O->ASK), "%s", ARGV[++I]);
		else if (IS_OPTION(ARGV[I], "to") && I + 1 < ARGC)
			snprintf(O->TO, sizeof(O->TO), "%s", ARGV[++I]);
		else if (IS_OPTION(ARGV[I], "background"))
			O->BACKGROUND = 1;
		else if (IS_OPTION(ARGV[I], "hidden"))
			O->HIDDEN = 1;
		else if (IS_OPTION(ARGV[I], "update-finish"))
			O->UPDATE_FINISH = 1;
		else if (IS_OPTION(ARGV[I], "allow"))
		{
			uint32_t	NETS[32];
			uint32_t	MASKS[32];

			if (
				I + 1 >= ARGC ||
				strlen(ARGV[I + 1]) >= sizeof(O->ALLOW) ||
				ALLOW_PARSE(ARGV[I + 1], NETS, MASKS, 32) <= 0
			)
				TEXT_ADDF(ERRORS, "  {r}%s{0}\n", LANG(STR_E_ALLOW));
			else
				snprintf(O->ALLOW, sizeof(O->ALLOW), "%s", ARGV[I + 1]);

			if (I + 1 < ARGC)
				++I;
		}
		else if (IS_OPTION(ARGV[I], "clip") && I + 3 < ARGC)
		{
			O->HELPER = 1;
			snprintf(O->CLIP[0], sizeof(O->CLIP[0]), "%s", ARGV[++I]);
			snprintf(O->CLIP[1], sizeof(O->CLIP[1]), "%s", ARGV[++I]);
			snprintf(O->CLIP[2], sizeof(O->CLIP[2]), "%s", ARGV[++I]);
		}
		else if (
			IS_OPTION(ARGV[I], "h") ||
			IS_OPTION(ARGV[I], "?") ||
			IS_OPTION(ARGV[I], "help")
		)
			O->HELP = 1;
		else
		{
			TEXT_ADD(ERRORS, "  {r}");
			TEXT_ADDF(ERRORS, LANG(STR_E_UNKNOWN), ARGV[I]);
			TEXT_ADD(ERRORS, "{0}\n");
		}
	}
}
/*   /\   #==========================================================#   /\   */
/*  //\\  |                         START UP                         |  //\\  */
/* '""""' #==========================================================# '""""' */

/* .,,,,. #==========================================================# .,,,,. */
/*  \\//  |                         SCREENS                          |  \\//  */
/*   \/   #==========================================================#   \/   */
/* THIS PC'S NAME, THE ONE OTHER PCS CAN TYPE INSTEAD OF THE ADDRESS */
static int
	MY_NAME(char *OUTPUT, size_t CAP)
{
	DWORD	SIZE;

	SIZE = (DWORD)CAP;
	OUTPUT[0] = '\0';

	if (!GetComputerNameExA(ComputerNameDnsHostname, OUTPUT, &SIZE))
	{
		SIZE = (DWORD)CAP;

		if (!GetComputerNameA(OUTPUT, &SIZE))
			OUTPUT[0] = '\0';
	}

	return (OUTPUT[0] != '\0');
}

static void
	TITLE_BOX(struct S_TEXT *OUTPUT, const char *TITLE)
{
	struct S_TEXT	LINE = {0};
	const char		*LINES[1];
	int				PAD;

	PAD = (BOX_INNER - 4 - VISIBLE_LENGTH(TITLE)) / 2;

	while (PAD-- > 0)
		TEXT_ADD(&LINE, " ");

	TEXT_ADD(&LINE, TITLE);
	LINES[0] = LINE.DATA;
	BOX(OUTPUT, "", LINES, 1, "{c}", 1);
	TEXT_FREE(&LINE);
}

static void
	DRAW_HOME(void)
{
	struct S_TEXT	OUTPUT = {0};
	struct S_TEXT	L[8];
	const char		*LINES[8];
	char			ADDRESS[24];
	char			CODE[16];
	char			STATUS[64];
	char			NAME[64];
	int				COUNT;
	int				I;

	memset(L, 0, sizeof(L));
	EnterCriticalSection(&G_CONSOLE_LOCK);
	snprintf(STATUS, sizeof(STATUS), "%s", G_HOST_STATUS);
	LeaveCriticalSection(&G_CONSOLE_LOCK);
	TEXT_ADD(&OUTPUT, CLEAR_SCREEN());
	TEXT_ADD(&OUTPUT, "\n");
	TITLE_BOX(
		&OUTPUT,
		"{w}I N W A Y{0}   {d}v" INWAY_VERSION_TEXT INWAY_BITS_TEXT "{0}"
	);
	TEXT_ADD(&OUTPUT, "\n");

	if (G_MY_IP)
		IP_SHORT(G_MY_IP, ADDRESS, sizeof(ADDRESS));

	COUNT = 0;

	if (G_SVC_RUNNING || G_LISTEN != INVALID_SOCKET)
	{
		if (G_SVC_RUNNING && strlen(G_SVC_CODE) == 6)
			CODE_TEXT(atoi(G_SVC_CODE), CODE, sizeof(CODE));
		else if (!G_SVC_RUNNING)
			CODE_TEXT(G_CODE, CODE, sizeof(CODE));
		else
			snprintf(CODE, sizeof(CODE), "%s", "------");

		TEXT_ADD(&L[COUNT++], "");
		TEXT_ADDF(&L[COUNT++], "%-9s {y}%s{0}", LANG(STR_ADDRESS),
			G_MY_IP ? ADDRESS : LANG(STR_NO_NETWORK));

		if (MY_NAME(NAME, sizeof(NAME)))
			TEXT_ADDF(&L[COUNT++], "%-9s {y}%s{0}", LANG(STR_NAME), NAME);

		TEXT_ADDF(&L[COUNT++], "%-9s {y}%s{0}", LANG(STR_CODE),
			(G_SVC_RUNNING && strlen(G_SVC_CODE) != 6) ?
			LANG(STR_SVC_CODE_UNKNOWN) : CODE);
		TEXT_ADD(&L[COUNT++], "");
		TEXT_ADDF(&L[COUNT++], "{d}%s{0}", LANG(G_SVC_RUNNING == 2 ?
			STR_SVC_USER_HINT : G_SVC_RUNNING ? STR_SVC_HINT : STR_SHARE_HINT));

		if (STATUS[0])
		{
			TEXT_ADDF(&L[COUNT], "{y}%s ", SYM("●", "*"));
			TEXT_ADDF(&L[COUNT], LANG(STR_STATUS_CONTROLLING), STATUS);
			TEXT_ADD(&L[COUNT++], "{0}");
		}
	}
	else
	{
		TEXT_ADDF(&L[COUNT++], "{r}%s{0}", LANG(STR_SHARE_OFF));
		TEXT_ADD(&L[COUNT++], LANG(STR_SHARE_OFF_HINT));
	}

	for (I = 0; I < COUNT; ++I)
	{
		if (L[I].DATA)
			LINES[I] = L[I].DATA;
		else
			LINES[I] = "";
	}

	BOX(&OUTPUT, LANG(STR_SHARE_TITLE), LINES, COUNT, "{Y}", 0);
	TEXT_ADD(&OUTPUT, "\n");

	for (I = 0; I < COUNT; ++I)
		TEXT_FREE(&L[I]);

	TEXT_ADD(&L[0], LANG(STR_CONNECT_HINT));
	TEXT_ADDF(&L[1], "{d}%s{0}", LANG(STR_EXAMPLE));
	LINES[0] = L[0].DATA;
	LINES[1] = L[1].DATA;
	BOX(&OUTPUT, LANG(STR_CONNECT_TITLE), LINES, 2, "{G}", 0);
	TEXT_ADDF(&OUTPUT, "  {d}%s{0}\n", LANG(STR_CLOSING_STOPS));
	SAY(OUTPUT.DATA);
	TEXT_FREE(&L[0]);
	TEXT_FREE(&L[1]);
	TEXT_FREE(&OUTPUT);
}

/* PART AT THE END OF OUTPUT, WITH A SPACE BEFORE IT WHEN OUTPUT HAS TEXT */
static void
	WAIT_ADD(char *OUTPUT, size_t CAP, const char *PART)
{
	const size_t	N = strlen(OUTPUT);

	if (N)
		snprintf(OUTPUT + N, CAP - N, " %s", PART);
	else
		snprintf(OUTPUT, CAP, "%s", PART);
}

/* 4000 -> "1 H 6 MIN", 299 -> "4 MIN 59 SEC", 10 -> "10 SEC" */
static void
	WAIT_TEXT(DWORD SECONDS, char *OUTPUT, size_t CAP)
{
	const unsigned	HOURS = (unsigned)(SECONDS / 3600);
	const unsigned	MINUTES = (unsigned)(SECONDS % 3600 / 60);
	const unsigned	REST = (unsigned)(SECONDS % 60);
	char			PART[24];

	OUTPUT[0] = '\0';

	if (HOURS)
	{
		snprintf(PART, sizeof(PART), LANG(STR_TIME_H), HOURS);
		WAIT_ADD(OUTPUT, CAP, PART);
	}

	if (MINUTES)
	{
		snprintf(PART, sizeof(PART), LANG(STR_TIME_M), MINUTES);
		WAIT_ADD(OUTPUT, CAP, PART);
	}

	if (!HOURS && (REST || !MINUTES))
	{
		snprintf(PART, sizeof(PART), LANG(STR_TIME_S), REST);
		WAIT_ADD(OUTPUT, CAP, PART);
	}
}

/* A RED BOX WITH ONE "%s" SENTENCE (AND OPTIONAL MORE LINES) */
static void
	SHOW_RESULT_BOX(
		struct S_TEXT *OUTPUT,
		enum E_STR TITLE,
		enum E_STR TEXT,
		const char *LABEL,
		const char *const *MORE,
		int MORE_COUNT
	)
{
	struct S_TEXT	FIRST = {0};
	const char		*LINES[6];
	int				I;

	TEXT_ADDF(&FIRST, LANG(TEXT), LABEL);
	LINES[0] = FIRST.DATA;

	for (I = 0; I < MORE_COUNT && I < 5; ++I)
		LINES[I + 1] = MORE[I];

	BOX(
		OUTPUT,
		LANG(TITLE),
		LINES,
		1 + (MORE_COUNT < 5 ? MORE_COUNT : 5),
		"{r}",
		0
	);
	TEXT_FREE(&FIRST);
}

static void
	SHOW_RESULT(struct S_TEXT *OUTPUT, enum E_RESULT R, const char *LABEL)
{
	const char	*CHECKS[3];

	switch (R)
	{
		case (CR_ENDED):
		{
			TEXT_ADDF(OUTPUT, "  {g}%s ", SYM("●", "*"));
			TEXT_ADDF(OUTPUT, LANG(STR_R_ENDED), LABEL);
			TEXT_ADD(OUTPUT, "{0}\n");
		}
		return ;
		case (CR_WRONG_CODE):
		{
			SHOW_RESULT_BOX(OUTPUT, STR_R_WRONG_T, STR_R_WRONG, LABEL, NULL, 0);
		}
		return ;
		case (CR_NEED_CODE):
		{
			SHOW_RESULT_BOX(
				OUTPUT,
				STR_R_NEED_T,
				STR_NEED_CODE_RETRY,
				LABEL,
				NULL,
				0
			);
		}
		return ;
		case (CR_DECLINED):
		{
			SHOW_RESULT_BOX(
				OUTPUT,
				STR_R_DECLINED_T,
				STR_R_DECLINED,
				LABEL,
				NULL,
				0
			);
		}
		return ;
		case (CR_NO_ANSWER):
		{
			SHOW_RESULT_BOX(
				OUTPUT,
				STR_R_NO_ANSWER_T,
				STR_R_NO_ANSWER,
				LABEL,
				NULL,
				0
			);
		}
		return ;
		case (CR_BUSY):
		{
			SHOW_RESULT_BOX(OUTPUT, STR_R_BUSY_T, STR_R_BUSY, LABEL, NULL, 0);
		}
		return ;
		case (CR_UPDATING):
		{
			SHOW_RESULT_BOX(
				OUTPUT,
				STR_R_UPDATING_T,
				STR_R_UPDATING,
				LABEL,
				NULL,
				0
			);
		}
		return ;
		case (CR_BANNED):
		{
			char	WAIT[48];
			char	LINE[128];

			WAIT_TEXT(G_BAN_SECONDS, WAIT, sizeof(WAIT));
			snprintf(LINE, sizeof(LINE), LANG(STR_R_BANNED_WAIT), WAIT);
			CHECKS[0] = LINE;
			SHOW_RESULT_BOX(
				OUTPUT,
				STR_R_BANNED_T,
				STR_R_BANNED,
				LABEL,
				CHECKS,
				1
			);
		}
		return ;
		case (CR_NOT_ALLOWED):
		{
			char	SEEN[16];
			char	LINE[160];

			IP_FULL(G_SEEN_IP, SEEN, sizeof(SEEN));
			snprintf(LINE, sizeof(LINE), LANG(STR_R_NOT_ALLOWED_SEEN), SEEN);
			CHECKS[0] = LINE;
			CHECKS[1] = LANG(STR_R_NOT_ALLOWED_FIX);
			SHOW_RESULT_BOX(
				OUTPUT,
				STR_R_NOT_ALLOWED_T,
				STR_R_NOT_ALLOWED,
				LABEL,
				CHECKS,
				2
			);
		}
		return ;
		case (CR_NO_PC):
		{
			CHECKS[0] = LANG(STR_R_NO_PC_1);
			CHECKS[1] = LANG(STR_R_NO_PC_2);
			CHECKS[2] = LANG(STR_R_NO_PC_3);
			SHOW_RESULT_BOX(
				OUTPUT,
				STR_R_NO_PC_T,
				STR_R_NO_PC,
				LABEL,
				CHECKS,
				3
			);
		}
		return ;
		case (CR_VERSION):
		case (CR_DROPPED):
		{
			SHOW_RESULT_BOX(
				OUTPUT,
				STR_R_NO_PC_T,
				STR_R_DROPPED,
				LABEL,
				NULL,
				0
			);
		}
		return ;
		default:
		{
			SHOW_RESULT_BOX(OUTPUT, STR_R_NO_PC_T, STR_R_ERROR, LABEL, NULL, 0);
		}
		return ;
	}
}

static void
	PRESS_ENTER(enum E_STR ID)
{
	char			LINE[16];
	struct S_TEXT	T = {0};

	TEXT_ADDF(&T, "  {d}%s{0}", LANG(ID));
	ASK(T.DATA, LINE, sizeof(LINE));
	TEXT_FREE(&T);
}
/*   /\   #==========================================================#   /\   */
/*  //\\  |                         SCREENS                          |  //\\  */
/* '""""' #==========================================================# '""""' */

/* .,,,,. #==========================================================# .,,,,. */
/*  \\//  |                          MODES                           |  \\//  */
/*   \/   #==========================================================#   \/   */
/* THE GREEN "DONE" BOX, OR THE RED REASON WHY IT DID NOT WORK */
static void
	SHOW_ADMIN_RESULT(const struct S_OPTIONS *O, int RESULT, int TELL_WHY)
{
	struct S_TEXT	OUTPUT = {0};
	struct S_TEXT	L[7];
	const char		*LINES[7];
	char			ADDRESS[24];
	char			CODE[16];
	char			NAME[64];
	int				COUNT;
	int				I;

	memset(L, 0, sizeof(L));

	if (RESULT != SVC_DONE && RESULT != SVC_DONE_USER)
	{
		if (!TELL_WHY)
			return ; /* THE JOB ALREADY SAID WHY, IN THIS WINDOW */

		switch (RESULT & 0XFF)
		{
			case (SVC_NO_SCM):
			{
				TEXT_ADDF(&OUTPUT, "  {r}%s{0}\n", LANG(STR_I_NO_SCM));
			}
			break ;
			case (SVC_COPY_FAILED):
			{
				TEXT_ADDF(&OUTPUT, "  {r}%s{0}\n", LANG(STR_I_COPY_FAIL));
			}
			break ;
			case (SVC_CREATE_FAILED):
			{
				TEXT_ADD(&OUTPUT, "  {r}");
				TEXT_ADDF(&OUTPUT, LANG(STR_I_CREATE_FAIL),
					(unsigned long)(RESULT >> 8));
				TEXT_ADD(&OUTPUT, "{0}\n");
			}
			break ;
			case (SVC_NOT_STARTED):
			{
				TEXT_ADDF(&OUTPUT, "  {r}%s{0}\n", LANG(STR_I_NOT_STARTED));
			}
			break ;
			default:
			{
				TEXT_ADDF(&OUTPUT, "  {r}%s{0}\n", LANG(STR_I_NO_PERMISSION));
			}
			break ;
		}
	}
	else if (O->INSTALL)
	{
		G_MY_IP = PICK_LOCAL_IP();
		IP_SHORT(G_MY_IP, ADDRESS, sizeof(ADDRESS));
		CODE_TEXT(atoi(O->CODE), CODE, sizeof(CODE));
		COUNT = 0;
		TEXT_ADD(&L[COUNT++], LANG(RESULT == SVC_DONE_USER ? STR_I_USER_DONE :
			STR_I_DONE));
		TEXT_ADDF(
			&L[COUNT++],
			"%-9s {y}%s{0}",
			LANG(STR_ADDRESS),
			G_MY_IP ? ADDRESS : "?"
		);

		if (MY_NAME(NAME, sizeof(NAME)))
			TEXT_ADDF(&L[COUNT++], "%-9s {y}%s{0}", LANG(STR_NAME), NAME);

		TEXT_ADDF(&L[COUNT++], "%-9s {y}%s{0}", LANG(STR_CODE), CODE);
		TEXT_ADDF(&L[COUNT++], "{d}%s{0}", LANG(STR_I_TAKEOVER));

		if (RESULT == SVC_DONE_USER)
			TEXT_ADDF(&L[COUNT++], "{d}%s{0}", LANG(STR_I_USER_UPGRADE));

		TEXT_ADDF(&L[COUNT++], "{d}%s{0}", LANG(STR_I_REMOVE_HINT));

		for (I = 0; I < COUNT; ++I)
			LINES[I] = L[I].DATA;

		BOX(&OUTPUT, LANG(STR_I_DONE_T), LINES, COUNT, "{G}", 0);
	}
	else
	{
		LINES[0] = LANG(O->UNINSTALL ? STR_I_REMOVED : STR_I_OLD_REMOVED);
		BOX(&OUTPUT, LANG(STR_I_DONE_T), LINES, 1, "{G}", 0);
	}

	SAY("\n");
	SAY(OUTPUT.DATA);

	for (I = 0; I < 7; ++I)
		TEXT_FREE(&L[I]);

	TEXT_FREE(&OUTPUT);
}

static int
	RUN_ADMIN_JOB(const struct S_OPTIONS *O)
{
	if (O->INSTALL)
		return (SERVICE_INSTALL(O->CODE, O->NO_UPDATE, O->ALLOW));

	if (O->UNINSTALL)
		return (SERVICE_UNINSTALL());

	return (SERVICE_REMOVE_OLD());
}

/*
# -INSTALL, -UNINSTALL, -REMOVEOLD.
# WITHOUT ADMIN RIGHTS, A HIDDEN ADMIN COPY ("-QUIET") DOES THE WORK AND THIS
# NORMAL WINDOW SHOWS THE RESULT. A VISIBLE ADMIN WINDOW WOULD FREEZE A REMOTE
# SESSION: WINDOWS DOES NOT LET A NORMAL PROGRAM CLICK OR TYPE INTO IT.
# - -INSTALL AND "NO" ON THE ADMIN QUESTION: THE NORMAL-RIGHTS SERVER.
# - -UNINSTALL REMOVES THE NORMAL-RIGHTS SERVER WITHOUT ASKING, AND ONLY ASKS
#   FOR ADMIN RIGHTS WHEN THE FULL SERVER IS THERE TOO.
# - ONLY ADMINS CAN READ A SERVER'S CODE. -INSTALL WITHOUT -P ON A SERVER THAT
#   IS THERE: THE ADMIN COPY KEEPS ITS CODE AND SENDS IT BACK IN ITS EXIT CODE
#   (SVC_DONE | CODE << 8), SO THIS WINDOW CAN SHOW IT.
*/
static int
	ADMIN_JOB(struct S_OPTIONS *O, const char *ERRORS)
{
	struct S_TEXT	OUTPUT = {0};
	char			PARAMETERS[512];
	char			EXTRA[16];
	int				RESULT;
	int				REMOVED_USER;

	if (O->QUIET)
	{
		if (!SERVICE_IS_ADMIN())
			return (SVC_NO_PERMISSION);

		RESULT = RUN_ADMIN_JOB(O);

		if (RESULT == SVC_DONE && O->INSTALL)
			RESULT = SVC_DONE | (atoi(O->CODE) << 8);

		return (RESULT);
	}

	if (O->INSTALL && !O->CODE[0] && !O->KEEP_CODE)
	{
		SAYF("\n%s  {r}%s{0}\n", ERRORS, LANG(STR_I_NEEDS_CODE));
		PRESS_ENTER(STR_PRESS_ENTER_CLOSE);
		return (1);
	}

	SAY("\n");
	TITLE_BOX(&OUTPUT, O->INSTALL ? LANG(STR_I_TITLE_INSTALL) :
		O->UNINSTALL ? LANG(STR_I_TITLE_REMOVE) : LANG(STR_I_TITLE_OLD));
	TEXT_ADD(&OUTPUT, "\n");
	SAY(OUTPUT.DATA);
	TEXT_FREE(&OUTPUT);

	if (O->UNINSTALL)
		REMOVED_USER = SERVICE_UNINSTALL_USER();
	else
		REMOVED_USER = 0;

	if (O->UNINSTALL && !SERVICE_EXISTS())
	{
		if (!REMOVED_USER)
			SAYF("  {d}%s{0}\n", LANG(STR_I_NOT_INSTALLED));

		RESULT = SVC_DONE; /* NO FULL SERVER: NO ADMIN QUESTION */
		SHOW_ADMIN_RESULT(O, RESULT, 0);
	}
	else if (SERVICE_IS_ADMIN())
	{
		RESULT = RUN_ADMIN_JOB(O);
		SHOW_ADMIN_RESULT(O, RESULT, 0);
	}
	else
	{
		SAYF("  {y}%s{0}\n", LANG(O->INSTALL ? STR_I_PERMISSION_INSTALL :
			STR_I_PERMISSION));

		if (O->INSTALL)
			snprintf(
				PARAMETERS,
				sizeof(PARAMETERS),
				"-quiet -install%s%s%s%s%s",
				O->CODE[0] ? " -p " : "",
				O->CODE,
				O->NO_UPDATE ? " -noupdate" : "",
				O->ALLOW[0] ? " -allow " : "",
				O->ALLOW
			);
		else
			snprintf(PARAMETERS, sizeof(PARAMETERS), "-quiet %s",
				O->UNINSTALL ? "-uninstall" : "-removeold");

		if (O->LANGUAGE[0])
		{
			snprintf(EXTRA, sizeof(EXTRA), " -lang %.2s", O->LANGUAGE);
			strcat(PARAMETERS, EXTRA);
		}

		RESULT = SERVICE_RELAUNCH_AS_ADMIN(PARAMETERS);

		/* THE CODE THE ADMIN COPY USED, IN THE BITS ABOVE 8 */
		if (
			O->INSTALL &&
			RESULT > 0 &&
			(RESULT & 0XFF) == SVC_DONE &&
			(RESULT >> 8) >= 100000 &&
			(RESULT >> 8) <= 999999
		)
		{
			snprintf(O->CODE, sizeof(O->CODE), "%d", RESULT >> 8);
			RESULT = SVC_DONE;
		}

		if (O->INSTALL && RESULT == SVC_DECLINED && !SERVICE_EXISTS())
		{
			RESULT = SERVICE_INSTALL_USER(O->CODE, O->NO_UPDATE, O->ALLOW);
			SHOW_ADMIN_RESULT(O, RESULT, 0);
		}
		else
			SHOW_ADMIN_RESULT(O, RESULT, 1);
	}

	PRESS_ENTER(STR_PRESS_ENTER_CLOSE);

	if (RESULT == SVC_DONE || RESULT == SVC_DONE_USER)
		return (0);
	else
		return (1);
}

/*
# AN ADDRESS OR A PC NAME. A NAME IS LOOKED UP FIRST AND THEN SHOWN AS IT IS;
# AN ADDRESS IS SHOWN SHORT ("2.253"). 0 = OK, OR THE REASON IS ON THE SCREEN.
*/
static int
	FIND_PC(const char *INPUT, uint32_t *IP, char *LABEL, size_t CAP)
{
	int	NAMED;
	int	RESULT;

	NAMED = ADDRESS_NAME(INPUT, LABEL, CAP);

	if (NAMED)
	{
		SAY("  {d}");
		SAYF(LANG(STR_LOOKING), LABEL);
		SAY("{0}\n");
	}

	RESULT = PARSE_ADDRESS(INPUT, IP);

	if (RESULT == 2)
	{
		SAY("  {r}");
		SAYF(LANG(STR_NO_SUCH_NAME), LABEL);
		SAY("{0}\n");
		return (2);
	}

	if (RESULT != 0)
	{
		SAYF("  {r}%s{0}\n", LANG(STR_BAD_ADDRESS));
		return (1);
	}

	if (!NAMED)
		IP_SHORT(*IP, LABEL, CAP);

	return (0);
}

/*
# -C: CONNECT ONCE. WHEN THAT SESSION ENDS, INWAY ENDS. -C A [CODE] B [CODE]:
# B IS REACHED THROUGH A (VIEWER_CONNECT_VIA). ONLY A IS LOOKED UP HERE; A
# LOOKS B UP ON ITS OWN NETWORK, SO "2.253" THERE IS A'S 192.168.2.253.
*/
static int
	CONNECT_ONCE(const struct S_OPTIONS *O)
{
	struct S_TEXT	OUTPUT = {0};
	struct S_TEXT	CHAIN = {0};
	struct S_HOP	PCS[INWAY_MAX_HOPS + 1];
	enum E_RESULT	R;
	uint32_t		IP;
	uint32_t		OTHER;
	DWORD			PIDS[4];
	const char		*MORE[1];
	char			NAME[64];
	char			TEXT[16];
	int				COUNT;
	int				FAILED;
	int				I;

	SAY("\n");
	memset(PCS, 0, sizeof(PCS));

	if (FIND_PC(O->ADDRESS, &IP, PCS[0].LABEL, sizeof(PCS[0].LABEL)) != 0)
	{
		PRESS_ENTER(STR_PRESS_ENTER_CLOSE);
		return (1);
	}

	if (O->CONNECT_CODE[0])
		PCS[0].CODE = atoi(O->CONNECT_CODE);
	else
		PCS[0].CODE = 0;

	COUNT = 1 + O->NEXT_COUNT;

	for (I = 1; I < COUNT; ++I)
	{
		snprintf(PCS[I].ADDRESS, sizeof(PCS[I].ADDRESS), "%s", O->NEXT[I - 1]);
		snprintf(PCS[I].LABEL, sizeof(PCS[I].LABEL), "%s", O->NEXT[I - 1]);

		if (O->NEXT_CODE[I - 1][0])
			PCS[I].CODE = atoi(O->NEXT_CODE[I - 1]);
		else
			PCS[I].CODE = 0;
	}

	SAY("  {c}");

	if (COUNT > 1)
	{
		for (I = 0; I + 1 < COUNT; ++I)
		{
			if (I)
				TEXT_ADDF(&CHAIN, " %s ", SYM("→", "->"));

			TEXT_ADDF(&CHAIN, "%s", PCS[I].LABEL);
		}

		SAYF(LANG(STR_VIA), PCS[COUNT - 1].LABEL, CHAIN.DATA);
		TEXT_FREE(&CHAIN);
	}
	else
		SAYF(LANG(PCS[0].CODE ? STR_CONNECTING : STR_WAITING), PCS[0].LABEL);

	SAY("{0}\n");
	G_HIDE_CONSOLE = 1;
	R = VIEWER_CONNECT_VIA(IP, PCS, COUNT, &FAILED);

	/*
	# THE FIRST PC, FOUND BY ITS NAME, TURNED THIS ONE AWAY: IT MAY ONLY TAKE
	# ITS TAILSCALE ADDRESS (-ALLOW), WHILE THE NAME GAVE ITS OFFICE ONE. WHEN
	# WINDOWS KNOWS ANOTHER ADDRESS FOR THAT NAME, IT IS TRIED ONCE.
	*/
	if (
		(R == CR_NOT_ALLOWED || R == CR_DROPPED) &&
		FAILED == 0 &&
		ADDRESS_NAME(O->ADDRESS, NAME, sizeof(NAME)) &&
		NAME_OTHER_ADDRESS(NAME, IP, &OTHER)
	)
	{
		IP_FULL(OTHER, TEXT, sizeof(TEXT));
		SAY("  {c}");
		SAYF(LANG(STR_OTHER_ADDRESS), PCS[0].LABEL, TEXT);
		SAY("{0}\n");
		IP = OTHER;
		R = VIEWER_CONNECT_VIA(IP, PCS, COUNT, &FAILED);
	}

	/*
	# THE TEXT WINDOW WAS HIDDEN DURING THE SESSION. WHEN IT BELONGS TO A .BAT
	# OR ANOTHER PROGRAM TOO, SHOW IT AGAIN: THAT ONE GOES ON AFTER US.
	*/
	if (GetConsoleWindow() && GetConsoleProcessList(PIDS, 4) > 1)
		ShowWindow(GetConsoleWindow(), SW_SHOW);

	if (R == CR_ENDED)
		return (0);

	if (R == CR_WRONG_CODE && FAILED + 1 < COUNT)
	{
		MORE[0] = LANG(STR_R_OLD_HOP); /* AN OLD INWAY TAKES IT FOR A CODE */
		SHOW_RESULT_BOX(
			&OUTPUT,
			STR_R_WRONG_T,
			STR_R_WRONG,
			PCS[FAILED].LABEL,
			MORE,
			1
		);
	}
	else
		SHOW_RESULT(&OUTPUT, R, PCS[FAILED].LABEL);

	SAY("\n");
	SAY(OUTPUT.DATA);
	TEXT_FREE(&OUTPUT);
	PRESS_ENTER(STR_PRESS_ENTER_CLOSE);
	return (1);
}

/* THE NORMAL SCREEN: SHARE THIS PC, ASK FOR ANOTHER ONE */
static int
	INTERACTIVE(const char *ERRORS)
{
	struct S_TEXT	NOTICE = {0};
	struct S_TEXT	Q = {0};
	enum E_RESULT	R;
	uint32_t		IP;
	char			INPUT[128];
	char			DIGITS[8];
	char			LABEL[64];
	char			WAIT[48];
	const char		*ARROW;
	size_t			K;
	size_t			N;
	int				TYPED;
	int				CODE_ONLY;

	TEXT_ADD(&NOTICE, ERRORS);
	ARROW = SYM("►", ">");

	for (;;)
	{
		DRAW_HOME();

		if (NOTICE.LEN)
		{
			SAY("\n");
			SAY(NOTICE.DATA);
			NOTICE.LEN = 0;
		}

		/* 1) THE ADDRESS */
		for (;;)
		{
			Q.LEN = 0;
			TEXT_ADDF(&Q, "  {g}%s{0} {w}%s{0} ", ARROW, LANG(STR_ASK_ADDRESS));
			ASK(Q.DATA, INPUT, sizeof(INPUT));

			if (!INPUT[strspn(INPUT, " \t")])
				continue ;

			if (FIND_PC(INPUT, &IP, LABEL, sizeof(LABEL)) != 0)
				continue ;

			if (IP == G_MY_IP)
			{
				SAYF("  {r}%s{0}\n", LANG(STR_SELF_ADDRESS));
				continue ;
			}

			break ;
		}

		/* 2) THE CODE, OR NOTHING TO ASK THEM */
		CODE_ONLY = 0;

		for (;;)
		{
			SAY("\n  {d}");
			SAYF(LANG(CODE_ONLY ? STR_CODE_ONLY_HINT : STR_CODE_HINT), LABEL);
			SAY("{0}\n");
			Q.LEN = 0;
			TEXT_ADDF(&Q, "  {g}%s{0} {w}%s{0} ", ARROW, LANG(STR_ASK_CODE));
			ASK(Q.DATA, INPUT, sizeof(INPUT));
			N = 0;
			TYPED = 0;

			for (K = 0; INPUT[K]; ++K)
			{
				if (INPUT[K] != ' ' && INPUT[K] != '\t')
					TYPED = 1;

				if (INPUT[K] >= '0' && INPUT[K] <= '9' && N < 7)
					DIGITS[N++] = INPUT[K];
			}

			DIGITS[N] = '\0';

			if (TYPED && N != 6)
			{
				SAYF("  {r}%s{0}\n", LANG(STR_CODE_6));
				continue ;
			}

			SAY("\n  {c}");
			SAYF(LANG(N ? STR_CONNECTING : STR_WAITING), LABEL);
			SAY("{0}\n");
			R = VIEWER_CONNECT(IP, N ? atoi(DIGITS) : 0, LABEL);

			if (G_QUIT)
				return (0); /* CTRL + C */

			if (R == CR_WRONG_CODE)
			{
				SAYF("  {r}%s{0}\n", LANG(STR_WRONG_CODE_RETRY));
				continue ;
			}

			if (R == CR_BANNED)
			{
				WAIT_TEXT(G_BAN_SECONDS, WAIT, sizeof(WAIT));
				SAY("  {r}");
				SAYF(LANG(STR_BANNED_RETRY), WAIT);
				SAY("{0}\n");
				continue ;
			}

			if (R == CR_NEED_CODE)
			{
				SAY("  {r}");
				SAYF(LANG(STR_NEED_CODE_RETRY), LABEL);
				SAY("{0}\n");
				CODE_ONLY = 1;
				continue ;
			}

			break ;
		}

		/* 3) WHAT HAPPENED */
		SHOW_RESULT(&NOTICE, R, LABEL);
	}
}
/*   /\   #==========================================================#   /\   */
/*  //\\  |                          MODES                           |  //\\  */
/* '""""' #==========================================================# '""""' */

int
	main(int ARGC, char **ARGV)
{
	struct S_OPTIONS	O;
	struct S_TEXT		ERRORS = {0};
	WSADATA				WD;
	char				KEPT[8];
	int					RESULT;

	DPI_AWARE();
	CONSOLE_INIT();
	LANG_INIT(NULL);
	READ_OPTIONS(ARGC, ARGV, &O, &ERRORS);

	if (O.LANGUAGE[0])
	{
		LANG_INIT(O.LANGUAGE);
		ERRORS.LEN = 0; /* READ AGAIN, NOW IN THE CHOSEN LANGUAGE */
		READ_OPTIONS(ARGC, ARGV, &O, &ERRORS);
	}

	/* BACKGROUND MODES: NO WINDOW OF THEIR OWN */
	if (O.SERVICE)
		return (SERVICE_RUN(O.CODE, O.NO_UPDATE));

	if (O.SERVICE_SWAP)
		return (SERVICE_SWAP());

	if (WSAStartup(MAKEWORD(2, 2), &WD) != 0)
		return (1);

	/*
	# BEFORE ANYTHING USES COM: EXPLORER MAY PASTE FROM US (VFILES.C). NOT IN
	# THE SERVICE'S WORKER: IT RUNS AS SYSTEM AND LEAVES COPY AND PASTE TO ITS
	# HELPER, WHICH RUNS AS THE PERSON SIGNED IN.
	*/
	if (!O.NOTICE[0] && !O.ASK[0] && !O.WORKER)
		VF_INIT();

	if (O.HELPER)
		return (HELPER_MAIN(O.CLIP[0], O.CLIP[1], O.CLIP[2]));

	if (O.WORKER)
	{
		/* THE CODE AND THE -ALLOW LIST ARE IN THE PROTECTED KEY (SERVICE.C) */
		SERVICE_LOAD_SECRET(KEPT, sizeof(KEPT), O.ALLOW, sizeof(O.ALLOW));

		if (!O.CODE[0])
			snprintf(O.CODE, sizeof(O.CODE), "%s", KEPT);

		if (strlen(O.CODE) != 6 || !HOST_SET_ALLOW(O.ALLOW))
			return (1);

		G_CODE = atoi(O.CODE);
		G_MY_IP = PICK_LOCAL_IP();
		return (SERVICE_WORKER());
	}

	if (O.SERVE[0])
		return (HOST_TAKE_OVER(O.SERVE)); /* THE ADMIN COPY OF ONE SESSION */

	if (O.NOTICE[0])
		return (HTMLUI_NOTICE(O.NOTICE)); /* 1 = DISCONNECT WAS CLICKED */

	if (O.ASK[0])
	{
		/* 1 = ACCEPT */
		return (HTMLUI_ASK(INVALID_SOCKET, O.ASK, O.TO[0] ? O.TO : NULL) == 1);
	}

	if (O.BACKGROUND)
	{
		if (!O.CODE[0])
			return (1);

		if (!O.HIDDEN && GetConsoleWindow())
			return (RESTART_HIDDEN()); /* STARTED WITH A WINDOW AT SIGN-IN */

		if (O.UPDATE_FINISH)
			UPDATE_FINISH();

		HOST_SET_ALLOW(O.ALLOW);
		return (SERVICE_RUN_USER(O.CODE, O.NO_UPDATE));
	}

	CONSOLE_SETUP();

	if (O.INSTALL && !O.CODE[0] && !ERRORS.LEN)
	{
		/* NO -P: KEEP THE CODE OF A SERVER THAT IS THERE, OR PICK ONE */
		SERVICE_READ_INFO();

		if (strlen(G_SVC_CODE) == 6)
			snprintf(O.CODE, sizeof(O.CODE), "%s", G_SVC_CODE);
		else if (SERVICE_EXISTS() && !SERVICE_IS_ADMIN())
			O.KEEP_CODE = 1; /* ITS CODE IS THERE, BUT ONLY FOR ADMINS */
		else
			snprintf(O.CODE, sizeof(O.CODE), "%d", RANDOM_CODE());
	}

	if (O.INSTALL || O.UNINSTALL || O.REMOVE_OLD)
	{
		RESULT = ADMIN_JOB(&O, ERRORS.DATA ? ERRORS.DATA : "");
		TEXT_FREE(&ERRORS);
		WSACleanup();
		return (RESULT);
	}

	if (O.UPDATE_FINISH)
		UPDATE_FINISH();
	else if (!O.NO_UPDATE)
		UPDATE_CHECK(); /* ENDS THIS PROCESS WHEN A NEWER ONE TAKES OVER */

	VIEWER_INIT();
	G_MY_IP = PICK_LOCAL_IP();

	if (O.CODE[0])
		G_CODE = atoi(O.CODE);
	else
		G_CODE = RANDOM_CODE();

	HOST_SET_ALLOW(O.ALLOW);

	if (O.CONNECT)
	{
		if (ERRORS.LEN)
		{
			SAY("\n");
			SAY(ERRORS.DATA);
		}

		RESULT = CONNECT_ONCE(&O);
		TEXT_FREE(&ERRORS);
		WSACleanup();
		return (RESULT);
	}

	SERVICE_READ_INFO(); /* BACKGROUND SHARING ON? THEN IT DOES THE SHARING */

	if (!G_SVC_RUNNING)
		HOST_START();

	if (O.HELP)
	{
		SAYF("\n%s\n", LANG(STR_HELP));
		PRESS_ENTER(STR_PRESS_ENTER);
	}

	RESULT = INTERACTIVE(ERRORS.DATA ? ERRORS.DATA : "");
	TEXT_FREE(&ERRORS);
	WSACleanup();
	return (RESULT);
}
