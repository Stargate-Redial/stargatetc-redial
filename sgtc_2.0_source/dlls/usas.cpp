#include "extdll.h"
#include "util.h"
#include "cbase.h"
#include "monsters.h"
#include "weapons.h"
#include "nodes.h"
#include "player.h"
#include "gamerules.h"

// special deathmatch shotgun spreads
#define VECTOR_CONE_DM_SHOTGUN	Vector( 0.08716, 0.04362, 0.00  )// 10 degrees by 5 degrees
#define VECTOR_CONE_DM_DOUBLESHOTGUN Vector( 0.17365, 0.04362, 0.00 ) // 20 degrees by 5 degrees

enum usas_e {
	USAS_LONGIDLE = 0,
	USAS_IDLE,
	USAS_HOLSTER,
	USAS_RELOAD,
	USAS_DRAW,
	USAS_FIRE,
};

LINK_ENTITY_TO_CLASS( weapon_usas, CUsas );

void CUsas::Spawn( )
{
	Precache( );
	m_iId = WEAPON_USAS;
	SET_MODEL(ENT(pev), "models/w_usas.mdl");

	m_iDefaultAmmo = USAS_DEFAULT_GIVE;

	FallInit();// get ready to fall
}


void CUsas::Precache( void )
{
	PRECACHE_MODEL("models/v_usas.mdl");
	PRECACHE_MODEL("models/w_usas.mdl");
	PRECACHE_MODEL("models/p_usas.mdl");

	m_iShell = PRECACHE_MODEL ("models/shell.mdl");// shotgun shell

	PRECACHE_SOUND("items/9mmclip1.wav");              

	PRECACHE_SOUND ("weapons/dbarrel1.wav");//shotgun
	PRECACHE_SOUND ("weapons/sbarrel1.wav");//shotgun

	PRECACHE_SOUND ("weapons/reload1.wav");	// shotgun reload
	PRECACHE_SOUND ("weapons/reload3.wav");	// shotgun reload

	PRECACHE_SOUND ("weapons/spaspomp.wav");
	PRECACHE_SOUND ("weapons/spastir.wav");

//	PRECACHE_SOUND ("weapons/sshell1.wav");	// shotgun reload - played on client
//	PRECACHE_SOUND ("weapons/sshell3.wav");	// shotgun reload - played on client
	
	PRECACHE_SOUND ("weapons/spump.wav");	// cock gun

	m_usSingleFire = PRECACHE_EVENT( 1, "events/usas.sc" );
	m_usRapidFire = PRECACHE_EVENT( 1, "events/spas2.sc" );
}

int CUsas::AddToPlayer( CBasePlayer *pPlayer )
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


int CUsas::GetItemInfo(ItemInfo *p)
{
	p->pszName = STRING(pev->classname);
	p->pszAmmo1 = "buckshot";
	p->iMaxAmmo1 = BUCKSHOT_MAX_CARRY;
	p->pszAmmo2 = NULL;
	p->iMaxAmmo2 = -1;
	p->iMaxClip = USAS_MAX_CLIP;
	p->iSlot = 2;
	p->iPosition = 5;
	p->iFlags = 0;
	p->iId = m_iId = WEAPON_USAS;
	p->iWeight = 20;

	return 1;
}


BOOL CUsas::Deploy( )
{
		#ifndef CLIENT_DLL
	m_pPlayer->WeapDispSet(2);
	#endif
	m_flLastRealShot = UTIL_WeaponTimeBase();
	return DefaultDeploy( "models/v_usas.mdl", "models/p_usas.mdl", USAS_DRAW, "mp5" );
}

