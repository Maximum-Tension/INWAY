/******************************************************************************\
# H - eventlog                                   #       Maximum Tension       #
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
# WHO CAME AND WHAT HAPPENED, ALSO IN WINDOWS' EVENT LOG: "APPLICATION", SOURCE
# "INWAY", ONE EVENT ID FOR EACH KIND (EV_...). EVERY EVENT CARRIES THE SAME
# THREE TEXTS, SO OTHER PROGRAMS (USRMNGR'S LOGS PAGE) CAN READ THEM:
# 1. THE OTHER PC'S ADDRESS, "192.168.2.253";
# 2. ITS PC NAME, "LAPTOP-D746JUV9", OR "-" WHEN IT DID NOT SEND ONE;
# 3. THE DETAIL: SECONDS FOR EV_STOPPED AND EV_BANNED, THE NEXT PC'S ADDRESS
#    FOR EV_RELAYED, ELSE "-".
# THE WORDS EVENT VIEWER SHOWS FOR THEM ARE IN RES/INWAY.RC (MESSAGETABLE).
# EVENT_SOURCE_SETUP(), CALLED BY THE SERVICE WHEN IT STARTS, TELLS WINDOWS
# WHERE THOSE WORDS ARE; WITHOUT IT (THE NORMAL-RIGHTS SERVER) THE EVENTS ARE
# STILL WRITTEN, EVENT VIEWER ONLY SHOWS THEIR THREE TEXTS.
*/

#ifndef EVENTLOG_H
#define EVENTLOG_H

/* **************************** [v] INCLUDES [v] **************************** */
#include <windows.h>
/******* """""""""""
 * typedef	WCHAR;
 */
#include <stdint.h>
/******* """"""""""
 * typedef	uint32_t;
 */
/* **************************** [^] INCLUDES [^] **************************** */

#define EV_CONTROL_CODE 1000 /* CONTROLLING THIS PC, CAME IN WITH THE CODE */
#define EV_CONTROL_ACCEPT 1001 /* CONTROLLING THIS PC, LET IN WITH ACCEPT */
#define EV_STOPPED 1002 /* STOPPED CONTROLLING, DETAIL = SECONDS */
#define EV_WRONG_CODE 1003
#define EV_BANNED 1004 /* TOO MANY WRONG CODES, DETAIL = SECONDS */
#define EV_DECLINED 1005 /* SOMEONE AT THIS PC DID NOT LET THEM IN */
#define EV_NOT_ALLOWED 1006 /* NOT ON THE -ALLOW LIST, NOT ANSWERED */
#define EV_RELAYED 1007 /* WENT THROUGH THIS PC, DETAIL = THE NEXT PC */

extern void	EVENT_LOG(int ID, uint32_t IP, const char *WHO, const char *DETAIL);
extern void	EVENT_SOURCE_SETUP(const WCHAR *EXE);
extern void	EVENT_SOURCE_REMOVE(const WCHAR *DIR);

#endif /* !EVENTLOG_H */
