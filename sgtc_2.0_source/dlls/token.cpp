#include	"extdll.h"
#include	"util.h"
#include	"cbase.h"
#include	"schedule.h"
#include    "weapons.h"
#include    "monsters.h"
#include    "nodes.h"
#include    "player.h"
#include    "effects.h"
#include    "gamerules.h"
#include    "soundent.h"
#include    "triggers.h"

extern Vector Endo_HorizonSwing(Vector C, Vector P, int angle);
extern int Endo_distance3d(Vector first, Vector second);
extern int Endo_intconstrain(int min, int max, int number);
extern Vector Endo_InverseVelocity(Vector Velocity, int mode);
extern Vector Endo_InverseAngle(Vector Angle, int mode);
extern float Endo_takefromlarger(int first, int second);
extern Vector firstplace, LastKeyPlace;
extern bool bomby;
extern int g_mapmode;
extern cvar_t gamemodex;

int GlobalBombState=0;
extern int GameModeSet;

#define SF_ALL_STARTON		0x0002

LINK_ENTITY_TO_CLASS( game_nuke, CToken );

void CToken :: Spawn( void )
{
    Precache();
	SET_MODEL(ENT(pev), "models/bomb.mdl");
	pev->classname = MAKE_STRING( "game_nuke" );
	
	pev->takedamage     = false;
	pev->health			= 100;
	pev->view_ofs		= Vector ( 0, 0, 0 );
	
	pev->movetype = MOVETYPE_NONE;
	pev->solid = SOLID_BBOX;
    pev->renderamt = 255;

    UTIL_SetOrigin( pev, pev->origin );
    UTIL_SetSize(pev, Vector( -18, -2, 0), Vector(18, 2, 12));
	
	//pev->origin.z -= 128;

	pev->nextthink = gpGlobals->time + 0.1;
	SetThink( &CToken ::Think );
}

void CToken :: Precache( void )
{
PRECACHE_MODEL("models/bomb.mdl");
PRECACHE_SOUND("misc/nukepower.wav");
PRECACHE_SOUND("items/cliprelease1.wav");
}

bool CToken :: Activator( CBaseEntity *pActivator )
{
	bool hasdone=false;
    if (!pActivator->IsPlayer() || Endo_distance3d(pActivator->pev->origin, pev->origin) > 60 || (Endo_takefromlarger(pActivator->pev->origin.z, pev->origin.z) > 60))
       return false;
    
	CBasePlayer *pOtherr;
	pOtherr = (CBasePlayer*)pActivator;
	
	if (pOtherr->m_rgItems[ITEM_SECURITY]>0)
	{
		if (pOtherr->progress > 99)
		{
		pOtherr->m_rgItems[ITEM_SECURITY] = 0;
		if (!hasdone)
		{
		   ((CBasePlayer *)pActivator)->Weapon_Points += 4;
		   SUB_UseTargets( this, USE_TOGGLE, 0 );
		}
		hasdone=true;
		return true;
		}
		else
		{
           pOtherr->progress++;
		   pOtherr->resetpbartime = gpGlobals->time + 0.15;
		   return false;
		}
	}
	return false;
}

void CToken::KeyValue( KeyValueData *pkvd )
{
	if (FStrEq(pkvd->szKeyName, "countdown"))
	{
		countdowntime = atof(pkvd->szValue);
		pkvd->fHandled = TRUE;
	}
	else
		CToken::KeyValue( pkvd );
}

void CToken::Deconax( void )
{
		pev->renderfx = kRenderFxNone; 
		pev->rendermode = kRenderNormal;
        pev->renderamt = 255;

		pev->health = 100;
}

