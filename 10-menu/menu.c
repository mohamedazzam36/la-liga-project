/* menu.c - main menu, search, input checks, tests.  Owner: member 10 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#include "menu.h"
#include "../3-teams/teams.h"
#include "../4-players/players.h"
#include "../5-matches/matches.h"
#include "../6-records/records.h"
#include "../7-minutes/minutes.h"
#include "../8-profile/profile.h"
#include "../9-stats/stats.h"
#include "../1-common-league/league.h"
#include "../2-storage/storage.h"

/* ---------- isValidNumber: inside min..max ---------- */
bool isValidNumber(int value, int min, int max)
{
    return value >= min && value <= max;
}

/* ---------- showMainMenu ---------- */
void showMainMenu(void)
{
    printf("\n============================================================\n");
    printf("                        La Liga Manager\n");
    printf("============================================================\n");
}

/* ---------- getLatestMatches: last n matches with a saved result, newest first ---------- */

// MatchList getLatestMatches(int n)
// {
//     MatchList list;
//     int i;
//     list.count = 0;
//     if (n <= 0) {
//         return list;
//     }
//     for (i = matches.count - 1; i >= 0 && list.count < n; i--) {
//         if (matches.items[i].played) {
//             list.items[list.count] = matches.items[i];
//             list.count++;
//         }
//     }
//     return list;
// }

static int matchCompare(const void *a, const void *b){
    const Match *match1 = *(Match * const *)a;
    const Match *match2 = *(Match * const *)b;
    return strcmp(match2->date, match1->date);
}

Match **getLatestMatches(int n){

    int playedCount = 0;
    for (int i = 0; i < matches.count; i++)
        if (matches.items[i].played)
            playedCount++;
    
    if (playedCount < n || n <= 0)
        return NULL;

    Match **lastestMatches = malloc( n * sizeof(*lastestMatches));
    if (lastestMatches == NULL){
        printf("Malloc Failed at %s\n", __FILE__);
        exit(1);
    }

    int minDateMatchIndex = -1;
    int count = 0, i = 0;
    while(count != n){
        if (matches.items[i].played == false){
            i++;
            continue;
        }
        lastestMatches[count] = &matches.items[i];
        if (minDateMatchIndex == -1)
            minDateMatchIndex = count;
        else{
            if (strcmp(matches.items[i].date, lastestMatches[minDateMatchIndex]->date) < 0)
                minDateMatchIndex = count;
        }
        i++;
        count++;
    }
    for (i = i; i < matches.count; i++){
        if (matches.items[i].played == false)
            continue;
        
        if (strcmp(matches.items[i].date, lastestMatches[minDateMatchIndex]->date) > 0){
            lastestMatches[minDateMatchIndex] = &matches.items[i]; 
            for (int j = 0; j < n; j++){
                if (strcmp(lastestMatches[j]->date, lastestMatches[minDateMatchIndex]->date) < 0)
                    minDateMatchIndex = j;
            }
        }
    }
    
    qsort(lastestMatches, n, sizeof(lastestMatches[0]), matchCompare);

    return lastestMatches;
}

/* ---------- showHomePage: last results and the quick links ---------- */
void showHomePage(void)
{
    Match **latest = getLatestMatches(3);
        
    int i;

    printf("\n-- Home --\n");
    printf("Last results:\n");
    if (latest == NULL) {
        printf("  (no results yet)\n");
    }
    else {
    for (i = 0; i < 3; i++) {
        Team *home = getTeamById(latest[i]->homeTeamId);
        Team *away = getTeamById(latest[i]->awayTeamId);

        printf("  %-18s %d-%d %-18s %s\n",
               home != NULL ? home->name : "?", latest[i]->homeScore,
               latest[i]->awayScore,
               away != NULL ? away->name : "?", latest[i]->date);
    }
    }
    free(latest);
    system("pause");
}

