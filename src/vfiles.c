/******************************************************************************\
# C - vfiles                                     #       Maximum Tension       #
################################################################################
#                                                #      -__            __-     #
# Teoman Deniz                                   #  :    :!1!-_    _-!1!:    : #
# maximum-tension.com                            #  ::                      :: #
#                                                #  :!:    : :: : :  :  ::::!: #
# +.....................++.....................+ #   :!:: :!:!1:!:!::1:::!!!:  #
# : C - Maximum Tension :: Create - 2026/12/09 : #   ::!::!!1001010!:!11!!::   #
# :---------------------::---------------------: #   :!1!!11000000000011!!:    #
# : License - GPL-3.0   :: Update - 2026/12/12 : #    ::::!!!1!!1!!!1!!!::     #
# +.....................++.....................+ #       ::::!::!:::!::::      #
\******************************************************************************/

/*
# TWO THREADS PER SESSION:
# - THE WINDOW THREAD (PASTING SIDE) OWNS THE CLIPBOARD OBJECT. EXPLORER CALLS
#   INTO IT FROM ITS OWN PROCESS, SO EVERY CALL ARRIVES HERE AS A WINDOW
#   MESSAGE AND RUNS ON THIS THREAD. IT MAY WAIT FOR BYTES IN STREAM_READ():
#   ONLY ITS OWN EXPLORER CALLS WAIT WITH IT.
# - THE SERVER THREAD (COPYING SIDE) ANSWERS MSG_CLIP_PULL: IT READS THE FILE
#   AND SENDS IT IN 64 KB PIECES.
# THE NETWORK THREAD ONLY HANDS THINGS OVER (VF_PIECE, VF_PULL), IT NEVER
# WAITS FOR A FILE. NOTHING IS SENT WHILE THE LOCK IS HELD: A FULL NETWORK
# MUST NEVER STOP THE NETWORK THREAD, IT HAS TO KEEP READING.
# A SESSION THAT ENDS (VF_STOP) WAKES EVERY READ() UP WITH AN ERROR AND TAKES
# THE VIRTUAL FILES OFF THE CLIPBOARD. THE MEMORY STAYS UNTIL THE LAST
# REFERENCE IS GONE (EXPLORER MAY STILL HOLD A STREAM FOR A MOMENT).
*/

/* **************************** [v] INCLUDES [v] **************************** */
#include "inway.h"
/******* """""""""
 * #define _WIN32_WINNT
 * #define CLIP_SIZE_UNKNOWN
 * #define COBJMACROS
 * #define INWAY_WHO
 * #define MSG_CLIP_FAIL
 * #define MSG_CLIP_LIST
 * #define MSG_CLIP_PIECE
 * #define MSG_CLIP_PULL
 * #define WIN32_LEAN_AND_MEAN
 * struct S_CLIP_ITEM;
 * struct S_CLIP_PIECE;
 * struct S_CLIP_PULL;
 */
#include <windows.h>
/******* """""""""""
 * #define CALLBACK
 * #define FILE_ATTRIBUTE_DIRECTORY
 * #define FILE_ATTRIBUTE_NORMAL
 * #define FILE_ATTRIBUTE_REPARSE_POINT
 * #define FILE_BEGIN
 * #define FILE_FLAG_SEQUENTIAL_SCAN
 * #define FILE_SHARE_DELETE
 * #define FILE_SHARE_READ
 * #define FILE_SHARE_WRITE
 * #define GENERIC_READ
 * #define GHND
 * #define GMEM_MOVEABLE
 * #define GWLP_USERDATA
 * #define HWND_MESSAGE
 * #define INFINITE
 * #define INVALID_HANDLE_VALUE
 * #define OPEN_EXISTING
 * #define WAIT_OBJECT_0
 * #define WAIT_TIMEOUT
 * #define WINAPI
 * #define WM_APP
 * #define WM_CLOSE
 * #define WM_DESTROY
 * enum GET_FILEEX_INFO_LEVELS;
 * typedef	CRITICAL_SECTION;
 * typedef	FILETIME;
 * typedef	HGLOBAL;
 * typedef	LARGE_INTEGER;
 * typedef	MSG;
 * typedef	SECURITY_DESCRIPTOR;
 * typedef	ULARGE_INTEGER;
 * typedef	WIN32_FILE_ATTRIBUTE_DATA;
 * typedef	WIN32_FIND_DATAW;
 * typedef	WNDCLASSW;
 * BOOL		CloseHandle(HANDLE);
 * HANDLE	CreateEventW(LPSECURITY_ATTRIBUTES, BOOL, BOOL, LPCWSTR);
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
 * void		DeleteCriticalSection(LPCRITICAL_SECTION);
 * BOOL		DestroyWindow(HWND);
 * LRESULT	DispatchMessageW(const MSG *);
 * void		EnterCriticalSection(LPCRITICAL_SECTION);
 * BOOL		FindClose(HANDLE);
 * HANDLE	FindFirstFileW(LPCWSTR, LPWIN32_FIND_DATAW);
 * BOOL		FindNextFileW(HANDLE, LPWIN32_FIND_DATAW);
 * DWORD	GetClipboardSequenceNumber(void);
 * BOOL		GetFileAttributesExW(LPCWSTR, GET_FILEEX_INFO_LEVELS, LPVOID);
 * BOOL		GetMessageW(LPMSG, HWND, UINT, UINT);
 * HMODULE	GetModuleHandleW(LPCWSTR);
 * void		GetSystemTimeAsFileTime(LPFILETIME);
 * DWORD	GetTickCount(void);
 * LONG_PTR	GetWindowLongPtrW(HWND, int);
 * HGLOBAL	GlobalAlloc(UINT, SIZE_T);
 * HGLOBAL	GlobalFree(HGLOBAL);
 * LPVOID	GlobalLock(HGLOBAL);
 * SIZE_T	GlobalSize(HGLOBAL);
 * BOOL		GlobalUnlock(HGLOBAL);
 * void		InitializeCriticalSection(LPCRITICAL_SECTION);
 * BOOL		IsClipboardFormatAvailable(UINT);
 * void		LeaveCriticalSection(LPCRITICAL_SECTION);
 * HLOCAL	LocalFree(HLOCAL);
 * int		lstrcmpW(LPCWSTR, LPCWSTR);
 * LPWSTR	lstrcpynW(LPWSTR, LPCWSTR, int);
 * int		lstrlenW(LPCWSTR);
 * BOOL		MakeAbsoluteSD(
 * 	PSECURITY_DESCRIPTOR,
 * 	PSECURITY_DESCRIPTOR,
 * 	LPDWORD,
 * 	PACL,
 * 	LPDWORD,
 * 	PACL,
 * 	LPDWORD,
 * 	PSID,
 * 	LPDWORD,
 * 	PSID,
 * 	LPDWORD
 * );
 * BOOL		PostMessageW(HWND, UINT, WPARAM, LPARAM);
 * void		PostQuitMessage(int);
 * BOOL		ReadFile(HANDLE, LPVOID, DWORD, LPDWORD, LPOVERLAPPED);
 * ATOM		RegisterClassW(const WNDCLASSW *);
 * UINT		RegisterClipboardFormatW(LPCWSTR);
 * BOOL		ResetEvent(HANDLE);
 * BOOL		SetEvent(HANDLE);
 * BOOL		SetFilePointerEx(HANDLE, LARGE_INTEGER, PLARGE_INTEGER, DWORD);
 * LONG_PTR	SetWindowLongPtrW(HWND, int, LONG_PTR);
 * void		Sleep(DWORD);
 * DWORD	WaitForSingleObject(HANDLE, DWORD);
 */
#include <sddl.h>
/******* """"""""
 * #define SDDL_REVISION_1
 * BOOL	ConvertStringSecurityDescriptorToSecurityDescriptorW(
 * 	LPCWSTR,
 * 	DWORD,
 * 	PSECURITY_DESCRIPTOR *,
 * 	PULONG
 * );
 */
#include <ole2.h>
/******* """"""""
 * #define DATA_S_SAMEFORMATETC
 * #define DATADIR_GET
 * #define DROPEFFECT_COPY
 * #define DV_E_FORMATETC
 * #define DV_E_LINDEX
 * #define DV_E_TYMED
 * #define DVASPECT_CONTENT
 * #define E_NOINTERFACE
 * #define E_NOTIMPL
 * #define E_OUTOFMEMORY
 * #define EOAC_NONE
 * #define IDataObject_GetData(This, pformatetcIn, pmedium)
 * #define IDataObject_Release(This)
 * #define IsEqualIID(riid1, riid2)
 * #define IStream_AddRef(This)
 * #define IStream_Read(This, pv, cb, pcbRead)
 * #define IStream_Release(This)
 * #define IStream_Seek(This, dlibMove, dwOrigin, plibNewPosition)
 * #define IStream_SetSize(This, libNewSize)
 * #define IStream_Write(This, pv, cb, pcbWritten)
 * #define OLE_E_ADVISENOTSUPPORTED
 * #define RPC_C_AUTHN_LEVEL_DEFAULT
 * #define RPC_C_IMP_LEVEL_IDENTIFY
 * #define STATFLAG_NONAME
 * #define STG_E_ACCESSDENIED
 * #define STG_E_INSUFFICIENTMEMORY
 * #define STG_E_INVALIDFUNCTION
 * #define STG_E_READFAULT
 * #define STGM_READ
 * #define STGTY_STREAM
 * #define STREAM_SEEK_CUR
 * #define STREAM_SEEK_END
 * #define STREAM_SEEK_SET
 * #define TYMED_HGLOBAL
 * #define TYMED_ISTREAM
 * typedef	FORMATETC;
 * typedef	IAdviseSink;
 * typedef	IDataObject;
 * typedef	IDataObjectVtbl;
 * typedef	IEnumFORMATETC;
 * typedef	IEnumSTATDATA;
 * typedef	IStream;
 * typedef	IStreamVtbl;
 * typedef	STATSTG;
 * typedef	STGMEDIUM;
 * IID		IID_IDataObject;
 * IID		IID_ISequentialStream;
 * IID		IID_IStream;
 * IID		IID_IUnknown;
 * HRESULT	CoGetInterfaceAndReleaseStream(LPSTREAM, REFIID, LPVOID *);
 * HRESULT	CoInitializeEx(LPVOID, DWORD);
 * HRESULT	CoInitializeSecurity(
 * 	PSECURITY_DESCRIPTOR,
 * 	LONG,
 * 	SOLE_AUTHENTICATION_SERVICE *,
 * 	void *,
 * 	DWORD,
 * 	DWORD,
 * 	void *,
 * 	DWORD,
 * 	void *
 * );
 * HRESULT	CoMarshalInterThreadInterfaceInStream(
 * 	REFIID,
 * 	LPUNKNOWN,
 * 	LPSTREAM *
 * );
 * HRESULT	CoReleaseMarshalData(LPSTREAM);
 * LPVOID	CoTaskMemAlloc(SIZE_T);
 * void		CoUninitialize(void);
 * HRESULT	CreateStreamOnHGlobal(HGLOBAL, BOOL, LPSTREAM *);
 * HRESULT	OleGetClipboard(LPDATAOBJECT *);
 * HRESULT	OleInitialize(LPVOID);
 * HRESULT	OleIsCurrentClipboard(LPDATAOBJECT);
 * HRESULT	OleSetClipboard(LPDATAOBJECT);
 * void		OleUninitialize(void);
 * void		ReleaseStgMedium(LPSTGMEDIUM);
 */
#include <shlobj.h>
/******* """"""""""
 * #define FD_ATTRIBUTES
 * #define FD_FILESIZE
 * #define FD_PROGRESSUI
 * #define FD_WRITESTIME
 * typedef	FILEDESCRIPTORW;
 * typedef	FILEGROUPDESCRIPTORW;
 * HRESULT	SHCreateStdEnumFmtEtc(UINT, const FORMATETC *, IEnumFORMATETC **);
 */
#include <shldisp.h>
/******* """"""""""
 * typedef	IDataObjectAsyncCapability;
 * typedef	IDataObjectAsyncCapabilityVtbl;
 */
#include <stddef.h>
/******* """"""""""
 * #define offsetof(TYPE, MEMBER)
 */
#include <stdio.h>
/******* """""""""
 * int	snprintf(char *, size_t, const char *, ...);
 */
#include <stdlib.h>
/******* """"""""""
 * void	*calloc(size_t, size_t);
 * void	free(void *);
 * void	*malloc(size_t);
 * void	*realloc(void *, size_t);
 */
