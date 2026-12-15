#include	"extdll.h"
#include	"util.h"
#include	"cbase.h"
#include	"monsters.h"
#include	"weapons.h"
#include	"soundent.h"
#include	"animation.h"
#include	"gamerules.h"
#include	"schedule.h"
#include	"game.h"

extern int Endo_roundto(int input);
extern int Endo_intconstrain(int min, int max, int number);

extern int gmsgGtickets;
extern int gmsgTtickets;
extern int G_players, T_players;
extern int G_players_focused, T_players_focused;
extern int T_tickets, G_tickets;

extern cvar_t hpstruct;

// Struct Position Markers Used By Mappers

//Conflictmode stuff
class CGouStruct : public CBaseEntity  //endocode
{
public:
	void Spawn( void );
	void Think();
	int Classify ( void );
};

class CTauStruct : public CBaseEntity  //endocode
{
public:
	void Spawn( void );
	void Think();
	int Classify ( void );
};

class CGouStructActual : public CBaseMonster  //endocode
{
public:
	void Spawn( void );
	void Precache( void );
	void Think( void );
	int Classify ( void );
	int	TakeDamage( entvars_t *pevInflictor, entvars_t *pevAttacker, float flDamage, int bitsDamageType );
	void TraceAttack( entvars_t *pevAttacker, float flDamage, Vector vecDir, TraceResult *ptr, int bitsDamageType);
    
	int lasthealth, starthealth, lastread;
	bool muchdead;
	int m_Glass;
	float healper;
};

class CGouStructActualsb : public CBaseEntity  //endocode
{
public:
	void Spawn( void );
	void Think();
	int Classify ( void );
};

class CTauStructActual : public CBaseMonster  //endocode
{
public:
	void Spawn( void );
	void Precache( void );
	void Think( void );
	//void RunAI( void );
	int Classify ( void );
	int	TakeDamage( entvars_t *pevInflictor, entvars_t *pevAttacker, float flDamage, int bitsDamageType );
	void TraceAttack( entvars_t *pevAttacker, float flDamage, Vector vecDir, TraceResult *ptr, int bitsDamageType);

	int lasthealth, starthealth, lastread;
	bool muchdead;
	int m_Glass;
	float healper;
};

class CTauStructActualsb : public CBaseEntity  //endocode
{
public:
	void Spawn( void );
	void Think();
	int Classify ( void );
};

//end classes




LINK_ENTITY_TO_CLASS( struct_goa, CGouStruct );

int	CGouStruct :: Classify ( void )
{
	return CLASS_NONE;
}

void CGouStruct :: Think( void )
{
pev->nextthink = gpGlobals->time + 10.0;
}

void CGouStruct :: Spawn( void )
{
	pev->solid			= SOLID_NOT;
	pev->movetype		= MOVETYPE_NONE;
	pev->health			= 100;
    pev->renderamt      = 0;
	pev->rendermode     = kRenderTransAdd;
}

LINK_ENTITY_TO_CLASS( struct_tau, CTauStruct );

int	CTauStruct :: Classify ( void )
{
	return CLASS_NONE;
}

void CTauStruct :: Think( void )
{
pev->nextthink = gpGlobals->time + 10.0;
}

void CTauStruct :: Spawn( void )
{
	pev->solid			= SOLID_NOT;
	pev->movetype		= MOVETYPE_NONE;
	pev->health			= 100;
    pev->renderamt      = 0;
	pev->rendermode     = kRenderTransAdd;
}

// End of markers

// Start of: Actual Structures

LINK_ENTITY_TO_CLASS( struct_goa_actual, CGouStructActual );

int	CGouStructActual :: Classify ( void )
{
	return CLASS_HUMAN_MILITARY;
}