void CUsas::PrimaryAttack()
{
	if (m_pPlayer->gatetime > gpGlobals->time)
		return;

	if ( m_flLastFirstShot > UTIL_WeaponTimeBase() && !m_pPlayer->special)
	{
		m_flLastFirstShot = UTIL_WeaponTimeBase() + 0.05;
		return;
	}

	int flags;
#if defined( CLIENT_WEAPONS )
	flags = FEV_NOTHOST;
#else
	flags = 0;
#endif

	// don't fire underwater
	if (m_pPlayer->pev->waterlevel == 3)
	{
		PlayEmptySound( );
		m_flNextPrimaryAttack = UTIL_WeaponTimeBase() + 0.15;
		return;
	}

	if (m_iClip <= 0)
	{
		Reload( );
		if (m_iClip == 0)
			PlayEmptySound( );
		return;
	}


	m_pPlayer->m_iWeaponVolume = LOUD_GUN_VOLUME;
	m_pPlayer->m_iWeaponFlash = NORMAL_GUN_FLASH;
	
	#ifndef CLIENT_DLL
    if (!m_pPlayer->special)
	{
    m_pPlayer->SnagInvis();
	m_pPlayer->stamina -= 12;
    m_pPlayer->UpdateStamina();
	if (m_pPlayer->stamina < 20)
        m_pPlayer->stamina = 0;
	}
    #endif

	m_pPlayer->pev->effects = (int)(m_pPlayer->pev->effects) | EF_MUZZLEFLASH;
	m_pPlayer->SetAnimation( PLAYER_ATTACK1 );

	UTIL_MakeVectors( m_pPlayer->pev->v_angle );
	Vector vecSrc	 = m_pPlayer->GetGunPosition( );
	Vector vecAiming = m_pPlayer->GetAutoaimVector( AUTOAIM_5DEGREES );

	Vector vecDir;

	vecDir = m_pPlayer->FireBulletsPlayer( 8, vecSrc, vecAiming, VECTOR_CONE_10DEGREES, 1024, BULLET_PLAYER_BUCKSHOT, 0, 0, m_pPlayer->pev, m_pPlayer->random_seed);

	PLAYBACK_EVENT_FULL( flags, m_pPlayer->edict(), m_usSingleFire, 0.0, (float *)&g_vecZero, (float *)&g_vecZero, vecDir.x, vecDir.y, 0, 0, 0, 0 );

	if (!m_pPlayer->special)
		m_flLastFirstShot = UTIL_WeaponTimeBase() + 0.10;

	if (!m_pPlayer->special)
		m_iClip--;

	if (m_iClip != 0)
		m_flTimeWeaponIdle = UTIL_WeaponTimeBase() + 6.0;
	else
	{
		m_flTimeWeaponIdle = UTIL_WeaponTimeBase() + 0.9;
		if (m_pPlayer->special)
			m_flNextPrimaryAttack = UTIL_WeaponTimeBase()+ 0.1;
		if (!m_pPlayer->special)
			m_flLastRealShot = UTIL_WeaponTimeBase();
	}
}

void CUsas::Reload( void )
{
	if (m_pPlayer->m_rgAmmo[m_iPrimaryAmmoType] <= 0 || m_iClip == USAS_MAX_CLIP)
		return;

	// don't reload until recoil is done
	if (m_flNextPrimaryAttack > UTIL_WeaponTimeBase())
		return;

    int resulted = DefaultReload( USAS_MAX_CLIP, USAS_RELOAD, 2 );

	if (resulted)
	{
       m_flLastRealShot = UTIL_WeaponTimeBase();
	   m_pPlayer->SetAnimation( PLAYER_RELOAD );
	}
}


void CUsas::WeaponIdle( void )
{
	ResetEmptySound( );

	int flags;
#if defined( CLIENT_WEAPONS )
	flags = FEV_NOTHOST;
#else
	flags = 0;
#endif

	m_pPlayer->GetAutoaimVector( AUTOAIM_5DEGREES );

	m_flLastFirstShot=m_flNextPrimaryAttack=UTIL_WeaponTimeBase();

	if (m_flTimeWeaponIdle <  UTIL_WeaponTimeBase() )
	{
		int iAnim;
		float flRand = UTIL_SharedRandomFloat( m_pPlayer->random_seed, 0, 1 );
			
		iAnim = USAS_IDLE;
		m_flTimeWeaponIdle = UTIL_WeaponTimeBase() + (60.0/12.0);// * RANDOM_LONG(2, 5);
		SendWeaponAnim( iAnim );
	}
}


