/******************************************************************************\
# C - cliphelp                                   #       Maximum Tension       #
################################################################################
#                                                #      -__            __-     #
# Teoman Deniz                                   #  :    :!1!-_    _-!1!:    : #
# maximum-tension.com                            #  ::                      :: #
#                                                #  :!:    : :: : :  :  ::::!: #
# +.....................++.....................+ #   :!:: :!:!1:!:!::1:::!!!:  #
# : C - Maximum Tension :: Create - 2026/12/12 : #   ::!::!!1001010!:!11!!::   #
# :---------------------::---------------------: #   :!1!!11000000000011!!:    #
# : License - GPL-3.0   :: Update - 2026/12/12 : #    ::::!!!1!!1!!!1!!!::     #
# +.....................++.....................+ #       ::::!::!:::!::::      #
\******************************************************************************/

/*
# THE SERVICE'S SIDE LISTENS ON 127.0.0.1, ON A PORT WINDOWS PICKS, AND STARTS
# "INWAY.EXE -CLIP <PORT> <SECRET> <WHO>" AS THE PERSON SIGNED IN. THE HELPER
# CONNECTS AND SENDS THE SECRET (16 RANDOM BYTES, NEW FOR EVERY HELPER) FIRST;
# A CONNECTION WITHOUT IT IS CLOSED. FROM THEN ON BOTH SIDES TALK IN THE SAME
# MESSAGES AS THE OTHER PC (STRUCT S_MSG_HDR), AND THE SERVICE PASSES ONLY
# CLIPBOARD MESSAGES ON, IN BOTH DIRECTIONS. THE HELPER ANSWERS COPIED TEXT,
# A FILE LIST OR THE END OF COPIED FILES WITH HELPER_ACK ONCE IT IS ON THE
# CLIPBOARD. NOBODY SIGNED IN, OR THE HELPER ENDED (SIGNED OUT): THE SERVICE
# TRIES AGAIN EVERY 3 SECONDS.
*/

/* **************************** [v] INCLUDES [v] **************************** */
#include "inway.h"
/******* """""""""
 * #define _WIN32_WINNT
 * #define INWAY_WHO
 * #define IS_CLIP_MSG(T)
 * #define MSG_CAN
 * #define MSG_CLIP_END
 * #define MSG_CLIP_LIST
 * #define MSG_CLIP_TEXT
 * #define WIN32_LEAN_AND_MEAN
 */
#include <winsock2.h>
/******* """"""""""""
 * #define AF_INET
 * #define FD_SET(fd, set)
 * #define FD_ZERO(set)
 * #define INADDR_LOOPBACK
 * #define INVALID_SOCKET
 * #define IPPROTO_TCP
 * #define SD_BOTH
 * #define SO_RCVTIMEO
 * #define SOCK_STREAM
 * #define SOL_SOCKET
 * struct sockaddr;
 * struct sockaddr_in;
 * struct timeval;
 * typedef	fd_set;
 * typedef	SOCKET;
 * SOCKET	accept(SOCKET, struct sockaddr *, int *);
 * int		bind(SOCKET, const struct sockaddr *, int);
 * int		closesocket(SOCKET);
 * int		connect(SOCKET, const struct sockaddr *, int);
 * int		getsockname(SOCKET, struct sockaddr *, int *);
 * u_long	htonl(u_long);
 * u_short	htons(u_short);
 * int		listen(SOCKET, int);
 * u_short	ntohs(u_short);
 * int		select(int, fd_set *, fd_set *, fd_set *, const struct timeval *);
 * int		setsockopt(SOCKET, int, int, const char *, int);
 * int		shutdown(SOCKET, int);
 * SOCKET	socket(int, int, int);
 */
#include <windows.h>
/******* """""""""""
 * #define FALSE
 * #define TRUE
 * #define WAIT_TIMEOUT
 * #define WINAPI
 * typedef	CRITICAL_SECTION;
 * BOOL		CloseHandle(HANDLE);
 * HANDLE	CreateEventW(LPSECURITY_ATTRIBUTES, BOOL, BOOL, LPCWSTR);
 * HANDLE	CreateThread(
 * 	LPSECURITY_ATTRIBUTES,
 * 	SIZE_T,
 * 	LPTHREAD_START_ROUTINE,
 * 	LPVOID,
 * 	DWORD,
 * 	LPDWORD
 * );
 * void		DeleteCriticalSection(LPCRITICAL_SECTION);
 * void		EnterCriticalSection(LPCRITICAL_SECTION);
 * DWORD	GetTickCount(void);
 * void		InitializeCriticalSection(LPCRITICAL_SECTION);
 * void		LeaveCriticalSection(LPCRITICAL_SECTION);
 * BOOL		ResetEvent(HANDLE);
 * BOOL		SetEvent(HANDLE);
 * BOOL		TerminateProcess(HANDLE, UINT);
 * DWORD	WaitForMultipleObjects(DWORD, const HANDLE *, BOOL, DWORD);
 * DWORD	WaitForSingleObject(HANDLE, DWORD);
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
 * int		atoi(const char *);
 * void	*calloc(size_t, size_t);
 * void	free(void *);
 */
