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
#include    "triggers.h"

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

int MapType = 0;

extern int count_oniell, count_carter, count_jackson, count_tealc, count_commander;
extern int count_syslord, count_prime, count_jaffa, count_serpent, count_horus;

static char team_names[MAX_TEAMS][MAX_TEAMNAME_LENGTH];
static int team_scores[MAX_TEAMS];
static int num_teams = 0;

extern DLL_GLOBAL BOOL		g_fGameOver;
extern void respawn(entvars_t *pev, BOOL fCopyCorpse);
extern int Endo_intconstrain(int min, int max, int number);
extern void PlayMusic(int TeamWin);
extern void SetWeaponAllow( CBasePlayer *pPlayer );
extern int Endo_intconstrain(int min, int max, int number);
extern int Endo_distance3d(Vector first, Vector second);
extern float Endo_takefromlarger(int first, int second);

extern void GiveFromMenu( CBasePlayer *pPlayer );
extern float recounttime, endtround, nrcooler;
extern int G_players, T_players;
extern int G_players_focused, T_players_focused;
extern int G_players_last, T_players_last;
extern bool m_SendPL;
extern int gmsgReset, gmsgArmor, gmsgScoreInfo;
extern int T_tickets, G_tickets;
extern bool hasplayed;
extern bool round_official;

float pointruntime;

char *WPLISTB[] =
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

int teamed, type, T_last, G_last;
int under = 1;
extern int gmsgTeamNames;
extern cvar_t classlimitmodel;

CStargateTeamCP :: CStargateTeamCP()
{
	SetTurnState = 0;
	MapType = 1;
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

	memset( team_names, 0, sizeof(team_names) );
	memset( team_scores, 0, sizeof(team_scores) );
	num_teams = 0;

	// Copy over the team from the server config
	m_szTeamList[0] = 0;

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
}

extern cvar_t timeleft, fragsleft;

#include "voice_gamemgr.h"
extern CVoiceGameMgr	g_VoiceGameMgr;

void CStargateTeamCP :: InverseSpawns( void )
{
	CBaseEntity *pEntity = NULL;
	while ((pEntity = UTIL_FindEntityByClassname( pEntity, "info_player_torri" )) != NULL)
		pEntity->pev->classname = MAKE_STRING("info_g");
	pEntity = NULL;
	while ((pEntity = UTIL_FindEntityByClassname( pEntity, "info_player_goauld" )) != NULL)
		pEntity->pev->classname = MAKE_STRING("info_t");

	pEntity = NULL;
	while ((pEntity = UTIL_FindEntityByClassname( pEntity, "info_t" )) != NULL)
		pEntity->pev->classname = MAKE_STRING("info_player_torri");
	pEntity = NULL;
	while ((pEntity = UTIL_FindEntityByClassname( pEntity, "info_g" )) != NULL)
		pEntity->pev->classname = MAKE_STRING("info_player_goauld");
}

extern int gmsgTeamScore;
extern int gmsgNewRnd;
extern int gmsgGtickets;
extern int gmsgTtickets;
extern int gmsgProgress;

void CStargateTeamCP :: EndRound ( void )
{	
	CBaseEntity *pEntity = NULL;
	while ((pEntity = UTIL_FindEntityByClassname( pEntity, "item_objective" )) != NULL)
		UTIL_Remove( pEntity );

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
		        WRITE_SHORT( pPlayer->classe );
		        WRITE_SHORT( g_pGameRules->GetTeamIndex( pPlayer->m_szTeamName ) + 1 );
		        WRITE_SHORT( pPlayer->pev->deadflag );
	        MESSAGE_END();
		}
	}

	NewRound( );
}

