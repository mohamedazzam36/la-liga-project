/* main.c - program entry point, global lists, main menu loop.  Owner: member 1 */
#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "1-common-league/common.h"
#include "10-menu/menu.h"
#include "2-storage/storage.h"
#include "3-teams/teams.h"
#include "4-players/players.h"
#include "5-matches/matches.h"
#include "6-records/records.h"
#include "7-minutes/minutes.h"
#include "8-profile/profile.h"
#include "9-stats/stats.h"
#include "1-common-league/league.h"

/* ---------- the 3 global lists (declared extern in common.h) ---------- */
TeamList   teams;
PlayerList players;
MatchList  matches;

/* ---------- generateId: last id + 1, or 1 if the list is empty ---------- */
int generateId(ListKind list)
{
    switch (list) {
    case L_TEAMS:
        return teams.count == 0 ? 1 : teams.items[teams.count - 1].id + 1;
    case L_PLAYERS:
        return players.count == 0 ? 1 : players.items[players.count - 1].id + 1;
    case L_MATCHES:
        return matches.count == 0 ? 1 : matches.items[matches.count - 1].id + 1;
    }
    return 1;
}

/* ---------- small input helpers (fgets based, no scanf) ---------- */
static int readInt(const char *prompt)
{
    char line[64];
    printf("%s", prompt);
    if (fgets(line, sizeof line, stdin) == NULL) {
        exit(0);   /* end of input: quit instead of looping on the menu forever */
    }
    return atoi(line);
}

static void readText(const char *prompt, char *out, int size)
{
    printf("%s", prompt);
    if (fgets(out, size, stdin) == NULL) {
        out[0] = '\0';
        return;
    }
    if (strchr(out, '\n') == NULL) {
        int ch;
        while ((ch = getchar()) != '\n' && ch != EOF) {
            /* drop the rest of an over-long line so it cannot leak into the next read */
        }
    }
    out[strcspn(out, "\n")] = '\0';
}

/* ----------  Date validation in format yyyy-mm-dd ----------*/
static bool validDate(char *date){
    if (strlen(date) != 10)
        return false;
    // 2313-31-13
    // 0123456789
    if (date[4] != '-' || date[7] != '-')
        return false;
    if (!(date[0] >= '1' && date[0] <= '2'))
        return false;
    if (!(date[1] >= '0' && date[1] <= '9'))
        return false;
    if (!(date[2] >= '0' && date[2] <= '9'))
        return false;
    if (!(date[3] >= '0' && date[3] <= '9'))
        return false;
    if (!(date[5] >= '0' && date[5] <= '1'))
        return false;
    if (!(date[6] >= '0' && date[6] <= '9'))
        return false;
    if (!(date[8] >= '0' && date[8] <= '3'))
        return false;
    if (!(date[9] >= '0' && date[9] <= '9'))
        return false;
    
    return true;

}

/* ---------- sub menus ---------- */
static void teamsMenu(void)
{
    int choice;
    const char* options[] = {"List teams","Add team","Show team players"};
    int count = sizeof(options) / sizeof(options[0]);

    while ((choice = selectMenu("Teams Options", options, count)) != MENU_BACK)
    {
        switch (choice)
        {
        case 1:
            printTeams();
            system("pause");
            break;


        case 2:
        {
            system("cls");
            char name[MAX_NAME], city[MAX_NAME], stadium[MAX_NAME];
            readText("Team name: ", name, sizeof name);
            readText("City: ", city, sizeof city);
            readText("Stadium: ", stadium, sizeof stadium);
            if (addTeam(name, city, stadium) == NULL) {
                printf("Could not add team (name taken or list full).\n");
            }
            else {
                printf("Team added.\n");
                saveData();
            }
            system("pause");
            break;
        }

        case 3:
        {
            system("cls");
            int teamId;
            const char* teamsname[MAX_TEAMS];

            getTeamsNames(teamsname);
            if ((teamId = selectMenu("Teams", teamsname, teams.count)) != MENU_BACK)
            {
                printTeamPlayers(teamId);
                system("pause");
            }
            break;
        }
        default:
            break;
        }
    }
}

