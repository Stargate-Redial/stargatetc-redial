/***
*
*	Copyright (c) 1996-2001, Valve LLC. All rights reserved.
*	
*	This product contains software technology licensed from Id 
*	Software, Inc. ("Id Technology").  Id Technology (c) 1996 Id Software, Inc. 
*	All Rights Reserved.
*
*   Use, distribution, and modification of this source code and/or resulting
*   object code is restricted to non-commercial enhancements to products from
*   Valve LLC.  All other use, distribution, or modification is prohibited
*   without written permission from Valve LLC.
*
****/
#if !defined( OEM_BUILD ) && !defined( HLDEMO_BUILD )

#include "extdll.h"
#include "util.h"
#include "cbase.h"
#include "monsters.h"
#include "weapons.h"
#include "nodes.h"
#include "player.h"
#include "gamerules.h"

extern int Endo_distance3d(Vector first, Vector second);

enum satchel_e {
	SATCHEL_IDLE = 0,
	SATCHEL_SHOOT,
	SATCHEL_DRAW,
	SATCHEL_PLANT,
	SATCHEL_DET_IDLE,
	SATCHEL_DET_SHOOT,
	SATCHEL_DET_DRAW
};
/*
enum satchel_radio_e {
	SATCHEL_RADIO_IDLE1 = 0,
	SATCHEL_RADIO_FIDGET1,
	SATCHEL_RADIO_DRAW,
	SATCHEL_RADIO_FIRE,
	SATCHEL_RADIO_HOLSTER
};
*/

/*
class CSatchelCharge : public CGrenade
{
	void Spawn( void );
	void Precache( void );
	void BounceSound( void );

	//void EXPORT SatchelSlide( CBaseEntity *pOther );
	void EXPORT SatchelThink( void );

public:
	void Deactivate( void );
};*/
LINK_ENTITY_TO_CLASS( monster_satchel, CSatchelCharge );

//=========================================================
// Deactivate - do whatever it is we do to an orphaned 
// satchel when we don't want it in the world anymore.
//=========================================================
void CSatchelCharge::Deactivate( void )
{
	pev->solid = SOLID_NOT;
	UTIL_Remove( this );
}


void CSatchelCharge :: Spawn( void )
{
	Precache( );

	UTIL_SetSize(pev, Vector( -4, -4, -4), Vector(4, 4, 4));
	UTIL_SetOrigin( pev, pev->origin );

	pev->movetype = MOVETYPE_FLY;
	pev->solid = SOLID_BBOX;
	
	pev->classname = MAKE_STRING( "monster_satchel" );
	
	SET_MODEL(ENT(pev), "models/w_c4.mdl");
	pev->frame = 0;
	pev->body = 3;
	pev->angles.x += 90;

	pev->sequence = 1;
	ResetSequenceInfo( );
	pev->framerate = 0;

	SetUse( &CGrenade ::DetonateUse );
	SetThink( &CSatchelCharge ::SatchelThink );
	pev->nextthink = gpGlobals->time + 0.2;

	pev->takedamage = DAMAGE_YES;
	pev->dmg = gSkillData.plrDmgTripmine;
	pev->health = 1; // don't let die normally
}

int CSatchelCharge :: TakeDamage( entvars_t *pevInflictor, entvars_t *pevAttacker, float flDamage, int bitsDamageType )
{
	flDamage = 0;

	if (Armed)
		return 0;

	if (!(bitsDamageType & DMG_RADIATION) && ((bitsDamageType & DMG_CLUB) || (bitsDamageType & DMG_BLAST) || (bitsDamageType & DMG_NEVERGIB)))
	{
	if (CBaseEntity::Instance(pevAttacker)->IsPlayer())
	    pev->owner = CBaseEntity::Instance(pevAttacker)->edict();
	else if (pevAttacker->owner)
        pev->owner = pevAttacker->owner;
	TraceResult tr;
	UTIL_TraceLine ( pev->origin, pev->origin + Vector ( 0, 0, -32 ),  ignore_monsters, ENT(pev), &tr);
	flDamage = 300;
	}

return CBaseMonster::TakeDamage( pevInflictor, pevAttacker, flDamage, bitsDamageType );
}