/* ---------- text search, ignoring upper/lower case ---------- */
static bool containsText(const char *text, const char *part)
{
    size_t textLength = strlen(text);
    size_t partLength = strlen(part);
    size_t i, j;

    if (partLength == 0) {
        return true;
    }
    if (partLength > textLength) {
        return false;
    }
    for (i = 0; i  <= textLength - partLength; i++) {
        for (j = 0; j < partLength; j++) {
            if (tolower((unsigned char)text[i + j])
                != tolower((unsigned char)part[j])) {
                break;
            }
        }
        if (j == partLength) {
            return true;
        }
    }
    return false;
}

/* ---------- searchPlayerByName: players whose name contains the text ---------- */
// PlayerList searchPlayerByName(const char *name)
// {
//     PlayerList found;
//     int i;
//     found.count = 0;
//     if (name == NULL) {
//         return found;
//     }
//     for (i = 0; i < players.count; i++) {
//         if (containsText(players.items[i].name, name)
//             && found.count < MAX_PLAYERS) {
//             found.items[found.count] = players.items[i];
//             found.count++;
//         }
//     }
//     return found;
// }

Player **searchPlayerByName(const char *name, int *count){
    *count = 0;
    int maxSize = 1;
    Player **playersFound = malloc( maxSize * sizeof(*playersFound));
    if (playersFound == NULL){
        printf("Malloc Failed at %s\n", __FILE__);
        exit(1);
    }

    for (int i = 0; i < players.count; i++)
        if (containsText(players.items[i].name, name) == true){
            if (*count >= maxSize){
                maxSize *= 2;
                Player **temp = realloc(playersFound, maxSize * sizeof(*playersFound));
                if (temp == NULL){
                    printf("Malloc Failed at %s\n", __FILE__);
                    free(playersFound);
                    exit(1);
                }
                playersFound = temp;
            }
            playersFound[*count] = &players.items[i];
            (*count)++;
        }
    if (*count == 0){
        free(playersFound);
        return NULL;
    }
    return playersFound;
}

/* ---------- searchTeamByName: teams whose name contains the text ---------- */
// TeamList searchTeamByName(const char *name)
// {
//     TeamList found;
//     int i;
//     found.count = 0;
//     if (name == NULL) {
//         return found;
//     }
//     for (i = 0; i < teams.count; i++) {
//         if (containsText(teams.items[i].name, name)
//             && found.count < MAX_TEAMS) {
//             found.items[found.count] = teams.items[i];
//             found.count++;
//         }
//     }
//     return found;
// }

Team   **searchTeamByName(const char *name, int *count){
    *count = 0;
    int maxSize = 1;
    Team **teamsFound = malloc( maxSize * sizeof(*teamsFound));
    if (teamsFound == NULL){
        printf("Malloc Failed at %s\n", __FILE__);
        exit(1);
    }

    for (int i = 0; i < teams.count; i++)
        if (containsText(teams.items[i].name, name) == true){
            if (*count >= maxSize){
                maxSize *= 2;
                Team **temp = realloc(teamsFound, maxSize * sizeof(*teamsFound));
                if (temp == NULL){
                    printf("Malloc Failed at %s\n", __FILE__);
                    free(teamsFound);
                    exit(1);
                }
                teamsFound = temp;
            }
            teamsFound[*count] = &teams.items[i];
            (*count)++;
        }
    if (*count == 0){
        free(teamsFound);
        return NULL;
    }
    return teamsFound;
}

/* ---------- input helper for the pages below ---------- */
// static int readInt(const char *prompt)
// {
//     char line[64];
//     printf("%s", prompt);
//     if (fgets(line, sizeof line, stdin) == NULL) {
//         return -1;
//     }
//     return atoi(line);
// }

/* ---------- the players page: one team, then a search ---------- */
// static void showPlayersPage(void)
// {
//     int teamId;
//     printTeams();
//     teamId = readInt("Team id (0 for all teams): ");
//     if (teamId == 0) {
//         int i;
//         for (i = 0; i < teams.count; i++) {
//             printTeamPlayers(teams.items[i].id);
//         }
//     } else {
//         printTeamPlayers(teamId);
//     }
// }

