/* league.c - league table, part 11.  Owner: member 11 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <conio.h>
#include <windows.h>

#include "league.h"
#include "../3-teams/teams.h"
#include "../5-matches/matches.h"




int selectMenu(const char* title, const char* options[], int count)
{
    HANDLE console = GetStdHandle(STD_OUTPUT_HANDLE);
    CONSOLE_SCREEN_BUFFER_INFO info;
    int current = 0;
    int key, i;

    GetConsoleScreenBufferInfo(console, &info);   /* remember the normal color */

    for (;;) {
        system("cls");
        printf("==============================\n");
        printf("       %s \n", title);
        printf("==============================\n\n");

        for (i = 0 ; i < count; i++) {
            if (i == current) {
                /* red text, normal background */
                SetConsoleTextAttribute(console,
                    (info.wAttributes & 0xF0) | FOREGROUND_RED | FOREGROUND_INTENSITY);
                printf(" > [%d]%s\n",i+1 ,options[i]);
                SetConsoleTextAttribute(console, info.wAttributes);
            }
            else {
                printf("   [%d]%s\n", i + 1, options[i]);
            }
        }
        printf("\n\n[Arrows] move   [Enter] select   [Backspace] back\n");

        key = _getch();
        if (key == 0 || key == 224) {        
            key = _getch();
            if (key == KEY_UP)   current = (current - 1 + count) % count;
            if (key == KEY_DOWN) current = (current + 1) % count;
        }
        else if (key == KEY_ENTER) {
            system("cls");
            return current+1;
        }
        else if (key == KEY_BACKSPACE) {
            system("cls");
            return MENU_BACK;
        }
    }
}

/* ---------- an empty row for one team ---------- */
static StandingRow emptyRow(int teamId)
{
    StandingRow row;

    memset(&row, 0, sizeof row);
    row.teamId = teamId;
    return row;
}

/* ---------- calculateStandings: one row per team, played matches only ---------- */
StandingList calculateStandings(void)
{
    StandingList list;
    int i, j;

    list.count = 0;
    for (i = 0; i < teams.count && i < MAX_TEAMS; i++) {
        list.rows[list.count] = emptyRow(teams.items[i].id);
        list.count++;
    }

    for (i = 0; i < matches.count; i++) {
        Match *match = &matches.items[i];
        StandingRow *home = NULL;
        StandingRow *away = NULL;

        if (!match->played) {
            continue;
        }
        for (j = 0; j < list.count; j++) {
            if (list.rows[j].teamId == match->homeTeamId) {
                home = &list.rows[j];
            }
            if (list.rows[j].teamId == match->awayTeamId) {
                away = &list.rows[j];
            }
        }
        if (home == NULL || away == NULL) {
            continue;
        }

        home->played++;
        away->played++;
        home->goalsFor     += match->homeScore;
        home->goalsAgainst += match->awayScore;
        away->goalsFor     += match->awayScore;
        away->goalsAgainst += match->homeScore;

        if (match->homeScore > match->awayScore) {
            home->won++;
            home->points += 3;
            away->lost++;
        } else if (match->homeScore < match->awayScore) {
            away->won++;
            away->points += 3;
            home->lost++;
        } else {
            home->drawn++;
            away->drawn++;
            home->points++;
            away->points++;
        }
    }

    for (j = 0; j < list.count; j++) {
        list.rows[j].goalDiff = list.rows[j].goalsFor - list.rows[j].goalsAgainst;
    }
    return list;
}

/* ---------- getTeamStats: teamId = -1 if the team is not found ---------- */
StandingRow getTeamStats(int teamId)
{
    StandingList list;
    int i;

    if (getTeamById(teamId) == NULL) {
        return emptyRow(-1);
    }

    list = calculateStandings();
    for (i = 0; i < list.count; i++) {
        if (list.rows[i].teamId == teamId) {
            return list.rows[i];
        }
    }
    return emptyRow(-1);
}

/* ---------- getTeamPoints: 0 if the team is not found ---------- */
int getTeamPoints(int teamId)
{
    return getTeamStats(teamId).points;
}

/* ---------- sortStandings: points, then goal difference, then goals scored ---------- */
StandingList sortStandings(StandingList standingsList)
{
    StandingList sorted;
    StandingRow item;
    int i, j;

    sorted.count = 0;
    for (i = 0; i < standingsList.count && i < MAX_TEAMS; i++) {
        item = standingsList.rows[i];
        j = sorted.count;
        while (j > 0) {
            StandingRow *before = &sorted.rows[j - 1];
            bool itemFirst = false;

            if (item.points != before->points) {
                itemFirst = item.points > before->points;
            } else if (item.goalDiff != before->goalDiff) {
                itemFirst = item.goalDiff > before->goalDiff;
            } else if (item.goalsFor != before->goalsFor) {
                itemFirst = item.goalsFor > before->goalsFor;
            } else {
                itemFirst = item.teamId < before->teamId;
            }
            if (!itemFirst) {
                break;
            }
            sorted.rows[j] = sorted.rows[j - 1];
            j--;
        }
        sorted.rows[j] = item;
        sorted.count++;
    }
    return sorted;
}