#include <string.h>
/******* """"""""""
 * #define NULL
 * typedef	size_t;
 * void	*memcpy(void *, const void *, size_t);
 * void	*memset(void *, int, size_t);
 */
#include <wchar.h>
/******* """"""""
 * wchar_t	*wcsrchr(const wchar_t *, wchar_t);
 */
#include <stdint.h>
/******* """"""""""
 * typedef	int64_t;
 * typedef	uint32_t;
 * typedef	uint64_t;
 * typedef	uint8_t;
 */
#include "text.h"
/******* """"""""
 * struct S_TEXT;
 * void	TEXT_ADD(struct S_TEXT *, const char *);
 * void	TEXT_ADDF(struct S_TEXT *, const char *, ...);
 * void	TEXT_ADDN(struct S_TEXT *, const char *, size_t);
 * void	TEXT_FREE(struct S_TEXT *);
 */
#include "lang.h"
/******* """"""""
 * enum E_STR;
 * const char	*LANG(enum E_STR);
 */
#include "console.h"
/******* """""""""""
 * void			NOTIFY(const char *, ...);
 * const char	*SYM(const char *, const char *);
 */
#include "net.h"
/******* """""""
 * struct S_LINK;
 * int	LINK_SEND(
 * 	struct S_LINK *,
 * 	uint32_t,
 * 	const void *,
 * 	uint32_t,
 * 	const void *,
 * 	uint32_t
 * );
 */
#include "clipboard.h"
/******* """""""""""""
 * #define CLIP_CHUNK
 * #define CLIP_MAX_TEXT
 */
#include "vfiles.h"
/******* """"""""""
 * struct S_VF;
 */
/* **************************** [^] INCLUDES [^] **************************** */

#define VF_WINDOW (4U << 20) /* ONE MSG_CLIP_PULL ASKS FOR THIS MUCH */
#define VF_AHEAD (8U << 20) /* ASKED FOR BUT NOT READ YET, AT MOST */
#define VF_PATIENCE_MS 60000 /* NOT ONE BYTE FOR THIS LONG: THE FILE FAILS */
#define VF_OFFERS 4 /* COPIES THE OTHER PC MAY STILL PASTE FROM */
#define VF_MAX_ITEMS 50000 /* MORE FILES IN ONE COPY: THE OLD WAY */
#define VF_MAX_QUEUE 64 /* MSG_CLIP_PULL WAITING FOR THE SERVER, AT MOST */
#define VF_CLASS L"INWAY_VFILES"
#define WM_VF_SET (WM_APP + 1) /* LPARAM = STRUCT S_DATA *, WITH ITS REF */

/*
# WHO MAY CALL INTO INWAY: SYSTEM, ADMINS AND THE PEOPLE SIGNED IN AT THIS PC
# (RIGHTS "CCDC" = COM_RIGHTS_EXECUTE AND COM_RIGHTS_EXECUTE_LOCAL), AND
# PROGRAMS WITH MEDIUM INTEGRITY OR MORE (EXPLORER), ALSO WHEN INWAY RUNS AS
# SYSTEM OR AS ADMIN.
*/
#define VF_SDDL \
	L"O:BAG:BAD:(A;;CCDC;;;SY)(A;;CCDC;;;BA)(A;;CCDC;;;IU)S:(ML;;NX;;;ME)"

/* .,,,,. #==========================================================# .,,,,. */
/*  \\//  |                         THE DATA                         |  \\//  */
/*   \/   #==========================================================#   \/   */
/* A PIECE OF A FILE THAT ARRIVED AND WAS NOT READ YET */
struct	S_PIECE
{
	struct S_PIECE	*NEXT;
	uint32_t		LEN;
	uint32_t		USED; /* BYTES READ FROM IT ALREADY */
	uint8_t			DATA[];
};

/* ONE FILE EXPLORER IS READING (FILECONTENTS) */
struct	S_STREAM
{
	IStreamVtbl		*lpVtbl; /* FIRST: THIS IS AN ISTREAM */
	volatile LONG	REFS;
	struct S_VF		*V;
	struct S_STREAM	*NEXT; /* IN V->STREAMS */
	uint32_t		ID; /* WHICH COPY */
	uint32_t		INDEX; /* WHICH ITEM OF ITS LIST */
	uint64_t		SIZE; /* CLIP_SIZE_UNKNOWN: UNTIL THE EMPTY PIECE */
	FILETIME		TIME;
	WCHAR			NAME[MAX_PATH]; /* WITHOUT ITS FOLDERS */
	uint64_t		POS; /* THE NEXT BYTE READ() GIVES */
	uint64_t		GOT_END; /* RIGHT AFTER THE LAST BYTE THAT ARRIVED */
	uint64_t		ASKED_END; /* RIGHT AFTER THE LAST BYTE ASKED FOR */
	struct S_PIECE	*FIRST; /* THE BYTES FROM POS TO GOT_END */
	struct S_PIECE	*LAST;
	int				ENDED; /* THE OTHER PC SAID: IT ENDS AT GOT_END */
	int				FAILED;
	HANDLE			ARRIVED; /* A PIECE CAME, OR THE SESSION ENDED */
};

/* ONE ITEM OF A COPY ON THE OTHER PC */
struct	S_IN_ITEM
{
	uint64_t	SIZE;
	FILETIME	TIME;
	int			IS_FOLDER;
	WCHAR		*NAME; /* "FOLDER\FILE.TXT", IN S_DATA.NAMES */
};

/* THE CLIPBOARD OBJECT: THE VIRTUAL FILES OF ONE COPY */
struct	S_DATA
{
	IDataObjectVtbl					*lpVtbl; /* FIRST: AN IDATAOBJECT */
	IDataObjectAsyncCapabilityVtbl	*ASYNC; /* EXPLORER COPIES IN THE BACK */
	volatile LONG					REFS;
	struct S_VF						*V;
	uint32_t						ID;
	uint32_t						COUNT;
	struct S_IN_ITEM				*ITEMS;
	WCHAR							*NAMES;
	BOOL							IN_OPERATION;
};

/* ONE ITEM OF A COPY MADE ON THIS PC */
struct	S_OUT_ITEM
{
	WCHAR		*FULL; /* THE FILE HERE; NULL: A FOLDER OR A VIRTUAL FILE */
	uint64_t	SIZE;
	int			IS_FOLDER;
	int			LINDEX; /* VIRTUAL FILE: ITS NUMBER IN THE CLIPBOARD OBJECT */
};

/* A COPY MADE ON THIS PC THAT THE OTHER PC MAY PASTE */
struct	S_OFFER
{
	struct S_OFFER		*NEXT; /* IN V->TRASH */
	uint32_t			ID;
	uint32_t			COUNT;
	struct S_OUT_ITEM	*ITEMS;
	int					TOLD; /* "%S IS PASTING" WAS SAID */
	IStream				*MARSHALED; /* VIRTUAL: THE OBJECT, NOT OPENED YET */
	IDataObject			*SOURCE; /* VIRTUAL: THE OBJECT, SERVER THREAD ONLY */
};

struct	S_PULL_JOB
{
	struct S_PULL_JOB	*NEXT;
	struct S_CLIP_PULL	P;
};

/* THE FILE THE SERVER HAS OPEN: THE NEXT PULL IS USUALLY FOR THE SAME ONE */
struct	S_CACHE
{
	int			OPEN;
	uint32_t	ID;
	uint32_t	INDEX;
	HANDLE		FILE; /* A FILE ON THIS PC */
	IStream		*STREAM; /* OR A VIRTUAL FILE */
	uint64_t	POS;
};

struct	S_VF
{
	volatile LONG		REFS; /* THE SESSION, EACH THREAD, OBJECT, STREAM */
	CRITICAL_SECTION	LOCK;
	struct S_LINK		*LINK; /* NULL ONCE THE SESSION ENDED */
	int					SENDING; /* LINK_SEND() CALLS GOING ON */
	int					STOPPING;
	char				WHO[INWAY_WHO];
	volatile LONG		*IGNORE_SEQ; /* OF CLIPBOARD.C: NOT OUR OWN COPY */
	/* PASTING SIDE */
	HANDLE				WINDOW_THREAD;
	HWND				WINDOW;
	HANDLE				READY;
	HANDLE				SET_DONE;
	int					SET_OK;
	struct S_DATA		*CURRENT; /* ON THE CLIPBOARD, WINDOW THREAD ONLY */
	struct S_STREAM		*STREAMS;
	/* COPYING SIDE */
	HANDLE				SERVER;
	HANDLE				WAKE;
	struct S_OFFER		*OFFERS[VF_OFFERS];
	int					NEXT_OFFER;
	struct S_OFFER		*TRASH; /* REPLACED: THE SERVER FREES THEM */
	struct S_PULL_JOB	*QUEUE;
	struct S_PULL_JOB	*QUEUE_END;
	int					QUEUED;
};

/* EVERY ITEM OF ONE COPY, AND THE MSG_CLIP_LIST MESSAGE FOR IT */
struct	S_BUILD
{
	struct S_OFFER	*O;
	struct S_TEXT	LIST;
	uint32_t		CAP; /* ITEMS O HAS ROOM FOR */
	volatile LONG	*CANCEL;
	int				TOO_MUCH;
};

/* **************************** [v] GLOBALS [v] ***************************** */
static volatile LONG	G__COM_OK__ = 0;
static volatile LONG	G__CLASS_DONE__ = 0;
static volatile LONG	G__NO_CANCEL__ = 0;
static UINT				G__CF_GROUP__ = 0; /* "FILEGROUPDESCRIPTORW" */
static UINT				G__CF_CONTENTS__ = 0; /* "FILECONTENTS" */
static UINT				G__CF_EFFECT__ = 0; /* "PREFERRED DROPEFFECT" */
static const GUID		G__IID_ASYNC__ = {
	0X3D8B0590,
	0XF691,
	0X11D2,
	{0X8E, 0XA9, 0X00, 0X60, 0X97, 0XDF, 0X5B, 0XD4}
};
/* **************************** [^] GLOBALS [^] ***************************** */
/*   /\   #==========================================================#   /\   */
/*  //\\  |                         THE DATA                         |  //\\  */
/* '""""' #==========================================================# '""""' */

/* .,,,,. #==========================================================# .,,,,. */
/*  \\//  |                      SMALL HELPERS                       |  \\//  */
/*   \/   #==========================================================#   \/   */
static void
	TELL(enum E_STR ID, const char *WHO)
{
	struct S_TEXT	T = {0};

	TEXT_ADDF(&T, "  {d}%s ", SYM("●", "*"));
	TEXT_ADDF(&T, LANG(ID), WHO);
	TEXT_ADD(&T, "{0}");
	NOTIFY("%s", T.DATA);
	TEXT_FREE(&T);
}

static void
	FORMATS(void)
{
	if (G__CF_GROUP__)
		return ;

	G__CF_CONTENTS__ = RegisterClipboardFormatW(L"FileContents");
	G__CF_EFFECT__ = RegisterClipboardFormatW(L"Preferred DropEffect");
	G__CF_GROUP__ = RegisterClipboardFormatW(L"FileGroupDescriptorW");
}

/* "A\B" + "C" -> NEW MEMORY "A\B\C" */
static WCHAR
	*JOIN(const WCHAR *A, const WCHAR *B)
{
	const size_t	LA = (size_t)lstrlenW(A);
	const size_t	LB = (size_t)lstrlenW(B);
	WCHAR			*OUTPUT;

	OUTPUT = (WCHAR *)malloc((LA + LB + 2) * sizeof(WCHAR));

	if (!OUTPUT)
		return (NULL);

	memcpy(OUTPUT, A, LA * sizeof(WCHAR));
	OUTPUT[LA] = L'\\';
	memcpy(OUTPUT + LA + 1, B, (LB + 1) * sizeof(WCHAR));
	return (OUTPUT);
}

static WCHAR
	*DUP(const WCHAR *TEXT)
{
	const size_t	BYTES = ((size_t)lstrlenW(TEXT) + 1) * sizeof(WCHAR);
	WCHAR			*OUTPUT;

	OUTPUT = (WCHAR *)malloc(BYTES);

	if (OUTPUT)
		memcpy(OUTPUT, TEXT, BYTES);

	return (OUTPUT);
}