/* ---------- the search page ---------- */
// static void showSearchPage(void)
// {
//     char text[MAX_NAME];
//     PlayerList foundPlayers;
//     TeamList foundTeams;
//     int i;
//     printf("Search text: ");
//     if (fgets(text, sizeof text, stdin) == NULL) {
//         return;
//     }
//     text[strcspn(text, "\n")] = '\0';
//     foundTeams = searchTeamByName(text);
//     printf("Teams found: %d\n", foundTeams.count);
//     for (i = 0; i < foundTeams.count; i++) {
//         printf("  [%d] %s (%s)\n", foundTeams.items[i].id,
//                foundTeams.items[i].name, foundTeams.items[i].city);
//     }
//     foundPlayers = searchPlayerByName(text);
//     printf("Players found: %d\n", foundPlayers.count);
//     for (i = 0; i < foundPlayers.count; i++) {
//         printf("  [%d] %s (#%d)\n", foundPlayers.items[i].id,
//                foundPlayers.items[i].name, foundPlayers.items[i].number);
//     }
// }

/* ---------- handleMenuChoice: run the page for the choice ---------- */
// void handleMenuChoice(int choice)
// {
//     if (!isValidNumber(choice, 0, 6)) {
//         printf("Please enter a number from 0 to 6.\n");
//         return;
//     }
//     switch (choice) {
//     case MENU_TEAMS:   printTeams();                break;
//     case MENU_PLAYERS: showPlayersPage();           break;
//     case MENU_MATCHES: printMatches();              break;
//     case MENU_SCORERS: printTopScorers(TOP_DEFAULT); break;
//     case MENU_TABLE:   showLeagueTableMenu();       break;
//     case MENU_SEARCH:  showSearchPage();            break;
//     case MENU_EXIT:    printf("Goodbye!\n");        break;
//     }
// }

/* ---------- runAllTests ---------- */
static void check(bool ok, const char *what, int *passed, int *failed)
{
    printf("  %s  %s\n", ok ? "PASS" : "FAIL", what);
    if (ok) {
        (*passed)++;
    } else {
        (*failed)++;
    }
}