void CGouStructActual:: Think( void )
{
	//CBaseMonster :: RunAI();

pev->owner = NULL;
if (!muchdead)
{
	Vector mop=pev->origin;
    mop.y -= 5;
	mop.z += 33;
	mop.x -= 13;

	Vector mopped=mop;
    mopped.x += 20; mopped.y += 9; mopped.z += 75; 
	UTIL_Bubbles( mop, mopped, 50 );
}

if (lasthealth > (int)pev->health)
	healper = gpGlobals->time + 20.0;

if (healper < gpGlobals->time && (int)pev->health != starthealth)
	pev->health = (int)starthealth;

if (lasthealth != (int)pev->health)
{
	if ( (int)pev->health < 1 )
	{
		pev->health = 0;
		if (!muchdead)
		{
			ResetSequenceInfo();
            pev->sequence = 1;
			pev->frame = 0;
			pev->framerate = 1.0;
	        CBaseEntity *pEntity = NULL;
	        while ((pEntity = UTIL_FindEntityByClassname( pEntity, "struct_goa_actual_sub" )) != NULL)
		          UTIL_Remove( pEntity );

			int pitch;
	        pitch = 95 + RANDOM_LONG(0,29);

	        if (pitch > 97 && pitch < 103)
		        pitch = 100;

	        Vector mop=pev->origin;
            mop.y -= 1;
	        mop.z += 33+47;
	        mop.x -= 3;

			switch ( RANDOM_LONG(0,1) )
			{
		    case 0:	EMIT_SOUND_DYN(ENT(pev), CHAN_VOICE, "debris/bustglass1.wav", 0.9, ATTN_NORM, 0, pitch);	
			break;
		    case 1:	EMIT_SOUND_DYN(ENT(pev), CHAN_VOICE, "debris/bustglass2.wav", 0.9, ATTN_NORM, 0, pitch);	
			break;
			}

		MESSAGE_BEGIN( MSG_PVS, SVC_TEMPENTITY, mop );
		WRITE_BYTE( TE_BREAKMODEL);
		WRITE_COORD( mop.x );
		WRITE_COORD( mop.y );
		WRITE_COORD( mop.z );
		WRITE_COORD( 8 );
		WRITE_COORD( 8 );
		WRITE_COORD( 8 );
		WRITE_COORD( 0 ); 
		WRITE_COORD( 0 );
		WRITE_COORD( -200 );
		WRITE_BYTE( 20 ); 
		WRITE_SHORT( m_Glass );	//model id#
		WRITE_BYTE( 4 );	// let client decide
		WRITE_BYTE( 25 );// 2.5 seconds
		WRITE_BYTE( BREAK_GLASS );
	    MESSAGE_END();

			g_pGameRules->Goal( 2 );
			muchdead = true;
		}
	}

	if (pev->health != starthealth && lastread && ((((int)pev->health) * 100)/starthealth) > lastread )
	{
	    pev->team=0;
        TakeDamage( pev, pev, (int)pev->health + 10, DMG_CLUB);
		pev->health = 1;
		MESSAGE_BEGIN( MSG_ALL, gmsgGtickets );
	    WRITE_BYTE( 0 );
	    MESSAGE_END();
		G_tickets = 0;
	}
	else
	{
	if ( (int)pev->health < 1 )
	{
		pev->health = 1;
		MESSAGE_BEGIN( MSG_ALL, gmsgGtickets );
	    WRITE_BYTE( 0 );
	    MESSAGE_END();
		G_tickets = 0;
	}
    else
	{
	    MESSAGE_BEGIN( MSG_ALL, gmsgGtickets );
	    if (((((int)pev->health) * 100)/starthealth) >= 1 && !muchdead)
		{
		   WRITE_BYTE( (int)((((int)pev->health) * 100)/starthealth) );
		   G_tickets = (int)((((int)pev->health) * 100)/starthealth);
		}
    	else
		{
	       WRITE_BYTE( 1 );
		   G_tickets = 1;
		}
		MESSAGE_END();
	}
	}
	lastread = (((int)pev->health) * 100)/starthealth;
	if (lastread < 1)
		lastread = 1;
}
lasthealth = (int)pev->health;
if (pev->sequence == 0)
    pev->framerate = 0.2;

pev->nextthink = gpGlobals->time + 0.3;
}

void CGouStructActual :: Precache( void )
{
	PRECACHE_MODEL("models/goabox.mdl");
	PRECACHE_MODEL("models/goaboxg.mdl");
	
	m_Glass = PRECACHE_MODEL( "models/glassgibs.mdl" );
	
	PRECACHE_SOUND("debris/bustglass1.wav");
	PRECACHE_SOUND("debris/bustglass2.wav");
}