static void playersMenu(void)
{
    int choice;
    const char* options[] = { "Add player","Edit player","Delete player","Player profile" };
    int count = sizeof(options) / sizeof(options[0]);
    
    char name[MAX_NAME];
    int playerId = 0, number, position, teamId;
    const char* positions[] = { "GK","DF","MF","FW" };
    const char* teamsname[MAX_TEAMS];
    getTeamsNames(teamsname);
    const char* playersname[MAX_PLAYERS];
    getPlayersNames(playersname);

    while ((choice = selectMenu("Players Options", options, count)) != MENU_BACK)
    {
        switch (choice)
        {
        case 1:
        {
            readText("Player name: ", name, sizeof name);
            if ((position = selectMenu("Player Position", positions, 4)-1) == MENU_BACK)
                break;
            if ((teamId = selectMenu("Teams", teamsname, teams.count)) == MENU_BACK)
                break;
            do
            {
                system("cls");
                number = readInt("Shirt number (1-99): ");
                if (isNumberTaken(teamId, number))
                {
                    printf("this number already taken\n");
                    printf("\ntry another");
                    system("pause");
                }
            } while (isNumberTaken(teamId, number));
            
            if (addPlayer(name, number, (Position)position, teamId) == NULL)
            {
                printf("Could not add player squad full.\n");
                system("pause");
            }
            else
            {
                printf("Player added.\n");
                saveData();
                getPlayersNames(playersname);
                system("pause");
            }
        }
        break;
        case 2:
        {
            int choiceToEdit;
            if ((playerId = selectMenu("Players", playersname, players.count)) != MENU_BACK)
            {
                number = players.items[playerId-1].number;
                position = players.items[playerId-1].position;
                teamId = players.items[playerId-1].teamId;
                strncpy(name, players.items[playerId - 1].name, sizeof name - 1);
                name[sizeof name - 1] = '\0';
                const char* optionsToEdit[] = { "Name","Number","position" };
                while ((choiceToEdit = selectMenu("Player To Edit", optionsToEdit, 3)) != MENU_BACK)
                {
                    switch (choiceToEdit)
                    {
                    case 1:
                        readText("Player name: ", name, sizeof name);
                        break;
                    case 2:
                        do
                        {
                            system("cls");
                            number = readInt("shirt number (1-99): ");
                            if (isNumberTaken(teamId, number))
                            {
                                printf("this number already taken\n");
                                printf("\ntry another");
                                system("pause");
                            }
                        } while (isNumberTaken(teamId, number));
                        break;
                    case 3:
                        if ((position = selectMenu("Player Position", positions, 4) - 1) == MENU_BACK)
                            break;
                        break;
                    }

                    if (updatePlayer(playerId, name, number,
                        (Position)position, teamId)) {
                        printf("Player updated.\n");
                        saveData();
                        system("pause");
                    }
                    else {
                        printf("Could not update player.\n");
                        system("pause");
                    }
                }

            }
        }
        break;
        case 3:
        {
            if ((playerId = selectMenu("Players", playersname, players.count)) != MENU_BACK)
            {
                if (deletePlayer(playerId))
                {
                    printf("Player deleted.\n");
                    saveData();
                    getPlayersNames(playersname);
                    system("pause");
                }
            }
            break;
        }
        case 4:
        {
            if ((playerId = selectMenu("Players", playersname, players.count)) != MENU_BACK)
            {
                printPlayerProfile(playerId);
                system("pause");
            }
            break;
        }
        }
        
    }
}