void runAllTests(void)
{
    TeamList   savedTeams   = teams;
    PlayerList savedPlayers = players;
    MatchList  savedMatches = matches;
    Player    *extra;
    int passed = 0, failed = 0;

    printf("\n-- Running the tests --\n");

    /* small fixture: 2 teams, 2 players, 1 played match (2-1) */
    clearAllData();
    addTeam("Test A", "City A", "Ground A");
    addTeam("Test B", "City B", "Ground B");
    addPlayer("Test One", 9, FW, 1);
    addPlayer("Test Two", 10, MF, 2);
    addMatch(1, 2, "2026-01-01");
    setMatchResult(1, 2, 1);
    addPlayerRecord(1, 1);
    addPlayerRecord(1, 2);
    recordGoals(1, 1, 2);
    recordAssists(1, 2, 1);
    setMinutes(1, 1, 90);

    printf(" input checks\n");
    check(isValidNumber(5, 0, 6), "isValidNumber(5,0,6) is true", &passed, &failed);
    check(!isValidNumber(7, 0, 6), "isValidNumber(7,0,6) is false", &passed, &failed);
    check(!isValidNumber(-1, 0, 6), "isValidNumber(-1,0,6) is false", &passed, &failed);

    printf(" teams\n");
    check(getTeamById(1) != NULL, "getTeamById(1) finds the team", &passed, &failed);
    check(getTeamById(999) == NULL, "getTeamById(999) is NULL", &passed, &failed);
    check(addTeam("Test A", "X", "Y") == NULL, "addTeam refuses a taken name", &passed, &failed);
    check(countTeamPlayers(1) == 1, "countTeamPlayers(1) is 1", &passed, &failed);

    printf(" players\n");
    check(isNumberTaken(1, 9), "isNumberTaken(1,9) is true", &passed, &failed);
    check(!isNumberTaken(1, 11), "isNumberTaken(1,11) is false", &passed, &failed);
    check(addPlayer("Test Three", 9, MF, 1) == NULL,
          "addPlayer refuses a taken number", &passed, &failed);
    extra = addPlayer("Test Four", 11, DF, 1);
    check(extra != NULL, "addPlayer accepts a free number", &passed, &failed);
    check(addPlayer("Test Five", 12, DF, 999) == NULL,
          "addPlayer refuses a missing team", &passed, &failed);
    check(!updatePlayer(999, "Nobody", 5, MF, 1),
          "updatePlayer(999) is false", &passed, &failed);
    check(!deletePlayer(999), "deletePlayer(999) is false", &passed, &failed);

    printf(" matches and results\n");
    check(addMatch(1, 1, "2026-01-02") == NULL,
          "addMatch refuses the same team twice", &passed, &failed);
    check(!setMatchResult(999, 1, 0), "setMatchResult(999) is false", &passed, &failed);
    check(getMatchResult(999) == NULL, "getMatchResult(999) is NULL", &passed, &failed);
    check(getMatchResult(1) != NULL
          && strcmp(getMatchResult(1), RESULT_HOME) == 0,
          "getMatchResult(1) is a home win", &passed, &failed);

    printf(" records and minutes\n");
    check(getPlayerGoals(1) == 2, "getPlayerGoals(1) is 2", &passed, &failed);
    check(getPlayerAssists(2) == 1, "getPlayerAssists(2) is 1", &passed, &failed);
    check(extra != NULL && !recordGoals(1, extra->id, 1),
          "recordGoals without a record is false", &passed, &failed);
    check(getTotalMinutes(1) == 90, "getTotalMinutes(1) is 90", &passed, &failed);
    check(getMinutesInMatch(1, 2) == 0, "getMinutesInMatch(1,2) is 0", &passed, &failed);
    check(!isValidMinutes(91), "isValidMinutes(91) is false", &passed, &failed);
    check(!setMinutes(1, 1, 91), "setMinutes refuses 91 minutes", &passed, &failed);

    printf(" profile\n");
    check(getPlayerProfile(1).matches == 1, "profile matches count is 1", &passed, &failed);
    check(strcmp(getPlayerProfile(1).teamName, "Test A") == 0,
          "profile carries the team name", &passed, &failed);
    check(getPlayerProfile(999).id == -1, "profile of a missing player is -1", &passed, &failed);

    printf(" stats\n");
    check(getTopScorers(1).count == 1, "getTopScorers(1) returns one player", &passed, &failed);
    check(strcmp(getTopScorers(1).items[0].name, "Test One") == 0,
          "the top scorer is Test One", &passed, &failed);
    check(sortPlayersByGoals(players).items[0].goals == 2,
          "sortPlayersByGoals puts 2 goals first", &passed, &failed);

    printf(" league table\n");
    check(getTeamPoints(1) == 3, "getTeamPoints(1) is 3", &passed, &failed);
    check(getTeamPoints(2) == 0, "getTeamPoints(2) is 0", &passed, &failed);
    check(getTeamPoints(999) == 0, "getTeamPoints(999) is 0", &passed, &failed);
    check(getTeamStats(999).teamId == -1, "getTeamStats(999) is -1", &passed, &failed);
    check(getTeamStats(1).played == 1, "getTeamStats(1).played is 1", &passed, &failed);
    check(getTeamPosition(1) == 1, "getTeamPosition(1) is 1", &passed, &failed);
    check(getTeamPosition(999) == -1, "getTeamPosition(999) is -1", &passed, &failed);
    check(sortStandings(calculateStandings()).rows[0].teamId == 1,
          "sortStandings puts the winner first", &passed, &failed);
    check(getTeamForm(1, 5).count == 1 && getTeamForm(1, 5).items[0] == 'W',
          "getTeamForm(1,5) is W", &passed, &failed);

    int count;
    printf(" search\n");
    searchPlayerByName("test one", &count);
    check(count == 1,
          "searchPlayerByName is case insensitive", &passed, &failed);
    searchTeamByName("zzz", &count);
    check(count == 0,
          "searchTeamByName finds nothing for zzz", &passed, &failed);

    printf(" delete cascades\n");
    check(deletePlayer(1), "deletePlayer(1) works", &passed, &failed);
    check(getPlayerMatchesCount(1) == 0,
          "the deleted player is gone from the match", &passed, &failed);

    /* put the real data back */
    teams   = savedTeams;
    players = savedPlayers;
    matches = savedMatches;

    printf("\nTests: %d passed, %d failed.\n", passed, failed);
    system("pause");
}