void CGouStructActual :: Spawn( void )
{
	Precache();
	SET_MODEL(ENT(pev), "models/goabox.mdl");
	UTIL_SetSize(pev, Vector(-32, -32, 0), Vector(32, 32, 100));

	pev->movetype		= MOVETYPE_FLY;
	pev->solid			= SOLID_SLIDEBOX;
	pev->takedamage		= DAMAGE_AIM;
	m_MonsterState		= MONSTERSTATE_NONE;
	m_bloodColor		= DONT_BLEED;

	starthealth = 0;

	if (hpstruct.value > 0)
	   pev->health = pev->max_health = starthealth = lasthealth = Endo_intconstrain(50, 10000, hpstruct.value);
    else if (T_players < 1)
	   pev->health = pev->max_health = starthealth = lasthealth = 1000 * 2;
    else
	   pev->health = pev->max_health = starthealth = lasthealth = T_players * 1000 * 2;


	pev->sequence = 0;

	MonsterInit();
	//SetThink( &CGouStructActual :: Think );
}

int CGouStructActual :: TakeDamage( entvars_t* pevInflictor, entvars_t* pevAttacker, float flDamage, int bitsDamageType )
{
	if (muchdead)
		return 0;

	if (pevAttacker->team != 1)
	{
	if (!((bitsDamageType & DMG_CLUB) || (bitsDamageType & DMG_SLASH)))
		return 0;
	}
	else
		flDamage = 0;


	while ((int)pev->health - flDamage < 0)
        flDamage--;

	return CBaseMonster :: TakeDamage ( pevInflictor, pevAttacker, flDamage, bitsDamageType );
}

void CGouStructActual :: TraceAttack( entvars_t *pevAttacker, float flDamage, Vector vecDir, TraceResult *ptr, int bitsDamageType)
{
    UTIL_Ricochet( ptr->vecEndPos, 1.0 );
	CBaseMonster::TraceAttack( pevAttacker, flDamage, vecDir, ptr, bitsDamageType );
}

LINK_ENTITY_TO_CLASS( struct_goa_actual_sub, CGouStructActualsb );

int	CGouStructActualsb :: Classify ( void )
{
	return CLASS_HUMAN_MILITARY;
}

void CGouStructActualsb :: Think( void )
{
pev->nextthink = gpGlobals->time + 0.3;
}

void CGouStructActualsb :: Spawn( void )
{
	SET_MODEL(ENT(pev), "models/goaboxg.mdl");

	pev->solid			= SOLID_NOT;
	pev->movetype		= MOVETYPE_NOCLIP;
	pev->takedamage     = DAMAGE_NO;
	pev->renderamt      = 120;
	pev->rendermode     = kRenderTransTexture;
}


LINK_ENTITY_TO_CLASS( struct_tau_actual, CTauStructActual );

int	CTauStructActual :: Classify ( void )
{
	return CLASS_HUMAN_MILITARY;
}

