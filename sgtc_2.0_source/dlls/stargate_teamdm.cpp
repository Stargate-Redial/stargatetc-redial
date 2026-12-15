#include	"extdll.h"
#include	"util.h"
#include	"cbase.h"
#include	"player.h"
#include	"weapons.h"
#include	"gamerules.h"
#include	"teamplay_gamerules.h"
#include	"game.h"
#include	"func_break.h"
#include    "effects.h"
#include    "sgtc_entities.h"
#include    "triggers.h"
#include    "votesys.h"

#define		NB_CLASSE	5

// only set common if it's max per class is 0
#define     common_t      5
#define     common_g      3

#define     GLTEXT_KEY_COLLECTED     1
#define     GLTEXT_KEY_DROPPED       2
#define     GLTEXT_BOMB_ARMING       3
#define     GLTEXT_BOMB_STOPPED      4
#define     GLTEXT_BOMB_ARMED        5
#define     GLTEXT_ENEMY_TAKES_POINT 6
#define     GLTEXT_ALLY_TAKES_POINT  7
#define     GLTEXT_STRUCT_ALERT      8
#define     GLTEXT_ENEMY_CAP_KILL    9
#define     GLTEXT_ALLY_CAP_KILL     10
#define     GLTEXT_TOURN_ACCEPT      11
#define     GLTEXT_TOURN_FAILED      12
#define     GLTEXT_TOURN_AWARD	     13
#define     GLTEXT_STND_TAU		     14
#define     GLTEXT_STND_GOU		     15
#define     GLTEXT_NORMAL		     16
#define     GLTEXT_TICKET		     17
#define     GLTEXT_CONFLICT		     18
#define     GLTEXT_UNAS 		     19
#define     GLTEXT_CAPTAIN		     20

int count_oniell=0, count_carter=0, count_jackson=0, count_tealc=0, count_commander=0;
int count_syslord=0, count_prime=0, count_jaffa=0, count_serpent=0, count_horus=0;

static char team_names[MAX_TEAMS][MAX_TEAMNAME_LENGTH];
static int team_scores[MAX_TEAMS];
static int num_teams = 0;

extern int gmsgTeamInfo;
extern int gmsgRadio;
extern int gmsgSayText;

int GameModeSet=-1;

extern int Endo_distance3d(Vector first, Vector second);
extern float Endo_takefromlarger(int first, int second);
//extern CVoteSys_Mode *pVote;
extern int GlobalBombState;
extern int MapType;

extern DLL_GLOBAL BOOL		g_fGameOver;
extern void respawn(entvars_t *pev, BOOL fCopyCorpse);
extern int Endo_intconstrain(int min, int max, int number);
extern float votetimer;
extern Vector Endo_FloorTrace( Vector Main );
extern int gmsgReset;
extern int gmsgAddPortrait;
bool hasplayed;
bool Elmo;
int UnasTeam;
//key data
Vector LastKeyPlace, firstplace, masterkey;
bool KeyInPlay, IsMarked, bomby;
float KeyTime, recounttime, endtround, nrcooler;
int G_players=0, T_players=0;
int G_players_focused=0, T_players_focused=0;
int G_players_last=0, T_players_last=0;
bool m_SendPL;
char *lcaptain_G;
char *lcaptain_T;
float classchecktime;
bool round_official;
//end key data
extern int gmsgTeamNames, gmsgArmor, gmsgScoreInfo;
int T_tickets, G_tickets;
extern cvar_t classlimitmodel;

int LastStateI[5];
bool LastState[5];

char *WPLIST[] =
{
    "weapon_glstaff",
    "weapon_usas",
    "weapon_batsup",
    "weapon_m92s",
    "weapon_mp5",
    "weapon_psg1",
    "weapon_p90",
    "weapon_spas",
    "weapon_m16",
    "weapon_main",
    "weapon_zat",
    "weapon_lance",
    "weapon_reetou",
    "weapon_zatarc",
    "weapon_tacgun",
    "weapon_handgrenade",
    "weapon_mine",
    "weapon_invis",
    "weapon_invis",
    "weapon_gacgoa",
    "weapon_c4",
    "weapon_larve",
    "weapon_medic",
    "weapon_smokegrenade",
    "weapon_nervegrenade",
    "weapon_narcogrenade",
    "weapon_mustardgrenade",
    "weapon_goaregen",
};

void SetWeaponAllow( CBasePlayer *pPlayer )
{
	if (pPlayer->pev->team == 2)
	{
		switch(pPlayer->classe)
		{
		case 1: //oneill
            pPlayer->WeaponAllow[0] = 0;
            pPlayer->WeaponAllow[2] = 0;
            pPlayer->WeaponAllow[7] = 0;
            pPlayer->WeaponAllow[9] = 0;
			pPlayer->WeaponAllow[12] = 0;
            pPlayer->WeaponAllow[13] = 0;
            pPlayer->WeaponAllow[14] = 0;
            pPlayer->WeaponAllow[17] = 0;
            pPlayer->WeaponAllow[18] = 0;
            pPlayer->WeaponAllow[19] = 0;
            pPlayer->WeaponAllow[21] = 0;
            pPlayer->WeaponAllow[22] = 0;
            pPlayer->WeaponAllow[27] = 0;
			break;
		case 2: //carter
            pPlayer->WeaponAllow[0] = 0;
            pPlayer->WeaponAllow[1] = 0;
            pPlayer->WeaponAllow[2] = 0;
			pPlayer->WeaponAllow[5] = 0;
			pPlayer->WeaponAllow[7] = 0;
			pPlayer->WeaponAllow[8] = 0;
			pPlayer->WeaponAllow[9] = 0;
			pPlayer->WeaponAllow[11] = 0;
            pPlayer->WeaponAllow[13] = 0;
            pPlayer->WeaponAllow[14] = 0;
			pPlayer->WeaponAllow[16] = 0;
            pPlayer->WeaponAllow[17] = 0;
            pPlayer->WeaponAllow[18] = 0;
            pPlayer->WeaponAllow[19] = 0;
            pPlayer->WeaponAllow[20] = 0;
			pPlayer->WeaponAllow[21] = 0;
			break;
		case 3: //jackson
            pPlayer->WeaponAllow[0] = 0;
            pPlayer->WeaponAllow[1] = 0;
            pPlayer->WeaponAllow[2] = 0;
			pPlayer->WeaponAllow[7] = 0;
            pPlayer->WeaponAllow[9] = 0;
			pPlayer->WeaponAllow[8] = 0;
			pPlayer->WeaponAllow[12] = 0;
			pPlayer->WeaponAllow[11] = 0;
            pPlayer->WeaponAllow[13] = 0;
            pPlayer->WeaponAllow[14] = 0;
			pPlayer->WeaponAllow[15] = 0;
            pPlayer->WeaponAllow[17] = 0;
            pPlayer->WeaponAllow[18] = 0;
            pPlayer->WeaponAllow[19] = 0;
			pPlayer->WeaponAllow[20] = 0;
            pPlayer->WeaponAllow[21] = 0;
            pPlayer->WeaponAllow[27] = 0;
			pPlayer->WeaponAllow[23] = 0;
			pPlayer->WeaponAllow[24] = 0;
			pPlayer->WeaponAllow[25] = 0;
			break;
		case 4: //teal'c
            pPlayer->WeaponAllow[2] = 0;
			pPlayer->WeaponAllow[5] = 0;
            pPlayer->WeaponAllow[6] = 0;
            pPlayer->WeaponAllow[9] = 0;
            pPlayer->WeaponAllow[13] = 0;
            pPlayer->WeaponAllow[14] = 0;
            pPlayer->WeaponAllow[17] = 0;
            pPlayer->WeaponAllow[18] = 0;
            pPlayer->WeaponAllow[19] = 0;
            pPlayer->WeaponAllow[21] = 0;
            pPlayer->WeaponAllow[24] = 0;
            pPlayer->WeaponAllow[26] = 0;
            pPlayer->WeaponAllow[27] = 0;
			break;
		case 5: //soildure
            pPlayer->WeaponAllow[0] = 0;
            pPlayer->WeaponAllow[2] = 0;
            pPlayer->WeaponAllow[9] = 0;
			pPlayer->WeaponAllow[10] = 0;
            pPlayer->WeaponAllow[11] = 0;
			pPlayer->WeaponAllow[12] = 0;
            pPlayer->WeaponAllow[13] = 0;
            pPlayer->WeaponAllow[14] = 0;
            pPlayer->WeaponAllow[16] = 0;
            pPlayer->WeaponAllow[17] = 0;
            pPlayer->WeaponAllow[18] = 0;
            pPlayer->WeaponAllow[19] = 0;
            pPlayer->WeaponAllow[20] = 0;
            pPlayer->WeaponAllow[21] = 0;
            pPlayer->WeaponAllow[22] = 0;
			pPlayer->WeaponAllow[24] = 0;
			pPlayer->WeaponAllow[26] = 0;
            pPlayer->WeaponAllow[27] = 0;
			break;
		}
	}

	if (pPlayer->pev->team == 1)
	{
		switch(pPlayer->classe)
		{
		case 1: //syslord
            pPlayer->WeaponAllow[0] = 0;
            pPlayer->WeaponAllow[1] = 0;
            pPlayer->WeaponAllow[3] = 0;
            pPlayer->WeaponAllow[4] = 0;
            pPlayer->WeaponAllow[5] = 0;
            pPlayer->WeaponAllow[6] = 0;
            pPlayer->WeaponAllow[7] = 0;
            pPlayer->WeaponAllow[8] = 0;
            pPlayer->WeaponAllow[12] = 0;
            pPlayer->WeaponAllow[11] = 0;
            pPlayer->WeaponAllow[15] = 0;
            pPlayer->WeaponAllow[16] = 0;
            pPlayer->WeaponAllow[19] = 0;
            pPlayer->WeaponAllow[20] = 0;
            pPlayer->WeaponAllow[22] = 0;
            pPlayer->WeaponAllow[23] = 0;
            pPlayer->WeaponAllow[24] = 0;
            pPlayer->WeaponAllow[25] = 0;
            pPlayer->WeaponAllow[26] = 0;
			break;
		case 2: //anubis guard
		    pPlayer->WeaponAllow[0] = 0;
            pPlayer->WeaponAllow[1] = 0;
            pPlayer->WeaponAllow[3] = 0;
            pPlayer->WeaponAllow[4] = 0;
            pPlayer->WeaponAllow[5] = 0;
            pPlayer->WeaponAllow[6] = 0;
            pPlayer->WeaponAllow[7] = 0;
            pPlayer->WeaponAllow[8] = 0;
            pPlayer->WeaponAllow[9] = 0;
            pPlayer->WeaponAllow[13] = 0;
            pPlayer->WeaponAllow[15] = 0;
            pPlayer->WeaponAllow[16] = 0;
            pPlayer->WeaponAllow[17] = 0;
	        pPlayer->WeaponAllow[18] = 0;
			pPlayer->WeaponAllow[19] = 0;
            pPlayer->WeaponAllow[20] = 0;
            pPlayer->WeaponAllow[22] = 0;
            pPlayer->WeaponAllow[23] = 0;
            pPlayer->WeaponAllow[24] = 0;
            pPlayer->WeaponAllow[25] = 0;
            pPlayer->WeaponAllow[26] = 0;
            pPlayer->WeaponAllow[27] = 0;
			break;
		case 3: //jaffa
	        pPlayer->WeaponAllow[0] = 0;
            pPlayer->WeaponAllow[1] = 0;
            pPlayer->WeaponAllow[2] = 0;
            pPlayer->WeaponAllow[3] = 0;
            pPlayer->WeaponAllow[4] = 0;
            pPlayer->WeaponAllow[5] = 0;
            pPlayer->WeaponAllow[6] = 0;
            pPlayer->WeaponAllow[7] = 0;
            pPlayer->WeaponAllow[8] = 0;
            pPlayer->WeaponAllow[9] = 0;
            pPlayer->WeaponAllow[12] = 0;
			pPlayer->WeaponAllow[14] = 0;
            pPlayer->WeaponAllow[15] = 0;
            pPlayer->WeaponAllow[16] = 0;
            pPlayer->WeaponAllow[17] = 0;
	        pPlayer->WeaponAllow[18] = 0;
            pPlayer->WeaponAllow[20] = 0;
		    pPlayer->WeaponAllow[21] = 0;
            pPlayer->WeaponAllow[22] = 0;
            pPlayer->WeaponAllow[23] = 0;
            pPlayer->WeaponAllow[24] = 0;
            pPlayer->WeaponAllow[25] = 0;
            pPlayer->WeaponAllow[26] = 0;
            pPlayer->WeaponAllow[27] = 0;
			break;
		case 4: //serpent guard
			pPlayer->WeaponAllow[1] = 0;
            pPlayer->WeaponAllow[3] = 0;
            pPlayer->WeaponAllow[4] = 0;
            pPlayer->WeaponAllow[5] = 0;
            pPlayer->WeaponAllow[6] = 0;
            pPlayer->WeaponAllow[7] = 0;
            pPlayer->WeaponAllow[8] = 0;
            pPlayer->WeaponAllow[9] = 0;
            pPlayer->WeaponAllow[13] = 0;
		    pPlayer->WeaponAllow[14] = 0;
            pPlayer->WeaponAllow[15] = 0;
            pPlayer->WeaponAllow[16] = 0;
            pPlayer->WeaponAllow[17] = 0;
	        pPlayer->WeaponAllow[18] = 0;
            pPlayer->WeaponAllow[20] = 0;
            pPlayer->WeaponAllow[22] = 0;
            pPlayer->WeaponAllow[23] = 0;
            pPlayer->WeaponAllow[24] = 0;
            pPlayer->WeaponAllow[25] = 0;
            pPlayer->WeaponAllow[26] = 0;
			break;
		case 5: //horus guard
			pPlayer->WeaponAllow[0] = 0;
			pPlayer->WeaponAllow[1] = 0;
            pPlayer->WeaponAllow[3] = 0;
            pPlayer->WeaponAllow[4] = 0;
            pPlayer->WeaponAllow[5] = 0;
            pPlayer->WeaponAllow[6] = 0;
            pPlayer->WeaponAllow[7] = 0;
            pPlayer->WeaponAllow[8] = 0;
            pPlayer->WeaponAllow[9] = 0;
		    pPlayer->WeaponAllow[10] = 0;
	        pPlayer->WeaponAllow[12] = 0;
		    pPlayer->WeaponAllow[14] = 0;
            pPlayer->WeaponAllow[15] = 0;
            pPlayer->WeaponAllow[16] = 0;
	        pPlayer->WeaponAllow[18] = 0;
	        pPlayer->WeaponAllow[19] = 0;
            pPlayer->WeaponAllow[20] = 0;
            pPlayer->WeaponAllow[21] = 0;
            pPlayer->WeaponAllow[22] = 0;
            pPlayer->WeaponAllow[23] = 0;
            pPlayer->WeaponAllow[24] = 0;
            pPlayer->WeaponAllow[25] = 0;
            pPlayer->WeaponAllow[26] = 0;
			break;
		}
	}

    if (pPlayer->pev->team == 0)
	{
		for (int l = 0; l<28; l++)
			pPlayer->WeaponAllow[l] = 0;
	}
}

void Penalty( CBasePlayer *pVictim, entvars_s *pKiller )
{
	if (!pKiller || pKiller == NULL)
		return;

	if (!pVictim || pVictim == NULL)
		return;

	if (!(CBaseEntity::Instance(pKiller))->IsPlayer()) // not player that killed
		return;

	if (pVictim == ((CBasePlayer *)CBaseEntity::Instance(pKiller))) // same player
		return;

	if (pVictim->captain)
	{
		CBaseEntity *pOtherx = NULL;
	    while ((pOtherx = UTIL_FindEntityByClassname( pOtherx, "player" )) != NULL)
		{
			if (pVictim != (CBasePlayer *)pOtherx)
			{
			if (pOtherx->pev->team == pVictim->pev->team && pOtherx->IsAlive())
			    pOtherx->TakeDamage( pOtherx->pev, pKiller, 1000, DMG_MORTAR );

			if (pOtherx->pev->team == pVictim->pev->team)
				((CBasePlayer *)pOtherx)->SendGlobalTextIndex( GLTEXT_ALLY_CAP_KILL);
			if (pOtherx->pev->team != pVictim->pev->team)
				((CBasePlayer *)pOtherx)->SendGlobalTextIndex( GLTEXT_ENEMY_CAP_KILL);
			}
		}
	}
}

void GiveFromMenu( CBasePlayer *pPlayer )
{
	if (!pPlayer->IsAlive() || pPlayer->IsObserver())
		return;

	pPlayer->RemoveAllItems( FALSE );
	pPlayer->invis_func = 0;
    for (int pop=0; pop<28; pop++)
	{
        if (pPlayer->WeaponPicked[pop] == 1)
		{
			pPlayer->HasTaken = true;
			if (pop == 17 || pop == 18)
			{
				if (pPlayer->invis_func == 0 && pop == 17)
					pPlayer->invis_func = 1;
				if (pPlayer->invis_func == 1 && pop == 18)
					pPlayer->invis_func = 3;
				if (pPlayer->invis_func == 0 && pop == 18)
					pPlayer->invis_func = 2;
				if (pPlayer->invis_func == 2 && pop == 17)
					pPlayer->invis_func = 3;
			}
			else
            pPlayer->GiveNamedItem( WPLIST[pop] );
/*
			if (pop == 17)
				pPlayer->GiveNamedItem( WPLIST[pop] );*/
		}
	}

	if (pPlayer->invis_func != 0 && !(pPlayer->pev->weapons & (1<<WEAPON_INVIS)))
        pPlayer->GiveNamedItem( WPLIST[17] );

	if (!pPlayer->IsObserver() && pPlayer->pev->solid != SOLID_NOT)
	{
	if ((pPlayer->pev->team-1))
	   pPlayer->GiveNamedItem( "weapon_couteau" );
	else
       pPlayer->GiveNamedItem( "weapon_coujaf" );
	}

	pPlayer->pickdone = false;
	pPlayer->HasTaken = true;
}

extern int gmsgShowGameTitle;

void SetCap( int Target )
{
        int sgoado=0, staudo=0;
		int pickt=0, pickg=0;

		CBasePlayer *pPlayerX;
		CBaseEntity *pEntity;
		pEntity = NULL;
	    while ((pEntity = UTIL_FindEntityByClassname( pEntity, "player" )) != NULL)
		{
			pPlayerX = (CBasePlayer *)pEntity;
			if (pPlayerX->IsAlive() && !pPlayerX->IsObserver())
			{
			if (pEntity->pev->team == 1)
			    sgoado++;
			if (pEntity->pev->team == 2)
			    staudo++;
			}
		}

        pickg = RANDOM_LONG(1,sgoado);
		pickt = RANDOM_LONG(1,staudo);
        pPlayerX = NULL;
		pEntity = NULL;  
		sgoado=0; staudo=0;
		while ((pEntity = UTIL_FindEntityByClassname( pEntity, "player" )) != NULL)
		{
			pPlayerX = (CBasePlayer *)pEntity;
			if (pPlayerX->IsAlive() && !pPlayerX->IsObserver())
			{
			if (pEntity->pev->team == 1)
			{
			    sgoado++;
				if (Target == 1 || Target == 3)
				{
				if (sgoado == pickg)
				{
                    pPlayerX->captain = true;
					lcaptain_G = (char *)STRING(pPlayerX->pev->netname);
				}
				else
				    pPlayerX->captain = false;
				}
			}
			if (pEntity->pev->team == 2)
			{
				staudo++;
				if (Target == 2 || Target == 3)
				{
				if (staudo == pickt)
				{
					lcaptain_T = (char *)STRING(pPlayerX->pev->netname);
                    pPlayerX->captain = true;
				}
				else
					pPlayerX->captain = false;
				}
			}
			}
		}
}

