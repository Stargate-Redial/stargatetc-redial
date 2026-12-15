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

#define	TRIPMINE_PRIMARY_VOLUME		450

extern int Endo_distance3d(Vector first, Vector second);

enum tripmine_e {
	TRIPMINE_IDLE = 0,
	TRIPMINE_DRAW,
	TRIPMINE_SHOOT,
	TRIPMINE_HOLSTER
};

#ifndef CLIENT_DLL

LINK_ENTITY_TO_CLASS( monster_mine, CTripmineGrenade );

void CTripmineGrenade :: Spawn( void )
{
	Precache( );
	SET_MODEL(ENT(pev), "models/w_mine.mdl");
	pev->classname = MAKE_STRING( "monster_mine" );
	pev->movetype = MOVETYPE_NONE;
    pev->solid = SOLID_NOT;
	pev->angles.x = 180;
    pev->origin.z -= 5; //fix model align problem
	pev->rendermode = kRenderTransTexture;
	pev->renderamt = 255;
    pev->takedamage = DAMAGE_YES;
	UTIL_SetOrigin( pev, pev->origin );
    UTIL_SetSize( pev, Vector(-18,-18,0), Vector(18,18,2));

	pev->owner = NULL;
	pev->nextthink = gpGlobals->time + 0.15;
	SetThink( &CBaseEntity::Think );
}

void CTripmineGrenade :: Precache( void )
{
	PRECACHE_MODEL("models/w_mine.mdl");
	PRECACHE_MODEL("models/pizza.mdl");
	PRECACHE_SOUND("weapons/land.wav");
}

void CTripmineGrenade :: Think( void  )
{
   	    bool bang=false;
		CBasePlayer *pEntitym = NULL;
		CBaseEntity *pScanned = NULL;

		TraceResult trk;
	    UTIL_TraceLine ( pev->origin, pev->origin + Vector(0,0,-24) * 300, ignore_monsters, ENT(pev), &trk );
	    if (pev->origin.z - trk.vecEndPos.z > 4)
		{
			TraceResult tr;
			UTIL_TraceLine ( pev->origin, pev->origin + Vector ( 0, 0, -32 ),  ignore_monsters, ENT(pev), &tr);
	        Exploder( &tr, DMG_BLAST );
			UTIL_Remove( this );
		}

	    while ((pScanned = UTIL_FindEntityInSphere( pScanned, pev->origin, 8)) != NULL)
		{	
			if (pScanned->IsPlayer() && pScanned->IsAlive() && (pScanned->pev->team > 0))
			{
			bang = true;
			pEntitym = (CBasePlayer*)pScanned;
		    if (!(pScanned->pev->flags & FL_ONGROUND))
			  bang = false;

			// dont explode if friendly player
			if (2 == pScanned->pev->team)
				bang = false;
			if (pEntitym->IsObserver())
				bang = false;
			}
		}

        if (armed && !bang)  //explode
		{
			TraceResult tr;
			UTIL_TraceLine ( pev->origin, pev->origin + Vector ( 0, 0, -32 ),  ignore_monsters, ENT(pev), &tr);
	        Exploder( &tr, DMG_BLAST );
			UTIL_Remove( this );
		}

		if (bang && !armed/* && pev->health==69*/)  //arm
		{
		    EMIT_SOUND(ENT(pev), CHAN_VOICE, "weapons/land.wav", 0.8, ATTN_NORM);
			armed = true;
		}

	if (pev->renderamt > 100)
		pev->renderamt -= 10;
	if (pev->renderamt < 100)
		pev->renderamt = 100;

	pev->nextthink = gpGlobals->time + 0.15;
}