/* ---------- getLeagueTable: calculate, then sort ---------- */
StandingList getLeagueTable(void)
{
    return sortStandings(calculateStandings());
}

/* ---------- getTeamPosition: 1..N, -1 if the team is not in the table ---------- */
int getTeamPosition(int teamId)
{
    StandingList table = getLeagueTable();
    int i;

    for (i = 0; i < table.count; i++) {
        if (table.rows[i].teamId == teamId) {
            return i + 1;
        }
    }
    return -1;
}

/* ---------- getTeamForm: last n results, oldest -> newest ---------- */
FormList getTeamForm(int teamId, int n)
{
    FormList form;
    char results[MAX_MATCHES];
    int i, count = 0, start;

    form.count = 0;
    if (n <= 0 || getTeamById(teamId) == NULL) {
        return form;
    }

    for (i = 0; i < matches.count && count < MAX_MATCHES; i++) {
        Match *match = &matches.items[i];
        bool isHome;

        if (!match->played) {
            continue;
        }
        if (match->homeTeamId != teamId && match->awayTeamId != teamId) {
            continue;
        }

        isHome = match->homeTeamId == teamId;
        if (match->homeScore == match->awayScore) {
            results[count] = 'D';
        } else if ((isHome && match->homeScore > match->awayScore)
                   || (!isHome && match->awayScore > match->homeScore)) {
            results[count] = 'W';
        } else {
            results[count] = 'L';
        }
        count++;
    }

    start = count > n ? count - n : 0;
    for (i = start; i < count && form.count < MAX_FORM; i++) {
        form.items[form.count] = results[i];
        form.count++;
    }
    return form;
}

/* ---------- printLeagueTable: the full table ---------- */
void printLeagueTable(void)
{
    StandingList table = getLeagueTable();
    int i;

    if (table.count == 0) {
        printf("No teams yet.\n");
        return;
    }

    printf("League Table\n");
    printf("%-3s %-22s %2s %2s %2s %2s %3s %3s %4s %4s\n",
           "#", "Team", "P", "W", "D", "L", "GF", "GA", "GD", "Pts");
    printf("------------------------------------------------------------\n");
    for (i = 0; i < table.count; i++) {
        StandingRow *row = &table.rows[i];
        Team *team = getTeamById(row->teamId);

        printf("%-3d %-22s %2d %2d %2d %2d %3d %3d %+4d %4d\n", i + 1,
               team != NULL ? team->name : "?", row->played, row->won,
               row->drawn, row->lost, row->goalsFor, row->goalsAgainst,
               row->goalDiff, row->points);
    }
}

/* ---------- printTeamStats: position and numbers of one team ---------- */
void printTeamStats(int teamId)
{
    Team *team = getTeamById(teamId);
    StandingRow row;
    FormList form;
    int i;

    if (team == NULL) {
        printf("Team not found.\n");
        return;
    }

    row  = getTeamStats(teamId);
    form = getTeamForm(teamId, 5);

    printf("%s\n", team->name);
    printf("  Position : %d\n", getTeamPosition(teamId));
    printf("  Played   : %d\n", row.played);
    printf("  W-D-L    : %d-%d-%d\n", row.won, row.drawn, row.lost);
    printf("  Goals    : %d scored, %d conceded (%+d)\n", row.goalsFor,
           row.goalsAgainst, row.goalDiff);
    printf("  Points   : %d\n", row.points);
    printf("  Form     : ");
    if (form.count == 0) {
        printf("(no results yet)");
    }
    for (i = 0; i < form.count; i++) {
        printf("%c ", form.items[i]);
    }
    printf("\n");
}

/* ---------- small input helper for the sub menu ---------- */
// static int readInt(const char *prompt)
// {
//     char line[64];
//     printf("%s", prompt);
//     if (fgets(line, sizeof line, stdin) == NULL) {
//         return -1;
//     }
//     return atoi(line);
// }

/* ---------- showLeagueTableMenu: table, team stats, team form ---------- */
void showLeagueTableMenu(void)
{
    int choice;
    const char* options[] = { "Full table","Team stats","Team form"};
    int count = sizeof(options) / sizeof(options[0]);
    int teamId;
    const char* teamsname[MAX_TEAMS];
    getTeamsNames(teamsname);

    while ((choice = selectMenu("League Table", options, count)) != MENU_BACK)
    {
        switch (choice)
        {
        case 1:
        {
            printLeagueTable();
            system("pause");
        }
        break;
        case 2:
        {
            if ((teamId = selectMenu("Teams", teamsname, teams.count)) == MENU_BACK)
                break;
            printTeamStats(teamId);
            system("pause");
        }
        break;
        case 3:
        {
            FormList form;
            if((teamId = selectMenu("Teams", teamsname, teams.count)) == MENU_BACK)
                break;
         
            form = getTeamForm(teamId, 5);
            printf("Form (oldest to newest): ");
            if (form.count == 0) {
                printf("(no results yet)");
            }
            for (int i = 0; i < form.count; i++) {
                printf("%c ", form.items[i]);
            }
            printf("\n");
            system("pause");
        }
        break;
        }
    }
    

}
