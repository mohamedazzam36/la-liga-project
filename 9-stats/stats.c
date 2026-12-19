/* stats.c - sorting and the top-n lists.  Owner: member 9 */
#include <stdio.h>
#include <stdlib.h>

#include "stats.h"
#include "../3-teams/teams.h"

/* which statistic a sort / ranking is based on */
typedef enum { KEY_GOALS, KEY_ASSISTS, KEY_MINUTES } StatKey;

/* ---------- value of one statistic for a player ---------- */
static int statOf(const Player *p, StatKey key)
{
    switch (key) {
    case KEY_GOALS:   return p->goals;
    case KEY_ASSISTS: return p->assists;
    case KEY_MINUTES: return p->minutes;
    }
    return 0;
}

/* ---------- should player a be placed BEFORE player b? ----------
 * 1) the main statistic, high first
 * 2) tie-break: the other "performance" statistic (goals <-> assists)
 * 3) tie-break: fewer minutes first (same output in fewer minutes is better),
 *    except when the main statistic IS minutes
 * Anything still equal keeps its original order (stable sort).            */
static bool comesBefore(const Player *a, const Player *b, StatKey key)
{
    StatKey second = (key == KEY_ASSISTS) ? KEY_GOALS : KEY_ASSISTS;
    if (key == KEY_MINUTES) {
        second = KEY_GOALS;
    }

    if (statOf(a, key) != statOf(b, key)) {
        return statOf(a, key) > statOf(b, key);
    }
    if (statOf(a, second) != statOf(b, second)) {
        return statOf(a, second) > statOf(b, second);
    }
    if (key != KEY_MINUTES && a->minutes != b->minutes) {
        return a->minutes < b->minutes;
    }
    return false;
}

/* ---------- stable insertion sort, in place ---------- */
static void sortInPlace(PlayerList *list, StatKey key)
{
    int i, j;
    Player item;

    if (list->count > MAX_PLAYERS) {
        list->count = MAX_PLAYERS;           /* defensive: never read past the array */
    }
    for (i = 1; i < list->count; i++) {
        item = list->items[i];
        j = i;
        while (j > 0 && comesBefore(&item, &list->items[j - 1], key)) {
            list->items[j] = list->items[j - 1];
            j--;
        }
        list->items[j] = item;
    }
}

/* ---------- public sorts: work on a copy, the caller's list is untouched ---------- */
PlayerList sortPlayersByGoals(PlayerList playersList)
{
    sortInPlace(&playersList, KEY_GOALS);
    return playersList;
}

PlayerList sortPlayersByAssists(PlayerList playersList)
{
    sortInPlace(&playersList, KEY_ASSISTS);
    return playersList;
}

PlayerList sortPlayersByMinutes(PlayerList playersList)
{
    sortInPlace(&playersList, KEY_MINUTES);
    return playersList;
}

/* ---------- cut a sorted list down to n players ---------- */
static PlayerList firstN(PlayerList list, int n)
{
    if (n <= 0) {
        list.count = 0;
    } else if (n < list.count) {
        list.count = n;
    }
    return list;
}

/* ---------- top-n lists (read the global players list) ---------- */
PlayerList getTopScorers(int n)
{
    return firstN(sortPlayersByGoals(players), n);
}

PlayerList getTopAssists(int n)
{
    return firstN(sortPlayersByAssists(players), n);
}

PlayerList getMostMinutes(int n)
{
    return firstN(sortPlayersByMinutes(players), n);
}

/* ---------- one ranking table, shared by the three print functions ----------
 * Players with 0 in the ranked statistic are not listed (a "top scorer" with
 * no goals means nothing), except for minutes where 0 is simply "did not play". */
static void printRanking(const char *title, PlayerList list, StatKey key)
{
    int i, shown = 0, rank = 0, previous = 0;

    printf("\n%s\n", title);
    printf("%-4s %-24s %-16s %3s %3s %5s\n",
           "#", "Player", "Team", "G", "A", "Min");
    printf("---- ------------------------ ---------------- --- --- -----\n");

    for (i = 0; i < list.count; i++) {
        const Player *p = &list.items[i];
        const Team *team;
        int value = statOf(p, key);

        if (value <= 0) {
            break;                           /* list is sorted: everything after is 0 too */
        }
        if (shown == 0 || value != previous) {
            rank = i + 1;                    /* 1, 2, 2, 4 style ranking for ties */
        }
        previous = value;

        team = getTeamById(p->teamId);
        printf("%-4d %-24.24s %-16.16s %3d %3d %5d\n", rank, p->name,
               team != NULL ? team->name : "?", p->goals, p->assists, p->minutes);
        shown++;
    }

    if (shown == 0) {
        printf("No data yet.\n");
    }
}

/* ---------- printTopScorers: the scorers table ---------- */
void printTopScorers(int n)
{
    printRanking("Top scorers", getTopScorers(n), KEY_GOALS);
    system("pause");
}

/* ---------- printTopAssists ---------- */
void printTopAssists(int n)
{
    printRanking("Top assists", getTopAssists(n), KEY_ASSISTS);
}

/* ---------- printTopMinutes ---------- */
void printTopMinutes(int n)
{
    printRanking("Most minutes played", getMostMinutes(n), KEY_MINUTES);
}