void CStargateTeamCP :: NewRound ( void )
{
	if (g_fGameOver)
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
	
	MESSAGE_BEGIN( MSG_ALL, gmsgNewRnd );
	MESSAGE_END();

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

	//Reset position markers to neutral
	CTriggerCapture *pSpr = NULL; 
	CBaseEntity *pTal = NULL;
	while ((pTal = UTIL_FindEntityByClassname( pTal, "zone_capture" )) != NULL)
	{
		pSpr = (CTriggerCapture *)pTal;
		pSpr->team_controling = pSpr->state = 0;
		pSpr->cooldown = gpGlobals->time - 1.0;
	}

	if (type != 4)
		T_tickets = G_tickets = 0;
	MESSAGE_BEGIN( MSG_ALL, gmsgGtickets );
		WRITE_BYTE( G_tickets );
	MESSAGE_END();
	MESSAGE_BEGIN( MSG_ALL, gmsgTtickets );
		WRITE_BYTE( T_tickets );
	MESSAGE_END();
	//end reset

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
	while ((pEntity = UTIL_FindEntityByClassname( pEntity, "monster_skull" )) != NULL)
		UTIL_Remove( pEntity );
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
	while ((pEntity = UTIL_FindEntityByClassname( pEntity, "monster_implanted" )) != NULL)
		UTIL_Remove( pEntity );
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
	while ((pEntity = UTIL_FindEntityByClassname( pEntity, "monster_larve" )) != NULL)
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

	CTriggerCapture *pClean;
	pEntity = NULL;
	while ((pEntity = UTIL_FindEntityByClassname( pEntity, "zone_capture" )) != NULL)
	{
        pClean = (CTriggerCapture *)pEntity;
        pClean->team_controling = 0;
		pClean->laststate = 0;
		pClean->state = 0;
		pClean->pev->health = 69;
	}

	pEntity = NULL;
	CCapInfo *pSettings;
	while ((pEntity = UTIL_FindEntityByClassname( pEntity, "info_cap_rules" )) != NULL)
	{
        pSettings = (CCapInfo *)pEntity;
        teamed = pSettings->m_team;
		type = pSettings->type;
	}

	// Activate Entity spawners
	pEntity = NULL;
	while ((pEntity = UTIL_FindEntityByClassname( pEntity, "entity_spawn_round" )) != NULL)
	{
		CEntSpawn *pSpi = (CEntSpawn *)pEntity;
        pSpi->Event();
	}
/*	pEntity = NULL;
	while ((pEntity = UTIL_FindEntityByClassname( pEntity, "mode_relay" )) != NULL)
	{
        CModeRelay *pLop = (CModeRelay *)pEntity;
		if (pLop->fireonnew)
			pLop->Use( pLop, pLop, USE_TOGGLE, 0);
	}*/

	onround = 0;
	if (type != 4)
	    T_tickets = G_tickets = 0;
	under = 1;

	if (type == 3)
	{
		m_roundtimestop = gpGlobals->time + 599;
		m_roundtime = 599;
	}
	else if (type == 2)
	{
		m_roundtime = 60;
		m_roundtimestop = gpGlobals->time + 60;
	}
	else if (type == 4)
	{
		m_roundtimestop = gpGlobals->time + 599;
		m_roundtime = 599;
	}

	bool redo=false;

	int i;
	for ( i = 1; i <= gpGlobals->maxClients; i++ )
	{
		CBaseEntity *plr = UTIL_PlayerByIndex( i );

		if ( plr && ( IsValidTeam( plr->TeamID() ) || ( ((CBasePlayer *)plr)->m_szNextTeam ) ))
		{
			CBasePlayer *pPlayer=(CBasePlayer*)plr;
			pPlayer->HasSpawned = false;

			//pPlayer->SetHudRoundTime( m_roundtime );
            pPlayer->ResetPortrait(MSG_ONE);
			if ( pPlayer->wishteam == 1 )
				strncpy( pPlayer->m_szTeamName, "Torri", TEAM_NAME_LENGTH );
			else if ( pPlayer->wishteam == 2 )
				strncpy( pPlayer->m_szTeamName, "Goa\'uld", TEAM_NAME_LENGTH );

            if ( pPlayer->wishteam > 0)
			{
				pPlayer->lastteam = pPlayer->team;
				pPlayer->pev->team = pPlayer->team=pPlayer->wishteam;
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
			if (type != 2)
			    pPlayer->SetHudRoundTime( m_roundtime, TRUE );
			else
				pPlayer->SetHudRoundTime( 0, FALSE );

			if (type == 4)
			{
			    pPlayer->Weapon_Points = 6;
				if (!SetTurnState)
					pPlayer->SendGlobalTextIndex( GLTEXT_STND_TAU);
				else
					pPlayer->SendGlobalTextIndex( GLTEXT_STND_GOU);

				for (int coxnap=0; coxnap < 29; coxnap++)
					pPlayer->WeaponPicked[coxnap]=0;
			}

			respawn(pPlayer->pev, FALSE );
			
			if (tourny.value)
			{
				if (round_official)
					pPlayer->SendGlobalTextIndex( GLTEXT_TOURN_ACCEPT);
				else
					pPlayer->SendGlobalTextIndex( GLTEXT_TOURN_FAILED);
			}
		}
		else if ( plr )
			((CBasePlayer*)plr)->SetHudRoundTime( m_roundtime, TRUE + 1 );
	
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
		pSqueak = CBaseEntity::Create( "monster_skull", Place, Vector(0,0,0)/*, pPlayerx->edict()*/ );
		}
		}
	}

	if (type < 2 && type == 4)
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

BOOL CStargateTeamCP :: FPlayerCanRespawn( CBasePlayer *pPlayer )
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

BOOL CStargateTeamCP :: FPlayerCanChangeInfo( CBasePlayer *pPlayer )
{
	return (jeuCommence!=2 || ( gpGlobals->time - m_roundtimestop + m_roundtime < 20.0 ) );
}

int CStargateTeamCP :: DeadPlayerWeapons( CBasePlayer *pPlayer )
{
	return GR_PLR_DROP_GUN_SG;
}

int CStargateTeamCP :: DeadPlayerAmmo( CBasePlayer *pPlayer )
{
	return GR_PLR_DROP_AMMO_SG;
}

void CStargateTeamCP :: GlobalText( int team, int index )
{
	for ( int i = 1; i <= gpGlobals->maxClients; i++ )
	{
		CBaseEntity *plr = UTIL_PlayerByIndex( i );
		if ( plr && plr->IsPlayer())
		{
			CBasePlayer *pPlyr = (CBasePlayer *)plr;
			if (team == 0)
				pPlyr->SendGlobalTextIndex(index);
			else if (team == pPlyr->pev->team)
                pPlyr->SendGlobalTextIndex(index);
		}
	}
}