void PlayMusic(int TeamWin)
{
           //KeyInPlay = false;
		MESSAGE_BEGIN( MSG_ALL, gmsgShowGameTitle, NULL );
		WRITE_BYTE( TeamWin+1 );
		MESSAGE_END();

		   CBaseEntity *pPlayFrom=NULL;
		   pPlayFrom = UTIL_FindEntityByClassname( pPlayFrom, "info_player_torri" );

		   if (TeamWin==0)
		   {
		   switch(RANDOM_LONG(1,3))
		   {
		   case 1:
			  EMIT_SOUND(ENT(pPlayFrom->pev), CHAN_STATIC, "music/tau01.wav", 1.0, ATTN_NONE);
		   break;
		   case 2:
			  EMIT_SOUND(ENT(pPlayFrom->pev), CHAN_STATIC, "music/tau02.wav", 1.0, ATTN_NONE);		   
		   break;
		   case 3:
			  EMIT_SOUND(ENT(pPlayFrom->pev), CHAN_STATIC, "music/tau03.wav", 1.0, ATTN_NONE);			   
		   break;
		   }
		   }

		   if (TeamWin==1)
		   {
		   switch(RANDOM_LONG(1,3))
		   {
		   case 1:
			  EMIT_SOUND(ENT(pPlayFrom->pev), CHAN_STATIC, "music/goa01.wav", 1.0, ATTN_NONE);
		   break;
		   case 2:
			  EMIT_SOUND(ENT(pPlayFrom->pev), CHAN_STATIC, "music/goa02.wav", 1.0, ATTN_NONE);
		   break;
		   case 3:
			  EMIT_SOUND(ENT(pPlayFrom->pev), CHAN_STATIC, "music/goa03.wav", 1.0, ATTN_NONE);	   
		   break;
		   }
		   }

		   if (TeamWin==2)
		   {
		   switch(RANDOM_LONG(1,3))
		   {
		   case 1:
			  EMIT_SOUND(ENT(pPlayFrom->pev), CHAN_STATIC, "music/draw01.wav", 1.0, ATTN_NONE);
		   break;
		   case 2:
			  EMIT_SOUND(ENT(pPlayFrom->pev), CHAN_STATIC, "music/draw02.wav", 1.0, ATTN_NONE);
		   break;
		   case 3:
			  EMIT_SOUND(ENT(pPlayFrom->pev), CHAN_STATIC, "music/draw03.wav", 1.0, ATTN_NONE);	   
		   break;
		   }
		   }
}

CStargateTeamDM :: CStargateTeamDM()
{
	if (GameModeSet < 0)
		GameModeSet = gamemodex.value;

	MapType = 0;
	jeuCommence=FALSE;
	nbjoueurs=0;
	lancerNouvRound=FALSE;
	ButAtteint=FALSE;
	m_lastrefresh = gpGlobals->time;
	m_DisableDeathMessages = FALSE;
	m_DisableDeathPenalty = FALSE;
	nrcooler = 0;
	hasplayed = false;
	onround = 0;

	firstplace = masterkey = Vector(0,0,0);

/*	if (pVote == NULL)
		pVote = (CVoteSys_Mode *)CBaseEntity::Create("vote_sys", Vector(0,0,0), Vector(0,0,0));
	*/
	memset( team_names, 0, sizeof(team_names) );
	memset( team_scores, 0, sizeof(team_scores) );
	num_teams = 0;

	// Copy over the team from the server config
	m_szTeamList[0] = 0;

	//prep votign system
	// Cache this because the team code doesn't want to deal with changing this in the middle of a game
	//strncpy( m_szTeamList, teamlist.string, TEAMPLAY_TEAMLISTLENGTH );
	strncpy( m_szTeamList, "Torri;Goa\'uld", TEAMPLAY_TEAMLISTLENGTH );
	edict_t *pWorld = INDEXENT(0);
	if ( pWorld && pWorld->v.team )
	{
		if ( teamoverride.value )
		{
			const char *pTeamList = STRING(pWorld->v.team);
			if ( pTeamList && strlen(pTeamList) )
			{
				strncpy( m_szTeamList, pTeamList, TEAMPLAY_TEAMLISTLENGTH );
			}
		}
	}
	// Has the server set teams
	if ( strlen( m_szTeamList ) )
		m_teamLimit = TRUE;
	else
		m_teamLimit = FALSE;

	RecountTeams();

	//Convert all weapons to round spawners
/*	CBaseEntity *pEntity = NULL;
	CEntSpawn *pObject = NULL;
	for (int lbj = 0; lbj < ARRAYSIZE(WPLIST)+1; lbj++)
	{
		//ALERT(at_console, "%s\n", WPLIST[lbj]);
	    while ((pEntity = UTIL_FindEntityByClassname( pEntity, STRING(WPLIST[lbj]) )) != NULL)
		{
            pObject = (CEntSpawn *)CBaseEntity::Create( "entity_spawn_round", pEntity->pev->origin, pEntity->pev->angles );
		    pObject->EntityName = WPLIST[lbj];
		}
	}*/

	if (roundforce.value > 0)
		NewRound();
}

extern cvar_t timeleft, fragsleft;

#include "voice_gamemgr.h"
extern CVoiceGameMgr	g_VoiceGameMgr;

void CStargateTeamDM :: Goal ( int team )
{
	if ( lancerNouvRound )
		return;
	if (hasplayed)
	    return;

	if (GameModeSet == 0 || GameModeSet == 2)
	{
/*
	RoundWin=team;
	ButAtteint=team;
	nouvRound=gpGlobals->time;
	
	lancerNouvRound=TRUE;
*/
    if (team == 1)
	{
	    KeyInPlay = false;
		PlayMusic(1);
		endtround = gpGlobals->time + 6.0;
		team_scores[ GetTeamIndex( "Goa'uld" ) ]++;
		//UTIL_ShowMessageAll( "#Team_win", "#Goauld" );
	}
	else if (team == 2)
	{
		KeyInPlay = false;
		PlayMusic(0);
		endtround = gpGlobals->time + 6.0;
		team_scores[ GetTeamIndex( "Torri" ) ]++;
		//UTIL_ShowMessageAll( "#Team_win", "#Torri" );
	}
	hasplayed = true;

	}
}

extern int gmsgTeamScore;
extern int gmsgNewRnd;
extern int gmsgGtickets;
extern int gmsgTtickets;

void CStargateTeamDM :: EndRound ( void )
{
	/*
	CBaseEntity *pEntity = NULL;
	while ((pEntity = UTIL_FindEntityByClassname( pEntity, "item_objective" )) != NULL)
		UTIL_Remove(pEntity);
*/
	for ( int i=0; i<2; i++)
	{
		MESSAGE_BEGIN( MSG_ALL, gmsgTeamScore, NULL );
			WRITE_STRING( team_names[i] );
			WRITE_SHORT( team_scores[i] );
			WRITE_SHORT( 0 );
		MESSAGE_END();
	}

	for ( int vi = 1; vi <= gpGlobals->maxClients; vi++ )
	{
		CBaseEntity *plr = UTIL_PlayerByIndex( vi );

		if ( plr && plr->IsPlayer())
		{
			CBasePlayer *pPlayer = (CBasePlayer *)plr;
	        MESSAGE_BEGIN( MSG_ALL, gmsgScoreInfo );
		        WRITE_BYTE( pPlayer->entindex() );
		        WRITE_SHORT( pPlayer->pev->frags );
		        WRITE_SHORT( pPlayer->m_iDeaths );
				if (!pPlayer->Unas)
					WRITE_SHORT( pPlayer->classe);
				else
					WRITE_SHORT( 6 );
		        WRITE_SHORT( g_pGameRules->GetTeamIndex( pPlayer->m_szTeamName ) + 1 );
		        WRITE_SHORT( pPlayer->pev->deadflag );
	        MESSAGE_END();
		}
	}

	//gGlobalState.ClearBodyQue( );
	NewRound( );
}

