/******************************************************************************\
# H - vfiles                                     #       Maximum Tension       #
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
# COPIED FILES ONLY GO OVER WHEN THEY ARE PASTED, WITH EXPLORER'S OWN COPY
# WINDOW (PROGRESS BAR, TIME LEFT, CANCEL). FOLDERS TOO, AND NO SIZE LIMIT.
# - THE COPYING SIDE SENDS ONLY A LIST (MSG_CLIP_LIST): EVERY FILE AND FOLDER
#   WITH ITS SIZE AND ITS PATH INSIDE THE COPY. VF_OFFER_FILES() FOR FILES
#   FROM A FOLDER, VF_OFFER_CLIPBOARD() FOR FILES THAT ONLY EXIST INSIDE
#   ANOTHER PROGRAM (A ZIP FOLDER, OUTLOOK, ANOTHER INWAY SESSION).
# - THE OTHER SIDE PUTS "VIRTUAL FILES" ON ITS CLIPBOARD (VF_TAKE_LIST): THE
#   SAME WAY A ZIP FOLDER DOES. NOTHING IS DOWNLOADED YET.
# - CTRL + V IN EXPLORER READS THEM: THEN THIS SIDE ASKS FOR THE BYTES
#   (MSG_CLIP_PULL, 4 MB AT A TIME, 8 MB AHEAD) AND THE COPYING SIDE SENDS
#   THEM (MSG_CLIP_PIECE, SERVED BY VF_PULL()).
# EXPLORER RUNS AS THE PERSON SIGNED IN, THE BACKGROUND SERVICE AS SYSTEM:
# VF_INIT() LETS THE PERSON'S PROGRAMS CALL INTO INWAY (COM SECURITY). IT IS
# CALLED ONCE, EARLY. WHEN IT DID NOT WORK, VF_CAN_TAKE() IS 0 AND THIS SIDE
# DOES NOT SAY CAN_PULL: THE OTHER SIDE THEN SENDS FILES THE OLD WAY.
# EVERYTHING ELSE MAY BE CALLED WITH NULL: IT THEN DOES NOTHING.
*/

#ifndef VFILES_H
#define VFILES_H

/* **************************** [v] INCLUDES [v] **************************** */
#include <windows.h>
/******* """""""""""
 * typedef	LONG;
 * typedef	WCHAR;
 */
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

struct	S_VF;

extern int			VF_INIT(void);
extern struct S_VF	*VF_START(
	struct S_LINK *LINK,
	volatile LONG *IGNORE_SEQ,
	const char *WHO
);
extern void			VF_STOP(struct S_VF *V);
extern int			VF_CAN_TAKE(const struct S_VF *V);
/* THE COPYING SIDE */
extern int			VF_OFFER_FILES(
	struct S_VF *V,
	uint32_t ID,
	const WCHAR *LIST,
	volatile LONG *CANCEL
);
extern int			VF_OFFER_CLIPBOARD(struct S_VF *V, uint32_t ID);
extern int			VF_CLIPBOARD_HAS_FILES(void);
extern void			VF_PULL(struct S_VF *V, const uint8_t *DATA, uint32_t SIZE);
/* THE PASTING SIDE */
extern void			VF_TAKE_LIST(
	struct S_VF *V,
	const uint8_t *DATA,
	uint32_t SIZE
);
extern void			VF_PIECE(
	struct S_VF *V,
	const uint8_t *DATA,
	uint32_t SIZE
);
extern void			VF_FAIL(struct S_VF *V, const uint8_t *DATA, uint32_t SIZE);

#endif /* !VFILES_H */