#include <string.h>
/******* """"""""""
 * #define NULL
 * void	*memcpy(void *, const void *, size_t);
 * void	*memset(void *, int, size_t);
 * size_t	strlen(const char *);
 */
#include <stdint.h>
/******* """"""""""
 * typedef	uint32_t;
 * typedef	uint8_t;
 */
#include "net.h"
/******* """""""
 * struct S_LINK;
 * void	LINK_FREE(struct S_LINK *);
 * void	LINK_INIT(struct S_LINK *, SOCKET);
 * int	LINK_SEND(
 * 	struct S_LINK *,
 * 	uint32_t,
 * 	const void *,
 * 	uint32_t,
 * 	const void *,
 * 	uint32_t
 * );
 * int	RECV_ALL(SOCKET, void *, int);
 * int	RECV_MSG(
 * 	SOCKET,
 * 	uint32_t *,
 * 	uint8_t **,
 * 	uint32_t *,
 * 	uint32_t *,
 * 	uint32_t
 * );
 * int	SEND_ALL(SOCKET, const void *, int);
 */
#include "clipboard.h"
/******* """""""""""""
 * #define CLIP_CHUNK
 * #define CLIP_MAX_TEXT
 * struct S_CLIP;
 * void				CLIP_RECEIVE(
 * 	struct S_CLIP *,
 * 	uint32_t,
 * 	const uint8_t *,
 * 	uint32_t
 * );
 * struct S_CLIP	*CLIP_START(struct S_LINK *, const char *);
 * void				CLIP_STOP(struct S_CLIP *);
 */
#include "service.h"
/******* """""""""""
 * HANDLE	SERVICE_START_AS_USER(const WCHAR *);
 */
#include "cliphelp.h"
/******* """"""""""""
 * struct S_HELPER;
 */
/* **************************** [^] INCLUDES [^] **************************** */

#define HELPER_ACK 100 /* HELPER > SERVICE ONLY, NEVER TO THE OTHER PC */
#define HELPER_SECRET 16
#define HELPER_RETRY_MS 3000
#define HELPER_MAX_MSG (CLIP_MAX_TEXT + CLIP_CHUNK + 64)

struct	S_HELPER
{
	CRITICAL_SECTION	LOCK;
	struct S_LINK		*NET; /* THE OTHER PC */
	struct S_LINK		LINK; /* THE HELPER, WHILE UP IS 1 */
	int					UP;
	int					NET_GONE;
	SOCKET				LISTEN;
	uint32_t			PORT;
	HANDLE				THREAD;
	HANDLE				PROCESS;
	HANDLE				ACK; /* THE HELPER PUT SOMETHING ON THE CLIPBOARD */
	HANDLE				STOP;
	uint32_t			CAN; /* THE OTHER PC'S MSG_CAN, FOR EVERY NEW HELPER */
	int					HAVE_CAN;
	char				WHO[INWAY_WHO];
};

/* .,,,,. #==========================================================# .,,,,. */
/*  \\//  |                    THE SERVICE'S SIDE                    |  \\//  */
/*   \/   #==========================================================#   \/   */
static SOCKET
	LOOPBACK_LISTENER(uint32_t *PORT)
{
	struct sockaddr_in	A;
	SOCKET				LS;
	int					SIZE;

	LS = socket(AF_INET, SOCK_STREAM, IPPROTO_TCP);

	if (LS == INVALID_SOCKET)
		return (INVALID_SOCKET);

	memset(&A, 0, sizeof(A));
	A.sin_family = AF_INET;
	A.sin_addr.s_addr = htonl(INADDR_LOOPBACK);
	SIZE = sizeof(A);

	if (
		bind(LS, (struct sockaddr *)&A, sizeof(A)) != 0 ||
		listen(LS, 4) != 0 ||
		getsockname(LS, (struct sockaddr *)&A, &SIZE) != 0
	)
	{
		closesocket(LS);
		return (INVALID_SOCKET);
	}

	*PORT = ntohs(A.sin_port);
	return (LS);
}