/*
# A PATH FROM THE OTHER PC MUST STAY INSIDE THE FOLDER IT IS PASTED IN: NO
# "..", NO DRIVE, NO LEADING SLASH, NOTHING EMPTY. "/" IS TURNED INTO "\".
*/
static int
	SAFE_PATH(WCHAR *NAME)
{
	WCHAR	*P;
	WCHAR	*START;

	if (!NAME[0] || NAME[0] == L'\\' || NAME[0] == L'/')
		return (0);

	for (P = NAME; *P; ++P)
	{
		if (*P == L'/')
			*P = L'\\';

		if (*P == L':' || *P < 32)
			return (0);
	}

	START = NAME;

	for (P = NAME; ; ++P)
	{
		if (*P == L'\\' || *P == L'\0')
		{
			if (
				P == START ||
				(P - START == 2 && START[0] == L'.' && START[1] == L'.') ||
				(P - START == 1 && START[0] == L'.')
			)
				return (0);

			if (*P == L'\0')
				break ;

			START = P + 1;
		}
	}

	return (1);
}

static void
	VF_HOLD(struct S_VF *V)
{
	InterlockedIncrement(&V->REFS);
}

static void
	VF_DROP(struct S_VF *V)
{
	struct S_PULL_JOB	*JOB;

	if (InterlockedDecrement(&V->REFS) != 0)
		return ;

	while (V->QUEUE)
	{
		JOB = V->QUEUE;
		V->QUEUE = JOB->NEXT;
		free(JOB);
	}

	if (V->READY)
		CloseHandle(V->READY);

	if (V->SET_DONE)
		CloseHandle(V->SET_DONE);

	if (V->WAKE)
		CloseHandle(V->WAKE);

	DeleteCriticalSection(&V->LOCK);
	free(V);
}

/* LINK_SEND(), NEVER WITH THE LOCK HELD. 0 ONCE THE SESSION ENDED */
static int
	VF_SEND(
		struct S_VF *V,
		uint32_t TYPE,
		const void *A,
		uint32_t LA,
		const void *B,
		uint32_t LB
	)
{
	struct S_LINK	*LINK;
	int				OK;

	EnterCriticalSection(&V->LOCK);
	LINK = V->LINK;

	if (LINK)
		++V->SENDING;

	LeaveCriticalSection(&V->LOCK);

	if (!LINK)
		return (0);

	OK = LINK_SEND(LINK, TYPE, A, LA, B, LB);
	EnterCriticalSection(&V->LOCK);
	--V->SENDING;
	LeaveCriticalSection(&V->LOCK);
	return (OK);
}
/*   /\   #==========================================================#   /\   */
/*  //\\  |                      SMALL HELPERS                       |  //\\  */
/* '""""' #==========================================================# '""""' */

/* .,,,,. #==========================================================# .,,,,. */
/*  \\//  |                       COM SECURITY                       |  \\//  */
/*   \/   #==========================================================#   \/   */
/* VF_SDDL FOR EVERY CALL INTO THIS PROCESS. 1 WHEN IT WORKED */
static LONG
	COM_SECURITY(void)
{
	static SECURITY_DESCRIPTOR	SD;
	static DWORD				DACL[256];
	static DWORD				SACL[64];
	static DWORD				OWNER[32];
	static DWORD				GROUP[32];
	PSECURITY_DESCRIPTOR		RELATIVE_SD;
	DWORD						SD_SIZE;
	DWORD						DACL_SIZE;
	DWORD						SACL_SIZE;
	DWORD						OWNER_SIZE;
	DWORD						GROUP_SIZE;
	BOOL						MADE;
	HRESULT						HR;

	if (
		!ConvertStringSecurityDescriptorToSecurityDescriptorW(
			VF_SDDL,
			SDDL_REVISION_1,
			&RELATIVE_SD,
			NULL
		)
	)
		return (0);

	SD_SIZE = sizeof(SD);
	DACL_SIZE = sizeof(DACL);
	SACL_SIZE = sizeof(SACL);
	OWNER_SIZE = sizeof(OWNER);
	GROUP_SIZE = sizeof(GROUP);
	MADE = MakeAbsoluteSD(
		RELATIVE_SD,
		&SD,
		&SD_SIZE,
		(PACL)DACL,
		&DACL_SIZE,
		(PACL)SACL,
		&SACL_SIZE,
		(PSID)OWNER,
		&OWNER_SIZE,
		(PSID)GROUP,
		&GROUP_SIZE
	);
	LocalFree(RELATIVE_SD);

	if (!MADE)
		return (0);

	HR = CoInitializeSecurity(
		&SD,
		-1,
		NULL,
		NULL,
		RPC_C_AUTHN_LEVEL_DEFAULT,
		RPC_C_IMP_LEVEL_IDENTIFY,
		NULL,
		EOAC_NONE,
		NULL
	);
	return (SUCCEEDED(HR));
}

/*
# COM SECURITY IS SET ONCE PER PROCESS, BEFORE ANYTHING ELSE USES COM. THIS
# THREAD JOINS THE PROCESS'S MULTI THREADED APARTMENT, SETS IT, AND THEN
# ONLY SLEEPS: WHILE IT LIVES, THE APARTMENT AND THE SETTING STAY.
*/
static DWORD WINAPI
	COM_THREAD(LPVOID PARAMETER)
{
	if (SUCCEEDED(CoInitializeEx(NULL, COINIT_MULTITHREADED)))
		InterlockedExchange(&G__COM_OK__, COM_SECURITY());

	SetEvent((HANDLE)PARAMETER);
	Sleep(INFINITE);
	return (0);
}

int
	VF_INIT(void)
{
	HANDLE	DONE;
	HANDLE	THREAD;

	FORMATS();
	DONE = CreateEventW(NULL, TRUE, FALSE, NULL);

	if (!DONE)
		return (0);

	THREAD = CreateThread(NULL, 0, COM_THREAD, DONE, 0, NULL);

	if (THREAD)
	{
		WaitForSingleObject(DONE, INFINITE);
		CloseHandle(THREAD);
	}

	CloseHandle(DONE);
	return ((int)G__COM_OK__);
}
/*   /\   #==========================================================#   /\   */
/*  //\\  |                       COM SECURITY                       |  //\\  */
/* '""""' #==========================================================# '""""' */

/* .,,,,. #==========================================================# .,,,,. */
/*  \\//  |               ONE FILE EXPLORER IS READING               |  \\//  */
/*   \/   #==========================================================#   \/   */
static void
	DROP_PIECES(struct S_STREAM *S)
{
	struct S_PIECE	*P;

	while (S->FIRST)
	{
		P = S->FIRST;
		S->FIRST = P->NEXT;
		free(P);
	}

	S->LAST = NULL;
}

/* THE BYTES THAT ARRIVED ALREADY, INTO OUTPUT. CALLED WITH THE LOCK */
static ULONG
	TAKE(struct S_STREAM *S, uint8_t *OUTPUT, ULONG WANT)
{
	struct S_PIECE	*P;
	ULONG			DONE;
	ULONG			N;

	DONE = 0;

	while (DONE < WANT && S->FIRST)
	{
		P = S->FIRST;
		N = P->LEN - P->USED;

		if (N > WANT - DONE)
			N = WANT - DONE;

		memcpy(OUTPUT + DONE, P->DATA + P->USED, N);
		P->USED += N;
		DONE += N;
		S->POS += N;

		if (P->USED == P->LEN)
		{
			S->FIRST = P->NEXT;

			if (!S->FIRST)
				S->LAST = NULL;

			free(P);
		}
	}

	return (DONE);
}

static int
	AT_END(const struct S_STREAM *S)
{
	if (S->SIZE != CLIP_SIZE_UNKNOWN && S->POS >= S->SIZE)
		return (1);

	return (S->ENDED && S->POS >= S->GOT_END);
}

/* MSG_CLIP_PULL REQUESTS THAT KEEP 8 MB ON THE WAY. CALLED WITH THE LOCK */
static int
	MORE_ASKS(struct S_STREAM *S, struct S_CLIP_PULL *ASK)
{
	uint64_t	LEN;
	int			N;

	N = 0;

	while (
		N < 2 &&
		!S->ENDED &&
		!S->FAILED &&
		S->ASKED_END - S->POS < VF_AHEAD &&
		(S->SIZE == CLIP_SIZE_UNKNOWN || S->ASKED_END < S->SIZE)
	)
	{
		LEN = VF_WINDOW;

		if (S->SIZE != CLIP_SIZE_UNKNOWN && S->SIZE - S->ASKED_END < LEN)
			LEN = S->SIZE - S->ASKED_END;

		ASK[N].ID = S->ID;
		ASK[N].INDEX = S->INDEX;
		ASK[N].OFFSET = S->ASKED_END;
		ASK[N].LENGTH = (uint32_t)LEN;
		S->ASKED_END += LEN;
		++N;
	}

	return (N);
}

static void
	SEND_ASKS(struct S_VF *V, const struct S_CLIP_PULL *ASK, int N)
{
	int	I;

	for (I = 0; I < N; ++I)
		VF_SEND(V, MSG_CLIP_PULL, &ASK[I], sizeof(ASK[I]), NULL, 0);
}

static HRESULT STDMETHODCALLTYPE
	STREAM_QUERY(IStream *SELF, REFIID IID, void **OUTPUT)
{
	if (
		IsEqualIID(IID, &IID_IUnknown) ||
		IsEqualIID(IID, &IID_ISequentialStream) ||
		IsEqualIID(IID, &IID_IStream)
	)
	{
		*OUTPUT = SELF;
		InterlockedIncrement(&((struct S_STREAM *)SELF)->REFS);
		return (S_OK);
	}

	*OUTPUT = NULL;
	return (E_NOINTERFACE);
}

static ULONG STDMETHODCALLTYPE
	STREAM_ADDREF(IStream *SELF)
{
	return ((ULONG)InterlockedIncrement(&((struct S_STREAM *)SELF)->REFS));
}

static ULONG STDMETHODCALLTYPE
	STREAM_RELEASE(IStream *SELF)
{
	struct S_STREAM	*S;
	struct S_STREAM	**AT;
	LONG			LEFT;

	S = (struct S_STREAM *)SELF;
	LEFT = InterlockedDecrement(&S->REFS);

	if (LEFT)
		return ((ULONG)LEFT);

	EnterCriticalSection(&S->V->LOCK);

	for (AT = &S->V->STREAMS; *AT && *AT != S; AT = &(*AT)->NEXT)
	{}

	if (*AT)
		*AT = S->NEXT;

	LeaveCriticalSection(&S->V->LOCK);
	DROP_PIECES(S);
	CloseHandle(S->ARRIVED);
	VF_DROP(S->V);
	free(S);
	return (0);
}

/*
# FILLS ALL OF OUTPUT UNLESS THE FILE ENDS: A SHORT READ WOULD LOOK LIKE THE
# END OF THE FILE. WAITS FOR THE OTHER PC WHEN NEEDED, AND ALWAYS LEAVES 8 MB
# ASKED FOR, SO THE NEXT READ USUALLY FINDS ITS BYTES ALREADY HERE.
*/
static HRESULT STDMETHODCALLTYPE
	STREAM_READ(IStream *SELF, void *OUTPUT, ULONG WANT, ULONG *GOT)
{
	struct S_STREAM		*S;
	struct S_VF			*V;
	struct S_CLIP_PULL	ASK[2];
	HRESULT				HR;
	ULONG				DONE;
	uint64_t			BEFORE;
	DWORD				QUIET;
	int					N;

	S = (struct S_STREAM *)SELF;
	V = S->V;
	HR = S_OK;
	DONE = 0;
	QUIET = GetTickCount();
	EnterCriticalSection(&V->LOCK);

	for (;;)
	{
		DONE += TAKE(S, (uint8_t *)OUTPUT + DONE, WANT - DONE);

		if (DONE == WANT || AT_END(S))
			break ;

		if (S->FAILED || !V->LINK || GetTickCount() - QUIET > VF_PATIENCE_MS)
		{
			S->FAILED = 1;
			HR = STG_E_READFAULT;
			break ;
		}

		N = MORE_ASKS(S, ASK);
		BEFORE = S->GOT_END;
		LeaveCriticalSection(&V->LOCK);
		SEND_ASKS(V, ASK, N);
		WaitForSingleObject(S->ARRIVED, 1000);
		EnterCriticalSection(&V->LOCK);

		if (S->GOT_END != BEFORE || S->ENDED)
			QUIET = GetTickCount();
	}

	N = MORE_ASKS(S, ASK); /* KEEP THE NEXT BYTES COMING */
	LeaveCriticalSection(&V->LOCK);
	SEND_ASKS(V, ASK, N);

	if (GOT)
		*GOT = DONE;

	return (HR);
}

static HRESULT STDMETHODCALLTYPE
	STREAM_WRITE(IStream *SELF, const void *DATA, ULONG SIZE, ULONG *DONE)
{
	(void)SELF;
	(void)DATA;
	(void)SIZE;

	if (DONE)
		*DONE = 0;

	return (STG_E_ACCESSDENIED);
}

