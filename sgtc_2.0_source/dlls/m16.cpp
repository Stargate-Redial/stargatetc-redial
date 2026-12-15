#include "extdll.h"
#include "util.h"
#include "cbase.h"
#include "monsters.h"
#include "weapons.h"
#include "nodes.h"
#include "player.h"
#include "soundent.h"
#include "gamerules.h"

enum m16_e
{
	M16_IDLE,
	M16_DRAW,
	M16_SHOOT,
	M16_RELOAD,
	M16_HOLSTER,
	M16_FIDGET,
};


LINK_ENTITY_TO_CLASS( weapon_m16, CM16 );


//=========================================================
//=========================================================


void CM16::Spawn( )
{
	pev->classname = MAKE_STRING("weapon_m16"); // hack to allow for old names
	Precache( );
	SET_MODEL(ENT(pev), "models/w_m16.mdl");
	m_iId = WEAPON_M16;

	m_iDefaultAmmo = M16_DEFAULT_GIVE;

	FallInit();// get ready to fall down.
}


void CM16::Precache( void )
{
	PRECACHE_MODEL("models/v_m16.mdl");
	PRECACHE_MODEL("models/w_m16.mdl");
	PRECACHE_MODEL("models/p_m16.mdl");

	m_iShell = PRECACHE_MODEL ("models/rshell.mdl");// brass shellTE_MODEL

	PRECACHE_MODEL("models/w_9mmARclip.mdl");
	PRECACHE_SOUND("items/9mmclip1.wav");              

	PRECACHE_SOUND("items/clipinsert1.wav");
	PRECACHE_SOUND("items/cliprelease1.wav");

	PRECACHE_SOUND ("weapons/M16-01.wav");
	PRECACHE_SOUND ("weapons/357_cock1.wav");

	m_usM16 = PRECACHE_EVENT( 1, "events/m16.sc" );
}

int CM16::GetItemInfo(ItemInfo *p)
{
	p->pszName = STRING(pev->classname);
	p->pszAmmo1 = "m16 ammo";
	p->iMaxAmmo1 = _M16_MAX_CARRY;
	p->iMaxClip = M16_MAX_CLIP;
	p->iSlot = 2;
	p->iPosition = 1;
	p->iFlags = 0;
	p->iId = m_iId = WEAPON_M16;
	p->iWeight = M16_WEIGHT;

	return 1;
}

int CM16::AddToPlayer( CBasePlayer *pPlayer )
{
	if ( CBasePlayerWeapon::AddToPlayer( pPlayer ) )
	{
		MESSAGE_BEGIN( MSG_ONE, gmsgWeapPickup, NULL, pPlayer->pev );
			WRITE_BYTE( m_iId );
		MESSAGE_END();
		return TRUE;
	}
	return FALSE;
}

BOOL CM16::Deploy( )
{
	#ifndef CLIENT_DLL
	m_pPlayer->WeapDispSet(2);
	#endif
	return DefaultDeploy( "models/v_m16.mdl", "models/p_m16.mdl", M16_DRAW, "mp5"/*, 0, submodelset*/);
}