void CStargateTeamDM :: NewRound ( void )
{
	if ( g_fGameOver )   // game is over map change soon, dont start new round
		return;

	if (nrcooler > gpGlobals->time)
		return;

	edict_t		*pEdict = g_engfuncs.pfnPEntityOfEntIndex( 1 );
	CBaseEntity *pEntitym;

	if ( !pEdict )
		return;
		
	for ( int jji = 1; jji < gpGlobals->maxEntities; jji++, pEdict++ )
	{
		if ( pEdict->free )	// Not in use
			continue;
		  
		pEntitym = CBaseEntity::Instance(pEdict);
		if ( !pEntitym )
			continue;
	    if( !strncmp( "weapon_", STRING(pEntitym->pev->classname), 7 ) )
		{	// Remove all non-players weapons
		if( !((CBasePlayerWeapon*)pEntitym)->m_pPlayer )
			((CBasePlayerWeapon*)pEntitym)->Drop();
		}
	}

	RecountTeams();
	bool MessageMode = false;

	if (NextMode > -1 && !tourny.value && allowmodevote.value) // Set voted game mode if not tourny mode
	{
		if (GameModeSet != NextMode)
			MessageMode = true;
		GameModeSet = NextMode;
		NextMode = -1;
	}

	if (GameModeSet < 0)
		GameModeSet = gamemodex.value;
	
	MESSAGE_BEGIN( MSG_ALL, gmsgNewRnd );
	MESSAGE_END();

	for ( int kii=0; kii<5; kii++)
	{
	LastStateI[kii] = 0;
    LastState[kii] = false;
	}

	round_official = false;
	if (tourny.value)
	{
		int FairCompare = (G_players_focused + T_players_focused)/2;
        bool fairness=true;
		if (G_players_focused > FairCompare + 2)
			fairness=false;
		if (T_players_focused > FairCompare + 2)
			fairness=false;

		if (G_players_focused > 3 && T_players_focused > 3 && fairness)
		{
			fadetoblack.value = 1;
			round_official = true;
			switch ((int)GameModeSet)
			{
			case 0:
				roundtime.value = 300;
				break;
			case 1:
				G_tickets = FairCompare * 7;
				T_tickets = FairCompare * 7;
				break;
			case 3:
				GameModeSet = 2;
				G_tickets = FairCompare * 7;
				T_tickets = FairCompare * 7;
				break;
			case 4:
				G_tickets = FairCompare * 7;
				T_tickets = FairCompare * 7;
				break;				
			}
			UTIL_ClientPrintAll( HUD_PRINTNOTIFY, "-=== Tournament Round Accepted ===-\n");
		}
		else
		{
			fadetoblack.value = 0;
			UTIL_ClientPrintAll( HUD_PRINTNOTIFY, "-=== Tournament Round Reject ===-\n");
			if (!(G_players_focused > 3 && T_players_focused))
				UTIL_ClientPrintAll( HUD_PRINTNOTIFY, "Not enough players!\n");
			if (!fairness)
				UTIL_ClientPrintAll( HUD_PRINTNOTIFY, "Teams Unfair!\n");
		}
	}

    bool nukealive;

	CBaseEntity *pEntity = NULL;
	while ((pEntity = UTIL_FindEntityByClassname( pEntity, "corpse_control" )) != NULL)
	{
		if (((CCorpseController *)pEntity)->pSprx)
			UTIL_Remove(((CCorpseController *)pEntity)->pSprx); //remove flame if any
		if (((CCorpseController *)pEntity)->pCorpse)
			STOP_SOUND( ENT(((CCorpseController *)pEntity)->pCorpse), CHAN_STATIC, "ambience/burning3.wav" );

		UTIL_Remove( pEntity );
	}
	while ((pEntity = UTIL_FindEntityByClassname( pEntity, "monster_trapbox" )) != NULL)
		UTIL_Remove( pEntity );
	while ((pEntity = UTIL_FindEntityByClassname( pEntity, "monster_zatboom" )) != NULL)
		UTIL_Remove( pEntity );
	while ((pEntity = UTIL_FindEntityByClassname( pEntity, "func_breakable" )) != NULL)
		pEntity->Reset( );
	pEntity = NULL;
	while ((pEntity = UTIL_FindEntityByClassname( pEntity, "func_door" )) != NULL)
		pEntity->Reset( );
	pEntity = NULL;
	while ((pEntity = UTIL_FindEntityByClassname( pEntity, "special_teleport_in" )) != NULL)
	{
		CSpecialTeleport *pSgt = (CSpecialTeleport *)pEntity;
		pSgt->Reset( );
	}
		//pEntity->pev->health = 69;
	pEntity = NULL;
	while ((pEntity = UTIL_FindEntityByClassname( pEntity, "func_door_rotating" )) != NULL)
		pEntity->Reset( );
	pEntity = NULL;
	while ((pEntity = UTIL_FindEntityByClassname( pEntity, "func_button" )) != NULL)
		pEntity->Reset( );
	pEntity = NULL;
	while ((pEntity = UTIL_FindEntityByClassname( pEntity, "func_rot_button" )) != NULL)
		pEntity->Reset( );
	pEntity = NULL;
	while ((pEntity = UTIL_FindEntityByClassname( pEntity, "multi_manager" )) != NULL)
		( (CMultiManager *)pEntity)->Stop( );
	pEntity = NULL;
	while ((pEntity = UTIL_FindEntityByClassname( pEntity, "func_rotating" )) != NULL)
		pEntity->Reset( );
	pEntity = NULL;
	while ((pEntity = UTIL_FindEntityByClassname( pEntity, "grenade" )) != NULL)
		UTIL_Remove( pEntity );
	pEntity = NULL;
	while ((pEntity = UTIL_FindEntityByClassname( pEntity, "struct_goa_actual" )) != NULL)
		UTIL_Remove( pEntity );
	pEntity = NULL;
	while ((pEntity = UTIL_FindEntityByClassname( pEntity, "struct_tau_actual" )) != NULL)
		UTIL_Remove( pEntity );
	pEntity = NULL;
	while ((pEntity = UTIL_FindEntityByClassname( pEntity, "struct_goa_actual_sub" )) != NULL)
		UTIL_Remove( pEntity );
	pEntity = NULL;
	while ((pEntity = UTIL_FindEntityByClassname( pEntity, "struct_tau_actual_sub" )) != NULL)
		UTIL_Remove( pEntity );
	pEntity = NULL;
	while ((pEntity = UTIL_FindEntityByClassname( pEntity, "rpg_rocket" )) != NULL)
		UTIL_Remove( pEntity );
	pEntity = NULL;
	while ((pEntity = UTIL_FindEntityByClassname( pEntity, "monster_implanted" )) != NULL)
		UTIL_Remove( pEntity );
	pEntity = NULL;
	while ((pEntity = UTIL_FindEntityByClassname( pEntity, "lance_proj" )) != NULL)
		UTIL_Remove( pEntity );
	pEntity = NULL;
	while ((pEntity = UTIL_FindEntityByClassname( pEntity, "big_lance_proj" )) != NULL)
		UTIL_Remove( pEntity );
	pEntity = NULL;
	while ((pEntity = UTIL_FindEntityByClassname( pEntity, "effect_shield" )) != NULL)
		UTIL_Remove( pEntity );
	pEntity = NULL;
	while ((pEntity = UTIL_FindEntityByClassname( pEntity, "reetou_proj" )) != NULL)
		UTIL_Remove( pEntity );
	pEntity = NULL;
	while ((pEntity = UTIL_FindEntityByClassname( pEntity, "monster_satchel" )) != NULL)
		((CSatchelCharge *)pEntity)->Deactivate( );
	pEntity = NULL;
	while ((pEntity = UTIL_FindEntityByClassname( pEntity, "monster_mine" )) != NULL)
		UTIL_Remove( pEntity );
	pEntity = NULL;
	while ((pEntity = UTIL_FindEntityByClassname( pEntity, "info_teleport_destination" )) != NULL)
		pEntity->Reset( );
	pEntity = NULL;
	while ((pEntity = UTIL_FindEntityByClassname( pEntity, "trigger_teleport" )) != NULL)
		pEntity->Reset( );
	pEntity = NULL;
	while ((pEntity = UTIL_FindEntityByClassname( pEntity, "trigger_adv_teleport" )) != NULL)
		pEntity->Reset( );
	pEntity = NULL;
	while ((pEntity = UTIL_FindEntityByClassname( pEntity, "func_illusionary" )) != NULL)
		pEntity->Reset( );
	/*pEntity = NULL;
	while ((pEntity = UTIL_FindEntityByClassname( pEntity, "ambient_generic" )) != NULL)
		pEntity->Reset( );*/
	pEntity = NULL;
	while ((pEntity = UTIL_FindEntityByClassname( pEntity, "func_wall" )) != NULL)
		pEntity->Reset( );
	pEntity = NULL;
	while ((pEntity = UTIL_FindEntityByClassname( pEntity, "env_render" )) != NULL)
		pEntity->Reset( );
	pEntity = NULL;
	while ((pEntity = UTIL_FindEntityByClassname( pEntity, "func_pushable" )) != NULL)
		pEntity->Reset( );
	pEntity = NULL;
	while ((pEntity = UTIL_FindEntityByClassname( pEntity, "func_train" )) != NULL)
		pEntity->Reset( );
	pEntity = NULL;
	while ((pEntity = UTIL_FindEntityByClassname( pEntity, "trigger_hurt" )) != NULL)
		pEntity->Reset( );
	pEntity = NULL;
	while ((pEntity = UTIL_FindEntityByClassname( pEntity, "func_wall_toggle" )) != NULL)
		pEntity->Reset( );
	pEntity = NULL;
	while ((pEntity = UTIL_FindEntityByClassname( pEntity, "func_tank" )) != NULL)
		pEntity->Reset( );
	pEntity = NULL;
	while ((pEntity = UTIL_FindEntityByClassname( pEntity, "func_tankgoauld" )) != NULL)
		pEntity->Reset( );
	pEntity = NULL;
	while ((pEntity = UTIL_FindEntityByClassname( pEntity, "func_tanklaser" )) != NULL)
		pEntity->Reset( );
	pEntity = NULL;
	while ((pEntity = UTIL_FindEntityByClassname( pEntity, "func_tankrocket" )) != NULL)
		pEntity->Reset( );
	pEntity = NULL;
	while ((pEntity = UTIL_FindEntityByClassname( pEntity, "func_tankmortar" )) != NULL)
		pEntity->Reset( );
	pEntity = NULL;
	while ((pEntity = UTIL_FindEntityByClassname( pEntity, "trigger_auto" )) != NULL)
		pEntity->Reset( );
	pEntity = NULL;
	while ((pEntity = UTIL_FindEntityByClassname( pEntity, "light" )) != NULL)
		pEntity->Reset( );
	pEntity = NULL;
	while ((pEntity = UTIL_FindEntityByClassname( pEntity, "game_nuke" )) != NULL)
	{
		pEntity->pev->health = 30; //dissarm nuke
        pEntity->Think();
		nukealive = true;
	}
	pEntity = NULL;
	while ((pEntity = UTIL_FindEntityByClassname( pEntity, "zone_bomb_target" )) != NULL)
	{
		pEntity->pev->health = 69;
        pEntity->Think();
	}
	pEntity = NULL;
	while ((pEntity = UTIL_FindEntityByClassname( pEntity, "light_spot" )) != NULL)
		pEntity->Reset( );
	pEntity = NULL;
	while ((pEntity = UTIL_FindEntityByClassname( pEntity, "trigger_changetarget" )) != NULL)
		pEntity->Reset( );
	pEntity = NULL;
	while ((pEntity = UTIL_FindEntityByClassname( pEntity, "trigger_multiple" )) != NULL)
		pEntity->Reset( );
	pEntity = NULL;
	while ((pEntity = UTIL_FindEntityByClassname( pEntity, "trigger_once" )) != NULL)
		pEntity->Reset( );
	pEntity = NULL;
	while ((pEntity = UTIL_FindEntityByClassname( pEntity, "multisource" )) != NULL)
		pEntity->Reset();
	pEntity = NULL;	
	while ((pEntity = UTIL_FindEntityByClassname( pEntity, "weapon_glock" )) != NULL)
		UTIL_Remove( pEntity );
	pEntity = NULL;	
	while ((pEntity = UTIL_FindEntityByClassname( pEntity, "monster_tac" )) != NULL)
		UTIL_Remove( pEntity );
	pEntity = NULL;	
	while ((pEntity = UTIL_FindEntityByClassname( pEntity, "monster_skull" )) != NULL)
		UTIL_Remove( pEntity );
	pEntity = NULL;
	while ((pEntity = UTIL_FindEntityByClassname( pEntity, "weapon_m92s" )) != NULL)
		UTIL_Remove( pEntity );
	pEntity = NULL;
	while ((pEntity = UTIL_FindEntityByClassname( pEntity, "weapon_9mmAR" )) != NULL)
		UTIL_Remove( pEntity );
	pEntity = NULL;
	while ((pEntity = UTIL_FindEntityByClassname( pEntity, "weapon_medic" )) != NULL)
		UTIL_Remove( pEntity );
	pEntity = NULL;
	while ((pEntity = UTIL_FindEntityByClassname( pEntity, "weapon_mp5" )) != NULL)
		UTIL_Remove( pEntity );
	pEntity = NULL;
	while ((pEntity = UTIL_FindEntityByClassname( pEntity, "weapon_psg1" )) != NULL)
		UTIL_Remove( pEntity );
	pEntity = NULL;
	while ((pEntity = UTIL_FindEntityByClassname( pEntity, "weapon_p90" )) != NULL)
		UTIL_Remove( pEntity );
	pEntity = NULL;
	while ((pEntity = UTIL_FindEntityByClassname( pEntity, "weapon_tacgun" )) != NULL)
		UTIL_Remove( pEntity );
	pEntity = NULL;
	while ((pEntity = UTIL_FindEntityByClassname( pEntity, "weapon_spas" )) != NULL)
		UTIL_Remove( pEntity );
	pEntity = NULL;
	while ((pEntity = UTIL_FindEntityByClassname( pEntity, "weapon_usas" )) != NULL)
		UTIL_Remove( pEntity );
	pEntity = NULL;
	while ((pEntity = UTIL_FindEntityByClassname( pEntity, "weapon_rpg" )) != NULL)
		UTIL_Remove( pEntity );
	pEntity = NULL;
	while ((pEntity = UTIL_FindEntityByClassname( pEntity, "weapon_invis" )) != NULL)
		UTIL_Remove( pEntity );
	pEntity = NULL;
	while ((pEntity = UTIL_FindEntityByClassname( pEntity, "weapon_gacgoa" )) != NULL)
		UTIL_Remove( pEntity );
	pEntity = NULL;
	while ((pEntity = UTIL_FindEntityByClassname( pEntity, "weapon_m16" )) != NULL)
		UTIL_Remove( pEntity );
	pEntity = NULL;
	while ((pEntity = UTIL_FindEntityByClassname( pEntity, "weapon_handgrenade" )) != NULL)
		UTIL_Remove( pEntity );
	pEntity = NULL;
	while ((pEntity = UTIL_FindEntityByClassname( pEntity, "weapon_goaregen" )) != NULL)
		UTIL_Remove( pEntity );
	pEntity = NULL;
	while ((pEntity = UTIL_FindEntityByClassname( pEntity, "weapon_mine" )) != NULL)
		UTIL_Remove( pEntity );
	pEntity = NULL;
	while ((pEntity = UTIL_FindEntityByClassname( pEntity, "weapon_medic" )) != NULL)
		UTIL_Remove( pEntity );
	pEntity = NULL;
	while ((pEntity = UTIL_FindEntityByClassname( pEntity, "weapon_smokegrenade" )) != NULL)
        UTIL_Remove( pEntity );
	pEntity = NULL;
	while ((pEntity = UTIL_FindEntityByClassname( pEntity, "weapon_nervegrenade" )) != NULL)
		UTIL_Remove( pEntity );
	pEntity = NULL;
	while ((pEntity = UTIL_FindEntityByClassname( pEntity, "weapon_narcogrenade" )) != NULL)
		UTIL_Remove( pEntity );
	pEntity = NULL;
	while ((pEntity = UTIL_FindEntityByClassname( pEntity, "weapon_mustardgrenade" )) != NULL)
		UTIL_Remove( pEntity );
	pEntity = NULL;
	while ((pEntity = UTIL_FindEntityByClassname( pEntity, "weapon_c4" )) != NULL)
		UTIL_Remove( pEntity );
	pEntity = NULL;
	while ((pEntity = UTIL_FindEntityByClassname( pEntity, "weapon_couteau" )) != NULL)
		UTIL_Remove( pEntity );
	pEntity = NULL;
	while ((pEntity = UTIL_FindEntityByClassname( pEntity, "weapon_main" )) != NULL)
		UTIL_Remove( pEntity );
	pEntity = NULL;
	while ((pEntity = UTIL_FindEntityByClassname( pEntity, "weapon_zat" )) != NULL)
		UTIL_Remove( pEntity );
	pEntity = NULL;
	while ((pEntity = UTIL_FindEntityByClassname( pEntity, "weapon_flashbang" )) != NULL)
		UTIL_Remove( pEntity );
	pEntity = NULL;
	while ((pEntity = UTIL_FindEntityByClassname( pEntity, "weapon_lance" )) != NULL)
		UTIL_Remove( pEntity );
	pEntity = NULL;
	while ((pEntity = UTIL_FindEntityByClassname( pEntity, "weapon_glstaff" )) != NULL)
		UTIL_Remove( pEntity );
	pEntity = NULL;
	while ((pEntity = UTIL_FindEntityByClassname( pEntity, "weapon_batsup" )) != NULL)
		UTIL_Remove( pEntity );
	pEntity = NULL;
	while ((pEntity = UTIL_FindEntityByClassname( pEntity, "weapon_coujaf" )) != NULL)
		UTIL_Remove( pEntity );
	pEntity = NULL;
	while ((pEntity = UTIL_FindEntityByClassname( pEntity, "weapon_reetou" )) != NULL)
		UTIL_Remove( pEntity );
	pEntity = NULL;
	while ((pEntity = UTIL_FindEntityByClassname( pEntity, "weapon_larve" )) != NULL)
		UTIL_Remove( pEntity );
	pEntity = NULL;
	while ((pEntity = UTIL_FindEntityByClassname( pEntity, "weapon_zatarc" )) != NULL)
		UTIL_Remove( pEntity );
	pEntity = NULL;
	while ((pEntity = UTIL_FindEntityByClassname( pEntity, "larve" )) != NULL)
		UTIL_Remove( pEntity );
	pEntity = NULL;
	while ((pEntity = UTIL_FindEntityByClassname( pEntity, "monster_larve" )) != NULL)
		UTIL_Remove( pEntity );
	pEntity = NULL;
	while ((pEntity = UTIL_FindEntityByClassname( pEntity, "env_particule" )) != NULL)
		pEntity->Reset();
	pEntity = NULL;
	while ((pEntity = UTIL_FindEntityByClassname( pEntity, "env_fountain" )) != NULL)
		pEntity->Reset();
	pEntity = NULL;
	while ((pEntity = UTIL_FindEntityByClassname( pEntity, "env_beam" )) != NULL)
		pEntity->Reset();
	pEntity = NULL;
	CBaseEntity *pScout = NULL;
	while ((pEntity = UTIL_FindEntityByClassname( pEntity, "env_sprite" )) != NULL)
	{
		bool nocull; //dont remove ctp flags
		pScout = NULL;
	    while ((pScout = UTIL_FindEntityByClassname( pScout, "info_marker" )) != NULL)
            if (pScout->pev->origin == pEntity->pev->origin)
                nocull = true;

        if (!nocull)
		    pEntity->Reset();
	}
	pEntity = NULL;
	while ((pEntity = UTIL_FindEntityByClassname( pEntity, "corpse" )) != NULL)
	{
        pEntity->pev->rendermode = kRenderTransAlpha;
        pEntity->pev->renderamt=0;
        pEntity->pev->origin = Vector(4096,4096,4096);
	}
/*	pEntity = NULL;
	while ((pEntity = UTIL_FindEntityByClassname( pEntity, "mode_relay" )) != NULL)
	{
        CModeRelay *pLop = (CModeRelay *)pEntity;
		if (pLop->fireonnew)
			pLop->Use( pLop, pLop, USE_TOGGLE, 0);
	}*/

	// Activate Entity spawners
	pEntity = NULL;
	while ((pEntity = UTIL_FindEntityByClassname( pEntity, "entity_spawn_round" )) != NULL)
	{
		CEntSpawn *pSpi = (CEntSpawn *)pEntity;
        pSpi->Event();
	}

	onround = 0;

	bool redo=false;

	if (GameModeSet > 4)
	{
		ALERT(at_console, "Null #:Game Mode, Defaulting");
        GameModeSet = 0;
		redo=true;
	}

	//key handles
	if (masterkey != Vector(0,0,0)) //no first key no key mechanics
	{
	if (GameModeSet > 0/* && GameModeSet != 3*/)
	{
	pEntity = NULL;
	while ((pEntity = UTIL_FindEntityByClassname( pEntity, "item_objective" )) != NULL)
		UTIL_Remove(pEntity);
	firstplace = Vector(4096, 4096, 4096); 
	}
	else
		firstplace = masterkey;

	//remove all keys to be sure
	//replace key
	if (firstplace != Vector(0,0,0))
	{
	   pEntity = NULL;
	   while ((pEntity = UTIL_FindEntityByClassname( pEntity, "item_objective" )) != NULL)
		     UTIL_Remove(pEntity);
       CBaseEntity *pKey = CBaseEntity::Create( "item_objective", firstplace, Vector(0,0,0) );
	}
	}

	TeamWin=-5;
	RoundWin=FALSE;
	lancerNouvRound=FALSE;
	ButAtteint=FALSE;
	LastKeyPlace = firstplace;
	m_roundtime = CVAR_GET_FLOAT("mp_roundtime");

    if (GameModeSet > 0/* && GameModeSet != 3*/)
        m_roundtime = 599;

	T_tickets = G_tickets = tickets.value;
    T_tickets = G_tickets = Endo_intconstrain(0, 99, T_tickets);

    m_roundtime = Endo_intconstrain(30, 599, m_roundtime);

	roundstarttime = gpGlobals->time;
	m_roundtimestop = gpGlobals->time + m_roundtime;

	//Captain mode
	if (GameModeSet == 4)
	{
        lcaptain_G = "";
		lcaptain_T = "";
        SetCap(3);
	}

	if (friendlyfire.value)
	    friendlyfire.value = 0;

	//Conflict mode
	if (GameModeSet == 2)
	{
        T_tickets = G_tickets = 100;
        int goado=0, taudo=0, Runover;

		goado=0, taudo=0;
		pEntity = NULL;
	    while ((pEntity = UTIL_FindEntityByClassname( pEntity, "struct_goa" )) != NULL)
			goado++;
		pEntity = NULL;           
		while ((pEntity = UTIL_FindEntityByClassname( pEntity, "struct_tau" )) != NULL)
			taudo++;
        
		//if there are no set struct points, replace a spawn poitn with one
		while(!(taudo > 0 && goado > 0) || Runover < 4)
		{  
	        Vector Placement;
			CBaseEntity *pGuzno;
		    if (goado < 1)
			{
		        pEntity = NULL;
				int xgoa, xxgoa;
		        while ((pEntity = UTIL_FindEntityByClassname( pEntity, "info_player_goauld" )) != NULL)
			        xgoa++;

				xxgoa = RANDOM_LONG(1, xgoa);
                pEntity = NULL; pGuzno = NULL;
	            while ((pEntity = UTIL_FindEntityByClassname( pEntity, "info_player_goauld" )) != NULL)
                    if (xgoa = xxgoa)
						pGuzno = pEntity;

		        if (pGuzno)
				{
		            Placement = pGuzno->pev->origin;
					Placement.z += 10;
                    Placement = Endo_FloorTrace( Placement );
					pEntity = NULL;
	                while ((pEntity = UTIL_FindEntityByClassname( pEntity, "info_player_goauld" )) != NULL)
                        if (pEntity != pGuzno)
							pGuzno->pev->origin = pEntity->pev->origin;
					CBaseEntity ::Create("struct_goa", Placement, Vector(0,0,0) );
				}
			}
		    if (taudo < 1)
			{
		        pEntity = NULL;
				int xtau, xxtau;
		        while ((pEntity = UTIL_FindEntityByClassname( pEntity, "info_player_torri" )) != NULL)
			        xtau++;

				xxtau = RANDOM_LONG(1, xtau);
                pEntity = NULL; pGuzno = NULL;
	            while ((pEntity = UTIL_FindEntityByClassname( pEntity, "info_player_torri" )) != NULL)
                    if (xtau = xxtau)
						pGuzno = pEntity;

		        if (pGuzno)
				{
		            Placement = pGuzno->pev->origin;
					Placement.z += 10;
					Placement = Endo_FloorTrace( Placement );
					pEntity = NULL;
	                while ((pEntity = UTIL_FindEntityByClassname( pEntity, "info_player_torri" )) != NULL)
                        if (pEntity != pGuzno)
							pGuzno->pev->origin = pEntity->pev->origin;
					CBaseEntity ::Create("struct_tau", Placement, Vector(0,0,0) );
				}
			}

		goado=0, taudo=0;
		pEntity = NULL;
	    while ((pEntity = UTIL_FindEntityByClassname( pEntity, "struct_goa" )) != NULL)
			goado++;
		pEntity = NULL;           
		while ((pEntity = UTIL_FindEntityByClassname( pEntity, "struct_tau" )) != NULL)
			taudo++;
        
		if (goado > 0 && taudo > 0)
			Runover = 10;
		Runover++;
		}
		
		goado=0, taudo=0;
		pEntity = NULL;
	    while ((pEntity = UTIL_FindEntityByClassname( pEntity, "struct_goa" )) != NULL)
			goado++;
		pEntity = NULL;           
		while ((pEntity = UTIL_FindEntityByClassname( pEntity, "struct_tau" )) != NULL)
			taudo++;

		if (taudo < 1 && goado < 1)
		{
			ALERT(at_console, "Null #:struct_goa/struct_tau \n");
            GameModeSet = 0;
            redo = true;
		}
		else
		{ 
            CBaseEntity *pEnt;

			int goadon = RANDOM_LONG(1, goado);
			int taudon = RANDOM_LONG(1, taudo);
            int septe=0;
			pEntity = NULL;
    	    while ((pEntity = UTIL_FindEntityByClassname( pEntity, "struct_goa" )) != NULL)
            {
				septe++;
				if (goadon == septe)
				    pEnt = pEntity;
			}
            
            CBaseEntity *pKeyp = CBaseEntity::Create( "struct_goa_actual", pEnt->pev->origin, pEnt->pev->v_angle );
            CBaseEntity *pKeypx = CBaseEntity::Create( "struct_goa_actual_sub", pEnt->pev->origin, pEnt->pev->v_angle );
			
            septe=0;
			pEntity = NULL;
    	    while ((pEntity = UTIL_FindEntityByClassname( pEntity, "struct_tau" )) != NULL)
            {
				septe++;
				if (taudon == septe)
				    pEnt = pEntity;
			}
            
			CBaseEntity *pKeypl = CBaseEntity::Create( "struct_tau_actual", pEnt->pev->origin, pEnt->pev->v_angle );
            CBaseEntity *pKeypxl = CBaseEntity::Create( "struct_tau_actual_sub", pEnt->pev->origin, pEnt->pev->v_angle );

			redo = false;
		}
	}

	int i;
	for ( i = 1; i <= gpGlobals->maxClients; i++ )
	{
		CBaseEntity *plr = UTIL_PlayerByIndex( i );

		if ( plr && ( IsValidTeam( plr->TeamID() ) || ( ((CBasePlayer *)plr)->m_szNextTeam ) ))
		{
			CBasePlayer *pPlayer=(CBasePlayer*)plr;


			pPlayer->HasSpawned = false;
			if ( GameModeSet != 4 )
                pPlayer->captain = false;

			//pPlayer->SetHudRoundTime( m_roundtime );
            pPlayer->ResetPortrait(MSG_ONE);
			if ( pPlayer->wishteam == 1 )
				strncpy( pPlayer->m_szTeamName, "Torri", TEAM_NAME_LENGTH );
			else if ( pPlayer->wishteam == 2 )
				strncpy( pPlayer->m_szTeamName, "Goa\'uld", TEAM_NAME_LENGTH );

            if ( pPlayer->wishteam > 0)
			{
				pPlayer->lastteam = pPlayer->team;
				pPlayer->pev->team = pPlayer->team = pPlayer->wishteam;
			}

			FPlayerCanRespawn(pPlayer);

			if (pPlayer->wishclasse > 0)
          		pPlayer->classe = pPlayer->wishclasse;

			//FPlayerCanRespawn(pPlayer);
		
			ChangePlayerTeam(pPlayer, pPlayer->m_szTeamName, FALSE, FALSE);
			pPlayer->RemoveAllItems( TRUE );
			//pPlayer->StopObserver( );
			g_pGameRules->SetDefaultPlayerTeam( pPlayer );
			g_pGameRules->GetPlayerSpawnSpot( pPlayer );
			pPlayer->SetHudRoundTime( m_roundtime, TRUE );
			respawn(pPlayer->pev, FALSE );
			if (tourny.value)
			{
				if (round_official)
					pPlayer->SendGlobalTextIndex( GLTEXT_TOURN_ACCEPT);
				else
					pPlayer->SendGlobalTextIndex( GLTEXT_TOURN_FAILED);
			}
			if (MessageMode)
			{
				if (GameModeSet == 0)
					pPlayer->SendGlobalTextIndex(GLTEXT_NORMAL);
				if (GameModeSet == 1)
					pPlayer->SendGlobalTextIndex(GLTEXT_TICKET);
				if (GameModeSet == 2)
					pPlayer->SendGlobalTextIndex(GLTEXT_CONFLICT);
				if (GameModeSet == 3)
					pPlayer->SendGlobalTextIndex(GLTEXT_UNAS);
				if (GameModeSet == 4)
					pPlayer->SendGlobalTextIndex(GLTEXT_CAPTAIN);
			}
			//pPlayer->SendAboutMe( pPlayer->pev->team,STRING(pPlayer->pev->netname), pPlayer->entindex() );
		}
		else if ( plr )
			((CBasePlayer*)plr)->SetHudRoundTime( m_roundtime, TRUE + 1 );
	
	}

	if (GameModeSet == 3)
	{
		int Countup=0;
		UnasTeam = RANDOM_LONG(1,2);
			CBaseEntity *pUnas = NULL;
    	    while ((pUnas = UTIL_FindEntityByClassname( pUnas, "player" )) != NULL)
				if (pUnas->pev->team == UnasTeam)
					Countup++;

		int Rand = RANDOM_LONG(1,Countup);
		Countup = 0;
		pUnas = NULL;
    	while ((pUnas = UTIL_FindEntityByClassname( pUnas, "player" )) != NULL)
		{
			((CBasePlayer *)pUnas)->UnasNext = false;
			if (pUnas->pev->team == UnasTeam)
			{
			Countup++;
			if (Countup == Rand)
				((CBasePlayer *)pUnas)->UnasNext = true;
			}
		}
	}

	if (crazymode.value)
	{
		CBaseEntity *plrx = UTIL_PlayerByIndex( 1 );
		CBasePlayer *pPlayerx=(CBasePlayer*)plrx;
		CBaseEntity *pSqueak=NULL;
		Vector Place;
		if (pPlayerx != NULL)
		{
		for (int xyz=0; xyz < 31; xyz++)
		{
		Place.x = RANDOM_LONG(0,8000) - 4000;
		Place.y = RANDOM_LONG(0,8000) - 4000;
		Place.z = RANDOM_LONG(0,8000) - 4000;
		pSqueak = NULL;
		pSqueak = CBaseEntity::Create( "monster_skull", Place, Vector(0,0,0)/*, NULL*/ );
		}
		}
	}

	if (GameModeSet > 0/* && GameModeSet != 3*/)
	{
	MESSAGE_BEGIN( MSG_ALL, gmsgGtickets );
		WRITE_BYTE( G_tickets );
	MESSAGE_END();
	MESSAGE_BEGIN( MSG_ALL, gmsgTtickets );
		WRITE_BYTE( T_tickets );
	MESSAGE_END();
	}

	hasplayed = false;
	nrcooler = gpGlobals->time + 2.0;

	if (redo)
		NewRound();
}