/* ONLY WHEN EXPLORER REALLY JUMPS: THE BYTES ON THE WAY ARE THEN DROPPED */
static HRESULT STDMETHODCALLTYPE
	STREAM_MOVE(
		IStream *SELF,
		LARGE_INTEGER MOVE,
		DWORD FROM,
		ULARGE_INTEGER *NEW_POS
	)
{
	struct S_STREAM	*S;
	int64_t			BASE;
	int64_t			TO;
	HRESULT			HR;

	S = (struct S_STREAM *)SELF;
	HR = S_OK;
	BASE = -1;
	EnterCriticalSection(&S->V->LOCK);

	if (FROM == STREAM_SEEK_SET)
		BASE = 0;
	else if (FROM == STREAM_SEEK_CUR)
		BASE = (int64_t)S->POS;
	else if (FROM == STREAM_SEEK_END && S->SIZE != CLIP_SIZE_UNKNOWN)
		BASE = (int64_t)S->SIZE;

	TO = BASE + MOVE.QuadPart;

	if (BASE < 0 || TO < 0)
		HR = STG_E_INVALIDFUNCTION;
	else if ((uint64_t)TO != S->POS)
	{
		DROP_PIECES(S);
		S->POS = (uint64_t)TO;
		S->GOT_END = S->POS;
		S->ASKED_END = S->POS;
		S->ENDED = 0;
	}

	if (NEW_POS)
		NEW_POS->QuadPart = S->POS;

	LeaveCriticalSection(&S->V->LOCK);
	return (HR);
}

static HRESULT STDMETHODCALLTYPE
	STREAM_SET_SIZE(IStream *SELF, ULARGE_INTEGER SIZE)
{
	(void)SELF;
	(void)SIZE;
	return (E_NOTIMPL);
}

static HRESULT STDMETHODCALLTYPE
	STREAM_COPY_TO(
		IStream *SELF,
		IStream *TO,
		ULARGE_INTEGER MOST,
		ULARGE_INTEGER *READ_BYTES,
		ULARGE_INTEGER *WRITTEN
	)
{
	uint8_t		*BUFFER;
	uint64_t	DONE_IN;
	uint64_t	DONE_OUT;
	ULONG		WANT;
	ULONG		GOT;
	ULONG		PUT;
	HRESULT		HR;

	BUFFER = (uint8_t *)malloc(CLIP_CHUNK);

	if (!BUFFER)
		return (E_OUTOFMEMORY);

	DONE_IN = 0;
	DONE_OUT = 0;
	HR = S_OK;

	while (DONE_IN < MOST.QuadPart)
	{
		WANT = CLIP_CHUNK;

		if (MOST.QuadPart - DONE_IN < WANT)
			WANT = (ULONG)(MOST.QuadPart - DONE_IN);

		GOT = 0;
		HR = STREAM_READ(SELF, BUFFER, WANT, &GOT);

		if (FAILED(HR) || !GOT)
			break ;

		DONE_IN += GOT;
		PUT = 0;
		HR = IStream_Write(TO, BUFFER, GOT, &PUT);
		DONE_OUT += PUT;

		if (FAILED(HR) || PUT != GOT)
			break ;
	}

	free(BUFFER);

	if (READ_BYTES)
		READ_BYTES->QuadPart = DONE_IN;

	if (WRITTEN)
		WRITTEN->QuadPart = DONE_OUT;

	if (SUCCEEDED(HR))
		HR = S_OK;

	return (HR);
}

static HRESULT STDMETHODCALLTYPE
	STREAM_COMMIT(IStream *SELF, DWORD FLAGS)
{
	(void)SELF;
	(void)FLAGS;
	return (S_OK);
}

static HRESULT STDMETHODCALLTYPE
	STREAM_REVERT(IStream *SELF)
{
	(void)SELF;
	return (E_NOTIMPL);
}

static HRESULT STDMETHODCALLTYPE
	STREAM_LOCK(
		IStream *SELF,
		ULARGE_INTEGER OFFSET,
		ULARGE_INTEGER BYTES,
		DWORD TYPE
	)
{
	(void)SELF;
	(void)OFFSET;
	(void)BYTES;
	(void)TYPE;
	return (STG_E_INVALIDFUNCTION);
}

static HRESULT STDMETHODCALLTYPE
	STREAM_STAT(IStream *SELF, STATSTG *OUTPUT, DWORD FLAGS)
{
	struct S_STREAM	*S;
	size_t			BYTES;

	S = (struct S_STREAM *)SELF;
	memset(OUTPUT, 0, sizeof(*OUTPUT));
	OUTPUT->type = STGTY_STREAM;
	OUTPUT->grfMode = STGM_READ;
	OUTPUT->mtime = S->TIME;
	OUTPUT->ctime = S->TIME;
	OUTPUT->atime = S->TIME;

	if (S->SIZE != CLIP_SIZE_UNKNOWN)
		OUTPUT->cbSize.QuadPart = S->SIZE;

	if (FLAGS & STATFLAG_NONAME)
		return (S_OK);

	BYTES = ((size_t)lstrlenW(S->NAME) + 1) * sizeof(WCHAR);
	OUTPUT->pwcsName = (LPOLESTR)CoTaskMemAlloc(BYTES);

	if (!OUTPUT->pwcsName)
		return (STG_E_INSUFFICIENTMEMORY);

	memcpy(OUTPUT->pwcsName, S->NAME, BYTES);
	return (S_OK);
}

static HRESULT STDMETHODCALLTYPE
	STREAM_CLONE(IStream *SELF, IStream **OUTPUT)
{
	(void)SELF;
	*OUTPUT = NULL;
	return (E_NOTIMPL);
}

static IStreamVtbl	G__STREAM_VTBL__ = {
	STREAM_QUERY,
	STREAM_ADDREF,
	STREAM_RELEASE,
	STREAM_READ,
	STREAM_WRITE,
	STREAM_MOVE,
	STREAM_SET_SIZE,
	STREAM_COPY_TO,
	STREAM_COMMIT,
	STREAM_REVERT,
	STREAM_LOCK,
	STREAM_LOCK,
	STREAM_STAT,
	STREAM_CLONE
};

static struct S_STREAM
	*NEW_STREAM(struct S_DATA *D, uint32_t INDEX)
{
	struct S_STREAM	*S;
	const WCHAR		*NAME;

	S = (struct S_STREAM *)calloc(1, sizeof(*S));

	if (!S)
		return (NULL);

	S->ARRIVED = CreateEventW(NULL, FALSE, FALSE, NULL);

	if (!S->ARRIVED)
	{
		free(S);
		return (NULL);
	}

	S->lpVtbl = &G__STREAM_VTBL__;
	S->REFS = 1;
	S->V = D->V;
	VF_HOLD(S->V);
	S->ID = D->ID;
	S->INDEX = INDEX;
	S->SIZE = D->ITEMS[INDEX].SIZE;
	S->TIME = D->ITEMS[INDEX].TIME;
	NAME = wcsrchr(D->ITEMS[INDEX].NAME, L'\\');

	if (NAME)
		NAME = NAME + 1;
	else
		NAME = D->ITEMS[INDEX].NAME;

	lstrcpynW(S->NAME, NAME, MAX_PATH);
	EnterCriticalSection(&S->V->LOCK);
	S->NEXT = S->V->STREAMS;
	S->V->STREAMS = S;
	LeaveCriticalSection(&S->V->LOCK);
	return (S);
}
/*   /\   #==========================================================#   /\   */
/*  //\\  |               ONE FILE EXPLORER IS READING               |  //\\  */
/* '""""' #==========================================================# '""""' */

/* .,,,,. #==========================================================# .,,,,. */
/*  \\//  |               THE OBJECT ON THE CLIPBOARD                |  \\//  */
/*   \/   #==========================================================#   \/   */
static HRESULT STDMETHODCALLTYPE
	DATA_QUERY(IDataObject *SELF, REFIID IID, void **OUTPUT)
{
	struct S_DATA	*D;

	D = (struct S_DATA *)SELF;
	*OUTPUT = NULL;

	if (IsEqualIID(IID, &IID_IUnknown) || IsEqualIID(IID, &IID_IDataObject))
		*OUTPUT = SELF;
	else if (IsEqualIID(IID, &G__IID_ASYNC__))
		*OUTPUT = &D->ASYNC;

	if (!*OUTPUT)
		return (E_NOINTERFACE);

	InterlockedIncrement(&D->REFS);
	return (S_OK);
}

static ULONG STDMETHODCALLTYPE
	DATA_ADDREF(IDataObject *SELF)
{
	return ((ULONG)InterlockedIncrement(&((struct S_DATA *)SELF)->REFS));
}

static ULONG STDMETHODCALLTYPE
	DATA_RELEASE(IDataObject *SELF)
{
	struct S_DATA	*D;
	LONG			LEFT;

	D = (struct S_DATA *)SELF;
	LEFT = InterlockedDecrement(&D->REFS);

	if (LEFT)
		return ((ULONG)LEFT);

	free(D->ITEMS);
	free(D->NAMES);

	if (D->V)
		VF_DROP(D->V);

	free(D);
	return (0);
}

/* FILEGROUPDESCRIPTORW: EVERY FILE AND FOLDER, WITH SIZE AND TIME */
static HGLOBAL
	GROUP_MEMORY(const struct S_DATA *D)
{
	FILEGROUPDESCRIPTORW	*GROUP;
	FILEDESCRIPTORW			*LIST;
	HGLOBAL					MEMORY;
	uint32_t				I;

	MEMORY = GlobalAlloc(
		GHND,
		sizeof(UINT) + (size_t)D->COUNT * sizeof(FILEDESCRIPTORW)
	);

	if (!MEMORY)
		return (NULL);

	GROUP = (FILEGROUPDESCRIPTORW *)GlobalLock(MEMORY);
	GROUP->cItems = D->COUNT;
	LIST = GROUP->fgd;

	for (I = 0; I < D->COUNT; ++I)
	{
		LIST[I].dwFlags = FD_ATTRIBUTES | FD_WRITESTIME;
		LIST[I].ftLastWriteTime = D->ITEMS[I].TIME;
		LIST[I].dwFileAttributes = FILE_ATTRIBUTE_NORMAL;

		if (I == 0)
			LIST[I].dwFlags |= FD_PROGRESSUI; /* EXPLORER'S COPY WINDOW */

		if (D->ITEMS[I].IS_FOLDER)
			LIST[I].dwFileAttributes = FILE_ATTRIBUTE_DIRECTORY;
		else if (D->ITEMS[I].SIZE != CLIP_SIZE_UNKNOWN)
		{
			LIST[I].dwFlags |= FD_FILESIZE;
			LIST[I].nFileSizeHigh = (DWORD)(D->ITEMS[I].SIZE >> 32);
			LIST[I].nFileSizeLow = (DWORD)D->ITEMS[I].SIZE;
		}

		lstrcpynW(LIST[I].cFileName, D->ITEMS[I].NAME, MAX_PATH);
	}

	GlobalUnlock(MEMORY);
	return (MEMORY);
}

static HRESULT STDMETHODCALLTYPE
	DATA_GET(IDataObject *SELF, FORMATETC *FORMAT, STGMEDIUM *MEDIUM)
{
	struct S_DATA	*D;
	struct S_STREAM	*S;
	DWORD			*EFFECT;

	D = (struct S_DATA *)SELF;
	memset(MEDIUM, 0, sizeof(*MEDIUM));

	if (
		(
			FORMAT->cfFormat == G__CF_GROUP__ ||
			FORMAT->cfFormat == G__CF_EFFECT__
		) &&
		!(FORMAT->tymed & TYMED_HGLOBAL)
	)
		return (DV_E_TYMED);

	if (FORMAT->cfFormat == G__CF_GROUP__)
	{
		MEDIUM->hGlobal = GROUP_MEMORY(D);

		if (!MEDIUM->hGlobal)
			return (E_OUTOFMEMORY);

		MEDIUM->tymed = TYMED_HGLOBAL;
		return (S_OK);
	}

	if (FORMAT->cfFormat == G__CF_EFFECT__)
	{
		MEDIUM->hGlobal = GlobalAlloc(GHND, sizeof(DWORD));

		if (!MEDIUM->hGlobal)
			return (E_OUTOFMEMORY);

		EFFECT = (DWORD *)GlobalLock(MEDIUM->hGlobal);
		*EFFECT = DROPEFFECT_COPY; /* PASTE COPIES, IT NEVER MOVES */
		GlobalUnlock(MEDIUM->hGlobal);
		MEDIUM->tymed = TYMED_HGLOBAL;
		return (S_OK);
	}

	if (FORMAT->cfFormat != G__CF_CONTENTS__)
		return (DV_E_FORMATETC);

	if (!(FORMAT->tymed & TYMED_ISTREAM))
		return (DV_E_TYMED);

	if (
		FORMAT->lindex < 0 ||
		(uint32_t)FORMAT->lindex >= D->COUNT ||
		D->ITEMS[FORMAT->lindex].IS_FOLDER
	)
		return (DV_E_LINDEX);

	S = NEW_STREAM(D, (uint32_t)FORMAT->lindex);

	if (!S)
		return (E_OUTOFMEMORY);

	MEDIUM->tymed = TYMED_ISTREAM;
	MEDIUM->pstm = (IStream *)S;
	return (S_OK);
}