/* THE SAME 16 BYTES? EVERY BYTE IS LOOKED AT, ALSO AFTER A DIFFERENCE */
static int
	SAME_SECRET(const uint8_t *A, const uint8_t *B)
{
	uint8_t	DIFFERENT;
	int		I;

	DIFFERENT = 0;

	for (I = 0; I < HELPER_SECRET; ++I)
		DIFFERENT |= (uint8_t)(A[I] ^ B[I]);

	return (DIFFERENT == 0);
}

static void
	END_PROCESS(struct S_HELPER *H)
{
	if (!H->PROCESS)
		return ;

	/* IT ENDS BY ITSELF ONCE ITS CONNECTION CLOSES */
	if (WaitForSingleObject(H->PROCESS, 3000) == WAIT_TIMEOUT)
		TerminateProcess(H->PROCESS, 0);

	CloseHandle(H->PROCESS);
	H->PROCESS = NULL;
}

/*
# STARTS A HELPER AS THE PERSON SIGNED IN AND WAITS UP TO 10 SECONDS FOR ITS
# CONNECTION. INVALID_SOCKET: NOBODY IS SIGNED IN, OR IT DID NOT COME.
*/
static SOCKET
	HELPER_CONNECT(struct S_HELPER *H)
{
	struct timeval	TV;
	fd_set			READY;
	uint8_t			SECRET[HELPER_SECRET];
	uint8_t			GOT[HELPER_SECRET];
	char			HEX[HELPER_SECRET * 2 + 1];
	WCHAR			ARGS[INWAY_WHO + 96];
	SOCKET			S;
	DWORD			START;
	DWORD			TIMEOUT;
	int				I;

	if (
		BCryptGenRandom(
			NULL,
			SECRET,
			sizeof(SECRET),
			BCRYPT_USE_SYSTEM_PREFERRED_RNG
		) != 0
	)
		return (INVALID_SOCKET);

	for (I = 0; I < HELPER_SECRET; ++I)
		snprintf(HEX + I * 2, 3, "%02x", SECRET[I]);

	swprintf(
		ARGS,
		INWAY_WHO + 96,
		L"-clip %u %hs \"%hs\"",
		(unsigned)H->PORT,
		HEX,
		H->WHO
	);
	H->PROCESS = SERVICE_START_AS_USER(ARGS);

	if (!H->PROCESS)
		return (INVALID_SOCKET);

	START = GetTickCount();

	while (
		GetTickCount() - START < 10000 &&
		WaitForSingleObject(H->STOP, 0) == WAIT_TIMEOUT &&
		WaitForSingleObject(H->PROCESS, 0) == WAIT_TIMEOUT
	)
	{
		FD_ZERO(&READY);
		FD_SET(H->LISTEN, &READY);
		TV.tv_sec = 0;
		TV.tv_usec = 500000;

		if (select(0, &READY, NULL, NULL, &TV) != 1)
			continue ;

		S = accept(H->LISTEN, NULL, NULL);

		if (S == INVALID_SOCKET)
			continue ;

		TIMEOUT = 3000;
		setsockopt(
			S,
			SOL_SOCKET,
			SO_RCVTIMEO,
			(char *)&TIMEOUT,
			sizeof(TIMEOUT)
		);

		if (RECV_ALL(S, GOT, HELPER_SECRET) && SAME_SECRET(GOT, SECRET))
		{
			TIMEOUT = 0;
			setsockopt(
				S,
				SOL_SOCKET,
				SO_RCVTIMEO,
				(char *)&TIMEOUT,
				sizeof(TIMEOUT)
			);
			return (S);
		}

		closesocket(S); /* NOT OUR HELPER */
	}

	END_PROCESS(H);
	return (INVALID_SOCKET);
}

