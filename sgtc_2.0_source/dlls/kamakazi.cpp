/***
*
*	Endo
*	
****/

#include "extdll.h"
#include "util.h"
#include "cbase.h"
#include "monsters.h"
#include "weapons.h"
#include "nodes.h"
#include "player.h"
#include "effects.h"
#include "gamerules.h"
#include "decals.h"
#include "soundent.h"
/*
extern int Endo_distance3d(Vector first, Vector second);

enum gibba_e {
	GIBBA_IDLE = 0,
	GIBBA_TIR1,
	GIBBA_CONT,
	GIBBA_TIR2,
	GIBBA_FIDGET,
	GIBBA_DRAW,
};

#define RANGE 100

LINK_ENTITY_TO_CLASS( weapon_kamakazi, CGibba );

void CGibba::Spawn( )
{
	//pev->classname = MAKE_STRING("weapon_main"); // hack to allow for old names
	Precache( );
	m_iId = WEAPON_KAMAKAZI;
	SET_MODEL(ENT(pev), "models/w_main.mdl");

	m_iDefaultAmmo = 1;

	FallInit();// get ready to fall down.
}


void CGibba::Precache( void )
{
	PRECACHE_MODEL("models/v_main.mdl");
	PRECACHE_MODEL("models/w_main.mdl");
	PRECACHE_MODEL("models/p_main.mdl");

}

int CGibba::GetItemInfo(ItemInfo *p)
{
	p->pszName = STRING(pev->classname);
	p->pszAmmo1 = NULL;
	p->iMaxAmmo1 = 1;
	p->pszAmmo2 = NULL;
	p->iMaxAmmo2 = -1;
	p->iMaxClip = WEAPON_NOCLIP;
	p->iSlot = 3;
	p->iPosition = 5;
	p->iFlags = 0;
	p->iId = m_iId = WEAPON_KAMAKAZI;
	p->iWeight = MAIN_WEIGHT;
	return 1;
}

BOOL CGibba::Deploy( )
{
	return DefaultDeploy( "models/v_main.mdl", "models/p_main.mdl", GIBBA_DRAW, "hive", 0 );
}

BOOL CGibba::IsUseable( void )
{
	return TRUE;
}

void CGibba::PrimaryAttack( void )
{
int flags;
#if defined( CLIENT_WEAPONS )
	flags = FEV_NOTHOST;
#else
	flags = 0;
#endif

if (!goodtoblow)
{
  	#ifndef CLIENT_DLL
    m_pPlayer->SnagInvis();
    #endif
  SendWeaponAnim( GIBBA_TIR1 );
  killtime = gpGlobals->time + 3.0;
  goodtoblow = true;
}
 
}

void CGibba::WeaponIdle( void )
{

int flags;
#if defined( CLIENT_WEAPONS )
	flags = FEV_NOTHOST;
#else
	flags = 0;
#endif

	SendWeaponAnim( GIBBA_IDLE );

	if (goodtoblow && killtime < gpGlobals->time)
	{
		TraceResult tr;
		UTIL_TraceLine ( m_pPlayer->pev->origin, m_pPlayer->pev->origin + Vector ( 0, 0, -32 ),  ignore_monsters, ENT(m_pPlayer->pev), &tr);
	    Exploder( &tr, DMG_BLAST );
		goodtoblow = false;
		#ifndef CLIENT_DLL
		g_pGameRules->GetNextBestWeapon( m_pPlayer, this );
        #endif
	}
	
	pev->nextthink = gpGlobals->time + 0.5;
}

void CGibba::Holster( int skiplocal )
{
SendWeaponAnim( GIBBA_IDLE );
}

void CGibba::Exploder( TraceResult *pTrace, int bitsDamageType )
{
	#ifndef CLIENT_DLL
	float		flRndSound;// sound randomizer

	pev->model = iStringNull;//invisible
	pev->solid = SOLID_NOT;// intangible
    pev->dmg = 500;
	pev->takedamage = DAMAGE_NO;

	// Pull out of the wall a bit
	if ( pTrace->flFraction != 1.0 )
	{
		pev->origin = pTrace->vecEndPos + (pTrace->vecPlaneNormal * (pev->dmg - 24) * 0.6);
	}

	int iContents = UTIL_PointContents ( m_pPlayer->pev->origin );
	
	if ( (pev->dmg!=60) && (pev->dmg!=50) )
	{
	MESSAGE_BEGIN( MSG_PAS, SVC_TEMPENTITY, m_pPlayer->pev->origin );
		WRITE_BYTE( TE_EXPLOSION );		// This makes a dynamic light and the explosion sprites/sound
		WRITE_COORD( m_pPlayer->pev->origin.x );	// Send to PAS because of the sound
		WRITE_COORD( m_pPlayer->pev->origin.y );
		WRITE_COORD( m_pPlayer->pev->origin.z );
		if (iContents != CONTENTS_WATER)
		{
			WRITE_SHORT( g_sModelIndexFireball );
		}
		else
		{
			WRITE_SHORT( g_sModelIndexWExplosion );
		}
		WRITE_BYTE( (pev->dmg - 50) * .60  ); // scale * 10
		WRITE_BYTE( 15  ); // framerate
		WRITE_BYTE( TE_EXPLFLAG_NONE );
	MESSAGE_END();
	}
	else
	{
		MESSAGE_BEGIN( MSG_PAS, SVC_TEMPENTITY, pev->origin );
		WRITE_BYTE( TE_EXPLOSION );		// This makes a dynamic light and the explosion sprites/sound
		WRITE_COORD( m_pPlayer->pev->origin.x );	// Send to PAS because of the sound
		WRITE_COORD( m_pPlayer->pev->origin.y );
		WRITE_COORD( m_pPlayer->pev->origin.z );
		if (iContents != CONTENTS_WATER)
		{
			WRITE_SHORT( g_sModelIndexFireball );
		}
		else
		{
			WRITE_SHORT( g_sModelIndexWExplosion );
		}
		WRITE_BYTE( 30 * .60  ); // scale * 10
		WRITE_BYTE( 15  ); // framerate
		WRITE_BYTE( TE_EXPLFLAG_NOSOUND );
	MESSAGE_END();
	}

	CSoundEnt::InsertSound ( bits_SOUND_COMBAT, pev->origin, NORMAL_EXPLOSION_VOLUME, 3.0 );

	//new expldoe sound here
	if ( (pev->dmg!=60) && (pev->dmg!=50) )
	{
	
		if ( RANDOM_FLOAT( 0 , 1 ) < 0.5 )
		{
			UTIL_DecalTrace( pTrace, DECAL_SCORCH1 );
		}
		else
		{
			UTIL_DecalTrace( pTrace, DECAL_SCORCH2 );
		}
		RadiusDamage( pev->origin, pev, m_pPlayer->pev, pev->dmg, pev->dmg * 1.5, CLASS_NONE, bitsDamageType );
	}
	else
	{
		RadiusDamage( pev->origin, pev, m_pPlayer->pev, pev->dmg, pev->dmg * 1.5, CLASS_NONE, bitsDamageType );
	}
	flRndSound = RANDOM_FLOAT( 0 , 1 );

	if (bitsDamageType == DMG_BLAST)
	{
	switch ( RANDOM_LONG( 0, 2 ) )
	{
		case 0:	EMIT_SOUND(ENT(pev), CHAN_VOICE, "weapons/debris1.wav", 0.55, ATTN_NORM);	break;
		case 1:	EMIT_SOUND(ENT(pev), CHAN_VOICE, "weapons/debris2.wav", 0.55, ATTN_NORM);	break;
		case 2:	EMIT_SOUND(ENT(pev), CHAN_VOICE, "weapons/debris3.wav", 0.55, ATTN_NORM);	break;
	}
    }
	pev->effects |= EF_NODRAW;
	pev->velocity = g_vecZero;
	pev->nextthink = gpGlobals->time + 0.3;

	if ( (iContents != CONTENTS_WATER) && ( (pev->dmg!=60) && (pev->dmg!=50) ) )
	{
		int sparkCount = RANDOM_LONG(0,3);
		for ( int i = 0; i < sparkCount; i++ )
			Create( "spark_shower", pev->origin, pTrace->vecPlaneNormal, NULL );
	}
	#endif
}

void CGibba::Smoker( void )
{
	#ifndef CLIENT_DLL
	if (UTIL_PointContents ( m_pPlayer->pev->origin ) == CONTENTS_WATER)
	{
		UTIL_Bubbles( m_pPlayer->pev->origin - Vector( 64, 64, 64 ), m_pPlayer->pev->origin + Vector( 64, 64, 64 ), 100 );
	}
	else if ( (pev->dmg!=60) && (pev->dmg!=50) )
	{
		MESSAGE_BEGIN( MSG_PVS, SVC_TEMPENTITY, m_pPlayer->pev->origin );
			WRITE_BYTE( TE_SMOKE );
			WRITE_COORD( m_pPlayer->pev->origin.x );
			WRITE_COORD( m_pPlayer->pev->origin.y );
			WRITE_COORD( m_pPlayer->pev->origin.z );
			WRITE_SHORT( g_sModelIndexSmoke );
			WRITE_BYTE( (pev->dmg - 50) * 0.80 ); // scale * 10
			WRITE_BYTE( 12  ); // framerate
		MESSAGE_END();
	}
	#endif
}
*/