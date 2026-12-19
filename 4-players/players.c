/* players.c - add / edit / delete a player.  Owner: member 4 */
#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <string.h>

#include "players.h"
#include "../8-profile/profile.h"
#include "../3-teams/teams.h"


bool isNumberTaken(int teamId, int number)
{
    for (int i = 0; i < players.count; i++)
        if (players.items[i].teamId == teamId && players.items[i].number == number)
            return true;

    return false;
}

void getPlayersNames(const char* names[])//Elmeshad
{
    for (int i = 0; i < players.count; i++) {
        names[i] = players.items[i].name;
    }
}


static bool teamExists(int teamId)
{
    for (int i = 0; i < teams.count; i++)
        if (teams.items[i].id == teamId)
            return true;
    return false;
}

static bool validInput(const char* name, int number, Position position, int teamId)
{
    return name != NULL && name[0] != '\0'
        && number >= 1 && number <= 99
        && position >= GK && position <= FW
        && teamExists(teamId);
}

static int squadSize(int teamId)
{
    int n = 0;
    for (int i = 0; i < players.count; i++)
        if (players.items[i].teamId == teamId)
            n++;
    return n;
}

Player* addPlayer(const char* name, int number, Position position, int teamId)
{
    if (players.count >= MAX_PLAYERS)              return NULL;
    if (!validInput(name, number, position, teamId)) return NULL;
    if (squadSize(teamId) >= MAX_SQUAD)            return NULL;
    if (isNumberTaken(teamId, number))             return NULL;

    Player* p = &players.items[players.count];
    p->id = generateId(L_PLAYERS);
    strncpy(p->name, name, MAX_NAME - 1);
    p->name[MAX_NAME - 1] = '\0';
    p->number = number;
    p->position = position;
    p->teamId = teamId;
    p->goals = 0;
    p->assists = 0;
    p->minutes = 0;

    players.count++;
    return p;
}

bool updatePlayer(int playerId, const char* name, int number,  Position position, int teamId)
{

    Player *p = getPlayerById(playerId);//Elmeshad
    if (p == NULL)
        return false;
    if (!validInput(name, number, position, teamId))
        return false;
    int num = p->number;
    if (num != number && isNumberTaken(teamId, number))//Elmeshad
    {
        return false;
    }

    strncpy(p->name, name, MAX_NAME - 1);
    p->name[MAX_NAME - 1] = '\0';
    p->number = number;
    p->position = position;
    p->teamId = teamId;
    return true;


}

bool deletePlayer(int playerId)
{
    for (int i = 0; i < players.count; i++) {
        if (players.items[i].id == playerId) {
            /* shift down to keep ids in order (generateId uses the last id) */
            for (int j = i; j < players.count - 1; j++)
            {
                players.items[j] = players.items[j + 1];
                players.items[j].id--;//Elmeshad
            }
                
            players.count--;
            return true;
        }
    }
    return false;
}