void CTripmineGrenade::Exploder( TraceResult *pTrace, int bitsDamageType )
{
	float		flRndSound;// sound randomizer

	pev->model = iStringNull;//invisible
	pev->solid = SOLID_NOT;// intangible
    pev->dmg = 120;
	pev->takedamage = DAMAGE_NO;

	entvars_t *pevOwner;
	if ( pev->owner )
		pevOwner = VARS( pev->owner );

	pev->owner = NULL; // can't traceline attack owner if this is set


	// Pull out of the wall a bit
	if ( pTrace->flFraction != 1.0 )
	{
		pev->origin = pTrace->vecEndPos + (pTrace->vecPlaneNormal * (pev->dmg - 24) * 0.6);
	}

	int iContents = UTIL_PointContents ( pev->origin );
	
	if ( (pev->dmg!=60) && (pev->dmg!=50) )
	{
	MESSAGE_BEGIN( MSG_PAS, SVC_TEMPENTITY, pev->origin );
		WRITE_BYTE( TE_EXPLOSION );		// This makes a dynamic light and the explosion sprites/sound
		WRITE_COORD( pev->origin.x );	// Send to PAS because of the sound
		WRITE_COORD( pev->origin.y );
		WRITE_COORD( pev->origin.z );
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
		WRITE_COORD( pev->origin.x );	// Send to PAS because of the sound
		WRITE_COORD( pev->origin.y );
		WRITE_COORD( pev->origin.z );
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
		RadiusDamage( pev->origin, pev, pevOwner, pev->dmg, CLASS_NONE, bitsDamageType );
	}
	else
	{
		RadiusDamage( pev->origin, pev, pevOwner, pev->dmg, CLASS_NONE, bitsDamageType );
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
	SetThink( &CGrenade::Smoke );
	pev->velocity = g_vecZero;
	pev->nextthink = gpGlobals->time + 0.3;

	if ( (iContents != CONTENTS_WATER) && ( (pev->dmg!=60) && (pev->dmg!=50) ) )
	{
		int sparkCount = RANDOM_LONG(0,3);
		for ( int i = 0; i < sparkCount; i++ )
			Create( "spark_shower", pev->origin, pTrace->vecPlaneNormal, NULL );
	}
	UTIL_Remove( this );
}

void CTripmineGrenade::Smoker( void )
{
	if (UTIL_PointContents ( pev->origin ) == CONTENTS_WATER)
	{
		UTIL_Bubbles( pev->origin - Vector( 64, 64, 64 ), pev->origin + Vector( 64, 64, 64 ), 100 );
	}
	else if ( (pev->dmg!=60) && (pev->dmg!=50) )
	{
		MESSAGE_BEGIN( MSG_PVS, SVC_TEMPENTITY, pev->origin );
			WRITE_BYTE( TE_SMOKE );
			WRITE_COORD( pev->origin.x );
			WRITE_COORD( pev->origin.y );
			WRITE_COORD( pev->origin.z );
			WRITE_SHORT( g_sModelIndexSmoke );
			WRITE_BYTE( (pev->dmg - 50) * 0.80 ); // scale * 10
			WRITE_BYTE( 12  ); // framerate
		MESSAGE_END();
	}
	UTIL_Remove( this );
}

int CTripmineGrenade :: TakeDamage( entvars_t *pevInflictor, entvars_t *pevAttacker, float flDamage, int bitsDamageType )
{
	flDamage = 0;

	if (armed)
		return 0;

	if (!(bitsDamageType & DMG_RADIATION) && ((bitsDamageType & DMG_CLUB) || (bitsDamageType & DMG_BLAST) || (bitsDamageType & DMG_NEVERGIB)))
	{
	if (CBaseEntity::Instance(pevAttacker)->IsPlayer())
	    pev->owner = CBaseEntity::Instance(pevAttacker)->edict();
	else if (pevAttacker->owner)
        pev->owner = pevAttacker->owner;
	TraceResult tr;
	UTIL_TraceLine ( pev->origin, pev->origin + Vector ( 0, 0, -32 ),  ignore_monsters, ENT(pev), &tr);
	Exploder( &tr, DMG_BLAST );
	flDamage = 300;
	}
	if (bitsDamageType & DMG_ENERGYBEAM)
	{
	if (CBaseEntity::Instance(pevAttacker)->IsPlayer())
    	pev->owner = CBaseEntity::Instance(pevAttacker)->edict();
	flDamage = 300;
	}
return CBaseMonster::TakeDamage( pevInflictor, pevAttacker, flDamage, bitsDamageType );
}

#endif

LINK_ENTITY_TO_CLASS( weapon_mine, CTripmine );

void CTripmine::Spawn( )
{
	Precache( );
	m_iId = WEAPON_TRIPMINE;
	SET_MODEL(ENT(pev), "models/w_mine.mdl");
	pev->frame = 0;
	pev->body = 3;
	//pev->sequence = TRIPMINE_DRAW;
	// ResetSequenceInfo( );
	pev->framerate = 0;

	FallInit();// get ready to fall down

	m_iDefaultAmmo = TRIPMINE_DEFAULT_GIVE;

#ifdef CLIENT_DLL
	if ( !bIsMultiplayer() )
#else
	if ( !g_pGameRules->IsDeathmatch() )
#endif
	{
		UTIL_SetSize(pev, Vector(-16, -16, 0), Vector(16, 16, 28) ); 
	}
}

void CTripmine::Precache( void )
{
	PRECACHE_MODEL ("models/v_mine.mdl");
	PRECACHE_MODEL ("models/w_mine.mdl");
	PRECACHE_MODEL ("models/pizza.mdl");
	PRECACHE_MODEL ("models/p_mine.mdl");
	PRECACHE_SOUND("weapons/landing.wav");
	UTIL_PrecacheOther( "monster_mine" );

	m_usTripFire = PRECACHE_EVENT( 1, "events/tripfire.sc" );
}

int CTripmine::GetItemInfo(ItemInfo *p)
{
	p->pszName = STRING(pev->classname);
	p->pszAmmo1 = "Trip Mine";
	p->iMaxAmmo1 = TRIPMINE_MAX_CARRY;
	p->pszAmmo2 = NULL;
	p->iMaxAmmo2 = -1;
	p->iMaxClip = WEAPON_NOCLIP;
	p->iSlot = 5;
	p->iPosition = 3;
	p->iId = m_iId = WEAPON_TRIPMINE;
	p->iWeight = TRIPMINE_WEIGHT;
	p->iFlags = ITEM_FLAG_LIMITINWORLD | ITEM_FLAG_EXHAUSTIBLE;

	return 1;
}

BOOL CTripmine::Deploy( )
{
	#ifndef CLIENT_DLL
	m_pPlayer->WeapDispSet(2);
	#endif
	//pev->body = 0;
	//trip
	return DefaultDeploy( "models/v_mine.mdl", "models/p_mine.mdl", TRIPMINE_DRAW, "trip" );
}


void CTripmine::Holster( int skiplocal /* = 0 */ )
{
	m_pPlayer->m_flNextAttack = UTIL_WeaponTimeBase() + 0.5;

	if (!m_pPlayer->m_rgAmmo[m_iPrimaryAmmoType])
	{
		// out of mines
		m_pPlayer->pev->weapons &= ~(1<<WEAPON_TRIPMINE);
		SetThink( &CBasePlayerItem::DestroyItem );
		pev->nextthink = gpGlobals->time + 0.1;
	}

	SendWeaponAnim( TRIPMINE_HOLSTER );
	EMIT_SOUND(ENT(m_pPlayer->pev), CHAN_WEAPON, "common/null.wav", 1.0, ATTN_NORM);
}

void CTripmine::PrimaryAttack( void )
{
	if (m_pPlayer->gatetime > gpGlobals->time)
		return;

	if (m_pPlayer->pev->button & IN_JUMP)
		return;

	if (m_pPlayer->m_rgAmmo[m_iPrimaryAmmoType] <= 0)
		return;

	if (!(m_pPlayer->pev->button & IN_DUCK))
		return;

	UTIL_MakeVectors( m_pPlayer->pev->v_angle + m_pPlayer->pev->punchangle );
	Vector vecSrc	 = m_pPlayer->GetGunPosition( );
	Vector vecAiming = gpGlobals->v_forward;

	TraceResult tr;

	UTIL_TraceLine( vecSrc, vecSrc + vecAiming * 60, dont_ignore_monsters, ENT( m_pPlayer->pev ), &tr );

	int flags;
#ifdef CLIENT_WEAPONS
	flags = FEV_NOTHOST;
#else
	flags = 0;
#endif

	PLAYBACK_EVENT_FULL( flags, m_pPlayer->edict(), m_usTripFire, 0.0, (float *)&g_vecZero, (float *)&g_vecZero, 0.0, 0.0, 0, 0, 0, 0 );

	if (tr.flFraction < 1.0)
	{
		CBaseEntity *pEntity = CBaseEntity::Instance( tr.pHit );
		if ( pEntity && !(pEntity->pev->flags & FL_CONVEYOR))
		{
			Vector angles = UTIL_VecToAngles( tr.vecPlaneNormal );
            #ifndef CLIENT_DLL
			CBaseEntity *pEnt = CBaseEntity::Create( "monster_mine", tr.vecEndPos + tr.vecPlaneNormal * 8, angles, m_pPlayer->edict() );
            
			int boglock=0;
			int allcount=0;
			CBaseEntity *pEntityx=NULL;
			while ((pEntityx = UTIL_FindEntityByClassname( pEntityx, "monster_mine" )) != NULL)
			{
				allcount++;
				if (Endo_distance3d(pEntityx->pev->origin, pEnt->pev->origin) < 18)
				   boglock++;
			}
			TraceResult trk;
	        UTIL_TraceLine ( pEnt->pev->origin, pEnt->pev->origin + Vector(0,0,-24) * 300, ignore_monsters, ENT(pEnt->pev), &trk );
	        int floordistance = pEnt->pev->origin.z - trk.vecEndPos.z;

			if ((pEnt->pev->origin.z + 10 > m_pPlayer->pev->origin.z) || (m_pPlayer->pev->flags & FL_INWATER) || boglock > 1 || (m_pPlayer->pev->flags & IN_JUMP) || floordistance > 3 || allcount > 20)
				UTIL_Remove( pEnt );
			else
			{
		    EMIT_SOUND(ENT(pev), CHAN_VOICE, "weapons/landing.wav", 0.8, ATTN_NORM);
            pEnt->pev->health = 69;
			pEnt->pev->owner = m_pPlayer->edict();
			
			if (m_pPlayer->special)
			   SET_MODEL(ENT(pEnt->pev), "models/pizza.mdl");
			
			if (!strncmp(m_pPlayer->m_szTeamName,"Goa\'uld",7))
               pEnt->pev->team = 1;
			if (!strncmp(m_pPlayer->m_szTeamName,"Torri",5))
               pEnt->pev->team = 2;

			m_pPlayer->m_rgAmmo[m_iPrimaryAmmoType]--;

			m_pPlayer->SetAnimation( PLAYER_ATTACK1 );
            SendWeaponAnim( TRIPMINE_SHOOT );
			m_flNextPrimaryAttack = UTIL_WeaponTimeBase() + 0.5;
			}
            #endif
		}

	}
	if (m_flNextPrimaryAttack < UTIL_WeaponTimeBase())
	    m_flNextPrimaryAttack = UTIL_WeaponTimeBase() + 0.3;
	SetThink( &CTripmine::WeaponIdle );
}

void CTripmine::WeaponIdle( void )
{
	if ( m_flNextPrimaryAttack > UTIL_WeaponTimeBase() )
		return;

	if ( m_pPlayer->m_rgAmmo[m_iPrimaryAmmoType] > 0 )
	{

	if (m_pPlayer->pev->weaponanim == TRIPMINE_SHOOT)
	{

	if ( m_pPlayer->m_rgAmmo[m_iPrimaryAmmoType] > 0 )
	    SendWeaponAnim( TRIPMINE_DRAW );
	else
	{
        RetireWeapon();
		Holster();
	}

	m_flNextPrimaryAttack = UTIL_WeaponTimeBase() + 0.5;
	} 
	else
	    SendWeaponAnim( TRIPMINE_IDLE );
	}
}