BOOL CStargateTeamDM :: FPlayerCanRespawn( CBasePlayer *pPlayer )
{
	bool fairteams = true;

	//paranoid check class

	if (/*(*/pPlayer->conf_classe != pPlayer->classe/* || pPlayer->conf_team != pPlayer->pev->team)*/|| pPlayer->wishclasse > 0)
	{
	UpdateClassCount();
	bool alternate=false;

	int xclass= pPlayer->wishclasse;
	if (xclass == 0)
		xclass = pPlayer->classe;

	int nextteam = pPlayer->wishteam;
	if (nextteam == 0)
        pPlayer->pev->team;

	if (nextteam == 2)
	{
		    switch (xclass)
			{
			case 1: 
				if (count_syslord >= max_syslord.value && max_syslord.value)
                    alternate = true;
			break;
			case 2: 
				if (count_prime >= max_anubis.value && max_anubis.value)
                    alternate = true;
			break;
			case 3: 
				if (count_jaffa >= max_jaffa.value && max_jaffa.value)
                    alternate = true;
			break;
			case 4: 
				if (count_serpent >= max_serpent.value && max_serpent.value)
                    alternate = true;
			break;
			case 5: 
				if (count_horus >= max_horus.value && max_horus.value)
                    alternate = true;
			break;
			}
		}
		else if (nextteam == 1)
		{
		    switch (xclass)
			{
			case 1: 
				if (count_oniell >= max_oniell.value && max_oniell.value)
                    alternate = true;
			break;
			case 2: 
				if (count_carter >= max_carter.value && max_carter.value)
                    alternate = true;
			break;
			case 3: 
				if (count_jackson >= max_jackson.value && max_jackson.value)
                    alternate = true;
			break;
			case 4: 
				if (count_tealc >= max_tealc.value && max_tealc.value)
                    alternate = true;
			break;
			case 5: 
				if (count_commander >= max_commander.value && max_commander.value)
                    alternate = true;
			break;
			}
	}
		
	if (alternate)
	{
            pPlayer->wishclasse = 0;
            if (nextteam == 2)
			{
				int Selected;
				while (pPlayer->wishclasse == 0)
				{
				Selected = RANDOM_LONG(1,5);
				if (max_syslord.value == 0 && Selected == 1)
					pPlayer->wishclasse = 1;
				if (max_anubis.value == 0 && Selected == 2)
					pPlayer->wishclasse = 2;
				if (max_jaffa.value == 0 && Selected == 3)
					pPlayer->wishclasse = 3;
				if (max_serpent.value == 0 && Selected == 4)
					pPlayer->wishclasse = 4;
				if (max_horus.value == 0 && Selected == 5)
					pPlayer->wishclasse = 5;
				}
			}
			if (nextteam == 1)
			{
				int Selected;
				while (pPlayer->wishclasse == 0)
				{
				Selected = RANDOM_LONG(1,5);
				if (max_oniell.value == 0 && Selected == 1)
					pPlayer->wishclasse = 1;
				if (max_carter.value == 0 && Selected == 2)
					pPlayer->wishclasse = 2;
				if (max_jackson.value == 0 && Selected == 3)
					pPlayer->wishclasse = 3;
				if (max_tealc.value == 0 && Selected == 4)
					pPlayer->wishclasse = 4;
				if (max_commander.value == 0 && Selected == 5)
					pPlayer->wishclasse = 5;
				}
			}
	}
	}
	//paranoid check ends

	if (pPlayer->wishclasse > 0)
		pPlayer->classe = pPlayer->wishclasse;

	pPlayer->wishclasse = 0;

	pPlayer->conf_classe = pPlayer->classe;
	pPlayer->conf_team = pPlayer->pev->team;

	if (((pPlayer->lastteam != pPlayer->team) && !fairteams ) && autobalance.value > 0)
		return false;

	return (jeuCommence==1 || (!jeuCommence && pPlayer->shallRespawn ) || ( (pPlayer->shallRespawn) && ( gpGlobals->time - m_roundtimestop + m_roundtime < 20.0 ) ) );
}

BOOL CStargateTeamDM :: FPlayerCanChangeInfo( CBasePlayer *pPlayer )
{
	return (jeuCommence!=2 || ( gpGlobals->time - m_roundtimestop + m_roundtime < 20.0 ) );
}

int CStargateTeamDM :: DeadPlayerWeapons( CBasePlayer *pPlayer )
{
	return GR_PLR_DROP_GUN_SG;
}

int CStargateTeamDM :: DeadPlayerAmmo( CBasePlayer *pPlayer )
{
	return GR_PLR_DROP_AMMO_SG;
}

void CStargateTeamDM :: GlobalText( int team, int index )
{
	for ( int i = 1; i <= gpGlobals->maxClients; i++ )
	{
		CBaseEntity *plr = UTIL_PlayerByIndex( i );
		if ( plr && plr->IsPlayer())
		{
			if (team == 0)
				((CBasePlayer *)plr)->SendGlobalTextIndex(index);
			else if (team == plr->pev->team)
                ((CBasePlayer *)plr)->SendGlobalTextIndex(index);
		}
	}
}

void CStargateTeamDM :: UpdateClassCount()
{
		count_oniell=0; count_carter=0; count_jackson=0; count_tealc=0; count_commander=0;
		count_syslord=0; count_prime=0; count_jaffa=0; count_serpent=0; count_horus=0;
		
		for ( int imx = 1; imx <= gpGlobals->maxClients; imx++ )
		{
		    CBaseEntity *plr = UTIL_PlayerByIndex( imx );
		    if ( plr && plr->IsPlayer())
			{
				CBasePlayer *pSubject = (CBasePlayer *)plr; 
				if (pSubject->classe > 0 && pSubject->pev->team > 0 && (pSubject->wishclasse == 0 || classlimitmodel.value))
				{
					if (pSubject->pev->team == 1)
					{
						switch (pSubject->classe)
						{
						case 1: count_syslord++; break;
						case 2: count_prime++;   break;
						case 3: count_jaffa++;   break;
						case 4: count_serpent++; break;
						case 5: count_horus++;   break;
						}
					}
					else if (pSubject->pev->team == 2)
					{
						switch (pSubject->classe)
						{
						case 1: count_oniell++;    break;
						case 2: count_carter++;    break;
						case 3: count_jackson++;   break;
						case 4: count_tealc++;     break;
						case 5: count_commander++; break;
						}
					}
				}
			}
		}
		//condit
        /*count_oniell += 1;
		count_prime += 1;
		count_syslord += 1;*/
//		ALERT(at_console, "T:%d %d %d %d %d   G:%d %d %d %d %d\n", count_oniell, count_carter, count_jackson, count_tealc, count_commander, count_syslord, count_prime, count_jaffa, count_serpent, count_horus);
}

int T_lasty=100, G_lasty=100;
float GapTime;

void CStargateTeamDM :: Think ( void )
{	
	if ( g_fGameOver )   // game is over no need to run checks
	{
		CHalfLifeMultiplay::Think();
		return;
	}
	//old place for ender
	if (m_SendPL)
	{
    int costx[27];
	costx[0] = wpnC0.value;
	costx[1] = wpnC1.value;
	costx[2] = wpnC2.value;
	costx[3] = wpnC3.value;
	costx[4] = wpnC4.value;
	costx[5] = wpnC5.value;
	costx[6] = wpnC6.value;
	costx[7] = wpnC7.value;
	costx[8] = wpnC8.value;
	costx[9] = wpnC9.value;
	costx[10] = wpnC10.value;
	costx[11] = wpnC11.value;
	costx[12] = wpnC12.value;
	costx[13] = wpnC13.value;
	costx[14] = wpnC14.value;
	costx[15] = wpnC15.value;
	costx[16] = wpnC16.value;
	costx[17] = wpnC17.value;
	costx[18] = wpnC18.value;
	costx[19] = wpnC19.value;
	costx[20] = wpnC20.value;
	costx[21] = wpnC21.value;
	costx[22] = wpnC22.value;
	costx[23] = wpnC23.value;
	costx[24] = wpnC24.value;
	costx[25] = wpnC25.value;
	costx[26] = wpnC26.value;
	costx[27] = wpnC27.value;

	MESSAGE_BEGIN( MSG_ALL, gmsgTeamNames, NULL );  
		WRITE_BYTE( num_teams );
		for ( int i = 0; i < num_teams; i++ )
			WRITE_STRING( team_names[ i ] );
		for ( int il = 0; il < 28; il++ )
		    WRITE_BYTE( costx[il] );
	MESSAGE_END();
	
	m_SendPL = false;
	}

	if (round_official)
	{
		int FairCompare = (G_players_focused + T_players_focused)/2;
        bool fairness=true;
		if (G_players_focused > FairCompare + 2)
			fairness=false;
		if (T_players_focused > FairCompare + 2)
			fairness=false;

		if (!fairness || G_players_focused < 4 || T_players_focused < 4)
            NewRound();
	}

	if (lastsuperguns != superguns.value)
	{
		for ( int i = 1; i <= gpGlobals->maxClients; i++ )
		{
		    CBaseEntity *plr = UTIL_PlayerByIndex( i );
		    if ( plr && plr->IsPlayer())
			{
                CBasePlayer *pPlx = (CBasePlayer *)plr;
	            MESSAGE_BEGIN( MSG_ONE, gmsgArmor, NULL, pPlx->pev);
		            WRITE_BYTE( (int)((pPlx->pev->armorvalue * 100) / pPlx->maxarmor) );
		            WRITE_BYTE( (int)superguns.value );
					WRITE_BYTE( 0 );
					WRITE_BYTE( 0 );
	            MESSAGE_END();
			}
		}
	}

	// Assure no buggy gamemode
	if (GameModeSet < 0)
		GameModeSet = gamemodex.value;

	//game mode changed? if so endround to swap to new mode
	if (lastticketmode != GameModeSet)
		EndRound();
	//fin

    lastsuperguns = superguns.value;
    lastticketmode = GameModeSet;
/*
	if (votetimer && votetimer < gpGlobals->time)
	{
        votetimer = NULL;
        pVote->VoteEnd();
	}
	if (votetimer && votetimer < gpGlobals->time + 10 && !pVote->warning)
	{
		char *szx="";
       	sprintf( szx, "10 #Seconds_Left\n");
        pVote->Message(szx);
		pVote->warning = true;
	}*/
	//teams have players roundrefresh

	int hasplayersstartedmix;

    if (G_players_focused > 0 && T_players_focused > 0)
		hasplayersstartedmix = 1;
	else
		hasplayersstartedmix = 0;

	if (hasplayersstarted == 0 && hasplayersstartedmix == 1)
	{
		nrcooler = 0;
		EndRound();
	}

	if (ForcedNewRound)
	{
		ForcedNewRound = false;
		EndRound();
	}

	hasplayersstarted = hasplayersstartedmix;
	//refresh ends

	///// Check game rules /////
	static int last_frags;
	static int last_time;
	
//	char text[1024];
	
	int frags_remaining = 0;
	int time_remaining = 0;

	g_VoiceGameMgr.Update(gpGlobals->frametime);

	if (resetround.value > 0)
	{
	   if (resetround.value > 1)
	   {
          team_scores[ GetTeamIndex( "Torri" ) ] = 0;
          team_scores[ GetTeamIndex( "Goa'uld" ) ] = 0;  
	   }
	   EndRound();
       resetround.value = 0;
	}

    if (KeyInPlay && (KeyTime < gpGlobals->time) && masterkey != Vector(0,0,0)) //key rules, scan and handle
	{
		CBaseEntity *pEntityd=NULL;
		CBasePlayer *pScaned=NULL;
		bool IsAble=false;
		int holders=0;

		if (GlobalBombState > 0)
			if (LastStateI[0] != GlobalBombState && GlobalBombState == 2)
				GlobalText( 0, GLTEXT_BOMB_ARMED);

		bool ILState=false;
        while ((pScaned = (CBasePlayer*)UTIL_FindEntityByClassname( pScaned, "player" )) != NULL)
		{
			if (pScaned->m_rgItems[ITEM_SECURITY]>0)
			{
                  IsAble=true;
				  holders++;
				  if (pScaned->progress > 5 && pScaned->progress < 100)
					  ILState = true;
			}
		}

		if (LastState[2] != ILState && !ILState && !(LastStateI[0] != GlobalBombState && GlobalBombState == 2))
            GlobalText( 0, GLTEXT_BOMB_STOPPED);
		if (LastState[2] != ILState && ILState)
            GlobalText( 0, GLTEXT_BOMB_ARMING);

		LastStateI[0] = GlobalBombState;
        LastState[2] = ILState;
        GlobalBombState = 0;

		if (LastState[0] != IsAble && IsAble)
			GlobalText( 0, GLTEXT_KEY_COLLECTED);

		if (Elmo)
			GlobalText( 0, GLTEXT_KEY_DROPPED);
		Elmo = false;

		LastState[0] = IsAble;
		
		if (!IsAble)
		{
        while ((pEntityd = UTIL_FindEntityByClassname( pEntityd, "item_objective" )) != NULL)
		    IsAble=true;
		}
        
		if (!IsAble && !bomby) //if there is no key in the game when a key was used before create one
		  CBaseEntity *pKey = CBaseEntity::Create( "item_objective", LastKeyPlace, Vector(0,0,0) );

		if (holders > 1) //if more than 1 player has a key strip them all and reset keys
		{
			ALERT(at_console, "GameRule: More than one player has a key!! Total %d\n", holders );
 	
	        pScaned=NULL;
			while ((pScaned = (CBasePlayer*)UTIL_FindEntityByClassname( pScaned, "player" )) != NULL)
			      pScaned->m_rgItems[ITEM_SECURITY]=0;
/*
		    pEntityd=NULL;
            while ((pEntityd = UTIL_FindEntityByClassname( pEntityd, "item_objective" )) != NULL)
                  UTIL_Remove( pEntityd );
*/
			//replace key
            CBaseEntity *pKey = CBaseEntity::Create( "item_objective", firstplace, Vector(0,0,0) );
		}
		KeyTime = gpGlobals->time + 2.0;
	}
/*
	if ( g_fGameOver )   // someone else quit the game already
	{
		CHalfLifeMultiplay::Think();
		return;
	}
*/

	// Check players for class limit
    if (classchecktime < gpGlobals->time)
	{
        UpdateClassCount();
		classchecktime = gpGlobals->time + 5.0;
	}
	// End class limit check

	if (recounttime < gpGlobals->time)
	{
		RecountTeams();
	    recounttime = gpGlobals->time + 1.0;
		for ( int im = 1; im <= gpGlobals->maxClients; im++ )
		{
		    CBaseEntity *plr = UTIL_PlayerByIndex( im );
		    if ( plr && plr->IsPlayer())
			{
                CBasePlayer *pPlxo = (CBasePlayer *)plr;
                if (pPlxo->IsAlive() && !pPlxo->IsObserver() && pPlxo->team == 0)
				{
                    pPlxo->pev->origin = Vector(4096,4096,4096);
				    pPlxo->pev->movetype = MOVETYPE_NONE;
				    UTIL_Remove(pPlxo);
				}

				if (pPlxo->IsAlive() && !pPlxo->IsObserver() && GameModeSet != 2 && pPlxo->pev->team > 0 && GameModeSet > 0)
				{
					CBaseEntity *pSpawn = NULL;
					char xsc[255];
					if (pPlxo->pev->team == 1)
						sprintf(xsc, "info_player_torri");
					else
						sprintf(xsc, "info_player_goauld");

					while ((pSpawn = UTIL_FindEntityByClassname( pSpawn, xsc )) != NULL)
						if (Endo_distance3d(pPlxo->pev->origin, pSpawn->pev->origin) < camperdist.value && (Endo_takefromlarger(pSpawn->pev->origin.z, pPlxo->pev->origin.z) < camperdist.value))
						{
							if (!pPlxo->InCampZone)
							{
								pPlxo->InCampZone = true;
								pPlxo->FirstBadTime = gpGlobals->time + (int)camptime.value;
							    pPlxo->LastBadTime = 0;
							}
							if (pPlxo->InCampZone && pPlxo->FirstBadTime < gpGlobals->time && pPlxo->LastBadTime < gpGlobals->time)
							{
								pPlxo->CampWarn(1);
								pPlxo->IsCamping = gpGlobals->time + 5.0;
								pPlxo->LastBadTime = gpGlobals->time + 3.0;
							}
						}
				}
			}
		}
	}

	float flTimeLimit = CVAR_GET_FLOAT("mp_timelimit") * 60;
	
	time_remaining = (int)(flTimeLimit ? ( flTimeLimit - gpGlobals->time ) : 0);

	if ( flTimeLimit != 0 && gpGlobals->time >= flTimeLimit )
	{
		if ((GameModeSet == 0/* || GameModeSet == 3*/) || (GameModeSet > 0/* && GameModeSet != 3*/ && endtround < gpGlobals->time && hasplayed == true))
		{
        T_tickets = G_tickets = tickets.value;
        T_tickets = G_tickets = Endo_intconstrain(0, 99, T_tickets);
		GoToIntermission();
		return;
		}
	}

	if (GameModeSet == 0/* || GameModeSet == 3*/)
	{
	float flFragLimit = fraglimit.value;
	if ( flFragLimit )
	{
		int bestfrags = 9999;
		int remain;

		// check if any team is over the frag limit
		for ( int i = 0; i < num_teams; i++ )
		{
			if ( team_scores[i] >= flFragLimit )
			{
				GoToIntermission();
				return;
			}

			remain = flFragLimit - team_scores[i];
			if ( remain < bestfrags )
			{
				bestfrags = remain;
			}
		}
		frags_remaining = bestfrags;
	}

/*	// Updates when frags change
	if ( frags_remaining != last_frags )
	{
		g_engfuncs.pfnCvar_DirectSet( &fragsleft, UTIL_VarArgs( "%i", frags_remaining ) );
	}
	last_frags = frags_remaining;*/

	BOOL Joueur=FALSE;
	
	int teamIndexListing[MAX_TEAMS];
	int teamIndexListingPhased[MAX_TEAMS];
	int hh;

	for ( hh = 0; hh<MAX_TEAMS; hh++)
		teamIndexListing[hh]=-5;
	for ( hh = 0; hh<MAX_TEAMS; hh++)
		teamIndexListingPhased[hh]=-5;

	int nbTeam=0;
	int nbTeamEnTout=0;

	for ( int i = 1; i <= gpGlobals->maxClients; i++ )
	{
		CBaseEntity *plr = UTIL_PlayerByIndex( i );
		if ( plr )
			
		
		if ( plr && IsValidTeam( plr->TeamID() ) )
		{
			CBasePlayer *pPlayer=(CBasePlayer*)plr;
			Joueur++;
		
			if ( pPlayer->IsAlive() && !pPlayer->Disabled)
			{
				BOOL trouve=FALSE;
				for ( int k = 0; k<nbTeam; k++)
				{
					if ( GetTeamIndex( pPlayer->TeamID() ) == teamIndexListing[k] )
						trouve++;
				}
				if ( !trouve )
					teamIndexListing[(++nbTeam)-1]=GetTeamIndex(pPlayer->TeamID());
			}
			BOOL trouve=FALSE;
			for ( int k = 0; k<nbTeamEnTout; k++)
			{
				if ( GetTeamIndex( pPlayer->TeamID() ) == teamIndexListingPhased[k] )
					trouve++;
			}
			if ( !trouve )
				teamIndexListingPhased[(++nbTeamEnTout)-1]=GetTeamIndex(pPlayer->TeamID());
		}
	}

	if (nbTeamEnTout <= 1 && jeuCommence)
		jeuCommence = 1;

	if (nbTeamEnTout>1)
		jeuCommence = 2;

	if ( jeuCommence == 1 && nbTeam>1)
	{
		//jeuCommence++;
		NewRound();
	}

	if ( ( jeuCommence > 1  && (nbTeam <= 1) ) || (!nbTeam && Joueur) )
	{
		if ( nbTeam )
		{
			TeamWin=teamIndexListing[0];
			RoundWin=TRUE;
		}
		if (!lancerNouvRound)
		{
			nouvRound=gpGlobals->time;
			lancerNouvRound=TRUE;
		}

	}
	else if (!ButAtteint)
		lancerNouvRound=FALSE;
		
	if ( ( gpGlobals->time >= m_roundtimestop && m_roundtime) || ( ( lancerNouvRound ) && ( ( gpGlobals->time - nouvRound) > 5.0 ) && ( gpGlobals->time - m_roundtimestop + m_roundtime > 20.0) ) )
		EndRound();
	else if ( ( lancerNouvRound ) && ( ( gpGlobals->time - nouvRound) < 5.0 ) && ( gpGlobals->time - m_roundtimestop + m_roundtime > 20.0 ) )
	{
		if ( ButAtteint == 1)
		{
			//UTIL_ShowMessageAll( "#Team_win", "#Torri" );
			team_scores[ GetTeamIndex( "Torri" ) ]++;
		}
		else if ( ButAtteint == 2 )
		{
			//UTIL_ShowMessageAll( "#Team_win", "#Goauld" );
			team_scores[ GetTeamIndex( "Goa'uld" ) ]++;
		}
		else if ( RoundWin && (TeamWin !=-5 ) )
		{
		if (!hasplayed)
		{
		if (TeamWin==0)
		{
			endtround = gpGlobals->time + 4.0;
			team_scores[ GetTeamIndex( "Torri" ) ]++;
			PlayMusic(0);
		}
		if (TeamWin==1)
		{
			endtround = gpGlobals->time + 4.0;
			team_scores[ GetTeamIndex( "Goa'uld" ) ]++;
			PlayMusic(1);
		}
		//UTIL_ShowMessageAll( "#Team_win", team_names[TeamWin] );
		hasplayed = true;
		}
		}
		else
		{
			if (!hasplayed)
			{
			//UTIL_ShowMessageAll( "#Round_draw");
    		PlayMusic(2);
			endtround = gpGlobals->time + 4.0;
			hasplayed = true;
			}
		}
	}
    }

	if (GameModeSet == 3 && next_unascheck < gpGlobals->time) // make sure theres an unas
	{
		bool renew = false;
		CBaseEntity *pUnas = NULL;
    	while ((pUnas = UTIL_FindEntityByClassname( pUnas, "player" )) != NULL)
			if (((CBasePlayer *)pUnas)->Unas || ((CBasePlayer *)pUnas)->UnasNext)
				renew = true;

		if (!renew)
		{
		int Countup=0;
		if (!UnasTeam)
			UnasTeam = RANDOM_LONG(1,2);

			pUnas = NULL;
    	    while ((pUnas = UTIL_FindEntityByClassname( pUnas, "player" )) != NULL)
				if (pUnas->pev->team == UnasTeam)
					Countup++;

		int Rand = RANDOM_LONG(1,Countup);
		Countup = 0;
		pUnas = NULL;
    	while ((pUnas = UTIL_FindEntityByClassname( pUnas, "player" )) != NULL)
		{
			((CBasePlayer *)pUnas)->UnasNext = false;
			if (pUnas->pev->team == UnasTeam)
			{
			Countup++;
			if (Countup == Rand)
				((CBasePlayer *)pUnas)->UnasNext = true;
			}
		}
		}
		next_unascheck = gpGlobals->time + 2.0;
	}

	if (GameModeSet == 4)  //Check That each team has 1 captain
	{
	   if (next_capcheck < gpGlobals->time)
	   {
		   int Tcap=0, Gcap=0;
		   CBaseEntity *pEntityX = NULL;
		   CBasePlayer *pPlayerX = NULL;

	       while ((pEntityX = UTIL_FindEntityByClassname( pEntityX, "player" )) != NULL)
		   {
			  pPlayerX = (CBasePlayer *)pEntityX;
			  if (pPlayerX->pev->team == 1 && (char *)STRING(pPlayerX->pev->netname) == lcaptain_G)
			  {
                  pPlayerX->captain = true;
                  Gcap++;
			  }
			  else if (pPlayerX->pev->team == 2 && (char *)STRING(pPlayerX->pev->netname) == lcaptain_T)
			  {
				  pPlayerX->captain = true;
                  Tcap++;
			  }
			  else
				  pPlayerX->captain = false;
		   }

		   if (Gcap != 1 && G_players > 0)
               SetCap(1);
		   if (Tcap != 1 && T_players > 0)
			   SetCap(2);

           next_capcheck = gpGlobals->time + 2.0;
	   }
	}

	if (GameModeSet == 1 || GameModeSet == 4)
	{
       m_roundtimestop = gpGlobals->time + 599;
       m_roundtime = 599;
//	   recounttime = gpGlobals->time + 599;
	   if (T_players < 1 && T_tickets < 1)
	   {
		   if (!hasplayed)
		   {
		   PlayMusic(1);
		   endtround = gpGlobals->time + 6.0;
		   team_scores[ GetTeamIndex( "Goa'uld" ) ]++;
		   //UTIL_ShowMessageAll( "#Team_win", "#Goauld" );
		   }
		   hasplayed = true;
	   }
	   if (G_players < 1 && G_tickets < 1)
	   {
		   if (!hasplayed)
		   {
		   PlayMusic(0);
		   endtround = gpGlobals->time + 6.0;
		   team_scores[ GetTeamIndex( "Torri" ) ]++;
		   //UTIL_ShowMessageAll( "#Team_win", "#Torri" );
		   }
		   hasplayed = true;
	   }
	   if (G_players < 1 && T_players < 1 && G_tickets < 1 && T_tickets < 1)
	   {
		   if (!hasplayed)
		   {
		   PlayMusic(2);
		   endtround = gpGlobals->time + 6.0;
		   //UTIL_ShowMessageAll( "#Round_draw" );
		   }
		   hasplayed = true;
	   }
	   
	   if (endtround < gpGlobals->time && hasplayed == true)
	   {
           endtround = 0;
		   onround++;
		   if (onround > roundspermap.value - 1)
		   {
    		 onround = 0;
			 T_tickets = G_tickets = tickets.value;
             T_tickets = G_tickets = Endo_intconstrain(0, 99, T_tickets);
			 GoToIntermission();
		   }
		   else
		     EndRound();
		  
		   onround = 0;
	   }
	}

	if (GameModeSet == 2)
	{
/*	   if (GapTime + 10 < gpGlobals->time)
	   {
	   if (T_tickets < T_lasty)
	   {
		   GlobalText( 2, GLTEXT_STRUCT_ALERT);
	       T_lasty = T_tickets;
		   GapTime = gpGlobals->time;
	   }
	   if (G_tickets < G_lasty)
	   {
		   GlobalText( 1, GLTEXT_STRUCT_ALERT);
		   G_lasty = G_tickets;
		   GapTime = gpGlobals->time;
	   }
	   		ALERT(at_console, "%d %d\n", G_tickets, G_lasty);
	   }*/

	   if (G_tickets == 100)
           G_lasty = 100; 
	   if (T_tickets == 100)
           T_lasty = 100; 

       m_roundtimestop = gpGlobals->time + 599;
       m_roundtime = 599;
//	   recounttime = gpGlobals->time + 599;
	   if (endtround < gpGlobals->time && hasplayed == true)
	   {
           endtround = 0;
		   onround++;
		   if (onround > roundspermap.value - 1)
		   {
    		 onround = 0;
             MESSAGE_BEGIN( MSG_ALL, gmsgGtickets );
	         WRITE_BYTE( 100 );
	         MESSAGE_END();
			 MESSAGE_BEGIN( MSG_ALL, gmsgTtickets );
	         WRITE_BYTE( 100 );
	         MESSAGE_END();
			 GoToIntermission();
		   }
		   else
		     EndRound();
		   
		   onround = 0;
	   }
	}    

	if (GameModeSet == 0/* || GameModeSet == 3 */|| GameModeSet == 2)
	{
	   if (endtround < gpGlobals->time && hasplayed == true)
	   {
           endtround = 0;
		   EndRound();
	   }
	}

		// Updates once per second
	if ( timeleft.value != last_time )
	{
		g_engfuncs.pfnCvar_DirectSet( &timeleft, UTIL_VarArgs( "%i", time_remaining ) );
	}
	last_time  = time_remaining;
	
}