static HRESULT STDMETHODCALLTYPE
	DATA_GET_HERE(IDataObject *SELF, FORMATETC *FORMAT, STGMEDIUM *MEDIUM)
{
	(void)SELF;
	(void)FORMAT;
	(void)MEDIUM;
	return (E_NOTIMPL);
}

static HRESULT STDMETHODCALLTYPE
	DATA_QUERY_GET(IDataObject *SELF, FORMATETC *FORMAT)
{
	(void)SELF;

	if (FORMAT->cfFormat == G__CF_GROUP__ || FORMAT->cfFormat == G__CF_EFFECT__)
	{
		if (FORMAT->tymed & TYMED_HGLOBAL)
			return (S_OK);

		return (DV_E_TYMED);
	}

	if (FORMAT->cfFormat != G__CF_CONTENTS__)
		return (DV_E_FORMATETC);

	if (FORMAT->tymed & TYMED_ISTREAM)
		return (S_OK);

	return (DV_E_TYMED);
}

static HRESULT STDMETHODCALLTYPE
	DATA_CANONICAL(IDataObject *SELF, FORMATETC *FORMAT, FORMATETC *OUTPUT)
{
	(void)SELF;
	*OUTPUT = *FORMAT;
	OUTPUT->ptd = NULL;
	return (DATA_S_SAMEFORMATETC);
}

/*
# EXPLORER SAYS "PASTE SUCCEEDED" AND SUCH HERE, ALWAYS IN MEMORY: NOTHING TO
# KEEP. ANYTHING ELSE IS REFUSED AND LEFT ALONE: RELEASING A FILE OR A STREAM
# SOMEONE ELSE HANDED IN COULD DELETE THEIR FILE.
*/
static HRESULT STDMETHODCALLTYPE
	DATA_SET(
		IDataObject *SELF,
		FORMATETC *FORMAT,
		STGMEDIUM *MEDIUM,
		BOOL RELEASE
	)
{
	(void)SELF;
	(void)FORMAT;

	if (!MEDIUM || MEDIUM->tymed != TYMED_HGLOBAL)
		return (DV_E_TYMED);

	if (RELEASE)
		ReleaseStgMedium(MEDIUM);

	return (S_OK);
}

static HRESULT STDMETHODCALLTYPE
	DATA_ENUM(IDataObject *SELF, DWORD DIRECTION, IEnumFORMATETC **OUTPUT)
{
	FORMATETC	LIST[3];
	int			I;

	(void)SELF;
	*OUTPUT = NULL;

	if (DIRECTION != DATADIR_GET)
		return (E_NOTIMPL);

	memset(LIST, 0, sizeof(LIST));
	LIST[0].cfFormat = (CLIPFORMAT)G__CF_GROUP__;
	LIST[0].tymed = TYMED_HGLOBAL;
	LIST[1].cfFormat = (CLIPFORMAT)G__CF_CONTENTS__;
	LIST[1].tymed = TYMED_ISTREAM;
	LIST[2].cfFormat = (CLIPFORMAT)G__CF_EFFECT__;
	LIST[2].tymed = TYMED_HGLOBAL;

	for (I = 0; I < 3; ++I)
	{
		LIST[I].dwAspect = DVASPECT_CONTENT;
		LIST[I].lindex = -1;
	}

	return (SHCreateStdEnumFmtEtc(3, LIST, OUTPUT));
}

static HRESULT STDMETHODCALLTYPE
	DATA_ADVISE(
		IDataObject *SELF,
		FORMATETC *FORMAT,
		DWORD FLAGS,
		IAdviseSink *SINK,
		DWORD *CONNECTION
	)
{
	(void)SELF;
	(void)FORMAT;
	(void)FLAGS;
	(void)SINK;
	(void)CONNECTION;
	return (OLE_E_ADVISENOTSUPPORTED);
}

static HRESULT STDMETHODCALLTYPE
	DATA_UNADVISE(IDataObject *SELF, DWORD CONNECTION)
{
	(void)SELF;
	(void)CONNECTION;
	return (OLE_E_ADVISENOTSUPPORTED);
}

static HRESULT STDMETHODCALLTYPE
	DATA_ENUM_ADVISE(IDataObject *SELF, IEnumSTATDATA **OUTPUT)
{
	(void)SELF;
	*OUTPUT = NULL;
	return (OLE_E_ADVISENOTSUPPORTED);
}

static IDataObjectVtbl	G__DATA_VTBL__ = {
	DATA_QUERY,
	DATA_ADDREF,
	DATA_RELEASE,
	DATA_GET,
	DATA_GET_HERE,
	DATA_QUERY_GET,
	DATA_CANONICAL,
	DATA_SET,
	DATA_ENUM,
	DATA_ADVISE,
	DATA_UNADVISE,
	DATA_ENUM_ADVISE
};

/*
# IDATAOBJECTASYNCCAPABILITY: "YES, COPY ME IN THE BACKGROUND". EXPLORER THEN
# READS THE FILES ON ITS OWN THREAD WITH ITS COPY WINDOW, AND ITS FOLDER
# WINDOW STAYS USABLE MEANWHILE.
*/
static struct S_DATA
	*OUTER(IDataObjectAsyncCapability *SELF)
{
	return ((struct S_DATA *)((char *)SELF - offsetof(struct S_DATA, ASYNC)));
}

static HRESULT STDMETHODCALLTYPE
	ASYNC_QUERY(IDataObjectAsyncCapability *SELF, REFIID IID, void **OUTPUT)
{
	return (DATA_QUERY((IDataObject *)OUTER(SELF), IID, OUTPUT));
}

static ULONG STDMETHODCALLTYPE
	ASYNC_ADDREF(IDataObjectAsyncCapability *SELF)
{
	return (DATA_ADDREF((IDataObject *)OUTER(SELF)));
}

static ULONG STDMETHODCALLTYPE
	ASYNC_RELEASE(IDataObjectAsyncCapability *SELF)
{
	return (DATA_RELEASE((IDataObject *)OUTER(SELF)));
}

static HRESULT STDMETHODCALLTYPE
	ASYNC_SET_MODE(IDataObjectAsyncCapability *SELF, BOOL ASYNC)
{
	(void)SELF;
	(void)ASYNC;
	return (S_OK);
}

static HRESULT STDMETHODCALLTYPE
	ASYNC_GET_MODE(IDataObjectAsyncCapability *SELF, BOOL *ASYNC)
{
	(void)SELF;
	*ASYNC = TRUE;
	return (S_OK);
}

static HRESULT STDMETHODCALLTYPE
	ASYNC_START(IDataObjectAsyncCapability *SELF, IBindCtx *RESERVED)
{
	(void)RESERVED;
	OUTER(SELF)->IN_OPERATION = TRUE;
	return (S_OK);
}

static HRESULT STDMETHODCALLTYPE
	ASYNC_IN_OPERATION(IDataObjectAsyncCapability *SELF, BOOL *BUSY)
{
	*BUSY = OUTER(SELF)->IN_OPERATION;
	return (S_OK);
}

static HRESULT STDMETHODCALLTYPE
	ASYNC_END(
		IDataObjectAsyncCapability *SELF,
		HRESULT RESULT,
		IBindCtx *RESERVED,
		DWORD EFFECTS
	)
{
	(void)RESULT;
	(void)RESERVED;
	(void)EFFECTS;
	OUTER(SELF)->IN_OPERATION = FALSE;
	return (S_OK);
}

static IDataObjectAsyncCapabilityVtbl	G__ASYNC_VTBL__ = {
	ASYNC_QUERY,
	ASYNC_ADDREF,
	ASYNC_RELEASE,
	ASYNC_SET_MODE,
	ASYNC_GET_MODE,
	ASYNC_START,
	ASYNC_IN_OPERATION,
	ASYNC_END
};

/* THE LIST FROM THE OTHER PC, CHECKED. 0 WHEN SOMETHING IS WRONG WITH IT */
static int
	READ_LIST(struct S_DATA *D, const uint8_t *DATA, uint32_t SIZE)
{
	struct S_CLIP_ITEM	IT;
	uint32_t			POS;
	uint32_t			I;
	size_t				AT;
	WCHAR				*NAME;

	POS = 8;
	AT = 0;

	for (I = 0; I < D->COUNT; ++I)
	{
		if (SIZE - POS < sizeof(IT))
			return (0);

		memcpy(&IT, DATA + POS, sizeof(IT));
		POS += sizeof(IT);

		if (
			IT.CHARS == 0 ||
			IT.CHARS >= MAX_PATH ||
			(SIZE - POS) / sizeof(WCHAR) < IT.CHARS
		)
			return (0);

		NAME = D->NAMES + AT;
		memcpy(NAME, DATA + POS, IT.CHARS * sizeof(WCHAR));
		NAME[IT.CHARS] = L'\0';
		POS += IT.CHARS * sizeof(WCHAR);
		AT += IT.CHARS + 1;

		if (!SAFE_PATH(NAME))
			return (0);

		D->ITEMS[I].NAME = NAME;
		D->ITEMS[I].IS_FOLDER = (IT.IS_FOLDER != 0);
		D->ITEMS[I].SIZE = IT.SIZE;
		D->ITEMS[I].TIME.dwLowDateTime = (DWORD)IT.TIME;
		D->ITEMS[I].TIME.dwHighDateTime = (DWORD)(IT.TIME >> 32);

		if (D->ITEMS[I].IS_FOLDER)
			D->ITEMS[I].SIZE = 0;
	}

	return (1);
}

static struct S_DATA
	*NEW_DATA(struct S_VF *V, const uint8_t *DATA, uint32_t SIZE)
{
	struct S_DATA	*D;
	uint32_t		HEAD[2]; /* ID, COUNT */

	memcpy(HEAD, DATA, 8);

	if (HEAD[1] == 0 || HEAD[1] > VF_MAX_ITEMS)
		return (NULL);

	D = (struct S_DATA *)calloc(1, sizeof(*D));

	if (!D)
		return (NULL);

	D->lpVtbl = &G__DATA_VTBL__;
	D->ASYNC = &G__ASYNC_VTBL__;
	D->REFS = 1;
	D->ID = HEAD[0];
	D->COUNT = HEAD[1];
	D->ITEMS = (struct S_IN_ITEM *)calloc(D->COUNT, sizeof(struct S_IN_ITEM));
	D->NAMES = (WCHAR *)calloc(SIZE / sizeof(WCHAR) + D->COUNT, sizeof(WCHAR));

	if (!D->ITEMS || !D->NAMES || !READ_LIST(D, DATA, SIZE))
	{
		DATA_RELEASE((IDataObject *)D);
		return (NULL);
	}

	D->V = V;
	VF_HOLD(V);
	return (D);
}
/*   /\   #==========================================================#   /\   */
/*  //\\  |               THE OBJECT ON THE CLIPBOARD                |  //\\  */
/* '""""' #==========================================================# '""""' */

