#include "matches.h"
#include <stdio.h>
#include <string.h>
Match *addMatch(int homeTeamId, int awayTeamId, const char *date)
{
    int i;
    bool homeFound = false;
    bool awayFound = false;

    if (date == NULL || strlen(date) != DATE_LEN - 1)
        return NULL;

    if (homeTeamId == awayTeamId)
        return NULL;

    if (matches.count >= MAX_MATCHES)
        return NULL;

    for (i = 0; i < teams.count; i++)
    {
        if (teams.items[i].id == homeTeamId)
            homeFound = true;

        if (teams.items[i].id == awayTeamId)
            awayFound = true;
    }

    if (!homeFound || !awayFound)
        return NULL;

    Match *newMatch = &matches.items[matches.count];

    newMatch->id = generateId(L_MATCHES);
    newMatch->homeTeamId = homeTeamId;
    newMatch->awayTeamId = awayTeamId;

    newMatch->homeScore = 0;
    newMatch->awayScore = 0;

    strcpy(newMatch->date, date);

    newMatch->played = false;
    newMatch->recordCount = 0;

    matches.count++;

    return newMatch;
}

bool setMatchResult(int matchId, int homeScore, int awayScore)
{
    int i;

    if (homeScore < 0 || awayScore < 0)
        return false;

    for (i = 0; i < matches.count; i++)
    {
        if (matches.items[i].id == matchId)
        {
            matches.items[i].homeScore = homeScore;
            matches.items[i].awayScore = awayScore;
            matches.items[i].played = true;

            return true;
        }
    }

    return false;
}

const char *getMatchResult(int matchId)
{
    int i;

    for (i = 0; i < matches.count; i++)
    {
        if (matches.items[i].id == matchId)
        {
            if (!matches.items[i].played)
                return NULL;

            if (matches.items[i].homeScore > matches.items[i].awayScore)
                return RESULT_HOME;

            else if (matches.items[i].homeScore < matches.items[i].awayScore)
                return RESULT_AWAY;

            else
                return RESULT_DRAW;
        }
    }

    return NULL;
}

Match *getMatchById(int matchId)
{
    int i;

    for (i = 0; i < matches.count; i++)
    {
        if (matches.items[i].id == matchId)
        {
            return &matches.items[i];
        }
    }

    return NULL;
}

MatchList getAllMatches(void)
{
    return matches;
}

void printMatches(void)
{
    int i;

    if (matches.count == 0)
    {
        printf("No matches found.\n");
        return;
    }

    for (i = 0; i < matches.count; i++)
    {
        printf("\nMatch ID: %d\n", matches.items[i].id);
        printf("Home Team ID: %d\n", matches.items[i].homeTeamId);
        printf("Away Team ID: %d\n", matches.items[i].awayTeamId);
        printf("Date: %s\n", matches.items[i].date);

        if (matches.items[i].played)
        {
            printf("Result: %d - %d\n",
                   matches.items[i].homeScore,
                   matches.items[i].awayScore);
        }
        else
        {
            printf("Status: Not Played Yet\n");
        }

        printf("-------------------------\n");
    }
}