/* ONE HELPER AT A TIME, FOR AS LONG AS THE SESSION LASTS */
static DWORD WINAPI
	HELPER_THREAD(LPVOID PARAMETER)
{
	struct S_HELPER	*H;
	uint8_t			*BUFFER;
	uint32_t		CAP;
	uint32_t		SIZE;
	uint32_t		TYPE;
	uint32_t		CAN;
	SOCKET			S;
	int				HAVE_CAN;

	H = (struct S_HELPER *)PARAMETER;
	BUFFER = NULL;
	CAP = 0;

	while (WaitForSingleObject(H->STOP, 0) == WAIT_TIMEOUT && !H->NET_GONE)
	{
		S = HELPER_CONNECT(H);

		if (S == INVALID_SOCKET)
		{
			WaitForSingleObject(H->STOP, HELPER_RETRY_MS);
			continue ;
		}

		EnterCriticalSection(&H->LOCK);
		LINK_INIT(&H->LINK, S);
		H->UP = 1;
		CAN = H->CAN;
		HAVE_CAN = H->HAVE_CAN;
		LeaveCriticalSection(&H->LOCK);

		if (HAVE_CAN)
			LINK_SEND(&H->LINK, MSG_CAN, &CAN, sizeof(CAN), NULL, 0);

		while (RECV_MSG(S, &TYPE, &BUFFER, &SIZE, &CAP, HELPER_MAX_MSG))
		{
			if (TYPE == HELPER_ACK)
				SetEvent(H->ACK);
			else if (
				IS_CLIP_MSG(TYPE) &&
				!LINK_SEND(H->NET, TYPE, BUFFER, SIZE, NULL, 0)
			)
			{
				H->NET_GONE = 1;
				break ;
			}
		}

		EnterCriticalSection(&H->LOCK);
		H->UP = 0; /* NO HELPER_RECEIVE() USES THE LINK AFTER THIS */
		LeaveCriticalSection(&H->LOCK);
		SetEvent(H->ACK); /* NOBODY WAITS FOR A HELPER THAT IS GONE */
		shutdown(S, SD_BOTH);
		closesocket(S);
		LINK_FREE(&H->LINK);
		END_PROCESS(H);
	}

	free(BUFFER);
	return (0);
}

struct S_HELPER
	*HELPER_START(struct S_LINK *LINK, const char *WHO)
{
	struct S_HELPER	*H;

	H = (struct S_HELPER *)calloc(1, sizeof(*H));

	if (!H)
		return (NULL);

	InitializeCriticalSection(&H->LOCK);
	H->NET = LINK;
	snprintf(H->WHO, sizeof(H->WHO), "%s", WHO);
	H->ACK = CreateEventW(NULL, FALSE, FALSE, NULL);
	H->STOP = CreateEventW(NULL, TRUE, FALSE, NULL);
	H->LISTEN = LOOPBACK_LISTENER(&H->PORT);

	if (H->ACK && H->STOP && H->LISTEN != INVALID_SOCKET)
		H->THREAD = CreateThread(NULL, 0, HELPER_THREAD, H, 0, NULL);

	if (H->THREAD)
		return (H);

	if (H->LISTEN != INVALID_SOCKET)
		closesocket(H->LISTEN);

	if (H->ACK)
		CloseHandle(H->ACK);

	if (H->STOP)
		CloseHandle(H->STOP);

	DeleteCriticalSection(&H->LOCK);
	free(H);
	return (NULL);
}

/*
# A CLIPBOARD MESSAGE FROM THE OTHER PC, TO THE HELPER. WITHOUT A HELPER (NOBODY
# SIGNED IN) IT IS DROPPED; ONLY MSG_CAN IS KEPT FOR THE NEXT ONE.
*/
void
	HELPER_RECEIVE(
		struct S_HELPER *H,
		uint32_t TYPE,
		const uint8_t *DATA,
		uint32_t SIZE
	)
{
	HANDLE	WAKE[2];
	int		SENT;
	int		WAIT_FOR_SET;

	if (!H)
		return ;

	WAIT_FOR_SET = (
		TYPE == MSG_CLIP_TEXT ||
		TYPE == MSG_CLIP_LIST ||
		TYPE == MSG_CLIP_END
	);
	SENT = 0;
	EnterCriticalSection(&H->LOCK);

	if (TYPE == MSG_CAN && SIZE >= sizeof(H->CAN))
	{
		memcpy(&H->CAN, DATA, sizeof(H->CAN));
		H->HAVE_CAN = 1;
	}

	if (H->UP)
	{
		if (WAIT_FOR_SET)
			ResetEvent(H->ACK);

		SENT = LINK_SEND(&H->LINK, TYPE, DATA, SIZE, NULL, 0);
	}

	LeaveCriticalSection(&H->LOCK);

	/* CTRL + V MAY COME RIGHT BEHIND IT: IT WAITS UNTIL THIS IS PASTEABLE */
	if (SENT && WAIT_FOR_SET)
	{
		WAKE[0] = H->ACK;
		WAKE[1] = H->STOP;
		WaitForMultipleObjects(2, WAKE, FALSE, 3000);
	}
}