//=========================================================
// ClientCommand
// the user has typed a command which is unrecognized by everything else;
// this check to see if the gamerules knows anything about the command
//=========================================================
BOOL CStargateTeamDM :: ClientCommand( CBasePlayer *pPlayer, const char *pcmd )
{
	if(g_VoiceGameMgr.ClientCommand(pPlayer, pcmd))
		return TRUE;

	if ( FStrEq( pcmd, "menuselect" ) )
	{
		if ( CMD_ARGC() < 2 )
			return TRUE;

		int slot = atoi( CMD_ARGV(1) );

		// select the item from the current menu

		return TRUE;
	}
	else if ( FStrEq (pcmd, "client" ) )
	{	
		if ( CMD_ARGC() >= 1 )
		{	
			pPlayer->clientRadio = atoi(CMD_ARGV(1));
			//ALERT( at_console, "client %d\n", pPlayer->clientRadio );
		
			return TRUE;
		}
		ALERT( at_console, "missing parameter, use clindex\n" );
		return TRUE;
	}
	else if ( FStrEq (pcmd, "radio" ) )
	{	
		if ( CMD_ARGC() >= 1 )
		{	
			CBaseEntity *pl = UTIL_PlayerByIndex( pPlayer->clientRadio );
			if (!pl)
				return TRUE;
			int msgRadio=atoi(CMD_ARGV(1));

			MESSAGE_BEGIN( MSG_ONE, gmsgRadio, NULL, pl->pev);
				WRITE_BYTE( msgRadio );
				WRITE_BYTE( ENTINDEX(pPlayer->edict()) );
			MESSAGE_END();

			
			//ALERT( at_console, "radio %d\n", msgRadio );
/*				char	text[128];
			sprintf( text, "%c%s: ", 2, STRING( pPlayer->pev->netname ) );

			MESSAGE_BEGIN( MSG_ONE, gmsgSayText, NULL, pPlayer->pev );
				WRITE_BYTE( ENTINDEX(pPlayer->edict()) );
				WRITE_STRING( text );
			MESSAGE_END();*/

			return TRUE;
		}
		return TRUE;

	}
/*	else if ( FStrEq (pcmd, "zat" ) )
	{
		pPlayer->ZatMarqueurTime = gpGlobals->time + 5.0;
		pPlayer->ZatMarqueur = true;
		return TRUE;
	}*/
/*	else if (FStrEq (pcmd, "portbuff" ))
	{
        StartPortrait( CBasePlayer *pTarget );
		return TRUE;
	}*/
/*	else if ( FStrEq (pcmd, "snakeme" ) )
	{
		pPlayer->snakehit = gpGlobals->time + 15.0;
		return TRUE;
	}*/
	else if ( FStrEq (pcmd, "customcolor" ) )
	{
		if (CMD_ARGC() > 0)
		{
            pPlayer->cust_g = atoi(CMD_ARGV(1));
		}
		return TRUE;
	}
	else if ( FStrEq (pcmd, "spook" ) )
	{
		if (pPlayer->special)
		{
		Vector ZOG = pPlayer->pev->origin;
		ZOG.z += 120;
		ZOG.x += 70;
        CBaseEntity *pNew = CBaseEntity::Create( "monster_implanted", ZOG, pPlayer->pev->angles );
		pNew->phOwner = pPlayer->edict();
		return TRUE;
		}
	}
	else if ( FStrEq (pcmd, "fakeman" ) )
	{
		if (pPlayer->special)
		{
		MESSAGE_BEGIN(MSG_ALL, gmsgAddPortrait);
			WRITE_SHORT( RANDOM_LONG(1,15) );
			WRITE_LONG( 100 );
			WRITE_SHORT( 2 );
			WRITE_SHORT( RANDOM_LONG(1,5) );
			WRITE_SHORT( RANDOM_LONG(1,10) );
			WRITE_SHORT( 0 );
			WRITE_SHORT( RANDOM_LONG(1,5) );
			WRITE_SHORT( RANDOM_LONG(1,5) );
			WRITE_STRING( "Endo-Clone" );
			WRITE_BYTE( 0 );
		MESSAGE_END();
		return TRUE;
		}
		else
			return FALSE;
	}
	else if ( FStrEq (pcmd, "spookstorm" ) )
	{
		if (pPlayer->special && CMD_ARGC() >= 1)
		{
		int count;
        CBaseEntity *pEntity = NULL;
	    while ((pEntity = UTIL_FindEntityByClassname( pEntity, "info_player_torri" )) != NULL && count < atoi(CMD_ARGV(1)))
		{
			count++;
            CBaseEntity *pNew = CBaseEntity::Create( "monster_implanted", pEntity->pev->origin, pEntity->pev->angles );
			pNew->phOwner = pPlayer->edict();
		}
		return TRUE;
		}
	}
/*	else if ( FStrEq (pcmd, "testmsg" ) )
	{
		UTIL_ShowMessageAll( "#Team_win", "super" );
		return TRUE;
	}*/
	else if ( FStrEq (pcmd, "timeleft" ) )
	{
		char sz[1024];
		if (int(timeleft.value)%60 <10)
			sprintf( sz, "%d:0%d", int(timeleft.value)/60, int(timeleft.value)%60 );
		else
			sprintf( sz, "%d:%d", int(timeleft.value)/60, int(timeleft.value)%60 );

		ClientPrint( pPlayer->pev, HUD_PRINTTALK, "%s: %s\n", "#time_left", sz );
	}
	else if ( FStrEq( pcmd, "sayitloud" ) )
	{
		ClientPrint( pPlayer->pev, HUD_PRINTTALK, UTIL_VarArgs("SteamID: %d\n", pPlayer->STEAM_ID) );
	    return TRUE;
	}
	else if ( FStrEq(pcmd, "autopick" ) )
	{
		int teamer=0;
        if (T_players_focused > G_players_focused)
            teamer = 1;
		else if (T_players_focused < G_players_focused)
			teamer = 2;

		if (T_players_focused == G_players_focused)
			teamer = RANDOM_LONG(1,2);

        pPlayer->wishteam = teamer;
		pPlayer->wishclasse = RANDOM_LONG(1,5);
        pPlayer->Disabled = false;
		return TRUE;
	}
	else if ( FStrEq( pcmd, "jointeam" ) )
	{
/*		pPlayer->Disabled = false;
		if (autobalance.value > 0)
		{
			bool G_canjoin = true, T_canjoin = true;

			if ((G_players_focused > T_players_focused) && ((G_players_focused - T_players_focused) > autobalance.value))
				G_canjoin = false;
			if ((T_players_focused > G_players_focused) && ((T_players_focused - G_players_focused) > autobalance.value))
				T_canjoin = false;

			if (((atoi(CMD_ARGV(1)) == 1) && T_canjoin) || ((atoi(CMD_ARGV(1)) == 2) && G_canjoin))
			    pPlayer->wishteam=atoi(CMD_ARGV(1));
			else
                ClientPrint( pPlayer->pev, HUD_PRINTCONSOLE, "Teams Unbalanced\n" );
		}
		else
		pPlayer->wishteam=atoi(CMD_ARGV(1));
		*/
		return TRUE;
	}
/*	else if ( FStrEq( pcmd, "votemode" ) )
	{
		//pVote->CastVoteMode((char *)STRING(pPlayer->pev->netname),atoi(CMD_ARGV(1)));
		//return TRUE;
	}*/
	else if ( FStrEq( pcmd, "mod" ) )
	{		
	/*	extern DLL_GLOBAL ULONG	g_ulModelIndexPlayer;
		pPlayer->pev->solid = SOLID_NOT;
		pPlayer->pev->model = pPlayer->pev->modelindex = 0;
		pPlayer->pev->sequence = 0;
		pPlayer->SpecialSettings[1] = 1;
		SET_MODEL(ENT(pPlayer->pev), "models/player/commander/commander.mdl");
		g_ulModelIndexPlayer = pPlayer->pev->modelindex;		
		g_engfuncs.pfnSetClientKeyValue( pPlayer->entindex(), g_engfuncs.pfnGetInfoKeyBuffer( pPlayer->edict() ), "model", "oneill");
		return TRUE;*/
	}
	else if ( FStrEq( pcmd, "showmenu" ) )
	{
	  	    pPlayer->ShowVGUIMenu(11);
		return TRUE;
	}
	else if ( FStrEq( pcmd, "showequip" ) )
	{
		if (!pPlayer->Unas)
		{
		if (weaponsel.value == 1)
	  	    pPlayer->ShowVGUIMenu(12);
		else if (weaponsel.value == 2)
	  	    pPlayer->ShowVGUIMenu(60);
		}
		return TRUE;
	}
	else if ( FStrEq( pcmd, "showmotd" ) )
	{
	  	    pPlayer->ShowVGUIMenu(10);
		return TRUE;
	}
	else if ( FStrEq( pcmd, "kill" ) )
	{
		pPlayer->CorpseToBurn = false;
		return TRUE;
	}
	else if ( FStrEq( pcmd, "classe" ) )
	{
		pPlayer->Disabled = false;
		pPlayer->wishteam = 0;
		RecountTeams();
		UpdateClassCount();

		if (round_official && atoi(CMD_ARGV(2)) > 0) //offical team change blocker
			return TRUE;

		//temp
	/*	char *xcx="";
		sprintf(xcx, "T:%d %d %d %d %d   G:%d %d %d %d %d\n", count_oniell, count_carter, count_jackson, count_tealc, count_commander, count_syslord, count_prime, count_jaffa, count_serpent, count_horus);
		ClientPrint( pPlayer->pev, HUD_PRINTCONSOLE, xcx);*/
		//temp ends

		if (atoi(CMD_ARGV(2)) > 0)
		{
		if (autobalance.value > 0)
		{
			bool G_canjoin = true, T_canjoin = true;

			if ((G_players_focused > T_players_focused) && ((G_players_focused - T_players_focused) > autobalance.value))
				G_canjoin = false;
			if ((T_players_focused > G_players_focused) && ((T_players_focused - G_players_focused) > autobalance.value))
				T_canjoin = false;

			if (((atoi(CMD_ARGV(2)) == 1) && T_canjoin) || ((atoi(CMD_ARGV(2)) == 2) && G_canjoin))
			    pPlayer->wishteam=atoi(CMD_ARGV(2));
			else
			{
				if (atoi(CMD_ARGV(2)) == 1)
					pPlayer->wishteam = 2;
				else
					pPlayer->wishteam = 1;

                ClientPrint( pPlayer->pev, HUD_PRINTCONSOLE, "Teams Unbalanced\n" );
			}
		}
		else
		pPlayer->wishteam=atoi(CMD_ARGV(2));
		}

		if (pPlayer->wishteam == 0)
		{
			if (G_players_focused > T_players_focused)
				pPlayer->wishteam = 2;
			else if (T_players_focused > G_players_focused)
				pPlayer->wishteam = 1;
			else
				pPlayer->wishteam = RANDOM_LONG(1,2);
		}

		if (CMD_ARGC() >= 1)
		{
		pPlayer->wishclasse = 0;
		pPlayer->actingclasse = pPlayer->classe;
		if (classlimitmodel.value)
			pPlayer->classe = 0;
		int wants = atoi(CMD_ARGV(1));
		int nextteam = pPlayer->wishteam;
		bool alternate=false;

		RecountTeams();
		UpdateClassCount();

		if (nextteam == 2)
		{
		    switch (wants)
			{
			case 1: 
				if (count_syslord >= max_syslord.value && max_syslord.value)
                    alternate = true;
			break;
			case 2: 
				if (count_prime >= max_anubis.value && max_anubis.value)
                    alternate = true;
			break;
			case 3: 
				if (count_jaffa >= max_jaffa.value && max_jaffa.value)
                    alternate = true;
			break;
			case 4: 
				if (count_serpent >= max_serpent.value && max_serpent.value)
                    alternate = true;
			break;
			case 5: 
				if (count_horus >= max_horus.value && max_horus.value)
                    alternate = true;
			break;
			}
		}
		else if (nextteam == 1)
		{
		    switch (wants)
			{
			case 1: 
				if (count_oniell >= max_oniell.value && max_oniell.value)
                    alternate = true;
			break;
			case 2: 
				if (count_carter >= max_carter.value && max_carter.value)
                    alternate = true;
			break;
			case 3: 
				if (count_jackson >= max_jackson.value && max_jackson.value)
                    alternate = true;
			break;
			case 4: 
				if (count_tealc >= max_tealc.value && max_tealc.value)
                    alternate = true;
			break;
			case 5: 
				if (count_commander >= max_commander.value && max_commander.value)
                    alternate = true;
			break;
			}
		}

		if ( !alternate && wants > 0 && wants < 6 ) 
		{
				//ALERT(at_console, "Good\n");
				pPlayer->wishclasse=wants;
				return TRUE;
		}
		else
			alternate = true;

		if (alternate)
		{
            if (nextteam == 2)
			{
				int Selected;
				while (pPlayer->wishclasse == 0)
				{
				Selected = RANDOM_LONG(1,5);
				if (max_syslord.value == 0 && Selected == 1)
					pPlayer->wishclasse = 1;
				if (max_anubis.value == 0 && Selected == 2)
					pPlayer->wishclasse = 2;
				if (max_jaffa.value == 0 && Selected == 3)
					pPlayer->wishclasse = 3;
				if (max_serpent.value == 0 && Selected == 4)
					pPlayer->wishclasse = 4;
				if (max_horus.value == 0 && Selected == 5)
					pPlayer->wishclasse = 5;
				}
			}
			if (nextteam == 1)
			{
				int Selected;
				while (pPlayer->wishclasse == 0)
				{
				Selected = RANDOM_LONG(1,5);
				if (max_oniell.value == 0 && Selected == 1)
					pPlayer->wishclasse = 1;
				if (max_carter.value == 0 && Selected == 2)
					pPlayer->wishclasse = 2;
				if (max_jackson.value == 0 && Selected == 3)
					pPlayer->wishclasse = 3;
				if (max_tealc.value == 0 && Selected == 4)
					pPlayer->wishclasse = 4;
				if (max_commander.value == 0 && Selected == 5)
					pPlayer->wishclasse = 5;
				}
			}
				//ALERT(at_console, "blocked\n");
		}

		}
		return TRUE;
	}
	else if ( FStrEq( pcmd, "resetptr" ) )
	{
	    pPlayer->ResetPortrait(MSG_ONE);
	}
	else if ( FStrEq( pcmd, "recount" ) )
	{
		RecountTeams();
		return TRUE;
	}
/*	else if ( FStrEq( pcmd, "oldobserver" ) )
	{
		ClearBits(pPlayer->pev->flags, FL_ONGROUND);
		TraceResult tr;
		strncpy( pPlayer->m_szTeamName, '\0' , TEAM_NAME_LENGTH );

//		RedrawPortrait( pPlayer );
	
		RecountTeams();
	    
		MESSAGE_BEGIN(MSG_ALL, gmsgReset);
	    WRITE_SHORT( pPlayer->entindex() );
	    WRITE_BYTE( 1 );
	    MESSAGE_END();
		UTIL_TraceLine( pPlayer->pev->origin, pPlayer->pev->origin + Vector( 0, 0, 128 ), ignore_monsters, pPlayer->edict(), &tr );

		pPlayer->StartObserver( tr.vecEndPos, UTIL_VecToAngles( tr.vecEndPos - pPlayer->pev->origin  ) );

		for ( int i = 1; i <= gpGlobals->maxClients; i++ )
		{
			CBaseEntity *plr = UTIL_PlayerByIndex( i );
			if ( plr && IsValidTeam( plr->TeamID() ) )
			{
				MESSAGE_BEGIN( MSG_ONE, gmsgTeamInfo, NULL, pPlayer->edict() );
					WRITE_BYTE( plr->entindex() );
					WRITE_STRING( plr->TeamID() );
				MESSAGE_END();
			}
		}

		return TRUE;
	}*/
	else if ( FStrEq( pcmd, "toggleportrait" ) )
	{
		pPlayer->TogglePortrait();
		return TRUE;
	}
	return FALSE;
}