void CTauStructActual :: Think( void )
{
pev->owner = NULL;
if ( (int)pev->health < 50 && RANDOM_LONG(0,2) == 1)
{
   Vector vecZon = pev->origin;
   vecZon.x = (vecZon.x - 32) + RANDOM_LONG(0,64);
   vecZon.y = (vecZon.y - 32) + RANDOM_LONG(0,64);
   vecZon.z = vecZon.z + RANDOM_LONG(0,100);
   UTIL_Sparks( vecZon );

   	        int pitchx;
	        pitchx = 95 + RANDOM_LONG(0,29);

	        if (pitchx > 97 && pitchx < 103)
		        pitchx = 100;
			switch ( RANDOM_LONG(0,2) )
			{
		    case 0:	EMIT_SOUND_DYN(ENT(pev), CHAN_BODY, "buttons/spark1.wav", 1.0, ATTN_NORM, 0, pitchx);	
			break;
		    case 1:	EMIT_SOUND_DYN(ENT(pev), CHAN_BODY, "buttons/spark2.wav", 1.0, ATTN_NORM, 0, pitchx);	
			break;
		    case 2:	EMIT_SOUND_DYN(ENT(pev), CHAN_BODY, "buttons/spark3.wav", 1.0, ATTN_NORM, 0, pitchx);	
			break;
			}

}

if (lasthealth > (int)pev->health)
	healper = gpGlobals->time + 20.0;

if (healper < gpGlobals->time && (int)pev->health != starthealth)
	pev->health = (int)starthealth;

if (lasthealth != (int)pev->health)
{
	if ( (int)pev->health < 1)
	{
		pev->health = 0;
		if (!muchdead)
		{
			ResetSequenceInfo();
            pev->sequence = 1;
			pev->framerate = 0.8;
	        CBaseEntity *pEntity = NULL;
	        while ((pEntity = UTIL_FindEntityByClassname( pEntity, "struct_tau_actual_sub" )) != NULL)
		          UTIL_Remove( pEntity );

			int pitch;
	        pitch = 95 + RANDOM_LONG(0,29);

	        if (pitch > 97 && pitch < 103)
		        pitch = 100;

	        Vector mop=pev->origin;
            mop.y -= 1;
	        mop.z += 33+47;
	        mop.x -= 3;

			switch ( RANDOM_LONG(0,1) )
			{
		    case 0:	EMIT_SOUND_DYN(ENT(pev), CHAN_VOICE, "debris/bustglass1.wav", 1.0, ATTN_NORM, 0, pitch);	
			break;
		    case 1:	EMIT_SOUND_DYN(ENT(pev), CHAN_VOICE, "debris/bustglass2.wav", 1.0, ATTN_NORM, 0, pitch);	
			break;
			}

            int pitcher;
	        pitcher = 95 + RANDOM_LONG(0,29);

	        if (pitcher > 97 && pitcher < 103)
		        pitcher = 100;
			switch ( RANDOM_LONG(0,2) )
			{
		    case 0:	EMIT_SOUND_DYN(ENT(pev), CHAN_STATIC, "buttons/spark1.wav", 1.0, ATTN_NORM, 0, pitcher);	
			break;
		    case 1:	EMIT_SOUND_DYN(ENT(pev), CHAN_STATIC, "buttons/spark2.wav", 1.0, ATTN_NORM, 0, pitcher);	
			break;
		    case 2:	EMIT_SOUND_DYN(ENT(pev), CHAN_STATIC, "buttons/spark3.wav", 1.0, ATTN_NORM, 0, pitcher);	
			break;
			}

			Vector vecZon;
            for (int ii=0 ; ii < 4 + RANDOM_LONG(0,5) ; ii++)
			{
            vecZon = pev->origin;
            vecZon.x = (vecZon.x - 32) + RANDOM_LONG(0,64);
            vecZon.y = (vecZon.y - 32) + RANDOM_LONG(0,64);
            vecZon.z = vecZon.z + RANDOM_LONG(0,100);
            UTIL_Sparks( vecZon );
			}

		MESSAGE_BEGIN( MSG_PVS, SVC_TEMPENTITY, mop );
		WRITE_BYTE( TE_BREAKMODEL);
		WRITE_COORD( mop.x );
		WRITE_COORD( mop.y );
		WRITE_COORD( mop.z );
		WRITE_COORD( 15 );
		WRITE_COORD( 15 );
		WRITE_COORD( 15 );
		WRITE_COORD( 0 ); 
		WRITE_COORD( 0 );
		WRITE_COORD( -200 );
		WRITE_BYTE( 20 ); 
		WRITE_SHORT( m_Glass );	//model id#
		WRITE_BYTE( 10 );	// let client decide
		WRITE_BYTE( 25 );// 2.5 seconds
		WRITE_BYTE( BREAK_GLASS );
	    MESSAGE_END();

			g_pGameRules->Goal( 1 );
			muchdead = true;
		}
	}

	if ( pev->health != starthealth && lastread && ((((int)pev->health) * 100)/starthealth) > lastread )
	{
	    pev->team=0;
        TakeDamage( pev, pev, (int)pev->health + 10, DMG_CLUB);
		pev->health = 1;
		MESSAGE_BEGIN( MSG_ALL, gmsgTtickets );
	    WRITE_BYTE( 0 );
	    MESSAGE_END();
		T_tickets = 0;
	}
	else
	{
	if ( (int)pev->health < 1 )
	{
		pev->health = 1;
		MESSAGE_BEGIN( MSG_ALL, gmsgTtickets );
	    WRITE_BYTE( 0 );
	    MESSAGE_END();
		T_tickets = 0;
	}
    else
	{
	    MESSAGE_BEGIN( MSG_ALL, gmsgTtickets );
	    if (((((int)pev->health) * 100)/starthealth) >= 1 && !muchdead)
		{
		   WRITE_BYTE( (int)((((int)pev->health) * 100)/starthealth) );
		   T_tickets = (int)((((int)pev->health) * 100)/starthealth);
		}
    	else
		{
	       WRITE_BYTE( 1 );
		   T_tickets = 1;
		}
		MESSAGE_END();
	}
	}

	lastread = (((int)pev->health) * 100)/starthealth;
	if (lastread < 1)
		lastread = 1;
}

lasthealth = (int)pev->health;

if (pev->sequence == 0)
    pev->framerate = 0.2;

pev->nextthink = gpGlobals->time + 0.3;
}