/* .,,,,. #==========================================================# .,,,,. */
/*  \\//  |              THE PASTING SIDE'S OWN THREAD               |  \\//  */
/*   \/   #==========================================================#   \/   */
static LRESULT CALLBACK
	VF_PROC(HWND WINDOW, UINT MSG, WPARAM WP, LPARAM LP)
{
	struct S_VF		*V;
	struct S_DATA	*D;

	V = (struct S_VF *)GetWindowLongPtrW(WINDOW, GWLP_USERDATA);

	switch (MSG)
	{
		case (WM_VF_SET):
		{
			D = (struct S_DATA *)LP;

			if (V && OleSetClipboard((IDataObject *)D) == S_OK)
			{
				/* CLIPBOARD.C MUST NOT SEND THIS STRAIGHT BACK */
				InterlockedExchange(
					V->IGNORE_SEQ,
					(LONG)GetClipboardSequenceNumber()
				);

				if (V->CURRENT)
					DATA_RELEASE((IDataObject *)V->CURRENT);

				V->CURRENT = D; /* OUR REFERENCE STAYS WITH IT */
				V->SET_OK = 1;
			}
			else
				DATA_RELEASE((IDataObject *)D);

			if (V)
				SetEvent(V->SET_DONE);
		}
		return (0);
		case (WM_CLOSE):
		{
			DestroyWindow(WINDOW);
		}
		return (0);
		case (WM_DESTROY):
		{
			/* THE SESSION ENDED: ITS VIRTUAL FILES CAN NOT BE PASTED NOW */
			if (V && V->CURRENT)
			{
				if (OleIsCurrentClipboard((IDataObject *)V->CURRENT) == S_OK)
					OleSetClipboard(NULL);

				DATA_RELEASE((IDataObject *)V->CURRENT);
				V->CURRENT = NULL;
			}

			PostQuitMessage(0);
		}
		return (0);
	}

	return (DefWindowProcW(WINDOW, MSG, WP, LP));
}

static DWORD WINAPI
	VF_THREAD(LPVOID PARAMETER)
{
	struct S_VF	*V;
	WNDCLASSW	WC;
	MSG			M;

	V = (struct S_VF *)PARAMETER;

	if (FAILED(OleInitialize(NULL)))
	{
		SetEvent(V->READY);
		VF_DROP(V);
		return (0);
	}

	if (InterlockedCompareExchange(&G__CLASS_DONE__, 1, 0) == 0)
	{
		memset(&WC, 0, sizeof(WC));
		WC.lpfnWndProc = VF_PROC;
		WC.hInstance = GetModuleHandleW(NULL);
		WC.lpszClassName = VF_CLASS;
		RegisterClassW(&WC);
	}

	V->WINDOW = CreateWindowExW(
		0,
		VF_CLASS,
		L"",
		0,
		0,
		0,
		0,
		0,
		HWND_MESSAGE,
		NULL,
		GetModuleHandleW(NULL),
		NULL
	);

	if (V->WINDOW)
		SetWindowLongPtrW(V->WINDOW, GWLP_USERDATA, (LONG_PTR)V);

	SetEvent(V->READY);

	if (V->WINDOW)
	{
		while (GetMessageW(&M, NULL, 0, 0) > 0)
			DispatchMessageW(&M);
	}

	OleUninitialize();
	VF_DROP(V);
	return (0);
}

/*
# MSG_CLIP_LIST: FILES WERE COPIED ON THE OTHER PC. THEY GO ON THE CLIPBOARD
# AS VIRTUAL FILES. LIKE WITH TEXT, THIS WAITS UNTIL THEY ARE THERE: A CTRL +
# V RIGHT BEHIND IT ON THE CONNECTION MUST FIND THEM.
*/
void
	VF_TAKE_LIST(struct S_VF *V, const uint8_t *DATA, uint32_t SIZE)
{
	struct S_DATA	*D;

	if (!V || !V->WINDOW || SIZE < 8)
		return ;

	D = NEW_DATA(V, DATA, SIZE);

	if (!D)
		return ;

	ResetEvent(V->SET_DONE);
	V->SET_OK = 0;

	if (!PostMessageW(V->WINDOW, WM_VF_SET, 0, (LPARAM)D))
	{
		DATA_RELEASE((IDataObject *)D);
		return ;
	}

	if (
		WaitForSingleObject(V->SET_DONE, 3000) == WAIT_OBJECT_0 &&
		V->SET_OK
	)
		TELL(STR_C_GOT, V->WHO);
}

/* MSG_CLIP_PIECE: BYTES OF A FILE EXPLORER IS READING. NO BYTES: IT ENDS */
void
	VF_PIECE(struct S_VF *V, const uint8_t *DATA, uint32_t SIZE)
{
	struct S_CLIP_PIECE	HDR;
	struct S_STREAM		*S;
	struct S_PIECE		*P;
	uint32_t			LEN;

	if (!V || SIZE < sizeof(HDR))
		return ;

	memcpy(&HDR, DATA, sizeof(HDR));
	LEN = SIZE - (uint32_t)sizeof(HDR);
	P = NULL;

	if (LEN)
	{
		P = (struct S_PIECE *)malloc(sizeof(*P) + LEN);

		if (!P)
			return ;

		P->NEXT = NULL;
		P->LEN = LEN;
		P->USED = 0;
		memcpy(P->DATA, DATA + sizeof(HDR), LEN);
	}

	EnterCriticalSection(&V->LOCK);

	/* ONLY THE BYTES THAT COME NEXT: OLD ONES (AFTER A SEEK) ARE DROPPED */
	for (S = V->STREAMS; S; S = S->NEXT)
	{
		if (
			S->ID == HDR.ID &&
			S->INDEX == HDR.INDEX &&
			S->GOT_END == HDR.OFFSET &&
			!S->ENDED
		)
			break ;
	}

	if (S && P)
	{
		if (S->LAST)
			S->LAST->NEXT = P;
		else
			S->FIRST = P;

		S->LAST = P;
		S->GOT_END += LEN;

		if (S->ASKED_END < S->GOT_END)
			S->ASKED_END = S->GOT_END;

		P = NULL;
	}
	else if (S)
		S->ENDED = 1;

	if (S)
		SetEvent(S->ARRIVED);

	LeaveCriticalSection(&V->LOCK);
	free(P); /* NOBODY WAITS FOR IT */
}

/* MSG_CLIP_FAIL: THE OTHER PC CAN NOT READ THAT FILE */
void
	VF_FAIL(struct S_VF *V, const uint8_t *DATA, uint32_t SIZE)
{
	struct S_STREAM	*S;
	uint32_t		WHICH[2]; /* ID, INDEX */

	if (!V || SIZE < sizeof(WHICH))
		return ;

	memcpy(WHICH, DATA, sizeof(WHICH));
	EnterCriticalSection(&V->LOCK);

	for (S = V->STREAMS; S; S = S->NEXT)
	{
		if (S->ID == WHICH[0] && S->INDEX == WHICH[1])
		{
			S->FAILED = 1;
			SetEvent(S->ARRIVED);
		}
	}

	LeaveCriticalSection(&V->LOCK);
}
/*   /\   #==========================================================#   /\   */
/*  //\\  |              THE PASTING SIDE'S OWN THREAD               |  //\\  */
/* '""""' #==========================================================# '""""' */

/* .,,,,. #==========================================================# .,,,,. */
/*  \\//  |                     OFFERING A COPY                      |  \\//  */
/*   \/   #==========================================================#   \/   */
/* ONLY THE SERVER THREAD AND THE CLIPBOARD THREAD (COM IS READY THERE) */
static void
	FREE_OFFER(struct S_OFFER *O)
{
	uint32_t	I;

	for (I = 0; I < O->COUNT; ++I)
		free(O->ITEMS[I].FULL);

	free(O->ITEMS);

	if (O->SOURCE)
		IDataObject_Release(O->SOURCE);

	if (O->MARSHALED)
	{
		CoReleaseMarshalData(O->MARSHALED);
		IStream_Release(O->MARSHALED);
	}

	free(O);
}

static int
	START_BUILD(struct S_BUILD *B, uint32_t ID, volatile LONG *CANCEL)
{
	const uint32_t	HEAD[2] = {ID, 0}; /* COUNT COMES WHEN IT IS KNOWN */

	memset(B, 0, sizeof(*B));
	B->O = (struct S_OFFER *)calloc(1, sizeof(struct S_OFFER));

	if (!B->O)
		return (0);

	B->O->ID = ID;
	B->CANCEL = CANCEL;

	if (!B->CANCEL)
		B->CANCEL = &G__NO_CANCEL__;

	TEXT_ADDN(&B->LIST, (const char *)HEAD, sizeof(HEAD));
	return (B->LIST.LEN == sizeof(HEAD));
}

static void
	DROP_BUILD(struct S_BUILD *B)
{
	if (B->O)
		FREE_OFFER(B->O);

	TEXT_FREE(&B->LIST);
	memset(B, 0, sizeof(*B));
}

/* ONE MORE ITEM. FULL BECOMES THE OFFER'S MEMORY (OR IS FREED) */
static int
	ADD_ITEM(
		struct S_BUILD *B,
		WCHAR *FULL,
		const WCHAR *NAME,
		uint64_t SIZE,
		const FILETIME *TIME,
		int IS_FOLDER,
		int LINDEX
	)
{
	struct S_CLIP_ITEM	IT;
	struct S_OUT_ITEM	*BIGGER;
	const size_t		CHARS = (size_t)lstrlenW(NAME);
	size_t				BEFORE;

	if (
		B->O->COUNT >= VF_MAX_ITEMS ||
		B->LIST.LEN + sizeof(IT) + CHARS * sizeof(WCHAR) + 64 > CLIP_MAX_TEXT
	)
	{
		B->TOO_MUCH = 1;
		free(FULL);
		return (0);
	}

	if (B->O->COUNT == B->CAP)
	{
		BIGGER = (struct S_OUT_ITEM *)realloc(
			B->O->ITEMS,
			((size_t)B->CAP * 2 + 64) * sizeof(struct S_OUT_ITEM)
		);

		if (!BIGGER)
		{
			B->TOO_MUCH = 1;
			free(FULL);
			return (0);
		}

		B->O->ITEMS = BIGGER;
		B->CAP = B->CAP * 2 + 64;
	}

	IT.SIZE = SIZE;
	IT.TIME = ((uint64_t)TIME->dwHighDateTime << 32) | TIME->dwLowDateTime;
	IT.IS_FOLDER = (uint32_t)IS_FOLDER;
	IT.CHARS = (uint32_t)CHARS;
	BEFORE = B->LIST.LEN;
	TEXT_ADDN(&B->LIST, (const char *)&IT, sizeof(IT));
	TEXT_ADDN(&B->LIST, (const char *)NAME, CHARS * sizeof(WCHAR));

	if (B->LIST.LEN != BEFORE + sizeof(IT) + CHARS * sizeof(WCHAR))
	{
		B->TOO_MUCH = 1; /* OUT OF MEMORY */
		free(FULL);
		return (0);
	}

	B->O->ITEMS[B->O->COUNT].FULL = FULL;
	B->O->ITEMS[B->O->COUNT].SIZE = SIZE;
	B->O->ITEMS[B->O->COUNT].IS_FOLDER = IS_FOLDER;
	B->O->ITEMS[B->O->COUNT].LINDEX = LINDEX;
	++B->O->COUNT;
	return (1);
}

/* A FILE OR A FOLDER ON THIS PC, AND EVERYTHING INSIDE IT */
static void
	ADD_TREE(
		struct S_BUILD *B,
		const WCHAR *FULL,
		const WCHAR *NAME,
		DWORD ATTR,
		uint64_t SIZE,
		const FILETIME *TIME
	)
{
	WIN32_FIND_DATAW	FD;
	HANDLE				FIND;
	WCHAR				*MASK;
	WCHAR				*CHILD_FULL;
	WCHAR				*CHILD_NAME;
	WCHAR				*COPY;

	/* EXPLORER TAKES PATHS OF UP TO 259 CHARACTERS INSIDE A COPY */
	if (B->TOO_MUCH || *B->CANCEL || lstrlenW(NAME) >= MAX_PATH)
		return ;

	if (!(ATTR & FILE_ATTRIBUTE_DIRECTORY))
	{
		COPY = DUP(FULL);

		if (COPY)
			ADD_ITEM(B, COPY, NAME, SIZE, TIME, 0, -1);

		return ;
	}

	if (!ADD_ITEM(B, NULL, NAME, 0, TIME, 1, -1))
		return ;

	/* A LINK TO ANOTHER FOLDER: ITS INSIDE IS NOT PART OF THE COPY */
	if (ATTR & FILE_ATTRIBUTE_REPARSE_POINT)
		return ;

	MASK = JOIN(FULL, L"*");

	if (MASK)
		FIND = FindFirstFileW(MASK, &FD);
	else
		FIND = INVALID_HANDLE_VALUE;

	free(MASK);

	if (FIND == INVALID_HANDLE_VALUE)
		return ;

	do
	{
		if (!lstrcmpW(FD.cFileName, L".") || !lstrcmpW(FD.cFileName, L".."))
			continue ;

		CHILD_FULL = JOIN(FULL, FD.cFileName);
		CHILD_NAME = JOIN(NAME, FD.cFileName);

		if (CHILD_FULL && CHILD_NAME)
			ADD_TREE(
				B,
				CHILD_FULL,
				CHILD_NAME,
				FD.dwFileAttributes,
				((uint64_t)FD.nFileSizeHigh << 32) | FD.nFileSizeLow,
				&FD.ftLastWriteTime
			);

		free(CHILD_FULL);
		free(CHILD_NAME);
	}
	while (!B->TOO_MUCH && !*B->CANCEL && FindNextFileW(FIND, &FD));

	FindClose(FIND);
}