extern int gmsgGameMode;
extern int gmsgSayText;
extern int gmsgTeamNames;
extern int gmsgScoreInfo;
extern int gmsgTicketMode;
extern int gmsgProgress;

void CStargateTeamDM :: UpdateGameMode( CBasePlayer *pPlayer )
{
	MESSAGE_BEGIN( MSG_ONE, gmsgGameMode, NULL, pPlayer->edict() );
		WRITE_BYTE( 1 );  // game mode teamplay
	MESSAGE_END();
}


const char *CStargateTeamDM::SetDefaultPlayerTeam( CBasePlayer *pPlayer )
{
	// copy out the team name from the model
	//char *mdls = g_engfuncs.pfnInfoKeyValue( g_engfuncs.pfnGetInfoKeyBuffer( pPlayer->edict() ), "model" );
	//strncpy( pPlayer->m_szTeamName, mdls, TEAM_NAME_LENGTH );
	//strncpy( pPlayer->m_szTeamName, "Torri", TEAM_NAME_LENGTH );
	RecountTeams();

	// update the current player of the team he is joining
	if ( pPlayer->m_szTeamName[0] == '\0' || !IsValidTeam( pPlayer->m_szTeamName ) || defaultteam.value )
	{
		const char *pTeamName = NULL;
		
		if ( defaultteam.value )
		{
			pTeamName = team_names[0];
		}
		else
		{
			pTeamName = TeamWithFewestPlayers();
		}
		strncpy( pPlayer->m_szTeamName, pTeamName, TEAM_NAME_LENGTH );
	}

	return pPlayer->m_szTeamName;
}


//=========================================================
// InitHUD
//=========================================================
void CStargateTeamDM::InitHUD( CBasePlayer *pPlayer )
{
	pPlayer->shallRespawn=false;
	pPlayer->classe=1;
	pPlayer->wishclasse = 0;
	pPlayer->wishteam = 0;

	int i, il;

    for ( i=0; i<5; i++)
	{
	LastStateI[i] = 0;
    LastState[i] = false;
	}
	strncpy( pPlayer->m_szTeamName, "", TEAM_NAME_LENGTH );
	CHalfLifeMultiplay::InitHUD( pPlayer );

	// Send down the team names
	MESSAGE_BEGIN( MSG_ONE, gmsgTeamNames, NULL, pPlayer->edict() );  
		WRITE_BYTE( num_teams );
		for ( i = 0; i < num_teams; i++ )
			WRITE_STRING( team_names[ i ] );
		for ( il = 0; il < 28; il++ )
		    WRITE_BYTE( 0/*costx[il]*/ );
	MESSAGE_END();
	
	int team=-2;
	
	RecountTeams();
	
	pPlayer->SetHudRoundTime( 0 , FALSE );

	// update this player with all the other players team info
	// loop through all active players and send their team info to the new client
	for ( i = 1; i <= gpGlobals->maxClients; i++ )
	{
		CBaseEntity *plr = UTIL_PlayerByIndex( i );
		if ( plr && IsValidTeam( plr->TeamID() ) )
		{
			MESSAGE_BEGIN( MSG_ONE, gmsgTeamInfo, NULL, pPlayer->edict() );
				WRITE_BYTE( plr->entindex() );
				WRITE_STRING( plr->TeamID() );
			MESSAGE_END();
		}
	}

	MESSAGE_BEGIN( MSG_ONE, gmsgScoreInfo, NULL, pPlayer->edict() );
		WRITE_BYTE( pPlayer->entindex());
		WRITE_SHORT( 0 );
		WRITE_SHORT( 0 );
				if (!pPlayer->Unas)
					WRITE_SHORT( pPlayer->classe);
				else
					WRITE_SHORT( 6 );
		WRITE_SHORT( g_pGameRules->GetTeamIndex( pPlayer->m_szTeamName ) + 1 );
		WRITE_SHORT( pPlayer->pev->deadflag );
	MESSAGE_END();

	for ( i = 1; i <= gpGlobals->maxClients; i++ )
	{
		CBaseEntity *plr = UTIL_PlayerByIndex( i );
		if ( plr && IsValidTeam( plr->TeamID() ) )
		{
			CBasePlayer *t_plr=(CBasePlayer *)plr;
			int portrait;
			char *mdls = g_engfuncs.pfnInfoKeyValue( g_engfuncs.pfnGetInfoKeyBuffer( pPlayer->edict() ), "model" );

			if ( !strcmp( mdls, "oneill" ) )
				portrait=1;
			else if ( !strcmp( mdls, "carter" ) )
				portrait=2;
			else if ( !strcmp( mdls, "jackson" ) )
				portrait=3;
			else if ( !strcmp( mdls, "tealc" ) )
				portrait=4;
			else if ( !strcmp( mdls, "commander" ) )
				portrait=5;
			else if ( !strcmp( mdls, "systemlord" ) )
				portrait=6;
			else if ( !strcmp( mdls, "anubis" ) )
				portrait=7;
			else if ( !strcmp( mdls, "goauld3" ) )
				portrait=8;
			else if ( !strcmp( mdls, "snakegoauld" ) )
				portrait=9;
			else if ( !strcmp( mdls, "horus" ) )
				portrait=10;
			else if ( !strcmp( mdls, "unas" ) )
				portrait=11;
			else
				portrait=12;
		
			pPlayer->AddHudPortrait( portrait, t_plr->pev->health, t_plr->pev->team,
				t_plr->classe, STRING(t_plr->pev->netname), MSG_ONE,
				t_plr->entindex(), NULL);
		}
	}
		
/*
	CBaseEntity *pEntity = NULL;
	while ((pEntity = UTIL_FindEntityByClassname( pEntity, "env_particule" )) != NULL)
		pEntity->SendValueTo( pPlayer );
	pEntity = NULL;
	while ((pEntity = UTIL_FindEntityByClassname( pEntity, "env_rain" )) != NULL)
		pEntity->SendValueTo( pPlayer );
	pEntity = NULL;
	while ((pEntity = UTIL_FindEntityByClassname( pEntity, "env_fountain" )) != NULL)
		pEntity->SendValueTo( pPlayer );
	pEntity = NULL;
	while ((pEntity = UTIL_FindEntityByClassname( pEntity, "env_lensflare" )) != NULL)
		pEntity->SendValueTo( pPlayer );
*/
pPlayer->StartDeathCam();

if (T_players_focused + G_players_focused < 1)
       EndRound();

pPlayer->introdo = gpGlobals->time + 3.0;
m_SendPL = true;
}


void CStargateTeamDM::ChangePlayerTeam( CBasePlayer *pPlayer, const char *pTeamName, BOOL bKill, BOOL bGib )
{
	char *TeamStore = pPlayer->m_szTeamName;

	int damageFlags = DMG_GENERIC;
	int clientIndex = pPlayer->entindex();

	if ( !bGib )
	{
		damageFlags |= DMG_NEVERGIB;
	}
	else
	{
		damageFlags |= DMG_ALWAYSGIB;
	}

	if ( bKill )
	{
		// kill the player,  remove a death,  and let them start on the new team
		m_DisableDeathMessages = TRUE;
		m_DisableDeathPenalty = TRUE;

		entvars_t *pevWorld = VARS( INDEXENT(0) );
		pPlayer->TakeDamage( pevWorld, pevWorld, 900, damageFlags );

		m_DisableDeathMessages = FALSE;
		m_DisableDeathPenalty = FALSE;
	}

	// copy out the team name from the model
	strncpy( pPlayer->m_szTeamName, pTeamName, TEAM_NAME_LENGTH );

	//g_engfuncs.pfnSetClientKeyValue( clientIndex, g_engfuncs.pfnGetInfoKeyBuffer( pPlayer->edict() ), "model", pPlayer->m_szTeamName );
	//g_engfuncs.pfnSetClientKeyValue( clientIndex, g_engfuncs.pfnGetInfoKeyBuffer( pPlayer->edict() ), "team", pPlayer->m_szTeamName );

	// notify everyone's HUD of the team change
	MESSAGE_BEGIN( MSG_ALL, gmsgTeamInfo );
		WRITE_BYTE( clientIndex );
		WRITE_STRING( pPlayer->m_szTeamName );
	MESSAGE_END();

	MESSAGE_BEGIN( MSG_ALL, gmsgScoreInfo );
		WRITE_BYTE( clientIndex );
		WRITE_SHORT( pPlayer->pev->frags );
		WRITE_SHORT( pPlayer->m_iDeaths );
				if (!pPlayer->Unas)
					WRITE_SHORT( pPlayer->classe);
				else
					WRITE_SHORT( 6 );
		WRITE_SHORT( g_pGameRules->GetTeamIndex( pPlayer->m_szTeamName ) + 1 );
		WRITE_SHORT( pPlayer->pev->deadflag );
	MESSAGE_END();

	if ( !jeuCommence )
	{
		jeuCommence = 1;
		NewRound();
	}

	RecountTeams();
	if (!pPlayer->IsObserver())
		pPlayer->CuePortraitFresh = true;
}

void CStargateTeamDM::AddPortrait( CBasePlayer *pPlayer )
{
	if (pPlayer->Disabled)
		return;

	int portrait;

	char *mdls = g_engfuncs.pfnInfoKeyValue( g_engfuncs.pfnGetInfoKeyBuffer( pPlayer->edict() ), "model" );

	if ( !strcmp( mdls, "oneill" ) )
		portrait=1;
	else if ( !strcmp( mdls, "carter" ) )
		portrait=2;
	else if ( !strcmp( mdls, "jackson" ) )
		portrait=3;
	else if ( !strcmp( mdls, "tealc" ) )
		portrait=4;
	else if ( !strcmp( mdls, "commander" ) )
		portrait=5;
	else if ( !strcmp( mdls, "systemlord" ) )
		portrait=6;
	else if ( !strcmp( mdls, "anubis" ) )
		portrait=7;
	else if ( !strcmp( mdls, "goauld3" ) )
		portrait=8;
	else if ( !strcmp( mdls, "snakegoauld" ) )
		portrait=9;
	else if ( !strcmp( mdls, "horus" ) )
		portrait=10;
	else if ( !strcmp( mdls, "unas" ) )
		portrait=11;
	else
		portrait=12;

	if (!pPlayer->IsObserver())
		pPlayer->CuePortraitFresh = true;

	pPlayer->AddHudPortrait( portrait, pPlayer->pev->health, pPlayer->pev->team,
		pPlayer->classe, STRING(pPlayer->pev->netname), MSG_ALL,
		pPlayer->entindex(), NULL);
}

void CStargateTeamDM::StartPortrait( CBasePlayer *pTarget )
{
	if (pTarget->Disabled)
		return;
	
	for ( int inm = 1; inm <= gpGlobals->maxClients; inm++ )
	{
		CBasePlayer *pPlayer = (CBasePlayer *)UTIL_PlayerByIndex( inm );

		if ( pPlayer )
		{
	    int portrait;

	    char *mdls = g_engfuncs.pfnInfoKeyValue( g_engfuncs.pfnGetInfoKeyBuffer( pPlayer->edict() ), "model" );
 
	    if ( !strcmp( mdls, "oneill" ) )
		    portrait=1;
	    else if ( !strcmp( mdls, "carter" ) )
		    portrait=2;
	    else if ( !strcmp( mdls, "jackson" ) )
		    portrait=3;
	    else if ( !strcmp( mdls, "tealc" ) )
		    portrait=4;
      	else if ( !strcmp( mdls, "commander" ) )
    		portrait=5;
    	else if ( !strcmp( mdls, "systemlord" ) )
    		portrait=6;
    	else if ( !strcmp( mdls, "anubis" ) )
    		portrait=7;
		else if ( !strcmp( mdls, "goauld3" ) )
			portrait=8;
		else if ( !strcmp( mdls, "snakegoauld" ) )
			portrait=9;
		else if ( !strcmp( mdls, "horus" ) )
			portrait=10;
		else if ( !strcmp( mdls, "unas" ) )
			portrait=11;
		else
			portrait=12;
	
		pPlayer->CuePortraitFresh = true;
		pPlayer->AddHudPortrait( portrait, pPlayer->pev->health, pPlayer->pev->team,
			pPlayer->classe, STRING(pPlayer->pev->netname), MSG_ONE,
			pPlayer->entindex(), pTarget);
		}
	}
}

void CStargateTeamDM::RedrawPortrait( CBasePlayer *pPlayer )
{
	if (pPlayer->Disabled)
		return;

	int portrait;

	char *mdls = g_engfuncs.pfnInfoKeyValue( g_engfuncs.pfnGetInfoKeyBuffer( pPlayer->edict() ), "model" );

	if ( !strcmp( mdls, "oneill" ) )
		portrait=1;
	else if ( !strcmp( mdls, "carter" ) )
		portrait=2;
	else if ( !strcmp( mdls, "jackson" ) )
		portrait=3;
	else if ( !strcmp( mdls, "tealc" ) )
		portrait=4;
	else if ( !strcmp( mdls, "commander" ) )
		portrait=5;
	else if ( !strcmp( mdls, "systemlord" ) )
		portrait=6;
	else if ( !strcmp( mdls, "anubis" ) )
		portrait=7;
	else if ( !strcmp( mdls, "goauld3" ) )
		portrait=8;
	else if ( !strcmp( mdls, "snakegoauld" ) )
		portrait=9;
	else if ( !strcmp( mdls, "horus" ) )
		portrait=10;
	else if ( !strcmp( mdls, "unas" ) )
		portrait=11;
	else
		portrait=12;


	pPlayer->AddHudPortrait( portrait, pPlayer->pev->health, pPlayer->pev->team,
		pPlayer->classe, STRING(pPlayer->pev->netname), MSG_ALL,
		pPlayer->entindex(), NULL);
}

