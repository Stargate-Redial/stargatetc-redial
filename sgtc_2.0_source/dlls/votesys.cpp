// sgtc vote system by Endolaylith
/*#include "extdll.h"
#include "eiface.h"
#include "util.h"
#include "cbase.h"
#include "game.h"
#include "player.h"
#include "votesys.h"
#include "gamerules.h"

extern int gmsgSayText;
extern cvar_t gamemodex;

float votetimer;

//CVoteSys_Mode *pVote = NULL;

char *MODENAME[] =
{
    "#Normal",
    "#Ticket",
    "#Conflict",
    "#Rambo",
    "#Captain",
};

LINK_ENTITY_TO_CLASS( vote_sys, CVoteSys_Mode );

void CVoteSys_Mode :: CastVoteMode(char *Caster, int Mode)
{
 		char *sz;

		for (int i=0; i <33; i++)
			if (Caster == votername[i])
                return;

		if (Mode > 4 || Mode < 0 || nextvote > gpGlobals->time)
			return;

        for (int ii=0; ii < 33; ii++)
		{
			if (voteset[ii] == -1)
			{
		        sz = "";
                votername[ii] = Caster;
                voteset[ii] = Mode;
				if (ii == 0)
				{
				   sprintf( sz, "%s #Start_Mode_Vote, %s #Vote_For %s\n", Caster, Caster, MODENAME[Mode]);
                   Message(sz);
				   votetimer = gpGlobals->time + 12.0;
				}
				else
				{
				   sprintf( sz, "%s #Vote_For %s\n", Caster, MODENAME[Mode]);
                   Message(sz);
				}

				return;
			}
		}
}

void CVoteSys_Mode :: VoteEnd( void )
{
		int Vote_Count[4];
		int result, total, last;
		result = -1;

        for (int kkl=0; kkl < 5; kkl++)
		    Vote_Count[kkl] = 0;

        int Clients=0;
		for ( int op = 1; op <= gpGlobals->maxClients; op++ )
		{
		CBaseEntity *plr = UTIL_PlayerByIndex( op );
		    if ( plr && plr->IsNetClient())
				Clients++;
		}

        for (int ix=0; ix < 33; ix++)
			if (voteset[ix] != -1 && voteset[ix] < 5 )
			{
			   total++;
			   Vote_Count[voteset[ix]]++;
               if (voteset[ix] == 4)
				   last++;
			}

        Vote_Count[4]--;
 /*
		for (int p=0; p < 5; p++)        //if more than half the votes are for this mode
           if (Vote_Count[p] > total/2 )
		       result = p;
*//*
		if (Vote_Count[0] > total - Vote_Count[0])
			result = 0;
		else if (Vote_Count[1] > total - Vote_Count[1])
            result = 1;
		else if (Vote_Count[2] > total - Vote_Count[2])
            result = 2;
        else if (Vote_Count[3] > total - Vote_Count[3])
            result = 3;
		else if (Vote_Count[4] > total - Vote_Count[4])
			result = 4;

		char *szl="";
		int hopper = Clients/2;
		if (hopper < 1)
			hopper = 1;

		if (result != -1 && hopper < total)
		{
			sprintf( szl, "%s #Wins_Vote\n", MODENAME[result]);
		    Message(szl);
			if (gamemodex.value != result)
			{
			    gamemodex.value = result;
			    g_pGameRules->EndRound();
			}
		}
		else
		{
			szl="";
			if (!(hopper < total))
			    sprintf( szl, "#Vote_Failed #Not_Enough_Votes\n");
			else if (result == -1)
			    sprintf( szl, "#Vote_Failed #Vote_Drawn\n");

			if (szl)
			    Message(szl);
		}

		ClearVote();
		nextvote = gpGlobals->time + 90.0;
}

void CVoteSys_Mode :: Message(char *text)
{
	for ( int i = 1; i <= gpGlobals->maxClients; i++ )
	{
		CBaseEntity *plr = UTIL_PlayerByIndex( i );
		if ( plr && plr->IsNetClient())
		{
		    MESSAGE_BEGIN( MSG_ALL, gmsgSayText, NULL );
		    WRITE_BYTE( ENTINDEX(plr->edict()) );
		    WRITE_STRING( text );
		    MESSAGE_END();
		}
	}
}

void CVoteSys_Mode :: ClearVote( void )
{
        for (int i=0; i <33; i++)
		{
            votername[i] = "";
			voteset[i] = -1;
		}
		votetimer = 0;
		warning = false;
}*/