void CToken :: Think( void )
{
int countdowntimex = Endo_intconstrain(5, 120, countdowntime);

CBasePlayer *pScaned=NULL;

if (pev->health == 30)
       Deconax();

    if (pev->health == 50)
	{
		pScaned=NULL;

		pev->renderfx = kRenderFxNone; 
		pev->rendermode = kRenderNormal;
        pev->renderamt = 255;

        while ((pScaned = (CBasePlayer*)UTIL_FindEntityByClassname( pScaned, "player" )) != NULL)
		{ 
			CBasePlayer *pScanedx=NULL;
			while ((pScanedx = (CBasePlayer*)UTIL_FindEntityByClassname( pScanedx, "player" )) != NULL)
			      pScanedx->m_rgItems[ITEM_SECURITY]=0;

		    CBaseEntity *pEntityd=NULL;
            while ((pEntityd = UTIL_FindEntityByClassname( pEntityd, "item_objective" )) != NULL)
                  UTIL_Remove( pEntityd );

			CBaseEntity *pKey = CBaseEntity::Create( "item_objective", firstplace, Vector(0,0,0) );
            LastKeyPlace = firstplace;

			bomby = false;

			if ((pScaned->Nukeproof < gpGlobals->time))
			{
		    UTIL_ScreenFade( pScaned, Vector(255,255,255), 0.5, 4.7, 255, 0x0000 );
			pScaned->TakeDamage( pScaned->pev, pev, 10000, DMG_CLUB );
			}
		}
        pev->health = 100;
		g_pGameRules->Goal( 2 );
	}

    pev->nextthink = gpGlobals->time + 0.1;

	//check for key holders
	pScaned=NULL;
    while ((pScaned = (CBasePlayer*)UTIL_FindEntityByClassname( pScaned, "player" )) != NULL)
	{
        if (Activator( pScaned ))
	 	    pev->health = 50;
	}

	if (pev->health == 50)
	{
        pev->nextthink = gpGlobals->time + countdowntimex;
		//arming sound here
		MESSAGE_BEGIN( MSG_PVS, SVC_TEMPENTITY, pev->origin);
		WRITE_BYTE(TE_DLIGHT);
		WRITE_COORD(pev->origin.x);	// X
		WRITE_COORD(pev->origin.y);	// Y
		WRITE_COORD(pev->origin.z);	// Z
		WRITE_BYTE( 70 );		// radius * 0.1
		WRITE_BYTE( 255 );		// r
		WRITE_BYTE( 104 );		// g
		WRITE_BYTE( 40 );		// b
		WRITE_BYTE( (countdowntimex * 10) * 2); // time * 10
		WRITE_BYTE( 0 );		// decay * 0.1
	    MESSAGE_END( );

	    pev->renderfx = kRenderFxGlowShell; 
        pev->renderamt = 10; 
        pev->rendercolor.x = 255 ; //r
        pev->rendercolor.y = 104 ; //g
        pev->rendercolor.z = 40 ; //b
	   
		EMIT_SOUND(ENT(pev), CHAN_VOICE, "misc/nukepower.wav", 1.0, ATTN_NORM);
		EMIT_SOUND(ENT(pev), CHAN_BODY, "items/cliprelease1.wav", 1.0, ATTN_NORM);

		UTIL_ScreenShake( pev->origin, 10.0, (countdowntimex * 10) * 2, countdowntimex, 2000 );
        LastKeyPlace = firstplace;
		GlobalBombState = 2;

		bomby = true;
	}
}


/*
class CSpecialTeleport : public CBaseTrigger
{
public:
	void Spawn( void );
	void TeleportTouch( CBaseEntity *pOther );
    void Think( void );
	void KeyValue( KeyValueData *pkvd );

	void Use( CBaseEntity *pActivator, CBaseEntity *pCaller, USE_TYPE useType, float value )
	{ 
		if (useType == USE_TOGGLE)
    		Disabled = !Disabled; 
		else if (useType == USE_ON)
            Disabled = false;
		else if (useType == USE_OFF)
			Disabled = true;
	};
    void Reset( void ) { Disabled = !(pev->spawnflags & SF_ALL_STARTON); };

	bool Disabled;
	const char *lasttarget;
	int Reverse, players;
	CBaseEntity *pStart;
	CBaseEntity *pTargetm;
};*/
LINK_ENTITY_TO_CLASS( special_teleport_in, CSpecialTeleport );

void CSpecialTeleport :: Think( void )
{
	pev->nextthink = gpGlobals->time + 0.5;
}