/* THE NEW COPY TAKES THE OLDEST PLACE; THE SERVER FREES WHAT WAS THERE */
static void
	PUT_OFFER(struct S_VF *V, struct S_OFFER *O)
{
	struct S_OFFER	*OLD;

	EnterCriticalSection(&V->LOCK);
	OLD = V->OFFERS[V->NEXT_OFFER];
	V->OFFERS[V->NEXT_OFFER] = O;
	V->NEXT_OFFER = (V->NEXT_OFFER + 1) % VF_OFFERS;

	if (OLD)
	{
		OLD->NEXT = V->TRASH;
		V->TRASH = OLD;
	}

	LeaveCriticalSection(&V->LOCK);

	if (OLD)
		SetEvent(V->WAKE);
}

/* KEEPS THE COPY AND SENDS ITS LIST. 0 WHEN THERE IS NOTHING TO OFFER */
static int
	FINISH_BUILD(struct S_VF *V, struct S_BUILD *B)
{
	uint32_t	COUNT;
	int			OK;

	if (B->TOO_MUCH || *B->CANCEL || !B->O->COUNT)
	{
		DROP_BUILD(B);
		return (0);
	}

	COUNT = B->O->COUNT;
	memcpy(B->LIST.DATA + 4, &COUNT, 4);
	PUT_OFFER(V, B->O);
	B->O = NULL;
	OK = VF_SEND(
		V,
		MSG_CLIP_LIST,
		B->LIST.DATA,
		(uint32_t)B->LIST.LEN,
		NULL,
		0
	);
	DROP_BUILD(B);
	return (OK);
}

/*
# FILES AND FOLDERS COPIED IN EXPLORER ("PATH\0PATH\0\0"). ONLY THE LIST GOES
# OVER NOW. 0: TOO MANY FILES (OR NOTHING READABLE): THE CALLER SENDS THEM
# THE OLD WAY.
*/
int
	VF_OFFER_FILES(
		struct S_VF *V,
		uint32_t ID,
		const WCHAR *LIST,
		volatile LONG *CANCEL
	)
{
	WIN32_FILE_ATTRIBUTE_DATA	INFO;
	struct S_BUILD				B;
	const WCHAR					*P;
	const WCHAR					*NAME;

	if (!V || !START_BUILD(&B, ID, CANCEL))
		return (0);

	for (P = LIST; *P && !B.TOO_MUCH && !*B.CANCEL; P += lstrlenW(P) + 1)
	{
		NAME = wcsrchr(P, L'\\');

		if (NAME)
			NAME = NAME + 1;
		else
			NAME = P;

		/* "C:\" ALONE HAS NO NAME: SKIP */
		if (*NAME && GetFileAttributesExW(P, GetFileExInfoStandard, &INFO))
			ADD_TREE(
				&B,
				P,
				NAME,
				INFO.dwFileAttributes,
				((uint64_t)INFO.nFileSizeHigh << 32) | INFO.nFileSizeLow,
				&INFO.ftLastWriteTime
			);
	}

	return (FINISH_BUILD(V, &B));
}

/* 1 WHEN THE CLIPBOARD HOLDS VIRTUAL FILES (A ZIP FOLDER, OUTLOOK, INWAY) */
int
	VF_CLIPBOARD_HAS_FILES(void)
{
	FORMATS();
	return (
		IsClipboardFormatAvailable(G__CF_GROUP__) &&
		IsClipboardFormatAvailable(G__CF_CONTENTS__)
	);
}

/* EVERY ENTRY OF A FILEGROUPDESCRIPTORW, AS ITEMS OF THE COPY */
static void
	ADD_GROUP(struct S_BUILD *B, HGLOBAL MEMORY)
{
	const FILEGROUPDESCRIPTORW	*GROUP;
	const FILEDESCRIPTORW		*LIST;
	WCHAR						NAME[MAX_PATH];
	FILETIME					TIME;
	SIZE_T						FITS;
	uint64_t					SIZE;
	UINT						I;
	int							IS_FOLDER;

	if (GlobalSize(MEMORY) < sizeof(FILEGROUPDESCRIPTORW))
		return ;

	GROUP = (const FILEGROUPDESCRIPTORW *)GlobalLock(MEMORY);

	if (!GROUP)
		return ;

	FITS = (GlobalSize(MEMORY) - sizeof(UINT)) / sizeof(FILEDESCRIPTORW);
	LIST = GROUP->fgd;

	for (I = 0; I < GROUP->cItems && I < FITS && !B->TOO_MUCH; ++I)
	{
		lstrcpynW(NAME, LIST[I].cFileName, MAX_PATH);

		if (!SAFE_PATH(NAME))
			continue ;

		IS_FOLDER = (LIST[I].dwFlags & FD_ATTRIBUTES) &&
			(LIST[I].dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY);
		SIZE = CLIP_SIZE_UNKNOWN;

		if (IS_FOLDER)
			SIZE = 0;
		else if (LIST[I].dwFlags & FD_FILESIZE)
			SIZE = ((uint64_t)LIST[I].nFileSizeHigh << 32) |
				LIST[I].nFileSizeLow;

		if (LIST[I].dwFlags & FD_WRITESTIME)
			TIME = LIST[I].ftLastWriteTime;
		else
			GetSystemTimeAsFileTime(&TIME);

		ADD_ITEM(B, NULL, NAME, SIZE, &TIME, IS_FOLDER, (int)I);
	}

	GlobalUnlock(MEMORY);
}

/*
# VIRTUAL FILES ON THIS PC'S CLIPBOARD (A ZIP FOLDER, OUTLOOK, FILES THAT
# ANOTHER INWAY SESSION OFFERS). ONLY ON THE CLIPBOARD THREAD (OLE IS READY
# THERE).
# THE OBJECT IS HANDED TO THE SERVER THREAD, WHICH READS FROM IT WHEN THE
# OTHER PC PASTES.
*/
int
	VF_OFFER_CLIPBOARD(struct S_VF *V, uint32_t ID)
{
	struct S_BUILD	B;
	IDataObject		*SOURCE;
	FORMATETC		FORMAT;
	STGMEDIUM		MEDIUM;
	int				OK;

	if (!V)
		return (0);

	FORMATS();

	if (OleGetClipboard(&SOURCE) != S_OK)
		return (0);

	memset(&FORMAT, 0, sizeof(FORMAT));
	FORMAT.cfFormat = (CLIPFORMAT)G__CF_GROUP__;
	FORMAT.dwAspect = DVASPECT_CONTENT;
	FORMAT.lindex = -1;
	FORMAT.tymed = TYMED_HGLOBAL;

	if (IDataObject_GetData(SOURCE, &FORMAT, &MEDIUM) != S_OK)
	{
		IDataObject_Release(SOURCE);
		return (0);
	}

	OK = START_BUILD(&B, ID, NULL);

	if (OK && MEDIUM.tymed == TYMED_HGLOBAL && MEDIUM.hGlobal)
		ADD_GROUP(&B, MEDIUM.hGlobal);

	ReleaseStgMedium(&MEDIUM);

	if (
		OK &&
		CoMarshalInterThreadInterfaceInStream(
			&IID_IDataObject,
			(IUnknown *)SOURCE,
			&B.O->MARSHALED
		) != S_OK
	)
		OK = 0;

	IDataObject_Release(SOURCE);

	if (!OK)
	{
		DROP_BUILD(&B);
		return (0);
	}

	return (FINISH_BUILD(V, &B));
}
/*   /\   #==========================================================#   /\   */
/*  //\\  |                     OFFERING A COPY                      |  //\\  */
/* '""""' #==========================================================# '""""' */

/* .,,,,. #==========================================================# .,,,,. */
/*  \\//  |             SENDING WHAT THE OTHER PC READS              |  \\//  */
/*   \/   #==========================================================#   \/   */
static void
	CLOSE_CACHE(struct S_CACHE *K)
{
	if (K->FILE != INVALID_HANDLE_VALUE)
		CloseHandle(K->FILE);

	if (K->STREAM)
		IStream_Release(K->STREAM);

	K->FILE = INVALID_HANDLE_VALUE;
	K->STREAM = NULL;
	K->OPEN = 0;
}

/* A STREAM OF ONE VIRTUAL FILE, FROM THE OBJECT OF ANOTHER PROGRAM */
static int
	SOURCE_STREAM(struct S_OFFER *O, int LINDEX, IStream **OUTPUT)
{
	FORMATETC		FORMAT;
	STGMEDIUM		MEDIUM;
	HGLOBAL			COPY;
	ULARGE_INTEGER	SIZE;
	void			*FROM;
	void			*TO;

	*OUTPUT = NULL;

	if (!O->SOURCE && O->MARSHALED)
	{
		if (
			CoGetInterfaceAndReleaseStream(
				O->MARSHALED,
				&IID_IDataObject,
				(void **)&O->SOURCE
			) != S_OK
		)
			O->SOURCE = NULL;

		O->MARSHALED = NULL;
	}

	if (!O->SOURCE)
		return (0);

	memset(&FORMAT, 0, sizeof(FORMAT));
	FORMAT.cfFormat = (CLIPFORMAT)G__CF_CONTENTS__;
	FORMAT.dwAspect = DVASPECT_CONTENT;
	FORMAT.lindex = LINDEX;
	FORMAT.tymed = TYMED_ISTREAM | TYMED_HGLOBAL;

	if (IDataObject_GetData(O->SOURCE, &FORMAT, &MEDIUM) != S_OK)
		return (0);

	if (MEDIUM.tymed == TYMED_ISTREAM && MEDIUM.pstm)
	{
		*OUTPUT = MEDIUM.pstm;
		IStream_AddRef(*OUTPUT);
	}
	else if (MEDIUM.tymed == TYMED_HGLOBAL && MEDIUM.hGlobal)
	{
		/* A SMALL FILE IN MEMORY: OUR OWN COPY, AS A STREAM */
		SIZE.QuadPart = GlobalSize(MEDIUM.hGlobal);
		COPY = GlobalAlloc(GMEM_MOVEABLE, (SIZE_T)SIZE.QuadPart + 1);
		FROM = GlobalLock(MEDIUM.hGlobal);
		TO = NULL;

		if (COPY)
			TO = GlobalLock(COPY);

		if (FROM && TO)
			memcpy(TO, FROM, (size_t)SIZE.QuadPart);

		if (TO)
			GlobalUnlock(COPY);

		if (FROM)
			GlobalUnlock(MEDIUM.hGlobal);

		if (!FROM || !TO || CreateStreamOnHGlobal(COPY, TRUE, OUTPUT) != S_OK)
		{
			if (COPY)
				GlobalFree(COPY);

			*OUTPUT = NULL;
		}
		else
			IStream_SetSize(*OUTPUT, SIZE);
	}

	ReleaseStgMedium(&MEDIUM);
	return (*OUTPUT != NULL);
}

/* THE ITEM OPEN IN THE CACHE, READY TO READ AT OFFSET */
static int
	OPEN_ITEM(
		struct S_CACHE *K,
		struct S_OFFER *O,
		uint32_t INDEX,
		uint64_t OFFSET
	)
{
	const struct S_OUT_ITEM	*ITEM = &O->ITEMS[INDEX];
	LARGE_INTEGER			TO;

	if (!K->OPEN || K->ID != O->ID || K->INDEX != INDEX)
	{
		CLOSE_CACHE(K);

		if (ITEM->FULL)
		{
			K->FILE = CreateFileW(
				ITEM->FULL,
				GENERIC_READ,
				FILE_SHARE_READ | FILE_SHARE_WRITE | FILE_SHARE_DELETE,
				NULL,
				OPEN_EXISTING,
				FILE_FLAG_SEQUENTIAL_SCAN,
				NULL
			);

			if (K->FILE == INVALID_HANDLE_VALUE)
				return (0);
		}
		else if (!SOURCE_STREAM(O, ITEM->LINDEX, &K->STREAM))
			return (0);

		K->OPEN = 1;
		K->ID = O->ID;
		K->INDEX = INDEX;
		K->POS = 0;
	}

	if (K->POS == OFFSET)
		return (1);

	TO.QuadPart = (LONGLONG)OFFSET;

	if (K->FILE != INVALID_HANDLE_VALUE)
	{
		if (!SetFilePointerEx(K->FILE, TO, NULL, FILE_BEGIN))
			return (0);
	}
	else if (IStream_Seek(K->STREAM, TO, STREAM_SEEK_SET, NULL) != S_OK)
	{
		if (OFFSET != 0)
			return (0);

		/* IT CAN NOT GO BACK: A NEW STREAM FROM THE START */
		IStream_Release(K->STREAM);
		K->STREAM = NULL;

		if (!SOURCE_STREAM(O, ITEM->LINDEX, &K->STREAM))
		{
			K->OPEN = 0;
			return (0);
		}
	}

	K->POS = OFFSET;
	return (1);
}

