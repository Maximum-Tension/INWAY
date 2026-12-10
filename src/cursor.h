/******************************************************************************\
# H - cursor                                     #       Maximum Tension       #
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
# THE OTHER PC'S MOUSE ON THIS SCREEN, LIKE ANYDESK: A YELLOW ARROW WITH THE
# OTHER PC'S NAME AT ITS BOTTOM RIGHT. INWAY MOVES THE REAL MOUSE FOR THE
# OTHER PC, SO THE ARROW SITS UNDER THE MOUSE WHILE THEY MOVE IT, AND STAYS
# WHERE THEY LEFT IT WHEN THE PERSON HERE TAKES THE MOUSE BACK.
# CURSOR_TAG_START("2.253 - LAPTOP-D746JUV9") SHOWS "LAPTOP-D746JUV9" FROM THE
# FIRST MOVE OF THE OTHER PC ON. CURSOR_TAG_STOP() REMOVES IT.
*/

#ifndef CURSOR_H
#define CURSOR_H

extern void	CURSOR_TAG_START(const char *WHO);
extern void	CURSOR_TAG_STOP(void);

#endif /* !CURSOR_H */