void CTauStructActual :: Precache( void )
{
	PRECACHE_MODEL("models/taubox.mdl");
	PRECACHE_MODEL("models/tauboxg.mdl");
	PRECACHE_SOUND("debris/bustglass1.wav");
	PRECACHE_SOUND("debris/bustglass2.wav");
	m_Glass = PRECACHE_MODEL( "models/glassgibs.mdl" );
	PRECACHE_SOUND ("buttons/spark1.wav");
	PRECACHE_SOUND ("buttons/spark2.wav");
	PRECACHE_SOUND ("buttons/spark3.wav");
}

void CTauStructActual :: Spawn( void )
{
	Precache();
	SET_MODEL(ENT(pev), "models/taubox.mdl");
	UTIL_SetSize(pev, Vector(-37, -37, 0), Vector(37, 37, 100));

	pev->takedamage		= DAMAGE_AIM;
	pev->movetype		= MOVETYPE_FLY;
	pev->solid			= SOLID_SLIDEBOX;
	m_MonsterState		= MONSTERSTATE_NONE;
	m_bloodColor		= DONT_BLEED;

	lasthealth = starthealth = 0;
    
	if (hpstruct.value > 0)
	   pev->health = pev->max_health = starthealth = lasthealth = Endo_intconstrain(50, 10000, hpstruct.value) * 1.5;
    else if (G_players < 1)
	   pev->health = pev->max_health = starthealth = lasthealth = 1000 * 2.0;
    else
	   pev->health = pev->max_health = starthealth = lasthealth = G_players * 1000 * 2.0;

	pev->sequence = 0;

	MonsterInit();
	SetThink( &CTauStructActual :: Think );
}

int CTauStructActual :: TakeDamage( entvars_t* pevInflictor, entvars_t* pevAttacker, float flDamage, int bitsDamageType )
{
	if (muchdead)
		return 0;

	if (pevAttacker->team != 2)
	{
	if (!((bitsDamageType & DMG_CLUB) || (bitsDamageType & DMG_SLASH)))
		return 0;
	}
	else
		flDamage = 0;

	while (pev->health - flDamage < 0)
        flDamage--;

	return CBaseMonster :: TakeDamage ( pevInflictor, pevAttacker, flDamage, bitsDamageType );
}

void CTauStructActual :: TraceAttack( entvars_t *pevAttacker, float flDamage, Vector vecDir, TraceResult *ptr, int bitsDamageType)
{
    UTIL_Ricochet( ptr->vecEndPos, 1.0 );
	CBaseMonster::TraceAttack( pevAttacker, flDamage, vecDir, ptr, bitsDamageType );
}

LINK_ENTITY_TO_CLASS( struct_tau_actual_sub, CTauStructActualsb );

int	CTauStructActualsb :: Classify ( void )
{
	return CLASS_HUMAN_MILITARY;
}

void CTauStructActualsb :: Think( void )
{
		MESSAGE_BEGIN( MSG_PVS, SVC_TEMPENTITY, pev->origin);
		WRITE_BYTE(TE_DLIGHT);
		WRITE_COORD(pev->origin.x);	// X
		WRITE_COORD(pev->origin.y - 7);	// Y
		WRITE_COORD(pev->origin.z);	// Z
		WRITE_BYTE( 9 );		// radius * 0.1
		WRITE_BYTE( 0 );		// r
		WRITE_BYTE( 255 );		// g
		WRITE_BYTE( 0 );		// b
		WRITE_BYTE( 0.7 * 10);		// time * 10
		WRITE_BYTE( 0 );		// decay * 0.1
	    MESSAGE_END( );

pev->nextthink = gpGlobals->time + 0.5;
}

void CTauStructActualsb :: Spawn( void )
{
	SET_MODEL(ENT(pev), "models/tauboxg.mdl");

	pev->solid			= SOLID_NOT;;
	pev->movetype		= MOVETYPE_NOCLIP;
	pev->takedamage     = DAMAGE_NO;
	pev->renderamt      = 180;
	pev->rendermode = kRenderTransAdd;
	pev->rendercolor.x = 0;
	pev->rendercolor.y = 255;
	pev->rendercolor.z = 0;
}