/* UP TO WANT BYTES; FEWER ONLY AT THE END OF THE FILE */
static int
	READ_ITEM(struct S_CACHE *K, uint8_t *BUFFER, ULONG WANT, ULONG *GOT)
{
	DWORD	N;
	ULONG	PART;

	*GOT = 0;

	if (K->FILE != INVALID_HANDLE_VALUE)
	{
		if (!ReadFile(K->FILE, BUFFER, WANT, &N, NULL))
			return (0);

		*GOT = N;
		return (1);
	}

	while (*GOT < WANT)
	{
		PART = 0;

		if (FAILED(IStream_Read(K->STREAM, BUFFER + *GOT, WANT - *GOT, &PART)))
			return (0);

		if (!PART)
			break ;

		*GOT += PART;
	}

	return (1);
}

static struct S_OFFER
	*FIND_OFFER(struct S_VF *V, uint32_t ID)
{
	struct S_OFFER	*O;
	int				I;

	O = NULL;
	EnterCriticalSection(&V->LOCK);

	for (I = 0; I < VF_OFFERS; ++I)
	{
		if (V->OFFERS[I] && V->OFFERS[I]->ID == ID)
			O = V->OFFERS[I];
	}

	LeaveCriticalSection(&V->LOCK);
	return (O); /* ONLY THIS (SERVER) THREAD EVER FREES IT */
}

static void
	SEND_FAIL(struct S_VF *V, const struct S_CLIP_PULL *P)
{
	uint32_t	WHICH[2];

	WHICH[0] = P->ID;
	WHICH[1] = P->INDEX;
	VF_SEND(V, MSG_CLIP_FAIL, WHICH, sizeof(WHICH), NULL, 0);
}

/* ONE MSG_CLIP_PULL: THOSE BYTES IN 64 KB PIECES, AN EMPTY PIECE AT THE END */
static void
	SERVE(
		struct S_VF *V,
		struct S_CACHE *K,
		const struct S_CLIP_PULL *P,
		uint8_t *BUFFER
	)
{
	struct S_CLIP_PIECE	HDR;
	struct S_OFFER		*O;
	uint32_t			LEFT;
	ULONG				WANT;
	ULONG				GOT;

	O = FIND_OFFER(V, P->ID);

	if (!O || P->INDEX >= O->COUNT || O->ITEMS[P->INDEX].IS_FOLDER)
	{
		SEND_FAIL(V, P);
		return ;
	}

	if (!O->TOLD)
	{
		O->TOLD = 1;
		TELL(STR_C_PASTING, V->WHO);
	}

	if (!OPEN_ITEM(K, O, P->INDEX, P->OFFSET))
	{
		CLOSE_CACHE(K);
		SEND_FAIL(V, P);
		return ;
	}

	HDR.ID = P->ID;
	HDR.INDEX = P->INDEX;
	HDR.OFFSET = P->OFFSET;
	LEFT = P->LENGTH;

	if (LEFT > 4 * VF_WINDOW)
		LEFT = 4 * VF_WINDOW;

	while (LEFT)
	{
		WANT = CLIP_CHUNK;

		if (LEFT < WANT)
			WANT = LEFT;

		if (!READ_ITEM(K, BUFFER, WANT, &GOT))
		{
			CLOSE_CACHE(K);
			SEND_FAIL(V, P);
			return ;
		}

		if (GOT && !VF_SEND(V, MSG_CLIP_PIECE, &HDR, sizeof(HDR), BUFFER, GOT))
		{
			CLOSE_CACHE(K);
			return ;
		}

		HDR.OFFSET += GOT;
		K->POS = HDR.OFFSET;
		LEFT -= GOT;

		if (GOT < WANT)
		{
			VF_SEND(V, MSG_CLIP_PIECE, &HDR, sizeof(HDR), NULL, 0); /* END */
			return ;
		}
	}
}

/* THE COPIES THAT WERE REPLACED. THE CACHE MAY STILL HOLD ONE OF THEM */
static void
	FREE_TRASH(struct S_OFFER *TRASH, struct S_CACHE *K)
{
	struct S_OFFER	*O;

	while (TRASH)
	{
		O = TRASH;
		TRASH = O->NEXT;

		if (K->OPEN && K->ID == O->ID)
			CLOSE_CACHE(K);

		FREE_OFFER(O);
	}
}

static DWORD WINAPI
	SERVER_THREAD(LPVOID PARAMETER)
{
	struct S_VF			*V;
	struct S_PULL_JOB	*JOBS;
	struct S_PULL_JOB	*JOB;
	struct S_OFFER		*TRASH;
	struct S_CACHE		K;
	uint8_t				*BUFFER;
	HRESULT				COM;
	int					STOP;
	int					I;

	V = (struct S_VF *)PARAMETER;
	COM = CoInitializeEx(NULL, COINIT_MULTITHREADED);
	memset(&K, 0, sizeof(K));
	K.FILE = INVALID_HANDLE_VALUE;
	BUFFER = (uint8_t *)malloc(CLIP_CHUNK);
	STOP = 0;

	while (!STOP)
	{
		/* NOTHING ASKED FOR A WHILE: LET GO OF THE OPEN FILE */
		if (WaitForSingleObject(V->WAKE, 3000) == WAIT_TIMEOUT)
		{
			CLOSE_CACHE(&K);
			continue ;
		}

		EnterCriticalSection(&V->LOCK);
		JOBS = V->QUEUE;
		V->QUEUE = NULL;
		V->QUEUE_END = NULL;
		V->QUEUED = 0;
		TRASH = V->TRASH;
		V->TRASH = NULL;
		STOP = V->STOPPING;
		LeaveCriticalSection(&V->LOCK);
		FREE_TRASH(TRASH, &K);

		while (JOBS)
		{
			JOB = JOBS;
			JOBS = JOB->NEXT;

			if (!STOP && !V->STOPPING && BUFFER)
				SERVE(V, &K, &JOB->P, BUFFER);

			free(JOB);
		}
	}

	CLOSE_CACHE(&K);
	free(BUFFER);

	/* EVERY COPY IS FORGOTTEN HERE, WHERE COM IS READY FOR IT */
	EnterCriticalSection(&V->LOCK);
	TRASH = V->TRASH;
	V->TRASH = NULL;

	for (I = 0; I < VF_OFFERS; ++I)
	{
		if (V->OFFERS[I])
		{
			V->OFFERS[I]->NEXT = TRASH;
			TRASH = V->OFFERS[I];
			V->OFFERS[I] = NULL;
		}
	}

	LeaveCriticalSection(&V->LOCK);
	FREE_TRASH(TRASH, &K);

	if (SUCCEEDED(COM))
		CoUninitialize();

	VF_DROP(V);
	return (0);
}

/* MSG_CLIP_PULL: THE OTHER PC PASTES AND WANTS BYTES. THE SERVER SENDS THEM */
void
	VF_PULL(struct S_VF *V, const uint8_t *DATA, uint32_t SIZE)
{
	struct S_PULL_JOB	*JOB;
	int					TAKEN;

	if (!V || SIZE < sizeof(struct S_CLIP_PULL))
		return ;

	JOB = (struct S_PULL_JOB *)malloc(sizeof(*JOB));

	if (!JOB)
		return ;

	memcpy(&JOB->P, DATA, sizeof(JOB->P));
	JOB->NEXT = NULL;
	EnterCriticalSection(&V->LOCK);
	TAKEN = (V->QUEUED < VF_MAX_QUEUE && !V->STOPPING);

	if (TAKEN)
	{
		if (V->QUEUE_END)
			V->QUEUE_END->NEXT = JOB;
		else
			V->QUEUE = JOB;

		V->QUEUE_END = JOB;
		++V->QUEUED;
	}

	LeaveCriticalSection(&V->LOCK);

	if (!TAKEN)
	{
		free(JOB); /* ONLY A BROKEN PEER ASKS SO MUCH AT ONCE */
		return ;
	}

	SetEvent(V->WAKE);
}
/*   /\   #==========================================================#   /\   */
/*  //\\  |             SENDING WHAT THE OTHER PC READS              |  //\\  */
/* '""""' #==========================================================# '""""' */

/* .,,,,. #==========================================================# .,,,,. */
/*  \\//  |                      START AND STOP                      |  \\//  */
/*   \/   #==========================================================#   \/   */
struct S_VF
	*VF_START(struct S_LINK *LINK, volatile LONG *IGNORE_SEQ, const char *WHO)
{
	struct S_VF	*V;

	FORMATS();
	V = (struct S_VF *)calloc(1, sizeof(*V));

	if (!V)
		return (NULL);

	InitializeCriticalSection(&V->LOCK);
	V->REFS = 1;
	V->LINK = LINK;
	V->IGNORE_SEQ = IGNORE_SEQ;
	snprintf(V->WHO, sizeof(V->WHO), "%s", WHO);
	V->READY = CreateEventW(NULL, TRUE, FALSE, NULL);
	V->SET_DONE = CreateEventW(NULL, TRUE, FALSE, NULL);
	V->WAKE = CreateEventW(NULL, FALSE, FALSE, NULL);

	if (!V->READY || !V->SET_DONE || !V->WAKE)
	{
		VF_DROP(V);
		return (NULL);
	}

	VF_HOLD(V); /* FOR THE SERVER THREAD */
	V->SERVER = CreateThread(NULL, 0, SERVER_THREAD, V, 0, NULL);

	if (!V->SERVER)
	{
		VF_DROP(V);
		VF_DROP(V);
		return (NULL);
	}

	/* WITHOUT COM SECURITY EXPLORER COULD NOT READ THE VIRTUAL FILES */
	if (!G__COM_OK__)
		return (V);

	VF_HOLD(V); /* FOR THE WINDOW THREAD */
	V->WINDOW_THREAD = CreateThread(NULL, 0, VF_THREAD, V, 0, NULL);

	if (V->WINDOW_THREAD)
		WaitForSingleObject(V->READY, 5000);
	else
		VF_DROP(V);

	return (V);
}

/* 1 WHEN THIS SIDE CAN PUT VIRTUAL FILES ON THE CLIPBOARD (SAY CAN_PULL) */
int
	VF_CAN_TAKE(const struct S_VF *V)
{
	return (V && V->WINDOW);
}

void
	VF_STOP(struct S_VF *V)
{
	struct S_STREAM	*S;
	int				BUSY;
	int				I;

	if (!V)
		return ;

	/* EVERY READ() WAITING FOR BYTES WAKES UP AND FAILS */
	EnterCriticalSection(&V->LOCK);
	V->LINK = NULL;
	V->STOPPING = 1;

	for (S = V->STREAMS; S; S = S->NEXT)
		SetEvent(S->ARRIVED);

	LeaveCriticalSection(&V->LOCK);
	SetEvent(V->WAKE);

	if (V->WINDOW)
		PostMessageW(V->WINDOW, WM_CLOSE, 0, 0);

	if (V->WINDOW_THREAD)
	{
		WaitForSingleObject(V->WINDOW_THREAD, 5000);
		CloseHandle(V->WINDOW_THREAD);
		V->WINDOW_THREAD = NULL;
	}

	if (V->SERVER)
	{
		WaitForSingleObject(V->SERVER, 5000);
		CloseHandle(V->SERVER);
		V->SERVER = NULL;
	}

	/* A LINK_SEND() STILL GOING ON MUST END BEFORE THE LINK IS FREED */
	for (I = 0; I < 500; ++I)
	{
		EnterCriticalSection(&V->LOCK);
		BUSY = V->SENDING;
		LeaveCriticalSection(&V->LOCK);

		if (!BUSY)
			break ;

		Sleep(10);
	}

	VF_DROP(V);
}
/*   /\   #==========================================================#   /\   */
/*  //\\  |                      START AND STOP                      |  //\\  */
/* '""""' #==========================================================# '""""' */