void CSatchelCharge :: SatchelThink( void )
{
	StudioFrameAdvance( );
	pev->nextthink = gpGlobals->time + 0.1;

	if (pev->health == 99 && !Armed && !evermoved)
	{
        Counter = gpGlobals->time + 10;
        Armed = true;
        SetUse( NULL );
		pev->health = 22;
	}

	if (pAttachment && pAttachment->pev->angles != oldangles)
		Unstick();

	oldangles = pAttachment->pev->angles;

	if (pAttachment != NULL)
	{
	    if (pAttachment->IsPlayer() || !pAttachment->pev->solid)
		{
			pev->angles.x = pev->angles.y = pev->angles.z = 0;
            pev->movetype = MOVETYPE_TOSS;
		}

		if (!hasoffset)
		{
			offset.x = pev->origin.x - pAttachment->pev->origin.x;
			offset.y = pev->origin.y - pAttachment->pev->origin.y;
			offset.z = pev->origin.z - pAttachment->pev->origin.z;
			EMIT_SOUND( ENT(pev), CHAN_BODY, "weapons/c4_beep.wav", 1.0, ATTN_NORM );
			hasoffset = true;
		}

		if (!Armed && pev->movetype == MOVETYPE_FLY)
		{
		Vector ShouldBe;
		ShouldBe.x = pAttachment->pev->origin.x + offset.x;
		ShouldBe.y = pAttachment->pev->origin.y + offset.y;
		ShouldBe.z = pAttachment->pev->origin.z + offset.z;
		if (ShouldBe != pev->origin)
			evermoved = true;
		pev->velocity = pAttachment->pev->velocity;
        pev->origin = ShouldBe;
		}
	}

	if (Armed)
	{
		if (Second < gpGlobals->time)
		{
			MESSAGE_BEGIN( MSG_PVS, SVC_TEMPENTITY, pev->origin);  //light effect on fire
		    WRITE_BYTE(TE_DLIGHT);
		    WRITE_COORD(pev->origin.x);	// X
		    WRITE_COORD(pev->origin.y);	// Y
		    WRITE_COORD(pev->origin.z);	// Z
		    WRITE_BYTE( 7 );		// radius * 0.1
		    WRITE_BYTE( 255 );   // r, g, b
		    WRITE_BYTE( 0 );   // r, g, b
		    WRITE_BYTE( 0 );   // r, g, b
		    WRITE_BYTE( 2 );		// time * 10
		    WRITE_BYTE( 0 );		// decay * 0.1
	        MESSAGE_END( );

			Sec_count++;
			Second = gpGlobals->time + 1.0;
            if (Sec_count < 10)
                EMIT_SOUND( ENT(pev), CHAN_BODY, "weapons/c4_beep.wav", 1.0, ATTN_NORM );
		    else if (Sec_count == 10)
                EMIT_SOUND( ENT(pev), CHAN_BODY, "weapons/c4_det.wav", 1.0, ATTN_NORM );
		}
		if (Counter < gpGlobals->time)
		{
            SetUse( &CGrenade ::DetonateUse );
			Use( CBaseEntity::Instance(pev->owner), CBaseEntity::Instance(pev->owner), USE_ON, 0 );
		}
	}
		
	if (!IsInWorld())
	{
		UTIL_Remove( this );
		return;
	}
}

void CSatchelCharge :: Precache( void )
{
	PRECACHE_MODEL("models/grenade.mdl");
	PRECACHE_SOUND("weapons/c4_beep.wav");
	PRECACHE_SOUND("weapons/c4_det.wav");
}

void CSatchelCharge :: BounceSound( void )
{
	switch ( RANDOM_LONG( 0, 2 ) )
	{
	case 0:	EMIT_SOUND(ENT(pev), CHAN_VOICE, "weapons/g_bounce1.wav", 1, ATTN_NORM);	break;
	case 1:	EMIT_SOUND(ENT(pev), CHAN_VOICE, "weapons/g_bounce2.wav", 1, ATTN_NORM);	break;
	case 2:	EMIT_SOUND(ENT(pev), CHAN_VOICE, "weapons/g_bounce3.wav", 1, ATTN_NORM);	break;
	}
}


LINK_ENTITY_TO_CLASS( weapon_c4, CSatchel );


//=========================================================
// CALLED THROUGH the newly-touched weapon's instance. The existing player weapon is pOriginal
//=========================================================
int CSatchel::AddDuplicate( CBasePlayerItem *pOriginal )
{
	CSatchel *pSatchel;

#ifdef CLIENT_DLL
	if ( bIsMultiplayer() )
#else
	if ( g_pGameRules->IsMultiplayer() )
#endif
	{
		pSatchel = (CSatchel *)pOriginal;

		if ( pSatchel->m_chargeReady != 0 )
		{
			// player has some satchels deployed. Refuse to add more.
			return FALSE;
		}
	}

	return CBasePlayerWeapon::AddDuplicate ( pOriginal );
}

