#include "extdll.h"
#include "util.h"
#include "cbase.h"
#include "monsters.h"
#include "weapons.h"
#include "nodes.h"
#include "player.h"

enum invis_e {
	INVIS_IDLE = 0,
	INVIS_TIR1,
	INVIS_DRAW,
	INVIS_FIDGET,
};

#define	INVIS_PRIMARY_VOLUME		450

LINK_ENTITY_TO_CLASS( weapon_invis, CInvis );

extern int gmsgHideWeapon;

void CInvis::Spawn( )
{
	IsInvis=false;
	Precache( );
	m_iId = WEAPON_INVIS;
	SET_MODEL(ENT(pev), "models/w_invis.mdl");

	m_iDefaultAmmo = INVIS_DEFAULT_GIVE;

	FallInit();// get ready to fall down.
}


void CInvis::Precache( void )
{
	PRECACHE_MODEL("models/w_invis.mdl");
	PRECACHE_MODEL("models/v_invis.mdl");
	PRECACHE_MODEL("models/p_invis.mdl");

	PRECACHE_SOUND("weapons/invis.wav");
	PRECACHE_SOUND("empty.wav");
	PRECACHE_SOUND("forcefield/forcefield_fail.wav");
	PRECACHE_SOUND("forcefield/forcefield_loading.wav");
	PRECACHE_SOUND("forcefield/forcefield_unloading.wav");

	m_usInvis = PRECACHE_EVENT( 1, "events/invis.sc");
	m_usShield = PRECACHE_EVENT( 1, "events/shield.sc" );
}

int CInvis::GetItemInfo(ItemInfo *p)
{
	p->pszName = STRING(pev->classname);
	p->pszAmmo1 = "Invis";
	p->iMaxAmmo1 = INVIS_MAX_CARRY;
	p->pszAmmo2 = "Invis";
	p->iMaxAmmo2 = INVIS_MAX_CARRY;
	p->iMaxClip = WEAPON_NOCLIP;
	p->iSlot = 4;
	p->iPosition = 3;
	p->iId = m_iId = WEAPON_INVIS;
	p->iWeight = INVIS_WEIGHT;
	p->iFlags = 5;

	return 1;
}


BOOL CInvis::Deploy( )
{
	#ifndef CLIENT_DLL
	m_pPlayer->WeapDispSet(2);
	#endif
	IsInvis=false;
	shielduptime = NULL;
	//crowbar
	return DefaultDeploy( "models/v_invis.mdl", "models/p_invis.mdl", INVIS_DRAW, "python" );
}

void CInvis::Holster( int skiplocal /* = 0 */ )
{
	
	m_pPlayer->m_flNextAttack = UTIL_WeaponTimeBase() + 0.3;
	if (IsInvis)
	{
#ifndef CLIENT_DLL
/*
		UTIL_ScreenFade( m_pPlayer, Vector(128,128,128), 0, 0, 200, 0x0001 );
		
		MESSAGE_BEGIN( MSG_ONE, gmsgHideWeapon, NULL, m_pPlayer->pev );
			WRITE_BYTE( FALSE );
		MESSAGE_END();*/

#endif	
		
		EMIT_SOUND(ENT(m_pPlayer->pev), CHAN_WEAPON, "weapons/invis.wav", 1.0, ATTN_NORM);
	}

	IsInvis=false;
	SetThink( NULL );

	if ( !(m_pPlayer->m_rgAmmo[ m_iPrimaryAmmoType ]) )
	{
		//m_pPlayer->pev->weapons &= ~(1<<WEAPON_INVIS);
		//SetThink( DestroyItem );
		pev->nextthink = gpGlobals->time + 0.1;
	}
	
//	m_pPlayer->pev->fov = m_pPlayer->m_iFOV = 0;
//	SendWeaponAnim( INVIS_HOLSTER );
}

void CInvis::PrimaryAttack()
{
	if (m_pPlayer->m_IsShielded)
		return;

	if (m_pPlayer->invis_func == 2)
		return;

	if ( !(m_pPlayer->m_rgAmmo[m_iPrimaryAmmoType] > 3) )
		return;
	
	EMIT_SOUND(ENT(m_pPlayer->pev), CHAN_WEAPON, "weapons/invis.wav", 1.0, ATTN_NORM);

	IsInvis=!IsInvis;
#ifndef CLIENT_DLL
	m_pPlayer->ToggleVis();

/*	if (IsInvis)
		UTIL_ScreenFade( m_pPlayer, Vector(128,128,128), 5, 5, 200, 0x0004 );
	else
		UTIL_ScreenFade( m_pPlayer, Vector(128,128,128), 0, 0, 200, 0x0001 );
	
	MESSAGE_BEGIN( MSG_ONE, gmsgHideWeapon, NULL, m_pPlayer->pev );
		WRITE_BYTE( IsInvis );
	MESSAGE_END();*/

#endif
	

	

	if (IsInvis)
	{
		MarqueTime = gpGlobals->time;
		SetThink( &CInvis::InvisThink);
		pev->nextthink=gpGlobals->time + 0.1;
	}
	else
	{
		SetThink( NULL );
	}

	m_flTimeWeaponIdle = UTIL_WeaponTimeBase()+0.5 ;

	int flags;

#if defined( CLIENT_WEAPONS )
	flags = FEV_NOTHOST;
#else
	flags = 0;
#endif
	PLAYBACK_EVENT( flags, m_pPlayer->edict(), m_usInvis );
    SendWeaponAnim( INVIS_TIR1 );
	m_flRechargeTime = gpGlobals->time;
	m_pPlayer->m_flNextAttack = UTIL_WeaponTimeBase() + 0.5;
}