static void matchesMenu(void)
{
    int choice;
    const char* options[] = { "List matches","Add match","Save result","Add player stats to a match" };
    int count = sizeof(options) / sizeof(options[0]);
    const char* teamsname[MAX_TEAMS];
    getTeamsNames(teamsname);
    const char* matchNames[MAX_MATCHES];
    getMatchs(matchNames);
    while ((choice = selectMenu("Matches Options", options, count)) != MENU_BACK)
    {
        switch (choice)
        {
        case 1:
        {
            printMatches();
            system("pause");
        }
        break;
        case 2:
        {
            char date[DATE_LEN];
            int homeId, awayId;

            if ((homeId = selectMenu("Home Team", teamsname, teams.count)) == MENU_BACK)
                break;
            do
            {
                system("cls");

                if ((awayId = selectMenu("Away Team", teamsname, teams.count)) == MENU_BACK)
                    break;

                if (homeId == awayId)
                {
                    printf("choose another team !\n");
                    system("pause");
                }
            } while (homeId == awayId);

            readText("Date (YYYY-MM-DD): ", date, sizeof date);
            while ( !validDate(date) ){
                printf("Wrong Format...");
                system("pause");
                readText("Date (YYYY-MM-DD): ", date, sizeof date);
            }
        
            if (addMatch(homeId, awayId, date) == NULL) {
                printf("Could not add match (teams must exist and differ).\n");
            }
            else {
                printf("Match added.\n");
                saveData();
                getMatchs(matchNames);
            }
        }
        break;
        case 3:
        {
            int matchId, homeScore, awayScore;
            do
            {
                system("cls");
                if ((matchId = selectMenu("Match Names", matchNames, matches.count)) == MENU_BACK)
                    break;
                if (matches.items[matchId - 1].played)
                {
                    printf("this match played already !\n");
                    system("pause");
                }
            } while (matches.items[matchId - 1].played);
            if (matches.items[matchId - 1].played)
            {
                break;
            }
            else
            {
                homeScore = readInt("Home score: ");
                awayScore = readInt("Away score: ");
                if (setMatchResult(matchId, homeScore, awayScore)) {
                    printf("Result saved: %s\n", getMatchResult(matchId));
                    saveData();
                }
                else {
                    printf("Could not save result.\n");
                }
            }

        }
        break;
        case 4:
        {
            int matchId, playerId, goals, assists, minutes;
            printMatches();
            matchId = readInt("Match id: ");
            printf("---------------------------------------\n\n");
            printTeamPlayers(matches.items[matchId-1].homeTeamId);
            printf("---------------------------------------\n\n");
            printTeamPlayers(matches.items[matchId - 1].awayTeamId);
            printf("---------------------------------------\n\n");
            playerId = readInt("Player id: ");
            if (addPlayerRecord(matchId, playerId) == NULL) {
                printf("Could not create the record.\n");
                return;
            }
            goals = readInt("Goals: ");
            assists = readInt("Assists: ");
            minutes = readInt("Minutes (0-90): ");
            if (!recordGoals(matchId, playerId, goals)
                || !recordAssists(matchId, playerId, assists)
                || !setMinutes(matchId, playerId, minutes)) {
                printf("Some values were rejected.\n");
            }
            else {
                printf("Player stats saved.\n");
            }
            saveData();
        }
        }
    }
}

static void searchMenu(void)
{
    char text[MAX_NAME];
    Player** foundPlayers;
    Team** foundTeams;
    int i;
    int count, choice;
    const char* options[] = { "Search Team","Search Player"};
    int size = sizeof(options) / sizeof(options[0]);
    while ((choice = selectMenu("Search Options", options, size))!= MENU_BACK)
    {
        system("cls");
        switch (choice)
        {
        case 1:
        {
            readText("Team name: ", text, sizeof text);
            foundTeams = searchTeamByName(text, &count);
            printf("Teams found: %d\n\n", count);
            printf("%-4s %-22s %-14s %-24s %s\n",
                "ID", "Name", "City", "Stadium", "Players");
            for (i = 0; i < count; i++) {
                printf("%-4d %-22s %-14s %-24s %d\n", foundTeams[i]->id,
                    foundTeams[i]->name, foundTeams[i]->city,
                    foundTeams[i]->stadium,countTeamPlayers(foundTeams[i]->id));
            }
            free(foundTeams);
        }
        break;
        case 2:
        {
            readText("Player name: ", text, sizeof text);
            foundPlayers = searchPlayerByName(text, &count);
            printf("Players found: %d\n", count);
            for (i = 0; i < count; i++) {
                printPlayerProfile(foundPlayers[i]->id);
            }
            free(foundPlayers);
        }
        break;
        }
        system("pause");
    }
}

/* ---------- main ---------- */
int main(void)
{
    int choice;
    const char* options[] = { "Team Menu","Player Menu","Match Menu", "Get Top Scorers", "League Table Menu", "Search", "Show Home Page", "Run All Tests", "Exit"};
    int count = sizeof(options) / sizeof(options[0]);
    /* Load saved data, or initialize the sample data on first run. */
    teams.count   = 0;
    players.count = 0;
    matches.count = 0;
    if (!loadData()) {
        loadSampleData();
    }

    do {
        choice = selectMenu("La Liga Manager", options, count);
        switch (choice) {
        case MENU_TEAMS:   teamsMenu();                  break;
        case MENU_PLAYERS: playersMenu();                break;
        case MENU_MATCHES: matchesMenu();                break;
        case MENU_SCORERS: printTopScorers(TOP_DEFAULT); break;
        case MENU_TABLE:   showLeagueTableMenu();        break;
        case MENU_SEARCH:  searchMenu();                 break;
        case MENU_HOME:    showHomePage();               break;
        case MENU_TEST:    runAllTests();                break;
        case MENU_EXIT:    printf("Goodbye!\n");         break;
        }
    } while (choice != MENU_EXIT);

    return 0;
}