//=========================================================
//=========================================================
int CSatchel::AddToPlayer( CBasePlayer *pPlayer )
{
	int bResult = CBasePlayerItem::AddToPlayer( pPlayer );

	pPlayer->pev->weapons |= (1<<m_iId);
	m_chargeReady = 0;// this satchel charge weapon now forgets that any satchels are deployed by it.

	if ( bResult )
	{
		return AddWeapon( );
	}
	return FALSE;
}

void CSatchel::Spawn( )
{
	Precache( );
	m_iId = WEAPON_SATCHEL;
	SET_MODEL(ENT(pev), "models/w_packc4.mdl");

	m_iDefaultAmmo = SATCHEL_DEFAULT_GIVE;
		
	FallInit();// get ready to fall down.
}


void CSatchel::Precache( void )
{
	PRECACHE_MODEL("models/v_c4.mdl");
	PRECACHE_MODEL("models/w_c4.mdl");
	PRECACHE_MODEL("models/w_packc4.mdl");
	PRECACHE_MODEL("models/p_c4.mdl");

	UTIL_PrecacheOther( "monster_satchel" );
}


int CSatchel::GetItemInfo(ItemInfo *p)
{
	p->pszName = STRING(pev->classname);
	p->pszAmmo1 = "Satchel Charge";
	p->iMaxAmmo1 = SATCHEL_MAX_CARRY;
	p->pszAmmo2 = NULL;
	p->iMaxAmmo2 = -1;
	p->iMaxClip = WEAPON_NOCLIP;
	p->iSlot = 5;
	p->iPosition = 2;
	p->iFlags = ITEM_FLAG_SELECTONEMPTY | ITEM_FLAG_LIMITINWORLD | ITEM_FLAG_EXHAUSTIBLE;
	p->iId = m_iId = WEAPON_SATCHEL;
	p->iWeight = SATCHEL_WEIGHT;

	return 1;
}

//=========================================================
//=========================================================
BOOL CSatchel::IsUseable( void )
{
	if ( m_pPlayer->m_rgAmmo[ PrimaryAmmoIndex() ] > 0 ) 
	{
		// player is carrying some satchels
		return TRUE;
	}

	if ( m_chargeReady > 0 )
	{
		// player isn't carrying any satchels, but has some out
		return TRUE;
	}

	edict_t *pPlayer = m_pPlayer->edict( );
	CBaseEntity *pSatchel = NULL;
	while ((pSatchel = UTIL_FindEntityInSphere( pSatchel, m_pPlayer->pev->origin, 8000 )) != NULL)
	{
		if (FClassnameIs( pSatchel->pev, "monster_satchel"))
		{
			if (pSatchel->pev->owner == pPlayer && !((CSatchelCharge *)pSatchel)->Armed)
			    return TRUE;
		}
	}

	return FALSE;
}

BOOL CSatchel::CanDeploy( void )
{
	if ( m_pPlayer->m_rgAmmo[ PrimaryAmmoIndex() ] > 0 ) 
	{
		// player is carrying some satchels
		return TRUE;
	}

	if ( m_chargeReady > 0 )
	{
		// player isn't carrying any satchels, but has some out
		return TRUE;
	}

	edict_t *pPlayer = m_pPlayer->edict( );
	CBaseEntity *pSatchel = NULL;
	while ((pSatchel = UTIL_FindEntityInSphere( pSatchel, m_pPlayer->pev->origin, 8000 )) != NULL)
	{
		if (FClassnameIs( pSatchel->pev, "monster_satchel"))
		{
			if (pSatchel->pev->owner == pPlayer && !((CSatchelCharge *)pSatchel)->Armed)
			    return TRUE;
		}
	}
	
	return FALSE;
}

BOOL CSatchel::Deploy( )
{
		#ifndef CLIENT_DLL
	m_pPlayer->WeapDispSet(2);
	#endif
	m_pPlayer->m_flNextAttack = UTIL_WeaponTimeBase() + 1.0;
	m_flTimeWeaponIdle = UTIL_WeaponTimeBase() + UTIL_SharedRandomFloat( m_pPlayer->random_seed, 10, 15 );
	
	m_chargeReady = 0;
	edict_t *pPlayer = m_pPlayer->edict( );
	CBaseEntity *pSatchel = NULL;
	while ((pSatchel = UTIL_FindEntityInSphere( pSatchel, m_pPlayer->pev->origin, 8000 )) != NULL)
	{
		if (FClassnameIs( pSatchel->pev, "monster_satchel"))
		{
			if (pSatchel->pev->owner == pPlayer && !((CSatchelCharge *)pSatchel)->Armed)
			    m_chargeReady++;
		}
	}

	if (m_pPlayer->m_rgAmmo[m_iPrimaryAmmoType])
	    return DefaultDeploy( "models/v_c4.mdl", "models/p_c4.mdl", SATCHEL_DRAW, "trip" );
    else
	    return DefaultDeploy( "models/v_c4.mdl", "models/p_c4.mdl", SATCHEL_DET_DRAW, "trip" );

	return TRUE;
}


