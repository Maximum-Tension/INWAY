/******************************************************************************\
# H - cliphelp                                   #       Maximum Tension       #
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
# THE BACKGROUND SERVICE RUNS WITH SYSTEM RIGHTS. COPY AND PASTE MEANS FILES,
# FOLDERS AND CLIPBOARD OBJECTS THAT OTHER PROGRAMS OF THE PC CAN TOUCH TOO,
# SO NOTHING OF IT RUNS WITH SYSTEM RIGHTS: A HELPER ("INWAY.EXE -CLIP") RUNS
# AS THE PERSON SIGNED IN AND DOES ALL OF IT (CLIPBOARD.C), LIKE ON A NORMAL
# INWAY. THE SERVICE ONLY PASSES THE CLIPBOARD MESSAGES BETWEEN THE OTHER PC
# AND THE HELPER, OVER 127.0.0.1, AND THE HELPER PROVES ITSELF WITH A SECRET.
# - HELPER_START(): THE SERVICE'S SIDE, FOR ONE SESSION. IT STARTS THE HELPER
#   AS SOON AS SOMEBODY IS SIGNED IN, AND AGAIN WHEN IT ENDS.
# - HELPER_RECEIVE(): A CLIPBOARD MESSAGE FROM THE OTHER PC. AFTER COPIED TEXT
#   OR FILES IT WAITS UNTIL THE HELPER PUT THEM ON THE CLIPBOARD: A CTRL + V
#   RIGHT BEHIND IT MUST FIND THEM.
# - HELPER_MAIN(): THE HELPER PROCESS ITSELF.
*/

#ifndef CLIPHELP_H
#define CLIPHELP_H

/* **************************** [v] INCLUDES [v] **************************** */
#include <stdint.h>
/******* """"""""""
 * typedef	uint32_t;
 * typedef	uint8_t;
 */
#include "net.h"
/******* """""""
 * struct S_LINK;
 */
/* **************************** [^] INCLUDES [^] **************************** */

struct	S_HELPER;

extern struct S_HELPER	*HELPER_START(struct S_LINK *LINK, const char *WHO);
extern void				HELPER_RECEIVE(
	struct S_HELPER *H,
	uint32_t TYPE,
	const uint8_t *DATA,
	uint32_t SIZE
);
extern void				HELPER_STOP(struct S_HELPER *H);
extern int				HELPER_MAIN(
	const char *PORT,
	const char *SECRET,
	const char *WHO
);

#endif /* !CLIPHELP_H */