void
	HELPER_STOP(struct S_HELPER *H)
{
	if (!H)
		return ;

	SetEvent(H->STOP);
	EnterCriticalSection(&H->LOCK);

	if (H->UP)
		shutdown(H->LINK.S, SD_BOTH);

	LeaveCriticalSection(&H->LOCK);

	/* STILL BUSY AFTER 8 SECONDS: IT IS LEFT, NOT FREED UNDER ITS FEET */
	if (WaitForSingleObject(H->THREAD, 8000) == WAIT_TIMEOUT)
		return ;

	CloseHandle(H->THREAD);
	closesocket(H->LISTEN);
	CloseHandle(H->ACK);
	CloseHandle(H->STOP);
	DeleteCriticalSection(&H->LOCK);
	free(H);
}
/*   /\   #==========================================================#   /\   */
/*  //\\  |                    THE SERVICE'S SIDE                    |  //\\  */
/* '""""' #==========================================================# '""""' */

/* .,,,,. #==========================================================# .,,,,. */
/*  \\//  |                    THE HELPER ITSELF                     |  \\//  */
/*   \/   #==========================================================#   \/   */
static int
	HEX_DIGIT(char C)
{
	if (C >= '0' && C <= '9')
		return (C - '0');

	if (C >= 'a' && C <= 'f')
		return (C - 'a' + 10);

	if (C >= 'A' && C <= 'F')
		return (C - 'A' + 10);

	return (-1);
}

/*
# "INWAY.EXE -CLIP <PORT> <SECRET> <WHO>", AS THE PERSON SIGNED IN: THE SAME
# CLIPBOARD CODE AS A NORMAL INWAY, ITS MESSAGES GO THROUGH THE SERVICE. IT
# ENDS WHEN THE SERVICE CLOSES THE CONNECTION.
*/
int
	HELPER_MAIN(const char *PORT, const char *SECRET, const char *WHO)
{
	struct sockaddr_in	A;
	struct S_LINK		LINK;
	struct S_CLIP		*C;
	uint8_t				KEY[HELPER_SECRET];
	uint8_t				*BUFFER;
	uint32_t			CAP;
	uint32_t			SIZE;
	uint32_t			TYPE;
	SOCKET				S;
	int					HIGH;
	int					LOW;
	int					I;

	if (strlen(SECRET) != HELPER_SECRET * 2 || atoi(PORT) <= 0)
		return (1);

	for (I = 0; I < HELPER_SECRET; ++I)
	{
		HIGH = HEX_DIGIT(SECRET[I * 2]);
		LOW = HEX_DIGIT(SECRET[I * 2 + 1]);

		if (HIGH < 0 || LOW < 0)
			return (1);

		KEY[I] = (uint8_t)(HIGH * 16 + LOW);
	}

	S = socket(AF_INET, SOCK_STREAM, IPPROTO_TCP);

	if (S == INVALID_SOCKET)
		return (1);

	memset(&A, 0, sizeof(A));
	A.sin_family = AF_INET;
	A.sin_port = htons((u_short)atoi(PORT));
	A.sin_addr.s_addr = htonl(INADDR_LOOPBACK);

	if (
		connect(S, (struct sockaddr *)&A, sizeof(A)) != 0 ||
		!SEND_ALL(S, KEY, HELPER_SECRET)
	)
	{
		closesocket(S);
		return (1);
	}

	LINK_INIT(&LINK, S);
	C = CLIP_START(&LINK, WHO);
	BUFFER = NULL;
	CAP = 0;

	while (C && RECV_MSG(S, &TYPE, &BUFFER, &SIZE, &CAP, HELPER_MAX_MSG))
	{
		if (!IS_CLIP_MSG(TYPE))
			continue ;

		CLIP_RECEIVE(C, TYPE, BUFFER, SIZE); /* WAITS UNTIL IT IS SET */

		if (
			TYPE == MSG_CLIP_TEXT ||
			TYPE == MSG_CLIP_LIST ||
			TYPE == MSG_CLIP_END
		)
			LINK_SEND(&LINK, HELPER_ACK, NULL, 0, NULL, 0);
	}

	shutdown(S, SD_BOTH);
	CLIP_STOP(C);
	closesocket(S);
	LINK_FREE(&LINK);
	free(BUFFER);
	return (0);
}
/*   /\   #==========================================================#   /\   */
/*  //\\  |                    THE HELPER ITSELF                     |  //\\  */
/* '""""' #==========================================================# '""""' */