void CSatchel::Holster( int skiplocal /* = 0 */ )
{
	m_pPlayer->m_flNextAttack = UTIL_WeaponTimeBase() + 0.5;

	bool HasOut = false;
	edict_t *pPlayer = m_pPlayer->edict( );
	CBaseEntity *pSatchel = NULL;
	while ((pSatchel = UTIL_FindEntityInSphere( pSatchel, m_pPlayer->pev->origin, 8000 )) != NULL)
	{
		if (FClassnameIs( pSatchel->pev, "monster_satchel"))
		{
			if (pSatchel->pev->owner == pPlayer && !((CSatchelCharge *)pSatchel)->Armed)
			    HasOut = true;
		}
	}

	if (!m_pPlayer->m_rgAmmo[m_iPrimaryAmmoType] && !HasOut)
	{
		// out of mines
		m_pPlayer->pev->weapons &= ~(1<<WEAPON_SATCHEL);
		SetThink( &CBasePlayerItem::DestroyItem );
		pev->nextthink = gpGlobals->time + 0.1;
	}
}


void CSatchel::PrimaryAttack()
{
	if (m_pPlayer->gatetime > gpGlobals->time)
		return;

	if (m_pPlayer->m_rgAmmo[m_iPrimaryAmmoType] <= 0)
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

	//PLAYBACK_EVENT_FULL( flags, m_pPlayer->edict(), m_usTripFire, 0.0, (float *)&g_vecZero, (float *)&g_vecZero, 0.0, 0.0, 0, 0, 0, 0 );

	if (tr.flFraction < 1.0)
	{
		CBaseEntity *pEntity = CBaseEntity::Instance( tr.pHit );
		if ( pEntity && !(pEntity->pev->flags & FL_CONVEYOR))
		{
			Vector angles = UTIL_VecToAngles( tr.vecPlaneNormal );
            #ifndef CLIENT_DLL
			CBaseEntity *pEnt = CBaseEntity::Create( "monster_satchel", tr.vecEndPos + tr.vecPlaneNormal * 8, angles, m_pPlayer->edict() );
            
			int boglock=0;
			CBaseEntity *pEntityx=NULL;
			while ((pEntityx = UTIL_FindEntityByClassname( pEntityx, "monster_satchel" )) != NULL)
			{
				if (Endo_distance3d(pEntityx->pev->origin, pEnt->pev->origin) < 18)
				   boglock++;
			}
			if (boglock > 1)
				UTIL_Remove( pEnt );
			else
			{
		    EMIT_SOUND(ENT(pev), CHAN_VOICE, "weapons/landing.wav", 0.8, ATTN_NORM);
			pEnt->pev->owner = m_pPlayer->edict();
			CSatchelCharge *pEntx = (CSatchelCharge *)pEnt;
			pEntx->pAttachment = pEntity;
			
			if (!strncmp(m_pPlayer->m_szTeamName,"Goa\'uld",7))
               pEnt->pev->team = 1;
			if (!strncmp(m_pPlayer->m_szTeamName,"Torri",5))
               pEnt->pev->team = 2;

			m_pPlayer->m_rgAmmo[m_iPrimaryAmmoType]--;

			// player "shoot" animation
			m_pPlayer->SetAnimation( PLAYER_ATTACK1 );
            SendWeaponAnim( SATCHEL_PLANT );
            m_chargeReady++;
			}
            #endif
		}

	}
	m_flNextPrimaryAttack = UTIL_WeaponTimeBase() + 0.8;
	m_flNextSecondaryAttack = UTIL_WeaponTimeBase() + 0.3;
	m_flTimeWeaponIdle = UTIL_WeaponTimeBase() + 0.8;
	m_flNextPrimaryAttack = UTIL_WeaponTimeBase() + 0.3;
	m_flTimeWeaponIdle = UTIL_WeaponTimeBase() + UTIL_SharedRandomFloat( m_pPlayer->random_seed, 10, 15 );
	SetThink( &CSatchel::WeaponIdle );
}


