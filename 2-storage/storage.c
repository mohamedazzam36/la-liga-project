/* storage.c - sample data and file save/load.  Owner: member 2 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "storage.h"
#include "../3-teams/teams.h"
#include "../4-players/players.h"
#include "../5-matches/matches.h"
#include "../6-records/records.h"
#include "../7-minutes/minutes.h"

/* ---------- clearAllData: resets the 3 lists ---------- */
void clearAllData(void)
{
    teams.count   = 0;
    players.count = 0;
    matches.count = 0;
}

/* ---------- one player's line in a match (record + values) ---------- */
static void addResult(int matchId, int playerId, int goals, int assists,
                      int minutes)
{
    if (addPlayerRecord(matchId, playerId) == NULL) {
        return;
    }
    recordGoals(matchId, playerId, goals);
    recordAssists(matchId, playerId, assists);
    setMinutes(matchId, playerId, minutes);
}

/* ---------- loadSampleData: 3 teams, 9 players, 2 played matches ---------- */
void loadSampleData(void)
{
    clearAllData();

    /* teams: name, city, stadium (ids 1, 2, 3) */
    addTeam("Real Madrid", "Madrid", "Santiago Bernabeu");
    addTeam("Barcelona", "Barcelona", "Camp Nou");
    addTeam("Atletico Madrid", "Madrid", "Metropolitano");

    /* players: name, number, position, teamId (ids 1..9) */
    addPlayer("Vinicius Junior", 7, FW, 1);
    addPlayer("Karim Benzema", 9, FW, 1);
    addPlayer("Luka Modric", 10, MF, 1);
    addPlayer("Robert Lewandowski", 9, FW, 2);
    addPlayer("Pedri", 8, MF, 2);
    addPlayer("Marc-Andre ter Stegen", 1, GK, 2);
    addPlayer("Antoine Griezmann", 7, FW, 3);
    addPlayer("Koke", 6, MF, 3);
    addPlayer("Jan Oblak", 13, GK, 3);

    /* match 1: Real Madrid 2 - 1 Barcelona */
    addMatch(1, 2, "2026-11-15");
    setMatchResult(1, 2, 1);
    addResult(1, 1, 1, 1, 90);   /* Vinicius */
    addResult(1, 2, 1, 0, 90);   /* Benzema */
    addResult(1, 3, 0, 1, 85);   /* Modric */
    addResult(1, 4, 1, 0, 90);   /* Lewandowski */
    addResult(1, 5, 0, 1, 90);   /* Pedri */
    addResult(1, 6, 0, 0, 90);   /* ter Stegen */

    /* match 2: Atletico Madrid 1 - 1 Real Madrid */
    addMatch(3, 1, "2026-11-22");
    setMatchResult(2, 1, 1);
    addResult(2, 7, 1, 0, 90);   /* Griezmann */
    addResult(2, 8, 0, 1, 90);   /* Koke */
    addResult(2, 9, 0, 0, 90);   /* Oblak */
    addResult(2, 1, 1, 0, 80);   /* Vinicius */
    addResult(2, 2, 0, 1, 90);   /* Benzema */
    addResult(2, 3, 0, 0, 90);   /* Modric */
}

/* ---------- small file readers: one value per line ---------- */
static bool readIntLine(FILE *file, int *out)
{
    char line[64];

    if (fgets(line, sizeof line, file) == NULL) {
        return false;
    }
    *out = atoi(line);
    return true;
}

static bool readTextLine(FILE *file, char *out, int size)
{
    char line[128];

    /* read the whole line first, so a full field never leaves a newline behind */
    if (fgets(line, sizeof line, file) == NULL) {
        return false;
    }
    line[strcspn(line, "\n")] = '\0';
    snprintf(out, size, "%s", line);
    return true;
}

static void failLoad(FILE *file)
{
    printf("Could not read %s, starting empty.\n", DATA_FILE);
    fclose(file);
    clearAllData();
}