void CSpecialTeleport :: TeleportTouch( CBaseEntity *pOther )
{
	if (Disabled)
		return;

	if (!pOther || pOther == NULL)
		return;

	if (pStart == NULL)
	{
		    CBaseEntity *pSource = NULL;
			while ((pSource = UTIL_FindEntityByTargetname( pSource, STRING(pev->message) )) != NULL)
	          pStart = pSource;	    
	}
	if (pTargetm == NULL || STRING(pev->target) != lasttarget)
	{
			CBaseEntity *pScaned2 = NULL;
			while ((pScaned2 = UTIL_FindEntityByTargetname( pScaned2, STRING(pev->target) )) != NULL)
				pTargetm = pScaned2;
			lasttarget = STRING(pev->target);
	}

	if (pTargetm == NULL || pStart == NULL)
	    return;

	CBasePlayer *pPlyr = NULL;
	CSatchelCharge *pSat = NULL;
	CBaseEntity *pScaned = NULL;
	CLanceProj *pProj = NULL;
	CBigLanceProj *pProjm = NULL;
	CEject *pEjected = NULL;
	Vector offset, ShouldBe;
	char *classer;
    
	int limit = 1;
    if (players > 0)
		limit = 0;

	for (int i = 0 + limit; i < 16; i++)
	{
    switch (i)
	{
	case 0:  classer = "player";           break;
	case 1:  classer = "grenade";          break;
	case 2:  classer = "larve";            break;
	case 3:  classer = "lance_proj";       break;
	case 4:  classer = "reetou_proj";      break;
	case 5:  classer = "monster_satchel";  break;
	case 6:  classer = "func_pushable";    break;
	case 7:  classer = "func_train";       break;
	case 8:  classer = "monster_tac";      break;
	case 9:  classer = "monster_mine";     break;
	case 10: classer = "func_breakable";   break;
	case 11: classer = "game_nuke";        break;
	case 12: classer = "big_lance_proj";   break;
	case 13: classer = "temp_eject";       break;
	case 14: classer = "zat_proj";		   break;
	case 15: classer = "monster_zatboom";  break;
	}

	while ((pScaned = UTIL_FindEntityByClassname( pScaned, classer )) != NULL)
	{
		if (pScaned == pOther)
		{
        offset.x = pScaned->pev->origin.x - pStart->pev->origin.x;
		offset.y = pScaned->pev->origin.y - pStart->pev->origin.y;
		offset.z = pScaned->pev->origin.z - pStart->pev->origin.z;

		ShouldBe.x = pTargetm->pev->origin.x + offset.x;
		ShouldBe.y = pTargetm->pev->origin.y + offset.y;
		ShouldBe.z = pTargetm->pev->origin.z + offset.z;

        pScaned->pev->origin = ShouldBe;

		if (Reverse)
		{
			pScaned->pev->angles = Endo_InverseAngle( pScaned->pev->angles, 0 );
			pScaned->pev->v_angle = Endo_InverseAngle( pScaned->pev->v_angle, 0 );
		}

		if (i == 6)
			pScaned->pev->velocity = pScaned->pev->velocity * 5.0;

		if (Reverse && i != 13)
            pScaned->pev->velocity = Endo_InverseVelocity( pScaned->pev->velocity, 2 );
		
		switch (i)
		{
		case 0:
		    pPlyr = (CBasePlayer *)pScaned;
			pPlyr->m_IsShielded = false;
			break;
		case 3:
			pProj = (CLanceProj *)pScaned;
			if (Reverse)
			   pProj->accel0 = Endo_InverseVelocity( pProj->accel0, 2 );
			break;
		case 5:
		    pSat = (CSatchelCharge *)pScaned;
			pSat->Unstick();
			break;
		case 12:
			pProjm = (CBigLanceProj *)pScaned;
			if (Reverse)
			   pProjm->accel0 = Endo_InverseVelocity( pProjm->accel0, 2 );
			break;
		case 13:
  		    pEjected = (CEject *)pScaned;
	        if (pEjected->Loaded)
			{
				if (Reverse)
			        pEjected->Direction = Endo_InverseVelocity( pEjected->Direction, 2 );

				UTIL_MakeVectors( pEjected->Direction );

				FireBullets( 1, pEjected->pev->origin + gpGlobals->v_forward * 12, pEjected->Direction, VECTOR_CONE_0DEGREES, 8192, pEjected->i_varA, pEjected->i_varC, pEjected->i_varB, VARS(pEjected->pev->owner) );
				UTIL_Remove(pEjected);
			}
			break;
		case 14:
			pScaned->SpecialSettings[9] = 1;
			break;
		}
	}
	}
	}
}

void CSpecialTeleport ::KeyValue( KeyValueData *pkvd )
{
	if (FStrEq(pkvd->szKeyName, "reverse"))
	{
		Reverse = atoi(pkvd->szValue);
		pkvd->fHandled = TRUE;
	}
	else if (FStrEq(pkvd->szKeyName, "players"))
	{
		players = atoi(pkvd->szValue);
		pkvd->fHandled = TRUE;
	}
	else 
		CBaseToggle::KeyValue( pkvd );
}

void CSpecialTeleport :: Spawn( void )
{
	InitTrigger();
	pStart = NULL;
	Disabled = true;
	SetTouch( &CSpecialTeleport ::TeleportTouch );
	SetThink( &CSpecialTeleport ::Think);
	SetUse( &CSpecialTeleport ::Use );
	pev->takedamage = DAMAGE_NO;
	pev->health = 100;
    CSpecialTeleport::Think();
	pev->nextthink = gpGlobals->time + 0.1;

	if (pev->spawnflags & SF_ALL_STARTON)
		Disabled = false;
}


LINK_ENTITY_TO_CLASS( info_cap_rules, CCapInfo );

void CCapInfo ::KeyValue( KeyValueData *pkvd )
{
	if (FStrEq(pkvd->szKeyName, "type"))
	{
		type = atoi(pkvd->szValue);
		pkvd->fHandled = TRUE;
	}
	else if (FStrEq(pkvd->szKeyName, "m_team"))
	{
		m_team = atoi(pkvd->szValue);
		pkvd->fHandled = TRUE;
	}
	else 
		CBaseEntity::KeyValue( pkvd );
}