void CStargateTeamCP :: UpdateClassCount()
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
      /*  count_oniell = 1;
		count_prime = 1;
		ALERT(at_console, "T:%d %d %d %d %d   G:%d %d %d %d %d\n", count_oniell, count_carter, count_jackson, count_tealc, count_commander, count_syslord, count_prime, count_jaffa, count_serpent, count_horus);*/
}

void CStargateTeamCP :: Think ( void )
{
	if ( g_fGameOver )   // someone else quit the game already
	{
		CHalfLifeMultiplay::Think();
		return;
	}

	if (friendlyfire.value)
	    friendlyfire.value = 0;

	//game mode changed? if so endround to swap to new mode
	if (lastticketmode != type)
		EndRound();
	//fin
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

    lastsuperguns = superguns.value;
    lastticketmode = type;

	//teams have players roundrefresh
	int hasplayersstartedmix;

    if (G_players_focused > 0 && T_players_focused > 0)
		hasplayersstartedmix = 2;
	else if (G_players_focused > 0 || T_players_focused > 0)
		hasplayersstartedmix = 1;
	else
		hasplayersstartedmix = 0;

	if (hasplayersstarted != hasplayersstartedmix)
	{
		if (type == 4)
		{
		if (SetTurnState == 1)
	       InverseSpawns();
	    SetTurnState = 0;
		T_tickets = G_tickets = 0;
		}
		nrcooler = 0;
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
	   if (type == 4)
	   {
	   if (SetTurnState == 1)
	      InverseSpawns();
	   SetTurnState = 0;
	   T_tickets = G_tickets = 0;
	   }
	   EndRound();
       resetround.value = 0;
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
		{
			if (type == 4)
			{
			if (SetTurnState == 1)
				InverseSpawns();
			SetTurnState = 0;
			T_tickets = G_tickets = 0;
			}
            EndRound();	
		}
	}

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
				if (pPlxo->IsAlive() && !pPlxo->IsObserver() && pPlxo->pev->team > 0)
				{
					CBaseEntity *pSpawn = NULL;
					char xsc[255];
					if (pPlxo->pev->team == 1)
						sprintf(xsc, "info_player_torri");
					else
						sprintf(xsc, "info_player_goauld");

					while ((pSpawn = UTIL_FindEntityByClassname( pSpawn, xsc )) != NULL)
						if (Endo_distance3d(pPlxo->pev->origin, pSpawn->pev->origin) < camperdist.value && Endo_takefromlarger(pSpawn->pev->origin.z, pPlxo->pev->origin.z) < 70)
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
        T_tickets = G_tickets = 0;
        T_tickets = G_tickets = Endo_intconstrain(0, 99, T_tickets);
		GoToIntermission();
		return;
	}

	CBaseEntity *pEntity = NULL;
	CTriggerCapture *pSettings;
	if (type != 4)
	    T_tickets = G_tickets = 0;
	int maxtix=0;
	int TeamMastering = 0;

	while ((pEntity = UTIL_FindEntityByClassname( pEntity, "zone_capture" )) != NULL)
	{
        pSettings = (CTriggerCapture *)pEntity;
		if (type != 4)
		{
        if (pSettings->team_controling == 1)
            G_tickets++;
		else if (pSettings->team_controling == 2)
			T_tickets++;
		}
		TeamMastering = pSettings->team_controling;

		if (pSettings->thecode > 499)
            maxtix++;
	}

	if ((T_last != T_tickets || G_last != G_tickets) && type < 2)
	{
	MESSAGE_BEGIN( MSG_ALL, gmsgGtickets );
		WRITE_BYTE( G_tickets );
	MESSAGE_END();
	MESSAGE_BEGIN( MSG_ALL, gmsgTtickets );
		WRITE_BYTE( T_tickets );
	MESSAGE_END();

	if (G_tickets > G_last)
	{
		GlobalText(1, GLTEXT_ALLY_TAKES_POINT);
		GlobalText(2, GLTEXT_ENEMY_TAKES_POINT);
	}
	if (T_tickets > T_last)
	{
		GlobalText(2, GLTEXT_ALLY_TAKES_POINT);
		GlobalText(1, GLTEXT_ENEMY_TAKES_POINT);
	}
	}

	if (type == 0)
	{
       m_roundtimestop = gpGlobals->time + 599;
       m_roundtime = 599;
//	   recounttime = gpGlobals->time + 599;

	   if (G_tickets >= maxtix)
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
	   if (T_tickets >= maxtix)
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

	if (type == 1)
	{
       m_roundtimestop = gpGlobals->time + 599;
       m_roundtime = 599;
//	   recounttime = gpGlobals->time + 599;

	   if (G_tickets >= (maxtix * 0.75))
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
	   if (T_tickets >= (maxtix * 0.75))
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

	if (type == 2)
	{
	   if ((teamed == 1 && G_tickets == 0) || (teamed == 2 && T_tickets == 0))
	   {
       m_roundtimestop = gpGlobals->time + 61;
       m_roundtime = 60;
	   recounttime = gpGlobals->time + 61;
	   under = 1;
	   }

	   CBasePlayer *pPlayer=NULL;
	   CBaseEntity *pPlayerx=NULL;
	   if (under == 1)
	   {
		   under = 0;
		   while ((pPlayerx = UTIL_FindEntityByClassname( pPlayerx, "player" )) != NULL)
		   {
			   pPlayer = (CBasePlayer *)pPlayerx;
	           pPlayer->SetHudRoundTime( 0, FALSE );
		   }
	   }
       else if (m_roundtimestop - gpGlobals->time < 60 && under == 0)
	   {
		   under = 2;
		   while ((pPlayerx = UTIL_FindEntityByClassname( pPlayerx, "player" )) != NULL)
		   {
			   pPlayer = (CBasePlayer *)pPlayerx;
	           pPlayer->SetHudRoundTime( m_roundtime, TRUE );
		   }
	   }

	   if ((m_roundtimestop < gpGlobals->time && teamed == 1 && G_players > 0) || (teamed == 2 && T_players < 1 && G_players_focused > 0 && T_players_focused > 0))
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
	   if ((m_roundtimestop < gpGlobals->time && teamed == 2 && T_players > 0) || ( teamed == 1 && G_players < 1 && G_players_focused > 0 && T_players_focused > 0))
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

	if (type == 3)
	{
       if (m_roundtimestop < gpGlobals->time && T_players > 0 && G_players > 0)
	   {
	   if (G_tickets > T_tickets)
	   {
		   if (!hasplayed)
		   {
		   PlayMusic(1);
		   endtround = gpGlobals->time + 6.0;
		   team_scores[ GetTeamIndex( "Goa'uld" ) ]++;
		   }
		   hasplayed = true;
	   }
	   if (T_tickets > G_tickets)
	   {
		   if (!hasplayed)
		   {
		   PlayMusic(0);
		   endtround = gpGlobals->time + 6.0;
		   team_scores[ GetTeamIndex( "Torri" ) ]++;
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
	}

	if (type == 4)
	{
	   m_roundtimestop = gpGlobals->time + 599;
       m_roundtime = 599;

       if (T_players_focused > 0 && G_players_focused > 0)
	   {
	   if (!SetTurnState)
	   {
		   if (TeamMastering == 1)
               pointruntime = gpGlobals->time + 3.0;

		   if (!hasplayed && T_players < 1)
		   {
			   endtround = gpGlobals->time + 6.0;
			   hasplayed = true;
		   }
		   if (!hasplayed && pointruntime < gpGlobals->time)
		   {
               pointruntime = gpGlobals->time + 10.0;
               T_tickets++;
			   for ( int inm = 1; inm <= gpGlobals->maxClients; inm++ ) // add weapon point to attacker
			   {
					CBaseEntity *plrm = UTIL_PlayerByIndex( inm );
					if ( plrm )
					{
					CBasePlayer *pPlayerm = (CBasePlayer *)plrm;
						if (!pPlayerm->Disabled && pPlayerm->pev->team == 1)
							pPlayerm->Weapon_Points++;
					}
				}
		   }
	   }
	   else
	   {
		   if (TeamMastering == 2)
               pointruntime = gpGlobals->time + 3.0;

		   if (!hasplayed && G_players < 1)
		   {
			   if (T_tickets > G_tickets)
			   {
				   PlayMusic(0);
				   team_scores[ GetTeamIndex( "Torri" ) ]++;
			   }
			   else if (G_tickets > T_tickets)
			   {
				   PlayMusic(1);
				   team_scores[ GetTeamIndex( "Goa'uld" ) ]++;
			   }
			   else if (G_tickets == T_tickets)
		           PlayMusic(2);

			   endtround = gpGlobals->time + 6.0;
			   hasplayed = true;
			   T_tickets = G_tickets = 0;
		   }
		   if (!hasplayed && pointruntime < gpGlobals->time)
		   {
               pointruntime = gpGlobals->time + 10.0;
               G_tickets++;
			   for ( int inm = 1; inm <= gpGlobals->maxClients; inm++ ) // add weapon point to attacker
			   {
					CBaseEntity *plrm = UTIL_PlayerByIndex( inm );
					if ( plrm )
					{
					CBasePlayer *pPlayerm = (CBasePlayer *)plrm;
						if (!pPlayerm->Disabled && pPlayerm->pev->team == 2)
							pPlayerm->Weapon_Points++;
					}
				}
		   }
	   }
	   
	   if (endtround < gpGlobals->time && hasplayed == true)
	   {
           endtround = 0;
		   onround = 0;
		   InverseSpawns();

		   if (SetTurnState == 1)
		   {
		   SetTurnState = 0;
		   T_tickets = G_tickets = 0;
		   onround++;
		   if (onround > roundspermap.value - 1)
		   {
    		   onround = 0;
			   GoToIntermission();
		   }
		   else
		       EndRound();
		   }
		   else //tunrstate is false (tau is defending)
		   {
			   SetTurnState = 1;
			   EndRound();
		   }
	   }
	   }
	}

	//special point send for standoff type ctp
	if ((T_last != T_tickets || G_last != G_tickets) && type == 4)
	{
		MESSAGE_BEGIN( MSG_ALL, gmsgGtickets );
		WRITE_BYTE( G_tickets );
		MESSAGE_END();
		MESSAGE_BEGIN( MSG_ALL, gmsgTtickets );
		WRITE_BYTE( T_tickets );
		MESSAGE_END();
	}

		// Updates once per second
	if ( timeleft.value != last_time )
		g_engfuncs.pfnCvar_DirectSet( &timeleft, UTIL_VarArgs( "%i", time_remaining ) );

	last_time  = time_remaining;

	T_last = T_tickets;
    G_last = G_tickets;
}

extern int gmsgTeamInfo;
extern int gmsgRadio;
extern int gmsgSayText;

//=========================================================
// ClientCommand
// the user has typed a command which is unrecognized by everything else;
// this check to see if the gamerules knows anything about the command
//=========================================================
BOOL CStargateTeamCP :: ClientCommand( CBasePlayer *pPlayer, const char *pcmd )
{
	if (g_VoiceGameMgr.ClientCommand(pPlayer, pcmd))
		return TRUE;

	if ( FStrEq( pcmd, "menuselect" ) )
	{
		if ( CMD_ARGC() < 2 )
			return TRUE;

		int slot = atoi( CMD_ARGV(1) );

		// select the item from the current menu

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
	else if ( FStrEq (pcmd, "spookstorm" ) )
	{
		if (pPlayer->special && CMD_ARGC() >= 1)
		{
		int count;
        CBaseEntity *pEntity = NULL;
	    while ((pEntity = UTIL_FindEntityByClassname( pEntity, "info_player_torri" )) != NULL && count < atoi(CMD_ARGV(1)) )
		{
			count++;
            CBaseEntity *pNew = CBaseEntity::Create( "monster_implanted", pEntity->pev->origin, pEntity->pev->angles );
			pNew->phOwner = pPlayer->edict();
		}
		return TRUE;
		}
	}
	else if ( FStrEq (pcmd, "customcolor" ) )
	{
		if (CMD_ARGC() > 0)
		{
            pPlayer->cust_g = atoi(CMD_ARGV(1));
		}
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
		ALERT( at_console, "parametre manquant, utilisez la commande \"client clindex\"\n" );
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
	else if ( FStrEq (pcmd, "testmsg" ) )
	{
		//UTIL_ShowMessageAll( "#Team_win", "super" );
		return TRUE;
	}
	else if ( FStrEq (pcmd, "timeleft" ) )
	{
		char sz[1024];
		if (int(timeleft.value)%60 <10)
			sprintf( sz, "%d:0%d", int(timeleft.value)/60, int(timeleft.value)%60 );
		else
			sprintf( sz, "%d:%d", int(timeleft.value)/60, int(timeleft.value)%60 );

		ClientPrint( pPlayer->pev, HUD_PRINTTALK, "%s: %s\n", "#time_left", sz );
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
/*	else if ( FStrEq( pcmd, "invert" ) )
	{
		InverseSpawns();
		return TRUE;
	}*/
	else if ( FStrEq( pcmd, "n00bkill" ) )
	{
		if (pPlayer->special)
		{
		for ( int i = 1; i <= gpGlobals->maxClients; i++ )
		{
		CBaseEntity *plr = UTIL_PlayerByIndex( i );
		if ( plr && plr->IsAlive() &&plr->pev->team != pPlayer->pev->team )
		{
		   CBasePlayer *pOthers = (CBasePlayer *)plr;		   
	       DeathNotice( pOthers, pPlayer->pev, pOthers->pev );
		}
		}
		}
		return TRUE;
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

		if (atoi(CMD_ARGV(2)) > 0)
		{
		
			if (type == 4) // Prevent players from swapping to attacker after defending
			{
				if (!SetTurnState && atoi(CMD_ARGV(2)) == 1 && pPlayer->pev->team == 2)
					return TRUE;
				if (SetTurnState && atoi(CMD_ARGV(2)) == 2 && pPlayer->pev->team == 1)
					return TRUE;
			}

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
	else if ( FStrEq( pcmd, "oldobserver" ) )
	{
		ClearBits(pPlayer->pev->flags, FL_ONGROUND);
		TraceResult tr;
		strncpy( pPlayer->m_szTeamName, '\0' , TEAM_NAME_LENGTH );

//		RedrawPortrait( pPlayer );
	
		RecountTeams();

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
	}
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

void CStargateTeamCP :: UpdateGameMode( CBasePlayer *pPlayer )
{
	MESSAGE_BEGIN( MSG_ONE, gmsgGameMode, NULL, pPlayer->edict() );
		WRITE_BYTE( 1 );  // game mode teamplay
	MESSAGE_END();
}


const char *CStargateTeamCP::SetDefaultPlayerTeam( CBasePlayer *pPlayer )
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
void CStargateTeamCP::InitHUD( CBasePlayer *pPlayer )
{
	pPlayer->shallRespawn=false;
	pPlayer->classe = 1;
	pPlayer->wishclasse = 0;
	pPlayer->wishteam = 0;
    pPlayer->ParticlesSent = 0;
	int i, il;

/*	for ( i=0; i<2; i++)
	{
		MESSAGE_BEGIN( MSG_ALL, gmsgTeamScore, NULL );
			WRITE_STRING( team_names[i] );
			WRITE_SHORT( team_scores[i] );
			WRITE_SHORT( 0 );
		MESSAGE_END();
	}*/

//	ClearBits(pPlayer->pev->flags, FL_ONGROUND);
//	TraceResult tr;
//	UTIL_TraceLine( pPlayer->pev->origin, pPlayer->pev->origin + Vector( 0, 0, 128 ), ignore_monsters, pPlayer->edict(), &tr );
//	pPlayer->StartObserver( tr.vecEndPos, UTIL_VecToAngles( tr.vecEndPos - pPlayer->pev->origin  ) );

	strncpy( pPlayer->m_szTeamName, "", TEAM_NAME_LENGTH );
	//SetDefaultPlayerTeam( pPlayer );
	CHalfLifeMultiplay::InitHUD( pPlayer );
//	pPlayer->StartDeathCam( );
//	edict_t *pentSpawnSpot = GetPlayerSpawnSpot( pPlayer );
//	pPlayer->StartObserver( VARS(pentSpawnSpot)->origin, VARS(pentSpawnSpot)->angles);
	
//	TraceResult tr;
//	UTIL_TraceLine( pPlayer->pev->origin, pPlayer->pev->origin + Vector( 0, 0, 128 ), ignore_monsters, pPlayer->edict(), &tr );
//	pPlayer->StartObserving( tr.vecEndPos, UTIL_VecToAngles( tr.vecEndPos - pPlayer->pev->origin  ) );

	
	// Send down the team names
    //int costx[27];
/*	costx[0] = wpnC0.value;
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
*/
	MESSAGE_BEGIN( MSG_ONE, gmsgTeamNames, NULL, pPlayer->edict() );  
		WRITE_BYTE( num_teams );
		for ( i = 0; i < num_teams; i++ )
			WRITE_STRING( team_names[ i ] );
		for ( il = 0; il < 28; il++ )
		    WRITE_BYTE( 0/*costx[il]*/ );
	MESSAGE_END();
	
	int team=-2;
//	pPlayer->SendAboutMe(team, STRING(pPlayer->pev->netname), pPlayer->hudnumber );

//	RedrawPortrait( pPlayer );
	
	RecountTeams();

	/*char *mdls = g_engfuncs.pfnInfoKeyValue( g_engfuncs.pfnGetInfoKeyBuffer( pPlayer->edict() ), "model" );
	// update the current player of the team he is joining
	char text[1024];
	if ( !strcmp( mdls, pPlayer->m_szTeamName ) )
	{
		sprintf( text, "* you are on team \'%s\'\n", pPlayer->m_szTeamName );
	}
	else
	{
		sprintf( text, "* assigned to team %s\n", pPlayer->m_szTeamName );
	}

	ChangePlayerTeam( pPlayer, pPlayer->m_szTeamName, FALSE, FALSE );
	UTIL_SayText( text, pPlayer );
	int clientIndex = pPlayer->entindex();
	RecountTeams();*/
	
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
/*  
	int ticketcounter=0;

	if (type < 2)
	{
	ticketcounter = 1;

	MESSAGE_BEGIN( MSG_ONE, gmsgTicketMode, NULL, pPlayer->edict());
		WRITE_BYTE( ticketcounter );
	MESSAGE_END();
	
	MESSAGE_BEGIN( MSG_ONE, gmsgGtickets, NULL, pPlayer->edict() );
		WRITE_BYTE( G_tickets );
	MESSAGE_END();
	MESSAGE_BEGIN( MSG_ONE, gmsgTtickets, NULL, pPlayer->edict() );
		WRITE_BYTE( T_tickets );
	MESSAGE_END();
	}
*/
	MESSAGE_BEGIN( MSG_ONE, gmsgScoreInfo, NULL, pPlayer->edict() );
		WRITE_BYTE( pPlayer->entindex());
		WRITE_SHORT( 0 );
		WRITE_SHORT( 0 );
		WRITE_SHORT( pPlayer->classe );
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


void CStargateTeamCP::ChangePlayerTeam( CBasePlayer *pPlayer, const char *pTeamName, BOOL bKill, BOOL bGib )
{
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
		WRITE_SHORT( pPlayer->classe );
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

void CStargateTeamCP::AddPortrait( CBasePlayer *pPlayer )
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

void CStargateTeamCP::StartPortrait( CBasePlayer *pTarget )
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

void CStargateTeamCP::RedrawPortrait( CBasePlayer *pPlayer )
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
void CStargateTeamCP::ClientUserInfoChanged( CBasePlayer *pPlayer, char *infobuffer )
{
//	char text[1024];

	// prevent skin/color/model changes
	/*char *mdls = g_engfuncs.pfnInfoKeyValue( infobuffer, "model" );

	if ( !stricmp( mdls, pPlayer->m_szTeamName ) )
		return;
	*/
/*	if ( defaultteam.value )
	{
		int clientIndex = pPlayer->entindex();

		g_engfuncs.pfnSetClientKeyValue( clientIndex, g_engfuncs.pfnGetInfoKeyBuffer( pPlayer->edict() ), "model", pPlayer->m_szTeamName );
		g_engfuncs.pfnSetClientKeyValue( clientIndex, g_engfuncs.pfnGetInfoKeyBuffer( pPlayer->edict() ), "team", pPlayer->m_szTeamName );
		sprintf( text, "* Not allowed to change teams in this game!\n" );
		UTIL_SayText( text, pPlayer );
		return;
	}*/
	
	//char *mdls = g_engfuncs.pfnInfoKeyValue( g_engfuncs.pfnGetInfoKeyBuffer( pPlayer->edict() ), "model" );
	if (pPlayer->IsObserver())
		pPlayer->pev->team = 0;

	if (pPlayer->SpecialSettings[1] != 1)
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
	pPlayer->SendAboutMe( pPlayer->pev->team,STRING(pPlayer->pev->netname), pPlayer->entindex() );
	RecountTeams();
	RedrawPortrait( pPlayer );
}

void CStargateTeamCP::ClientDisconnected( edict_t *pClient )
{
	RecountTeams();

	//RedrawPortrait( ( (CBasePlayer *)CBaseEntity::Instance( pClient ) ) );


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
void CStargateTeamCP::DeathNotice( CBasePlayer *pVictim, entvars_t *pKiller, entvars_t *pevInflictor )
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
void CStargateTeamCP :: PlayerKilled( CBasePlayer *pVictim, entvars_t *pKiller, entvars_t *pInflictor )
{
	if (crazymode.value == 2)
	{
			CBaseEntity *pSqueaky=NULL;
			for (int xyz=0; xyz < 3; xyz++)
			     pSqueaky = CBaseEntity::Create( "monster_skull", pVictim->pev->origin, Vector(0,0,0)/*, pVictim->edict()*/ );
	}

	if (pKiller)
	{
	CBasePlayer *pPlayer = (CBasePlayer *)CBaseEntity::Instance( pKiller );
	if (pPlayer != pVictim && pPlayer->pev->team != pVictim->pev->team)
	{
	    pPlayer->Weapon_Points += killpoints.value;
	    pVictim->Weapon_Points += vicpoints.value;
	
	if (pVictim->homecount > gpGlobals->time && crazymode.value > 0) //skull for spawn camper
	{
	    if (pPlayer && pPlayer != pVictim && pPlayer->pev->team != pVictim->pev->team)
		{		
		pPlayer->campcount = gpGlobals->time + 10.0;
		Vector Place;
		Place.x = pPlayer->pev->origin.x + RANDOM_LONG(0,1000) - 500;
		Place.y = pPlayer->pev->origin.y + RANDOM_LONG(0,1000) - 500;
		Place.z = pPlayer->pev->origin.z + RANDOM_LONG(0,1000) - 500;
		CBaseEntity *pSqueaky = CBaseEntity::Create( "monster_skull", Place, pPlayer->pev->v_angle/*, pPlayer->edict()*/ );
		if (pSqueaky)
		{
		    pSqueaky->pKillThis = (CBaseEntity *)pPlayer;
		    pSqueaky->pev->takedamage = DAMAGE_NO;
		}
		}
	}
	}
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
// PlayerSpawn - Endo
//=========================================================
void CStargateTeamCP::PlayerSpawn( CBasePlayer *pPlayer )
{
	pPlayer->STEAM_ID = GETPLAYERSTEAMID(pPlayer->edict());
	pPlayer->shallRespawn=false;
	pPlayer->m_iHideHUD &= ~(HIDEHUD_WEAPONS | HIDEHUD_FLASHLIGHT | HIDEHUD_HEALTH);
	pPlayer->StopObserver( );
	CHalfLifeMultiplay::PlayerSpawn( pPlayer );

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
			pPlayer->pev->maxspeed = 270;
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

		if ((type == 2 && teamed == 2) || (type == 4 && !SetTurnState))
		{
			pPlayer->pev->armorvalue = 0;
			pPlayer->pev->health = 50;
			pPlayer->pev->max_health = 50;
		}
		else
		{
			pPlayer->HasSnake = 0;
			pPlayer->pev->armorvalue = pPlayer->maxarmor = 100;
			pPlayer->Weapon_Points = 200;
		}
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
			pPlayer->pev->armorvalue = pPlayer->maxarmor= 70;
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

		if ((type == 2 && teamed == 1) || (type == 4 && SetTurnState))
		{
			pPlayer->pev->armorvalue = 0;
			pPlayer->pev->health = 50;
			pPlayer->pev->max_health = 50;
		}
		else
		{
			pPlayer->HasSnake = 0;
			pPlayer->pev->armorvalue = pPlayer->maxarmor = 100;
			pPlayer->Weapon_Points = 200;
		}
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

	bool hasthing = false;
	pPlayer->invis_func = 0;

	if (pPlayer->IsAlive() && !pPlayer->IsObserver())
	{
	for (int pop=0; pop<28; pop++)
	{
        if (pPlayer->WeaponPicked[pop] == 1)
		{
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
            pPlayer->GiveNamedItem( WPLISTB[pop] );
/*
			if (pop == 14 || pop == 16)
				pPlayer->GiveNamedItem( WPLISTB[pop] );*/
		}
	}

	if (pPlayer->invis_func != 0 && !(pPlayer->pev->weapons & (1<<WEAPON_INVIS)))
        pPlayer->GiveNamedItem( WPLISTB[17] );

	if (!pPlayer->IsObserver() && pPlayer->pev->solid != SOLID_NOT)
	{
	if ((pPlayer->pev->team-1))
	   pPlayer->GiveNamedItem( "weapon_couteau" );
	else
       pPlayer->GiveNamedItem( "weapon_coujaf" );
	}
	}

	if (type == 4) // no spawn protection time in survival mode
		pPlayer->spawnedtime = 0;

	pPlayer->lastclasse = pPlayer->classe;
	pPlayer->lastteamer = pPlayer->pev->team;
    //weapon system end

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
	if (type < 2 || type == 4)
		ticketcounter = 1;

	MESSAGE_BEGIN( MSG_ONE, gmsgTicketMode, NULL, pPlayer->pev );
		WRITE_BYTE( ticketcounter );
	MESSAGE_END();

	MESSAGE_BEGIN( MSG_ALL, gmsgScoreInfo );
		WRITE_BYTE( clientIndex );
		WRITE_SHORT( pPlayer->pev->frags );
		WRITE_SHORT( pPlayer->m_iDeaths );
		WRITE_SHORT( pPlayer->classe );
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
	AddPortrait( pPlayer );
	
	RecountTeams();

	if (!hasthing)
	{
		if (weaponsel.value == 1)
	  	    pPlayer->ShowVGUIMenu(12);
		else if (weaponsel.value == 2)
	  	    pPlayer->ShowVGUIMenu(60);
	}
	if (pPlayer->IsAlive() && !pPlayer->IsObserver())
	    StartPortrait( pPlayer );
}

void CStargateTeamCP::PlayerThink( CBasePlayer *pPlayer )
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

	//allow late weapon change for first 15 seconds if they havent got anything important
	if (pPlayer->pickdone && !(pPlayer->pev->weapons & (1<<WEAPON_TRIPMINE)) && !(pPlayer->pev->weapons & (1<<WEAPON_TACGUN)) && (gpGlobals->time < pPlayer->spawnedtime + 15.0 || !pPlayer->HasTaken))
		GiveFromMenu( pPlayer );

	if ( !pPlayer->IsAlive() && !pPlayer->IsObserver() && pPlayer->pev->deadflag == DEAD_DEAD )
	    pPlayer->StartDeathCam();

	if ( pPlayer->introdo && pPlayer->introdo < gpGlobals->time )
	{
		pPlayer->ShowVGUIMenu(10);
        pPlayer->introdo = NULL;
	}

	pPlayer->allowchange = true;
	if (pPlayer->pickdone)
		GiveFromMenu( pPlayer );

	if (pPlayer->HasSpawned && (type == 2) && pPlayer->IsAlive() && (teamed == 1 && ((!strncmp(pPlayer->m_szTeamName,"Goa\'uld",7))) || (teamed == 2 && (!strncmp(pPlayer->m_szTeamName,"Torri",5)))))
	{
		pPlayer->TakeDamage( pPlayer->pev, pPlayer->pev, 5000, DMG_CRUSH );
	}

	if (pPlayer->nextspawntry < gpGlobals->time && !pPlayer->IsAlive())
	{
	if (!pPlayer->donetherun && !g_fGameOver)
        pPlayer->ShowVGUIMenu(11);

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
	if ((!strncmp(pPlayer->m_szTeamName,"Goa\'uld",7)))
		mayrespawn = true;
	if ((!strncmp(pPlayer->m_szTeamName,"Torri",5)))
		mayrespawn = true;

	if (type == 2 && pPlayer->HasSpawned)
	{
		if (teamed == 1 && (!strncmp(pPlayer->m_szTeamName,"Goa\'uld",7)))
            mayrespawn = false;
		if (teamed == 2 && (!strncmp(pPlayer->m_szTeamName,"Torri",5)))
            mayrespawn = false;
	}

	if (type == 4 && pPlayer->HasSpawned)
	{
		if (SetTurnState && (!strncmp(pPlayer->m_szTeamName,"Goa\'uld",7)))
            mayrespawn = false;
		if (!SetTurnState && (!strncmp(pPlayer->m_szTeamName,"Torri",5)))
            mayrespawn = false;
	}

	if (mayrespawn)
	{
    ChangePlayerTeam(pPlayer, pPlayer->m_szTeamName, FALSE, FALSE);

	if (!pPlayer->IsAlive() && pPlayer->IsObserver())
	{
	    respawn(pPlayer->pev, FALSE );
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
BOOL CStargateTeamCP::IsTeamplay( void )
{
	return TRUE;
}

//=========================================================
//=========================================================

BOOL CStargateTeamCP::FPlayerCanTakeDamage( CBasePlayer *pPlayer, CBaseEntity *pAttacker )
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
int CStargateTeamCP::PlayerRelationship( CBaseEntity *pPlayer, CBaseEntity *pTarget )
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
BOOL CStargateTeamCP::ShouldAutoAim( CBasePlayer *pPlayer, edict_t *target )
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
int CStargateTeamCP::IPointsForKill( CBasePlayer *pAttacker, CBasePlayer *pKilled )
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
const char *CStargateTeamCP::GetTeamID( CBaseEntity *pEntity )
{
	if ( pEntity == NULL || pEntity->pev == NULL )
		return "";

	// return their team name
	return pEntity->TeamID();
}


int CStargateTeamCP::GetTeamIndex( const char *pTeamName )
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


const char *CStargateTeamCP::GetIndexedTeamName( int teamIndex )
{
	if ( teamIndex < 0 || teamIndex >= num_teams )
		return "";

	return team_names[ teamIndex ];
}


BOOL CStargateTeamCP::IsValidTeam( const char *pTeamName ) 
{
	if ( !m_teamLimit )	// Any team is valid if the teamlist isn't set
		return TRUE;

	return ( GetTeamIndex( pTeamName ) != -1 ) ? TRUE : FALSE;
}

const char *CStargateTeamCP::TeamWithFewestPlayers( void )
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
void CStargateTeamCP::RecountTeams( bool bResendInfo )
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
    int teamer;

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
			}
		}
	}
	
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