/* ---------- saveData: writes the 3 lists to DATA_FILE ---------- */
void saveData(void)
{
    FILE *file;
    int i, j;

    file = fopen(DATA_FILE, "w");
    if (file == NULL) {
        printf("Could not open %s for writing.\n", DATA_FILE);
        return;
    }

    fprintf(file, "%d\n", teams.count);
    for (i = 0; i < teams.count; i++) {
        fprintf(file, "%d\n%s\n%s\n%s\n", teams.items[i].id,
                teams.items[i].name, teams.items[i].city,
                teams.items[i].stadium);
    }

    fprintf(file, "%d\n", players.count);
    for (i = 0; i < players.count; i++) {
        Player *player = &players.items[i];
        fprintf(file, "%d\n%s\n%d\n%d\n%d\n%d\n%d\n%d\n", player->id,
                player->name, player->number, (int)player->position,
                player->teamId, player->goals, player->assists,
                player->minutes);
    }

    fprintf(file, "%d\n", matches.count);
    for (i = 0; i < matches.count; i++) {
        Match *match = &matches.items[i];
        fprintf(file, "%d\n%d\n%d\n%d\n%d\n%s\n%d\n%d\n", match->id,
                match->homeTeamId, match->awayTeamId, match->homeScore,
                match->awayScore, match->date, match->played ? 1 : 0,
                match->recordCount);
        for (j = 0; j < match->recordCount; j++) {
            fprintf(file, "%d\n%d\n%d\n%d\n", match->playerRecords[j].playerId,
                    match->playerRecords[j].goals,
                    match->playerRecords[j].assists,
                    match->playerRecords[j].minutes);
        }
    }

    fclose(file);
    printf("Data saved to %s.\n", DATA_FILE);
    system("pause");
    system("cls");
}

/* ---------- loadData: reads the 3 lists back from DATA_FILE ---------- */
bool loadData(void)
{
    FILE *file;
    int i, j, count;

    file = fopen(DATA_FILE, "r");
    if (file == NULL) {
        printf("No saved data in %s.\n", DATA_FILE);
        system("pause");
        system("cls");
        return false;
    }

    clearAllData();

    if (!readIntLine(file, &count) || count < 0 || count > MAX_TEAMS) {
        failLoad(file);
        return false;
    }
    for (i = 0; i < count; i++) {
        Team *team = &teams.items[i];
        if (!readIntLine(file, &team->id)
            || !readTextLine(file, team->name, MAX_NAME)
            || !readTextLine(file, team->city, MAX_NAME)
            || !readTextLine(file, team->stadium, MAX_NAME)) {
            failLoad(file);
            return false;
        }
    }
    teams.count = count;

    if (!readIntLine(file, &count) || count < 0 || count > MAX_PLAYERS) {
        failLoad(file);
        return false;
    }
    for (i = 0; i < count; i++) {
        Player *player = &players.items[i];
        int position;
        if (!readIntLine(file, &player->id)
            || !readTextLine(file, player->name, MAX_NAME)
            || !readIntLine(file, &player->number)
            || !readIntLine(file, &position)
            || !readIntLine(file, &player->teamId)
            || !readIntLine(file, &player->goals)
            || !readIntLine(file, &player->assists)
            || !readIntLine(file, &player->minutes)) {
            failLoad(file);
            return false;
        }
        player->position = (Position)position;
    }
    players.count = count;

    if (!readIntLine(file, &count) || count < 0 || count > MAX_MATCHES) {
        failLoad(file);
        return false;
    }
    for (i = 0; i < count; i++) {
        Match *match = &matches.items[i];
        int played;
        if (!readIntLine(file, &match->id)
            || !readIntLine(file, &match->homeTeamId)
            || !readIntLine(file, &match->awayTeamId)
            || !readIntLine(file, &match->homeScore)
            || !readIntLine(file, &match->awayScore)
            || !readTextLine(file, match->date, DATE_LEN)
            || !readIntLine(file, &played)
            || !readIntLine(file, &match->recordCount)) {
            failLoad(file);
            return false;
        }
        match->played = played != 0;
        if (match->recordCount < 0 || match->recordCount > MAX_RECORDS) {
            failLoad(file);
            return false;
        }
        for (j = 0; j < match->recordCount; j++) {
            if (!readIntLine(file, &match->playerRecords[j].playerId)
                || !readIntLine(file, &match->playerRecords[j].goals)
                || !readIntLine(file, &match->playerRecords[j].assists)
                || !readIntLine(file, &match->playerRecords[j].minutes)) {
                failLoad(file);
                return false;
            }
        }
    }
    matches.count = count;

    fclose(file);
    printf("Data loaded from %s.\n", DATA_FILE);
    system("pause");
    system("cls");
    return true;
}