void CCapInfo :: Spawn( void )
{
    CCapInfo::Think();
	pev->nextthink = gpGlobals->time + 0.1;
}



class CModeRelay : public CBaseEntity
{
public:
	void Spawn( void );
	void KeyValue( KeyValueData *pkvd );
    void Use( CBaseEntity *pActivator, CBaseEntity *pCaller, USE_TYPE useType, float value );

    int mode_a, mode_b, mode_c, mode_d, mode_e, mode_f/*, fireonnew*/;
	int triggerstate;
};

LINK_ENTITY_TO_CLASS( mode_relay, CModeRelay );

void CModeRelay ::KeyValue( KeyValueData *pkvd )
{
	if (FStrEq(pkvd->szKeyName, "mode_a"))
	{
		mode_a = atoi(pkvd->szValue);
		pkvd->fHandled = TRUE;
	}
	else if (FStrEq(pkvd->szKeyName, "mode_b"))
	{
		mode_b = atoi(pkvd->szValue);
		pkvd->fHandled = TRUE;
	}
	else if (FStrEq(pkvd->szKeyName, "mode_c"))
	{
		mode_c = atoi(pkvd->szValue);
		pkvd->fHandled = TRUE;
	}
	else if (FStrEq(pkvd->szKeyName, "mode_d"))
	{
		mode_d = atoi(pkvd->szValue);
		pkvd->fHandled = TRUE;
	}
	else if (FStrEq(pkvd->szKeyName, "mode_e"))
	{
		mode_e = atoi(pkvd->szValue);
		pkvd->fHandled = TRUE;
	}
	else if (FStrEq(pkvd->szKeyName, "mode_f"))
	{
		mode_f = atoi(pkvd->szValue);
		pkvd->fHandled = TRUE;
	}
	else if (FStrEq(pkvd->szKeyName, "triggerstate"))
	{
		triggerstate = atoi(pkvd->szValue);
		pkvd->fHandled = TRUE;
	}
/*	else if (FStrEq(pkvd->szKeyName, "fireonnew"))
	{
		fireonnew = atoi(pkvd->szValue);
		pkvd->fHandled = TRUE;
	}*/
	else 
		CBaseEntity::KeyValue( pkvd );
}

void CModeRelay :: Use( CBaseEntity *pActivator, CBaseEntity *pCaller, USE_TYPE useType, float value )
{
	bool isok=false;

	if (mode_a > 0 && GameModeSet == 0)
		isok=true;
	if (mode_b > 0 && GameModeSet == 1)
		isok=true;
	if (mode_c > 0 && GameModeSet == 2)
		isok=true;
	if (mode_d > 0 && GameModeSet == 3)
		isok=true;
	if (mode_e > 0 && GameModeSet == 4)
		isok=true;
	if (mode_f > 0 && g_mapmode == 2 )
		isok=true;

	if (isok)
	{
		if (triggerstate == 0)
            SUB_UseTargets( this, USE_OFF, 0 );
		if (triggerstate == 1)
            SUB_UseTargets( this, USE_ON, 0 );
		if (triggerstate == 2)
            SUB_UseTargets( this, USE_TOGGLE, 0 );
	}
}

void CModeRelay :: Spawn( void )
{
    CModeRelay::Think();
	SetUse( &CModeRelay ::Use );
	pev->nextthink = gpGlobals->time + 0.5;
}

LINK_ENTITY_TO_CLASS( entity_spawn_round, CEntSpawn );

void CEntSpawn :: Event( void )
{
    CBaseEntity *pObject = CBaseEntity::Create( EntityName, pev->origin, pev->angles );
}

void CEntSpawn :: Spawn( void )
{
	EntityName = (char *)STRING(pev->message);
	pev->nextthink = gpGlobals->time + 0.1;
}

LINK_ENTITY_TO_CLASS( temp_eject, CEject );

void CEject :: Think( void )
{
	if (pev->nextthink < gpGlobals->time && Loaded)
        UTIL_Remove( this );
}

void CEject :: Spawn( void )
{
	pev->movetype = MOVETYPE_BOUNCE;
	pev->solid = SOLID_BBOX;

	SET_MODEL(ENT(pev), "sprites/zatimpact.spr");
	UTIL_SetSize(pev, g_vecZero, g_vecZero );
	pev->effects |= EF_NODRAW;
	pev->angles = g_vecZero;
	pev->rendermode = kRenderTransAdd;
	pev->renderamt = 0;

	UTIL_SetOrigin( pev, pev->origin );

	pev->classname = MAKE_STRING("temp_eject");

	SetThink( &CEject::Think );

	pev->nextthink = gpGlobals->time + 0.5;
}