void CM16::PrimaryAttack()
{
	if (m_pPlayer->gatetime > gpGlobals->time)
		return;

	// don't fire underwater
	if (m_pPlayer->pev->waterlevel == 3)
	{
		PlayEmptySound( );
		m_flNextPrimaryAttack = 0.15;
		return;
	}

	if (m_iClip <= 0)
	{
		PlayEmptySound();
		m_flNextPrimaryAttack = 0.15;
		return;
	}

	m_pPlayer->pev->effects = (int)(m_pPlayer->pev->effects) | EF_MUZZLEFLASH;
	m_pPlayer->m_iWeaponVolume = NORMAL_GUN_VOLUME;
	m_pPlayer->m_iWeaponFlash = NORMAL_GUN_FLASH;
	#ifndef CLIENT_DLL
    m_pPlayer->SnagInvis();
    #endif

	m_iClip--;

	// player "shoot" animation
	m_pPlayer->SetAnimation( PLAYER_ATTACK1 );

	UTIL_MakeVectors( m_pPlayer->pev->v_angle );
	Vector vecSrc	 = m_pPlayer->GetGunPosition( );
	Vector vecAiming = m_pPlayer->GetAutoaimVector( AUTOAIM_5DEGREES );
	Vector vecDir;

	if ( m_pPlayer->m_iFOV = 0 )
		vecDir = m_pPlayer->FireBulletsPlayer( 1, vecSrc, vecAiming, VECTOR_CONE_6DEGREES, 8192, BULLET_PLAYER_M16, 2, 0, m_pPlayer->pev, m_pPlayer->random_seed );
	else
		vecDir = m_pPlayer->FireBulletsPlayer( 1, vecSrc, vecAiming, VECTOR_CONE_2DEGREES, 8192, BULLET_PLAYER_M16, 2, 0, m_pPlayer->pev, m_pPlayer->random_seed );

  int flags;
#if defined( CLIENT_WEAPONS )
	flags = FEV_NOTHOST;
#else
	flags = 0;
#endif

	PLAYBACK_EVENT_FULL( flags, m_pPlayer->edict(), m_usM16, 0.0, (float *)&g_vecZero, (float *)&g_vecZero, vecDir.x, vecDir.y, 0, 0, 0, 0 );
	SendWeaponAnim( M16_SHOOT/*, 0, submodelset */);

	if (!m_iClip && m_pPlayer->m_rgAmmo[m_iPrimaryAmmoType] <= 0)
		// HEV suit - indicate out of ammo condition
		m_pPlayer->SetSuitUpdate("!HEV_AMO0", FALSE, 0);

	m_flNextPrimaryAttack = UTIL_WeaponTimeBase() + 0.076;//0.11

	if ( m_flNextPrimaryAttack < UTIL_WeaponTimeBase() )
		m_flNextPrimaryAttack = UTIL_WeaponTimeBase() + 0.076;

	m_flTimeWeaponIdle = UTIL_WeaponTimeBase() + UTIL_SharedRandomFloat( m_pPlayer->random_seed, 10, 15 );
}



void CM16::SecondaryAttack( void )
{
	if (m_pPlayer->gatetime > gpGlobals->time)
		return;

	if ( m_pPlayer->pev->fov != 0 )
	{
		m_pPlayer->pev->fov = m_pPlayer->m_iFOV = 0; // 0 means reset to default fov
		m_fInZoom = 0;
	}
	else if ( m_pPlayer->pev->fov != 30 )
	{
		m_pPlayer->pev->fov = m_pPlayer->m_iFOV = 30;
		m_fInZoom = 1;
	}
	
	pev->nextthink = UTIL_WeaponTimeBase() + 0.1;
	m_flNextSecondaryAttack = UTIL_WeaponTimeBase() + 1.0;
}

void CM16::Reload( void )
{
	if ( m_pPlayer->ammo_m16 <= 0 )
		return;

	if ( m_iClip == M16_MAX_CLIP)
		return;
	
	if ( m_fInZoom )
	{
		SecondaryAttack( );
	}
    
	int resulted = DefaultReload( M16_MAX_CLIP, NULL, 1.5/*, submodelset */);
	SendWeaponAnim( M16_RELOAD/*, 0, submodelset */);

	if (resulted)
	{
	   m_flNextPrimaryAttack = UTIL_WeaponTimeBase() + 2.30;
	   m_flNextSecondaryAttack = UTIL_WeaponTimeBase() + 2.30;
	   m_pPlayer->SetAnimation( PLAYER_RELOAD );
	}
}

void CM16::WeaponIdle( void )
{
	ResetEmptySound( );

	m_pPlayer->GetAutoaimVector( AUTOAIM_5DEGREES );

	if ( m_flTimeWeaponIdle > UTIL_WeaponTimeBase() )
		return;
	
	if ( m_pPlayer->m_rgAmmo[m_iPrimaryAmmoType] )
	{
		int iAnim;
		float flRand = UTIL_SharedRandomFloat( m_pPlayer->random_seed, 0, 1 );
		if (flRand <= 0.75)
		{
			iAnim = M16_IDLE;
			m_flTimeWeaponIdle = UTIL_WeaponTimeBase() + UTIL_SharedRandomFloat( m_pPlayer->random_seed, 10, 15 );// how long till we do this again.
		}
		else 
		{
			iAnim = M16_FIDGET;		
			m_flTimeWeaponIdle = UTIL_WeaponTimeBase() + 0.6;
		}
		SendWeaponAnim( iAnim/*, 0, submodelset*/);
	}
}


void CM16::Holster( int skiplocal )
{
	if ( m_fInZoom )
	{
		SecondaryAttack( );
	}

	m_pPlayer->m_flNextAttack = UTIL_WeaponTimeBase() + 0.5;

	SendWeaponAnim( M16_HOLSTER/*, 0, submodelset */);
}