//=========================================================
// ClientUserInfoChanged
//=========================================================
void CStargateTeamDM::ClientUserInfoChanged( CBasePlayer *pPlayer, char *infobuffer )
{
	//char *mdls = g_engfuncs.pfnInfoKeyValue( g_engfuncs.pfnGetInfoKeyBuffer( pPlayer->edict() ), "model" );
	if (pPlayer->IsObserver())
		pPlayer->pev->team = 0;

	if (pPlayer->SpecialSettings[1] != 1 && !pPlayer->Unas)
	{
	if (!strncmp(pPlayer->m_szTeamName,"Goa\'uld",7 ) )
	{
		pPlayer->pev->team = 1;
		switch (pPlayer->classe)
		{
		case 1:
			g_engfuncs.pfnSetClientKeyValue( pPlayer->entindex(), g_engfuncs.pfnGetInfoKeyBuffer( pPlayer->edict() ), "model", "systemlord"); 
			break;
		case 2:
			g_engfuncs.pfnSetClientKeyValue( pPlayer->entindex(), g_engfuncs.pfnGetInfoKeyBuffer( pPlayer->edict() ), "model", "anubis"); 
			break;
		case 3:
			g_engfuncs.pfnSetClientKeyValue( pPlayer->entindex(), g_engfuncs.pfnGetInfoKeyBuffer( pPlayer->edict() ), "model", "goauld3"); 
			break;
		case 4:
			g_engfuncs.pfnSetClientKeyValue( pPlayer->entindex(), g_engfuncs.pfnGetInfoKeyBuffer( pPlayer->edict() ), "model", "snakegoauld"); 
			break;
		case 5:
			g_engfuncs.pfnSetClientKeyValue( pPlayer->entindex(), g_engfuncs.pfnGetInfoKeyBuffer( pPlayer->edict() ), "model", "horus"); 
			break;
		}
 	}
	else if (!strncmp(pPlayer->m_szTeamName,"Torri",5) )
	{
		pPlayer->pev->team = 2;
		switch (pPlayer->classe)
		{
		case 1:
			g_engfuncs.pfnSetClientKeyValue( pPlayer->entindex(), g_engfuncs.pfnGetInfoKeyBuffer( pPlayer->edict() ), "model", "oneill"); 
			break;
		case 2:
			g_engfuncs.pfnSetClientKeyValue( pPlayer->entindex(), g_engfuncs.pfnGetInfoKeyBuffer( pPlayer->edict() ), "model", "carter"); 
			break;
		case 3:
			g_engfuncs.pfnSetClientKeyValue( pPlayer->entindex(), g_engfuncs.pfnGetInfoKeyBuffer( pPlayer->edict() ), "model", "jackson"); 
			break;
		case 4:
			g_engfuncs.pfnSetClientKeyValue( pPlayer->entindex(), g_engfuncs.pfnGetInfoKeyBuffer( pPlayer->edict() ), "model", "tealc"); 
			break;
		case 5:
			g_engfuncs.pfnSetClientKeyValue( pPlayer->entindex(), g_engfuncs.pfnGetInfoKeyBuffer( pPlayer->edict() ), "model", "commander"); 
			break;
		}
	}
	}

	if (pPlayer->Unas && pPlayer->SpecialSettings[1] != 1)
		g_engfuncs.pfnSetClientKeyValue( pPlayer->entindex(), g_engfuncs.pfnGetInfoKeyBuffer( pPlayer->edict() ), "model", "unas");

	pPlayer->SendAboutMe( pPlayer->pev->team,STRING(pPlayer->pev->netname), pPlayer->entindex() );
	RecountTeams();
	if (!pPlayer->IsObserver())
		pPlayer->CuePortraitFresh = true;

	RedrawPortrait( pPlayer );
}

void CStargateTeamDM::ClientDisconnected( edict_t *pClient )
{
	RecountTeams();

	for ( int i = 1; i <= gpGlobals->maxClients; i++ )
	{
		CBaseEntity *plr = UTIL_PlayerByIndex( i );
		if ( plr && IsValidTeam( plr->TeamID() ) )
		{
			CBasePlayer *t_plr=(CBasePlayer *)plr;
	        //RedrawPortrait( t_plr );
			if (t_plr != ( (CBasePlayer *)CBaseEntity::Instance( pClient ) ))
			{
			MESSAGE_BEGIN(MSG_ONE, gmsgReset, NULL, t_plr->pev);
	        WRITE_SHORT( ( (CBasePlayer *)CBaseEntity::Instance( pClient ) )->entindex() );
	        WRITE_BYTE( 1 );
	        MESSAGE_END();
			}
		}
	}
	CBasePlayer *pOther = ( (CBasePlayer *)CBaseEntity::Instance( pClient ) );

    pOther->lastteam = pOther->team;
    pOther->team = 0;
    pOther->pev->team = 0;
    pOther->Disabled = true;
	pOther->pev->origin = Vector(4096,4096,4096);
	pOther->PrefMode = 0;
    
	CHalfLifeMultiplay::ClientDisconnected( pClient );
}

extern int gmsgDeathMsg;

//=========================================================
// Deathnotice. 
//=========================================================
void CStargateTeamDM::DeathNotice( CBasePlayer *pVictim, entvars_t *pKiller, entvars_t *pevInflictor )
{
/*	if ( pVictim->m_szNextTeam==1 )
		strncpy( pVictim->m_szTeamName, "Torri", TEAM_NAME_LENGTH );
	else if ( pVictim->m_szNextTeam==2 )
		strncpy( pVictim->m_szTeamName, "Goa\'uld", TEAM_NAME_LENGTH );
	if ( pVictim->m_szNextTeam )
		pVictim->team=pVictim->m_szNextTeam;
	pVictim->m_szNextTeam=0;
	
	ChangePlayerTeam(pVictim, pVictim->m_szTeamName, FALSE, FALSE);*/


	if ( m_DisableDeathMessages )
		return;
	
	if ( pVictim && pKiller && pKiller->flags & FL_CLIENT )
	{
		CBasePlayer *pk = (CBasePlayer*) CBaseEntity::Instance( pKiller );

		if ( pk )
		{
			if ( (pk != pVictim) && (PlayerRelationship( pVictim, pk ) == GR_TEAMMATE) )
			{
				MESSAGE_BEGIN( MSG_ALL, gmsgDeathMsg );
					WRITE_BYTE( ENTINDEX(ENT(pKiller)) );		// the killer
					WRITE_BYTE( ENTINDEX(pVictim->edict()) );	// the victim
					WRITE_STRING( "teammate" );		// flag this as a teammate kill
				MESSAGE_END();
				return;
			}
		}
	}
	if ( !FPlayerCanRespawn( pVictim) )
		pVictim->SetHudRoundTime( m_roundtimestop - gpGlobals->time , TRUE + 1 );

	CHalfLifeMultiplay::DeathNotice( pVictim, pKiller, pevInflictor );
}

//=========================================================
//=========================================================
void CStargateTeamDM :: PlayerKilled( CBasePlayer *pVictim, entvars_t *pKiller, entvars_t *pInflictor )
{
	Penalty(pVictim, pKiller);
	
	if (pKiller)
	{
	CBasePlayer *pPlayer = (CBasePlayer *)CBaseEntity::Instance( pKiller );
	if (pPlayer != pVictim && pPlayer->pev->team != pVictim->pev->team)
	{
	    pPlayer->Weapon_Points += killpoints.value;
	    pVictim->Weapon_Points += vicpoints.value;
	}

	if (pVictim->homecount > gpGlobals->time && crazymode.value > 0) //skull for spawn camper
	{
	    if (pPlayer && pPlayer != pVictim && pPlayer->pev->team != pVictim->pev->team)
		{		
		pPlayer->campcount = gpGlobals->time + 10.0;
		Vector Place;
		Place.x = pPlayer->pev->origin.x + RANDOM_LONG(0,1000) - 500;
		Place.y = pPlayer->pev->origin.y + RANDOM_LONG(0,1000) - 500;
		Place.z = pPlayer->pev->origin.z + RANDOM_LONG(0,1000) - 500;
		CBaseEntity *pSqueaky = CBaseEntity::Create( "monster_skull", Place, pPlayer->pev->v_angle );
		if (pSqueaky)
		{
		    pSqueaky->pKillThis = (CBaseEntity *)pPlayer;
		    pSqueaky->pev->takedamage = DAMAGE_NO;
		}
		}
	}

	}

	CBaseEntity	*pEntity = NULL;	
	while ((pEntity = UTIL_FindEntityByClassname( pEntity, "monster_skull" )) != NULL)
		if (pEntity->pKillThis == (CBaseEntity *)pVictim)
		    UTIL_Remove( pEntity );
	
	if (crazymode.value == 2)
	{
			CBaseEntity *pSqueaky=NULL;
			for (int xyz=0; xyz < 3; xyz++)
			     pSqueaky = CBaseEntity::Create( "monster_skull", pVictim->pev->origin, Vector(0,0,0) );
	}

	if (GameModeSet == 1 || GameModeSet == 4 || GameModeSet == 3)
	{
		if (pVictim->pev->team == 1 && G_tickets > 0)
              G_tickets--;
		if (pVictim->pev->team == 2 && T_tickets > 0)
              T_tickets--;

	MESSAGE_BEGIN( MSG_ALL, gmsgGtickets );
		WRITE_BYTE( G_tickets );
	MESSAGE_END();
	MESSAGE_BEGIN( MSG_ALL, gmsgTtickets );
		WRITE_BYTE( T_tickets );
	MESSAGE_END();	
	}
	if ( !m_DisableDeathPenalty )
	{
		CHalfLifeMultiplay::PlayerKilled( pVictim, pKiller, pInflictor );
		RedrawPortrait( pVictim );
		RecountTeams();
	}
	pVictim->HasSpawned = true;

	if (tourny.value && round_official) //Award Check
	{
		int Award=0;
		if (pVictim->BodyCount > 4)
			Award = 1;
		if (pVictim->BodyCount > 9)
			Award = 2;
		if (pVictim->BodyCount > 14)
			Award = 3;
		if (pVictim->BodyCount > 19)
			Award = 4;

		if (Award > pVictim->Rank_Index[0])
		{
			pVictim->Rank_Index[0] = Award;
//			pVictim->SendGlobalTextIndex(GLTEXT_TOURN_AWARD);
			pVictim->BodyCount = 0;
		}
	}
}

extern int gmsgArmor;
//=========================================================
// PlayerSpawn - BIG
//=========================================================
void CStargateTeamDM::PlayerSpawn( CBasePlayer *pPlayer )
{
	pPlayer->STEAM_ID = GETPLAYERSTEAMID(pPlayer->edict());
	pPlayer->shallRespawn=false;
	pPlayer->m_iHideHUD &= ~(HIDEHUD_WEAPONS | HIDEHUD_FLASHLIGHT | HIDEHUD_HEALTH);
	pPlayer->StopObserver( );
	CHalfLifeMultiplay::PlayerSpawn( pPlayer );

	if (GameModeSet != 3) //if not unas mode NO UNAS!
		pPlayer->Unas = pPlayer->UnasNext = false;

	pPlayer->fakedeath = false;

	if (!strncmp(pPlayer->m_szTeamName,"Goa\'uld",7 ) )
	{
		pPlayer->pev->team = 1;
        pPlayer->HasSnake = 0;
		if (!pPlayer->superman)
		switch (pPlayer->classe)
		{
		case 1:
			g_engfuncs.pfnSetClientKeyValue( pPlayer->entindex(), g_engfuncs.pfnGetInfoKeyBuffer( pPlayer->edict() ), "model", "systemlord"); 
			pPlayer->pev->maxspeed = 250;
			pPlayer->pev->armorvalue = pPlayer->maxarmor = 35;
            pPlayer->HasSnake = 1;
			break;
		case 2:
			g_engfuncs.pfnSetClientKeyValue( pPlayer->entindex(), g_engfuncs.pfnGetInfoKeyBuffer( pPlayer->edict() ), "model", "anubis"); 
			pPlayer->pev->maxspeed = 250;
			pPlayer->pev->armorvalue = pPlayer->maxarmor = 80;
            pPlayer->HasSnake = 1;
			break;
		case 3:
			g_engfuncs.pfnSetClientKeyValue( pPlayer->entindex(), g_engfuncs.pfnGetInfoKeyBuffer( pPlayer->edict() ), "model", "goauld3"); 
			pPlayer->pev->maxspeed = 325;
			pPlayer->pev->armorvalue = pPlayer->maxarmor = 40;
            pPlayer->HasSnake = 1;
			break;
		case 4:
			g_engfuncs.pfnSetClientKeyValue( pPlayer->entindex(), g_engfuncs.pfnGetInfoKeyBuffer( pPlayer->edict() ), "model", "snakegoauld"); 
			pPlayer->pev->maxspeed = 275;
			pPlayer->pev->armorvalue = pPlayer->maxarmor = 80;
            pPlayer->HasSnake = 1;
			break;
		case 5:
			g_engfuncs.pfnSetClientKeyValue( pPlayer->entindex(), g_engfuncs.pfnGetInfoKeyBuffer( pPlayer->edict() ), "model", "horus"); 
			pPlayer->pev->maxspeed = 325;
			pPlayer->pev->armorvalue = pPlayer->maxarmor = 30;
            pPlayer->HasSnake = 1;
			break;
		}

     /*   if (GameModeSet == 3)
           pPlayer->Weapon_Points = 200;*/
	}
	else if (!strncmp(pPlayer->m_szTeamName,"Torri",5) )
	{
		pPlayer->pev->team = 2;
        pPlayer->HasSnake = 0;
		if (!pPlayer->superman)
		switch (pPlayer->classe)
		{
		case 1:
			g_engfuncs.pfnSetClientKeyValue( pPlayer->entindex(), g_engfuncs.pfnGetInfoKeyBuffer( pPlayer->edict() ), "model", "oneill"); 
			pPlayer->pev->maxspeed = 250;
			pPlayer->pev->armorvalue = pPlayer->maxarmor = 70;
			break;
		case 2:
			g_engfuncs.pfnSetClientKeyValue( pPlayer->entindex(), g_engfuncs.pfnGetInfoKeyBuffer( pPlayer->edict() ), "model", "carter"); 
			pPlayer->pev->maxspeed = 275;
			pPlayer->pev->armorvalue = pPlayer->maxarmor = 40;
			break;
		case 3:
			g_engfuncs.pfnSetClientKeyValue( pPlayer->entindex(), g_engfuncs.pfnGetInfoKeyBuffer( pPlayer->edict() ), "model", "jackson"); 
			pPlayer->pev->maxspeed = 225;
			pPlayer->pev->armorvalue = pPlayer->maxarmor = 70;
			break;
		case 4:
			g_engfuncs.pfnSetClientKeyValue( pPlayer->entindex(), g_engfuncs.pfnGetInfoKeyBuffer( pPlayer->edict() ), "model", "tealc"); 
			pPlayer->pev->maxspeed = 275;
			pPlayer->pev->armorvalue = pPlayer->maxarmor = 25;
            pPlayer->HasSnake = 1;
			break;
		case 5:
			g_engfuncs.pfnSetClientKeyValue( pPlayer->entindex(), g_engfuncs.pfnGetInfoKeyBuffer( pPlayer->edict() ), "model", "commander"); 
			pPlayer->pev->maxspeed = 250;
			pPlayer->pev->armorvalue = pPlayer->maxarmor = 40;
			break;
		}
/*
        if (GameModeSet == 3)
           pPlayer->Weapon_Points = 200;*/
	}

	//weapon system start
    for (int u=0; u<28; u++)
		 pPlayer->WeaponAllow[u] = 1;

	SetWeaponAllow( pPlayer );

	if (pPlayer->lastclasse != pPlayer->classe || pPlayer->lastteamer != pPlayer->pev->team)
	{
		MESSAGE_BEGIN( MSG_ONE, gmsgProgress, NULL, pPlayer->pev);
		WRITE_BYTE( 0 );
		WRITE_BYTE( pPlayer->Weapon_Points );
		for (int u=0; u<28; u++)
		     WRITE_BYTE( pPlayer->WeaponAllow[u] );
		WRITE_BYTE( 1 );
	    MESSAGE_END();

		pPlayer->pickdone = false;
        for (int uui=0; uui<28; uui++)
             pPlayer->WeaponPicked[uui] = 0;
	}

	bool hasthing=false;
	pPlayer->HasTaken = false;
	pPlayer->invis_func = 0;

	if (pPlayer->IsAlive() && !pPlayer->IsObserver() && !pPlayer->Unas)
	{
    for (int pop=0; pop<28; pop++)
	{
        if (pPlayer->WeaponPicked[pop] == 1)
		{
		    pPlayer->HasTaken = true;
			hasthing = true;
			if (pop == 17 || pop == 18)
			{
				if (pPlayer->invis_func == 0 && pop == 17)
					pPlayer->invis_func = 1;
				if (pPlayer->invis_func == 1 && pop == 18)
					pPlayer->invis_func = 3;
				if (pPlayer->invis_func == 0 && pop == 18)
					pPlayer->invis_func = 2;
				if (pPlayer->invis_func == 2 && pop == 17)
					pPlayer->invis_func = 3;
			}
			else
            pPlayer->GiveNamedItem( WPLIST[pop] );
/*
			if (pop == 14 || pop == 16)
				pPlayer->GiveNamedItem( WPLIST[pop] );*/
		}
	}

	if (pPlayer->invis_func != 0 && !(pPlayer->pev->weapons & (1<<WEAPON_INVIS)))
        pPlayer->GiveNamedItem( WPLIST[17] );
				
	if ((pPlayer->pev->team-1))
	   pPlayer->GiveNamedItem( "weapon_couteau" );
	else
       pPlayer->GiveNamedItem( "weapon_coujaf" );
	}
	
	MESSAGE_BEGIN( MSG_ONE, gmsgArmor, NULL, pPlayer->pev);
		 WRITE_BYTE( 0 );
		 WRITE_BYTE( 0 );
		 WRITE_BYTE( 4 );
		 WRITE_BYTE( 0 );
	MESSAGE_END();

	if (pPlayer->Unas)
	{
		g_engfuncs.pfnSetClientKeyValue( pPlayer->entindex(), g_engfuncs.pfnGetInfoKeyBuffer( pPlayer->edict() ), "model", "unas");
		pPlayer->pev->maxspeed = 430;
		pPlayer->pev->armorvalue = pPlayer->maxarmor = 180;//180
        pPlayer->Weapon_Points = 0;
        pPlayer->HasSnake = 1;
		pPlayer->GiveNamedItem( "weapon_coujaf" );
		pPlayer->GiveNamedItem( "weapon_lance" );
		pPlayer->GiveNamedItem( "weapon_zat" );

		MESSAGE_BEGIN( MSG_ONE, gmsgArmor, NULL, pPlayer->pev);
		 WRITE_BYTE( 0 );
		 WRITE_BYTE( 0 );
		 WRITE_BYTE( 5 );
		 WRITE_BYTE( 0 );
		MESSAGE_END();
	}

	if ( FBitSet(pPlayer->pev->flags, FL_DUCKING) ) 
		UTIL_SetSize(pPlayer->pev, VEC_DUCK_HULL_MIN, VEC_DUCK_HULL_MAX);
	else
		UTIL_SetSize(pPlayer->pev, VEC_HULL_MIN, VEC_HULL_MAX);
	pPlayer->pev->view_ofs = VEC_VIEW;

/*	if (pPlayer->Unas)
		pPlayer->pev->view_ofs = VEC_VIEW_UNAS;*/

	pPlayer->lastclasse = pPlayer->classe;
	pPlayer->lastteamer = pPlayer->pev->team;
    //weapon system end

	if (pPlayer->captain)
	{
		pPlayer->pev->maxspeed = 400;
		pPlayer->pev->armorvalue = 100;

		pPlayer->pev->renderfx = kRenderFxGlowShell; 
        pPlayer->pev->renderamt = 2; 
        pPlayer->pev->rendercolor.x = 255; //r 
        pPlayer->pev->rendercolor.y = 0; //g 
        pPlayer->pev->rendercolor.z = 0; //b 
	}

/*	if (GameModeSet == 3)
        pPlayer->pev->armorvalue = 0;*/

	int clientIndex = pPlayer->entindex();
	
	//setup for submodels
	if (pPlayer->pev->team == 1)
    	pPlayer->submodel=0;
	else if (pPlayer->pev->team == 2)
    	pPlayer->submodel=1;
    else
    	pPlayer->submodel=2;
    //End

	pPlayer->ChangeSubmodel();

    if (pPlayer->IsAlive())
	{
	    pPlayer->StopObserver( );
	}

    if (!pPlayer->IsObserver())    
	{
    	pPlayer->pev->renderamt = 255;
		pPlayer->pev->renderfx = kRenderFxNone; 
		pPlayer->pev->rendermode = kRenderNormal;
		pPlayer->hasplayed = true;
	}

	if (pPlayer->IsObserver())
		pPlayer->pev->team = 0;

	int ticketcounter=0;
	if (GameModeSet > 0/* && GameModeSet != 3*/)
		ticketcounter = 1;

	MESSAGE_BEGIN( MSG_ONE, gmsgTicketMode, NULL, pPlayer->pev );
		WRITE_BYTE( ticketcounter );
	MESSAGE_END();

	MESSAGE_BEGIN( MSG_ALL, gmsgScoreInfo );
		WRITE_BYTE( clientIndex );
		WRITE_SHORT( pPlayer->pev->frags );
		WRITE_SHORT( pPlayer->m_iDeaths );
				if (!pPlayer->Unas)
					WRITE_SHORT( pPlayer->classe);
				else
					WRITE_SHORT( 6 );
		WRITE_SHORT( g_pGameRules->GetTeamIndex( pPlayer->m_szTeamName ) + 1 );
		WRITE_SHORT( 0 );
	MESSAGE_END();

	MESSAGE_BEGIN( MSG_ONE, gmsgArmor, NULL, pPlayer->pev);
		WRITE_BYTE( (int)((pPlayer->pev->armorvalue * 100) / pPlayer->maxarmor) );
		WRITE_BYTE( (int)superguns.value );
		WRITE_BYTE( 0 );
		WRITE_BYTE( 0 );
	MESSAGE_END();
	
	pPlayer->SendAboutMe( pPlayer->pev->team,STRING(pPlayer->pev->netname), pPlayer->entindex() );
	
	RecountTeams();

	if (!hasthing && !pPlayer->Unas)
	{
		if (weaponsel.value == 1)
	  	    pPlayer->ShowVGUIMenu(12);
		else if (weaponsel.value == 2)
	  	    pPlayer->ShowVGUIMenu(60);
	}
    pPlayer->given = false;
	AddPortrait( pPlayer );
	if (pPlayer->IsAlive() && !pPlayer->IsObserver())
	    StartPortrait( pPlayer );
}

