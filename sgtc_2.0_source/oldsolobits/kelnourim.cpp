//Endocode

#include "extdll.h"
#include "util.h"
#include "cbase.h"
#include "monsters.h"
#include "weapons.h"
#include "nodes.h"
#include "player.h"

enum invis_e {
	KELNOU_IDLE = 0,
	KELNOU_TIR1,
	KELNOU_DRAW,
	KELNOU_FIDGET,
};


LINK_ENTITY_TO_CLASS( weapon_kelnou, CKelnou );


void CKelnou::Spawn( )
{
	Precache( );
	pev->classname = MAKE_STRING("weapon_kelnou");
	SET_MODEL(ENT(pev), "models/w_invis.mdl");

	FallInit();// get ready to fall down.
}


void CKelnou::Precache( void )
{
	PRECACHE_MODEL("models/w_invis.mdl");
	PRECACHE_MODEL("models/v_invis.mdl");
	PRECACHE_MODEL("models/p_invis.mdl");
}

int CKelnou::GetItemInfo(ItemInfo *p)
{
	p->pszName = STRING(pev->classname);
	p->pszAmmo1 = NULL;
	p->iMaxAmmo1 = 1;
	p->pszAmmo2 = NULL;
	p->iMaxAmmo2 = -1;
	p->iMaxClip = WEAPON_NOCLIP;
	p->iSlot = 1;
	p->iPosition = 5;
	p->iId = m_iId = WEAPON_KELNOU;
	p->iWeight = KELNOU_WEIGHT;
	p->iFlags = ITEM_FLAG_EXHAUSTIBLE;

	return 1;
}


BOOL CKelnou::Deploy( )
{
	return DefaultDeploy( "models/v_invis.mdl", "models/p_invis.mdl", KELNOU_DRAW, "crowbar" );
}

void CKelnou::Holster( int skiplocal /* = 0 */ )
{
	if (!m_pPlayer->m_rgAmmo[m_iPrimaryAmmoType])
	{
		m_pPlayer->pev->weapons &= ~(1<<WEAPON_KELNOU);
		SetThink( DestroyItem );
		pev->nextthink = gpGlobals->time + 0.1;
	}
	m_pPlayer->m_flNextAttack = UTIL_WeaponTimeBase() + 0.3;
	SetThink( WeaponIdle );
	SendWeaponAnim( KELNOU_DRAW );
}

void CKelnou::PrimaryAttack()
{
    if ((m_pPlayer->pev->health < 100))
	{
	    SendWeaponAnim( KELNOU_TIR1 );
	    m_pPlayer->pev->health=100;
		m_pPlayer->m_rgAmmo[m_iPrimaryAmmoType]-=1;

		m_pPlayer->pev->weapons &= ~(1<<WEAPON_WEAPON_KELNOU);
		SetThink( DestroyItem );
		pev->nextthink = gpGlobals->time + 0.1;
	}

	pev->nextthink = UTIL_WeaponTimeBase() + 0.3;
	m_pPlayer->m_flNextAttack = UTIL_WeaponTimeBase() + 0.3;
}

void CKelnou::WeaponIdle( void )
{
	if ( m_flTimeWeaponIdle > UTIL_WeaponTimeBase() )
		return;

	int iAnim;
	float flRand = UTIL_SharedRandomFloat( m_pPlayer->random_seed, 0, 1 );
	if (flRand <= 0.75)
	{
		iAnim = KELNOU_IDLE;
		m_flTimeWeaponIdle = UTIL_WeaponTimeBase() + UTIL_SharedRandomFloat( m_pPlayer->random_seed, 7, 12 );// how long till we do this again.
	}
	else 
	{
		iAnim = KELNOU_FIDGET;
		m_flTimeWeaponIdle = UTIL_WeaponTimeBase() + 75.0 / 30.0;
	}
	SendWeaponAnim( iAnim );
	pev->nextthink = UTIL_WeaponTimeBase() + 0.1;
}