void CSatchel::SecondaryAttack( void )
{
	if (m_flNextSecondaryAttack > UTIL_WeaponTimeBase())
		return;

	edict_t *pPlayer = m_pPlayer->edict( );

	CBaseEntity *pSatchel = NULL;

	if (m_pPlayer->m_rgAmmo[m_iPrimaryAmmoType])
	    SendWeaponAnim( SATCHEL_SHOOT );
	else
	    SendWeaponAnim( SATCHEL_DET_SHOOT );	

	while ((pSatchel = UTIL_FindEntityInSphere( pSatchel, m_pPlayer->pev->origin, 8000 )) != NULL)
	{
		if (FClassnameIs( pSatchel->pev, "monster_satchel"))
		{
			if (pSatchel->pev->owner == pPlayer && !((CSatchelCharge *)pSatchel)->Armed)
			{
				m_chargeReady--;
                EMIT_SOUND( ENT(pSatchel->pev), CHAN_BODY, "weapons/c4_beep.wav", 1.0, ATTN_NORM );
				pSatchel->Use( m_pPlayer, m_pPlayer, USE_ON, 0 );
			}
		}
	}
	m_flNextPrimaryAttack = UTIL_WeaponTimeBase() + 0.5;
	m_flNextSecondaryAttack = UTIL_WeaponTimeBase() + 0.3;
	m_flTimeWeaponIdle = UTIL_WeaponTimeBase() + 0.5;
}

void CSatchel::WeaponIdle( void )
{
#ifndef CLIENT_DLL
	if ( m_pPlayer->m_rgAmmo[ PrimaryAmmoIndex() ] <= 0 && m_chargeReady <= 0) 
         g_pGameRules->GetNextBestWeapon( m_pPlayer, this );
#endif
/*
	if ( m_flTimeWeaponIdle > UTIL_WeaponTimeBase() )
		 return;
*/
	if (m_flNextPrimaryAttack > UTIL_WeaponTimeBase())
		return;

	if (m_pPlayer->pev->weaponanim == SATCHEL_PLANT)
	{
	if (m_pPlayer->m_rgAmmo[m_iPrimaryAmmoType])
	    SendWeaponAnim( SATCHEL_DRAW );
	else
        SendWeaponAnim( SATCHEL_DET_DRAW );

	m_flNextPrimaryAttack = UTIL_WeaponTimeBase() + 0.8;
	m_flNextSecondaryAttack = UTIL_WeaponTimeBase() + 0.5;
	} 
	else
	{
	if (m_pPlayer->m_rgAmmo[m_iPrimaryAmmoType])
	    SendWeaponAnim( SATCHEL_IDLE );
	else
        SendWeaponAnim( SATCHEL_DET_IDLE );
	}

	if (!m_pPlayer->m_rgAmmo[m_iPrimaryAmmoType] )
	{
		bool HasOut = false;
	    edict_t *pPlayer = m_pPlayer->edict( );
	    CBaseEntity *pSatchel = NULL;
	    while ((pSatchel = UTIL_FindEntityInSphere( pSatchel, m_pPlayer->pev->origin, 8000 )) != NULL)
		{
		      if (FClassnameIs( pSatchel->pev, "monster_satchel"))
			  {
			      if (pSatchel->pev->owner == pPlayer && !((CSatchelCharge *)pSatchel)->Armed)
			          HasOut = true;
			  }
		}

		if (!HasOut)
		{
		Holster();
		RetireWeapon(); 
		}
	}

	m_flTimeWeaponIdle = UTIL_WeaponTimeBase() + UTIL_SharedRandomFloat( m_pPlayer->random_seed, 10, 15 );// how long till we do this again.
}

//=========================================================
// DeactivateSatchels - removes all satchels owned by
// the provided player. Should only be used upon death.
//
// Made this global on purpose.
//=========================================================
void DeactivateSatchels( CBasePlayer *pOwner )
{
	edict_t *pFind; 

	pFind = FIND_ENTITY_BY_CLASSNAME( NULL, "monster_satchel" );

	while ( !FNullEnt( pFind ) )
	{
		CBaseEntity *pEnt = CBaseEntity::Instance( pFind );
		CSatchelCharge *pSatchel = (CSatchelCharge *)pEnt;

		if ( pSatchel )
		{
			if ( pSatchel->pev->owner == pOwner->edict() )
			{
				pSatchel->Deactivate();
			}
		}

		pFind = FIND_ENTITY_BY_CLASSNAME( pFind, "monster_satchel" );
	}
}

#endif