void CInvis::SecondaryAttack()
{
    if (IsInvis || (m_pPlayer->gatetime > gpGlobals->time) || m_pPlayer->IsOnLadder())
		return;

	if (m_pPlayer->invis_func == 1)
		return;

    //endocodes below
    if (m_pPlayer->m_flNextAttack > UTIL_WeaponTimeBase())
		return;

    if ( !(m_pPlayer->m_IsShielded) && ( m_pPlayer->pev->flags & FL_ONGROUND ))
	{
		if (!(m_pPlayer->m_rgAmmo[m_iPrimaryAmmoType] < 3) && m_pPlayer->CantShield < gpGlobals->time)
		{
		//PLAYBACK_EVENT_FULL( FEV_NOTHOST | FEV_RELIABLE, m_pPlayer->edict(), m_usShield, 0.01, (float *)&m_pPlayer->pev->origin, (float *)&m_pPlayer->pev->angles, 0.0, 0.0, 0, 0, 0, 1 );
		//On goes shield
	    EMIT_SOUND(ENT(pev), CHAN_ITEM, "forcefield/forcefield_loading.wav", 1, ATTN_NORM);
		shielduptime = gpGlobals->time;
        SendWeaponAnim( INVIS_TIR1 );
		//m_pPlayer->m_rgAmmo[m_iPrimaryAmmoType] = 0;
		//shield on effect here
		}
	}
	else if (m_pPlayer->m_IsShielded)
	{
		//Off goes shield
	    EMIT_SOUND(ENT(pev), CHAN_ITEM, "forcefield/forcefield_unloading.wav", 1, ATTN_NORM);
	    m_pPlayer->m_IsShielded = false;
	    SendWeaponAnim( INVIS_TIR1 );
        //shield off effect here
	}
	else
	{
	    EMIT_SOUND(ENT(pev), CHAN_ITEM, "forcefield/forcefield_fail.wav", 1, ATTN_NORM);
	    SendWeaponAnim( INVIS_TIR1 );
	}
	m_flTimeWeaponIdle = UTIL_WeaponTimeBase();
	m_pPlayer->m_flNextAttack = UTIL_WeaponTimeBase() + 1.0;
}

void CInvis::InvisThink( void )
{
/*	if ( gpGlobals->time - MarqueTime > 1.0 )
	{
		MarqueTime = MarqueTime + 1.0;
		m_pPlayer->ammo_invis--;
		EMIT_SOUND(ENT(m_pPlayer->pev), CHAN_WEAPON, "weapons/invisdec.wav", 1.0, ATTN_NORM);
	}*/
    if (m_pPlayer->m_rgAmmo[m_iPrimaryAmmoType] < 1)
	{
		IsInvis = false;
		#ifndef CLIENT_DLL
		m_pPlayer->ToggleVis();
        #endif
		EMIT_SOUND(ENT(m_pPlayer->pev), CHAN_WEAPON, "empty.wav", 0.8, ATTN_NORM);
		PlayEmptySound();
		m_pPlayer->m_flNextAttack = UTIL_WeaponTimeBase() + 1.0;
		m_flRechargeTime = gpGlobals->time;
		SetThink( NULL );
	}
	pev->nextthink = gpGlobals->time + 0.1;
}

void CInvis::WeaponIdle( void )
{
	m_pPlayer->m_rgAmmo[m_iPrimaryAmmoType] = m_pPlayer->ammo_invis;

	if (shielduptime != NULL && shielduptime < (gpGlobals->time - 0.5)) //delay till activation
	{
		m_pPlayer->m_IsShielded = true;
		shielduptime = NULL;
	}

	if ( m_flTimeWeaponIdle > UTIL_WeaponTimeBase() )
		return;

/*	if ( (m_pPlayer->IsInvis == true) && (gpGlobals->time - MarqueTime > 1.0 ) )
	{
		MarqueTime = MarqueTime + 1.0;
		m_pPlayer->m_rgAmmo[m_iPrimaryAmmoType]--;
		EMIT_SOUND(ENT(m_pPlayer->pev), CHAN_WEAPON, "weapons/invisdec.wav", 1.0, ATTN_NORM);
	}*/

	int iAnim;
	float flRand = UTIL_SharedRandomFloat( m_pPlayer->random_seed, 0, 1 );
	if (flRand <= 0.75)
	{
		iAnim = INVIS_IDLE;
		m_flTimeWeaponIdle = UTIL_WeaponTimeBase() + UTIL_SharedRandomFloat( m_pPlayer->random_seed, 10, 15 );// how long till we do this again.
	}
	else 
	{
		iAnim = INVIS_FIDGET;
		m_flTimeWeaponIdle = UTIL_WeaponTimeBase() + 75.0 / 30.0;
	}
	SendWeaponAnim( iAnim );
    m_pPlayer->m_rgAmmo[m_iPrimaryAmmoType] = m_pPlayer->ammo_invis;
	//m_flTimeWeaponIdle = UTIL_WeaponTimeBase() + 0.1;
	pev->nextthink = gpGlobals->time + 0.25;
}