void CStargateTeamDM::PlayerThink( CBasePlayer *pPlayer )
{
	CHalfLifeMultiplay::PlayerThink( pPlayer );

    if (g_fGameOver)
		return;

	if (pPlayer->ParticlesSent < 5 && pPlayer->m_particle < gpGlobals->time) //optimization for net traffic
	{
	switch (pPlayer->ParticlesSent)
	{
	case 1:
	    if ((pPlayer->pParticle = UTIL_FindEntityByClassname( pPlayer->pParticle, "env_particule" )) != NULL)
		   pPlayer->pParticle->SendValueTo( pPlayer );    
		break;
	case 2:
	    if ((pPlayer->pParticle = UTIL_FindEntityByClassname( pPlayer->pParticle, "env_rain" )) != NULL)
		   pPlayer->pParticle->SendValueTo( pPlayer );    
		break;
	case 3:
	    if ((pPlayer->pParticle = UTIL_FindEntityByClassname( pPlayer->pParticle, "env_fountain" )) != NULL)
		   pPlayer->pParticle->SendValueTo( pPlayer );    
		break;
	case 4:
	    if ((pPlayer->pParticle = UTIL_FindEntityByClassname( pPlayer->pParticle, "env_lensflare" )) != NULL)
		   pPlayer->pParticle->SendValueTo( pPlayer );    
		break;
	}
	if (pPlayer->pParticle == NULL)
        pPlayer->ParticlesSent++;

    particlelat.value = Endo_intconstrain(1, 10, particlelat.value);
	pPlayer->m_particle = gpGlobals->time + (particlelat.value/10);
	}

	if (roundstarttime + 1.0 == gpGlobals->time)
		pPlayer->CuePortraitFresh = true;

/*  if (pPlayer->campcount < gpGlobals->time)
	{
        if (GameModeSet < 2)
		{
			pPlayer->campcount = gpGlobals->time + 10.0;
			Vector Place;
			Place.x = pPlayer->pev->origin.x + RANDOM_LONG(0,1000) - 500;
			Place.y = pPlayer->pev->origin.y + RANDOM_LONG(0,1000) - 500;
			Place.z = pPlayer->pev->origin.z + RANDOM_LONG(0,1000) - 500;
			CBaseEntity *pSqueak = (CBaseEntity *)CBaseEntity::Create( "monster_skull", Place, pPlayer->pev->v_angle );
			pSqueak->pKillThis = (CBaseEntity *)pPlayer;
			pSqueak->pev->takedamage = DAMAGE_NO;
		}
	}*/
	if (pPlayer->captain && !pPlayer->given)
	{
		if (!(pPlayer->pev->weapons & (1<<WEAPON_BIGLANCE)) && pPlayer->pev->team == 1)
		{
	        pPlayer->GiveNamedItem( "weapon_glstaff" );
			pPlayer->given = true;
		}
		else if (!(pPlayer->pev->weapons & (1<<WEAPON_USAS)) && pPlayer->pev->team == 2)
		{
            pPlayer->GiveNamedItem( "weapon_usas" );
			pPlayer->given = true;
		}
	}

	//allow late weapon change for first 15 seconds if they havent got anything important
	if (pPlayer->pickdone && !(pPlayer->pev->weapons & (1<<WEAPON_TRIPMINE)) && !(pPlayer->pev->weapons & (1<<WEAPON_TACGUN)) && (gpGlobals->time < pPlayer->spawnedtime + 15.0 || !pPlayer->HasTaken))
		GiveFromMenu( pPlayer );

	if ( !pPlayer->IsAlive() && !pPlayer->IsObserver() && pPlayer->pev->deadflag == DEAD_DEAD )
	    pPlayer->StartDeathCam();

	if ( pPlayer->introdo && pPlayer->introdo < gpGlobals->time)
	{
		pPlayer->ShowVGUIMenu(10);
        pPlayer->introdo = NULL;
	}

	if (pPlayer->HasSpawned && (GameModeSet == 0/* || GameModeSet == 3*/) && pPlayer->IsAlive())
	{
		pPlayer->TakeDamage( pPlayer->pev, pPlayer->pev, 5000, DMG_CRUSH );
	}

	if (pPlayer->nextspawntry < gpGlobals->time)
	{
	bool mayrespawnbeta = false;
	if ((!strncmp(pPlayer->m_szTeamName,"Goa\'uld",7 )) && G_tickets > 0 && !g_fGameOver)
		mayrespawnbeta = true;
	if ((!strncmp(pPlayer->m_szTeamName,"Torri",5)) && T_tickets > 0 && !g_fGameOver)
		mayrespawnbeta = true;

	if (!pPlayer->Unas && !pPlayer->IsAlive() && !mayrespawnbeta && !pPlayer->donetherun && !g_fGameOver)
        pPlayer->ShowVGUIMenu(11);

	if ((((GameModeSet > 0/* && GameModeSet != 3*/) && mayrespawnbeta) || ((GameModeSet > 0/* && GameModeSet != 3*/) && (pPlayer->wishteam != 0) && (pPlayer->wishclasse != -1)) || ((GameModeSet == 0/* || GameModeSet == 3*/) && !pPlayer->donetherun && pPlayer->wishclasse != -1 && pPlayer->wishteam > 0) || ((GameModeSet == 0/* || GameModeSet == 3*/) && roundstarttime > gpGlobals->time - 30 && !mayrespawnbeta) || ((GameModeSet == 0/* || GameModeSet == 3*/) && winnerset != 0 && !mayrespawnbeta)) && (!pPlayer->IsAlive() || pPlayer->IsObserver()) && !g_fGameOver)
	{
			if ( pPlayer->wishteam == 1)
				strncpy( pPlayer->m_szTeamName, "Torri", TEAM_NAME_LENGTH );
			else if ( pPlayer->wishteam == 2 )
				strncpy( pPlayer->m_szTeamName, "Goa\'uld", TEAM_NAME_LENGTH );

            if ( pPlayer->wishteam )
			{
				pPlayer->lastteam = pPlayer->team;
				pPlayer->team=pPlayer->wishteam;
			}

			FPlayerCanRespawn(pPlayer);

			if (pPlayer->wishclasse > 0)
          		pPlayer->classe = pPlayer->wishclasse;

			//FPlayerCanRespawn(pPlayer);

    bool mayrespawn = false;
	if ((!strncmp(pPlayer->m_szTeamName,"Goa\'uld",7 )) && G_tickets > 0)
		mayrespawn = true;
	if ((!strncmp(pPlayer->m_szTeamName,"Torri",5)) && T_tickets > 0)
		mayrespawn = true;

	if (mayrespawn)
	{
    ChangePlayerTeam(pPlayer, pPlayer->m_szTeamName, FALSE, FALSE);
    int rxtime = Endo_intconstrain(3, 120, respawntime.value);

	if ((GameModeSet == 0/* || GameModeSet == 3*/) || !mayrespawnbeta)
		rxtime = 1;

	if ((!pPlayer->IsAlive() && pPlayer->IsObserver()) && (((GameModeSet > 0/* && GameModeSet != 3*/) && pPlayer->m_fDeadTime < gpGlobals->time - rxtime) || (GameModeSet == 0/* || GameModeSet == 3*/)))
	{	
	    respawn(pPlayer->pev, FALSE );
	}

	}
	}

    pPlayer->nextspawntry = gpGlobals->time + 1.0;
	}

	if (pPlayer->IsAlive())
		pPlayer->donetherun = true;

	RedrawPortrait( pPlayer );
}


//=========================================================
// IsTeamplay
//=========================================================
BOOL CStargateTeamDM::IsTeamplay( void )
{
	return TRUE;
}

//=========================================================
//=========================================================

BOOL CStargateTeamDM::FPlayerCanTakeDamage( CBasePlayer *pPlayer, CBaseEntity *pAttacker )
{
	if ( pAttacker && PlayerRelationship( pPlayer, pAttacker ) == GR_TEAMMATE )
	{
		// my teammate hit me.
		if ( (friendlyfire.value == 0) && (pAttacker != pPlayer) )
		{
			// friendly fire is off, and this hit came from someone other than myself,  then don't get hurt
			return FALSE;
		}
/*		if (pAttacker != pPlayer )
		{
			UTIL_ClientPrintAll(  HUD_PRINTCENTER, "%s %s", STRING(pAttacker->pev->netname), "#friendly_attack");

		}*/
	}

	return CHalfLifeMultiplay::FPlayerCanTakeDamage( pPlayer, pAttacker );
}

//=========================================================
//=========================================================
int CStargateTeamDM::PlayerRelationship( CBaseEntity *pPlayer, CBaseEntity *pTarget )
{
	// half life multiplay has a simple concept of Player Relationships.
	// you are either on another player's team, or you are not.
	if ( !pPlayer || !pTarget || !pTarget->IsPlayer() )
		return GR_NOTTEAMMATE;

	if ( (*GetTeamID(pPlayer) != '\0') && (*GetTeamID(pTarget) != '\0') && !stricmp( GetTeamID(pPlayer), GetTeamID(pTarget) ) || pPlayer->pev->team == pTarget->pev->team)
	{
		return GR_TEAMMATE;
	}

	return GR_NOTTEAMMATE;
}

//=========================================================
//=========================================================
BOOL CStargateTeamDM::ShouldAutoAim( CBasePlayer *pPlayer, edict_t *target )
{
	// always autoaim, unless target is a teammate
	CBaseEntity *pTgt = CBaseEntity::Instance( target );
	if ( pTgt && pTgt->IsPlayer() )
	{
		if ( PlayerRelationship( pPlayer, pTgt ) == GR_TEAMMATE )
			return FALSE; // don't autoaim at teammates
	}

	return CHalfLifeMultiplay::ShouldAutoAim( pPlayer, target );
}

//=========================================================
//=========================================================
int CStargateTeamDM::IPointsForKill( CBasePlayer *pAttacker, CBasePlayer *pKilled )
{
	if ( !pKilled )
		return 0;

	if ( !pAttacker )
		return 1;

	if ( pAttacker != pKilled && PlayerRelationship( pAttacker, pKilled ) == GR_TEAMMATE )
		return -1;

	return 1;
}

//=========================================================
//=========================================================
const char *CStargateTeamDM::GetTeamID( CBaseEntity *pEntity )
{
	if ( pEntity == NULL || pEntity->pev == NULL )
		return "";

	// return their team name
	return pEntity->TeamID();
}


int CStargateTeamDM::GetTeamIndex( const char *pTeamName )
{
	if ( pTeamName && *pTeamName != 0 )
	{
		// try to find existing team
		for ( int tm = 0; tm < num_teams; tm++ )
		{
			if ( !stricmp( team_names[tm], pTeamName ) )
				return tm;
		}
	}
	
	return -1;	// No match
}


const char *CStargateTeamDM::GetIndexedTeamName( int teamIndex )
{
	if ( teamIndex < 0 || teamIndex >= num_teams )
		return "";

	return team_names[ teamIndex ];
}


BOOL CStargateTeamDM::IsValidTeam( const char *pTeamName ) 
{
	if ( !m_teamLimit )	// Any team is valid if the teamlist isn't set
		return TRUE;

	return ( GetTeamIndex( pTeamName ) != -1 ) ? TRUE : FALSE;
}

const char *CStargateTeamDM::TeamWithFewestPlayers( void )
{
	int i;
	int minPlayers = MAX_TEAMS;
	int teamCount[ MAX_TEAMS ];
	char *pTeamName = NULL;

	memset( teamCount, 0, MAX_TEAMS * sizeof(int) );
	
	// loop through all clients, count number of players on each team
	for ( i = 1; i <= gpGlobals->maxClients; i++ )
	{
		CBaseEntity *plr = UTIL_PlayerByIndex( i );

		if ( plr )
		{
			int team = GetTeamIndex( plr->TeamID() );
			if ( team >= 0 )
				teamCount[team] ++;
		}
	}

	// Find team with least players
	for ( i = 0; i < num_teams; i++ )
	{
		if ( teamCount[i] < minPlayers )
		{
			minPlayers = teamCount[i];
			pTeamName = team_names[i];
		}
	}

	return pTeamName;
}


//=========================================================
//=========================================================
void CStargateTeamDM::RecountTeams( bool bResendInfo )
{
	char	*pName;
	char	teamlist[TEAMPLAY_TEAMLISTLENGTH];

	// loop through all teams, recounting everything
	num_teams = 0;

	// Copy all of the teams from the teamlist
	// make a copy because strtok is destructive
	strcpy( teamlist, m_szTeamList );
	pName = teamlist;
	pName = strtok( pName, ";" );
	while ( pName != NULL && *pName )
	{
		if ( GetTeamIndex( pName ) < 0 )
		{
			strcpy( team_names[num_teams], pName );
			num_teams++;
		}
		pName = strtok( NULL, ";" );
	}

	if ( num_teams < 2 )
	{
		num_teams = 0;
		m_teamLimit = FALSE;
	}

	//checker
	int torri=0, goa=0;
	char *pTeamName = NULL;
    int teamer=0;
	int ModeCount[5];
	int DrawSets[5];

	for (int pou=0; pou < 5; pou++)
	{
		DrawSets[pou]=0;
		ModeCount[pou]=0;
	}

	int AllPlayers=0, AllVotes=0;;
	for ( int in = 1; in <= gpGlobals->maxClients; in++ )
	{
		CBaseEntity *plr = UTIL_PlayerByIndex( in );

		if ( plr )
		{
			CBasePlayer *pPlayer = (CBasePlayer *)plr;
			if (pPlayer->IsAlive() && !pPlayer->IsObserver() && pPlayer->pev->team > 0 && !pPlayer->Disabled)
			{
			teamer = pPlayer->pev->team;
			if ( teamer == 1 )
                goa++;
			if ( teamer == 2 )
                torri++;
				if (pPlayer->PrefMode > 0 && pPlayer->PrefMode < 6) //Count Mode Votes
				{
					AllVotes++;
					ModeCount[pPlayer->PrefMode-1]++;
				}
			}
			if (!pPlayer->IsObserver() && pPlayer->pev->team > 0 && !pPlayer->Disabled)
				AllPlayers++;
		}
	}

    //NextMode Decider
	int BestMode=-1, BestCount=0, DrawCount=0;
	for (int pox=0; pox <5; pox++) //Check for Single Best Voted Object
	{
		if (ModeCount[pox] == BestCount && BestCount > 0) //check to see if there is a drawn vote
		{
			DrawCount++;
			DrawSets[DrawCount] = pox;
		}
		if (ModeCount[pox] > BestCount)
		{
			BestCount = ModeCount[pox];
			DrawSets[0] = BestMode = pox;
			DrawCount = 0;
		}
	}

	if (BestMode > -1)
	{
	if (DrawCount > 0)
		NextMode = DrawSets[RANDOM_LONG(0,DrawCount)]; // Vote is Drawn so randomly select from Drawn modes
	else
		NextMode = BestMode; // No Drawing Modes, so just set highist voted mode
	}
	else
		NextMode = gamemodex.value; //if theres no votes, return to server default mode
	
	//if everyone votes for it, change to it immediately !
	if (NextMode == BestMode && BestCount == AllPlayers && AllVotes > 0 && NextMode != GameModeSet)
		ForcedNewRound = true;

	if (NextMode == GameModeSet)
		NextMode = -1;
	//End: NextMode Decider

	G_players = goa;
	T_players = torri;

    int winitx=0, sink=0;

	if (goa < 1)
        winitx = 1;
	if (torri < 1)
        winitx = 2;
	if ((goa < 1) && (torri < 1))
        winitx = 3;
	if ((goa > 0) && (torri > 0))
        winitx = 0;

	CBaseEntity *pPex = NULL;
	while ((pPex = UTIL_FindEntityByClassname( pPex, "player" )) != NULL)
		sink++;

	if ( sink < 1 )
        winitx = 0;
	
    winnerset = winitx;

	T_players_focused=0;
	G_players_focused=0;
	for ( int inm = 1; inm <= gpGlobals->maxClients; inm++ )
	{
		CBaseEntity *plrm = UTIL_PlayerByIndex( inm );

		if ( plrm )
		{
			CBasePlayer *pPlayerm = (CBasePlayer *)plrm;
			if (!pPlayerm->Disabled)
			{
			teamer = pPlayerm->team;
			if ( teamer == 1 )
                G_players_focused++;
			if ( teamer == 2 )
                T_players_focused++;
			}
		}
	}

	if (autobalance.value > 0)
	{
		    BalanceState = 0;
			if ((G_players_focused > T_players_focused) && ((G_players_focused - T_players_focused) > autobalance.value))
				BalanceState = 1;
			if ((T_players_focused > G_players_focused) && ((T_players_focused - G_players_focused) > autobalance.value))
				BalanceState = 2;
	}

	// Sanity check
//	memset( team_scores, 0, sizeof(team_scores) );

	// loop through all clients
	for ( int i = 1; i <= gpGlobals->maxClients; i++ )
	{
		CBaseEntity *plr = UTIL_PlayerByIndex( i );

		if ( plr )
		{
			if (plr->IsPlayer() && (T_players_focused > T_players_last || G_players_focused > G_players_last))
				((CBasePlayer *)plr)->InitPort = false;
			const char *pTeamName = plr->TeamID();
			// try add to existing team
			int tm = GetTeamIndex( pTeamName );
			
			if ( tm < 0 ) // no team match found
			{ 
				if ( !m_teamLimit )
				{
					// add to new team
					tm = num_teams;
					num_teams++;
					//team_scores[tm] = 0;
					strncpy( team_names[tm], pTeamName, MAX_TEAMNAME_LENGTH );
				}
			}
			/*if ( tm >= 0 )
			{
				team_scores[tm] += plr->pev->frags;
			}*/

			if ( bResendInfo ) //Someone's info changed, let's send the team info again.
			{
				if ( plr && IsValidTeam( plr->TeamID() ) )
				{
					MESSAGE_BEGIN( MSG_ALL, gmsgTeamInfo, NULL );
						WRITE_BYTE( plr->entindex() );
						WRITE_STRING( plr->TeamID() );
					MESSAGE_END();
				}
			}
		}
	}

	T_players_last = T_players_focused;
	G_players_last = G_players_focused;
}
