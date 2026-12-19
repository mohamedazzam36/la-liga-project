/* menu.h - main menu, search, input checks, tests.  Owner: member 10 */
#ifndef MENU_H
#define MENU_H

#include "../1-common-league/common.h"

/* 5 = League Table, 6 = Search (after the part 11 update) */
#define MENU_TEAMS   1
#define MENU_PLAYERS 2
#define MENU_MATCHES 3
#define MENU_SCORERS 4
#define MENU_TABLE   5
#define MENU_SEARCH  6
#define MENU_HOME    7
#define MENU_TEST    8
#define MENU_EXIT    9

void       showMainMenu(void);
void       handleMenuChoice(int choice);   /* isValidNumber(choice, 0, 6) */
void       showHomePage(void);             /* last results + quick links */
Match  **getLatestMatches(int n);
Player **searchPlayerByName(const char *name, int *count);
Team   **searchTeamByName(const char *name, int *count);
bool       isValidNumber(int value, int min, int max);
void       runAllTests(void);

#endif
