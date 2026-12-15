#include "extdll.h"
#include "util.h"
#include "cbase.h"
#include "monsters.h"
#include "weapons.h"
#include "nodes.h"
#include "player.h"

enum eagle_e {
	EAGLE_IDLE = 0,
	EAGLE_DRAW,
	EAGLE_SHOOT,
	EAGLE_HOLSTER,
	EAGLE_RELOAD,
	EAGLE_IDLEEMPTY,
	EAGLE_LASTSHOOT,
	EAGLE_FIDGET,
};

LINK_ENTITY_TO_CLASS( weapon_m92s, CM92s );

void CM92s::Spawn( )
{
	pev->classname = MAKE_STRING("weapon_m92s"); // hack to allow for old names
	Precache( );
	m_iId = WEAPON_USP;
	//m_fSpotActive = 1;
	SET_MODEL(ENT(pev), "models/w_m92s.mdl");

	m_iDefaultAmmo = 60;

	FallInit();
}


void CM92s::Precache( void )
{
	PRECACHE_MODEL("models/v_m92s.mdl");
	PRECACHE_MODEL("models/w_m92s.mdl");
	PRECACHE_MODEL("models/p_m92s.mdl");

	m_iShell = PRECACHE_MODEL ("models/pshell.mdl");// brass shell

	PRECACHE_SOUND("items/9mmclip1.wav");
	PRECACHE_SOUND("items/9mmclip2.wav");

	PRECACHE_SOUND ("weapons/pl_gun1.wav");//silenced handgun
	PRECACHE_SOUND ("weapons/pl_gun2.wav");//silenced handgun
	PRECACHE_SOUND ("weapons/pl_gun3.wav");//handgun
	PRECACHE_SOUND ("weapons/pistol-01.wav");
	PRECACHE_SOUND ("weapons/pistol-02.wav");
	PRECACHE_SOUND ("weapons/pistol-03.wav");

	//UTIL_PrecacheOther( "laser_spot" );

	m_usEagle = PRECACHE_EVENT( 1, "events/eagle.sc" );
}

int CM92s::GetItemInfo(ItemInfo *p)
{
	p->pszName = STRING(pev->classname);
	p->pszAmmo1 = "9mmC";
	p->iMaxAmmo1 = 60;
	p->pszAmmo2 = NULL;
	p->iMaxAmmo2 = -1;
	p->iMaxClip = EAGLE_MAX_CLIP;
	p->iSlot = 1;
	p->iPosition = 3;
	p->iFlags = 0;
	p->iId = m_iId = WEAPON_USP;
	p->iWeight = EAGLE_WEIGHT;
	return 1;
}

BOOL CM92s::Deploy( )
{
	#ifndef CLIENT_DLL
	m_pPlayer->WeapDispSet(2);
	#endif
	// pev->body = 1;
	//onehanded
	m_flLastRealShot = UTIL_WeaponTimeBase();
	return DefaultDeploy( "models/v_m92s.mdl", "models/p_m92s.mdl", EAGLE_DRAW, "onehanded", /*UseDecrement() ? 1 : 0*/ 0 );
}

void CM92s::PrimaryAttack( void )
{
	if (m_pPlayer->gatetime > gpGlobals->time)
		return;

	Fire( 0.001, 0.2, FALSE );
	//UpdateSpot( );
}

/*void CM92s::SecondaryAttack( void )
{
	m_fSpotActive = ! m_fSpotActive;

#ifndef CLIENT_DLL
	if (!m_fSpotActive && m_pSpot)
	{
		m_pSpot->Killed( NULL, GIB_NORMAL );
		m_pSpot = NULL;
	}
#endif

	m_flNextSecondaryAttack = UTIL_WeaponTimeBase() + 0.2;
}*/

void CM92s::Fire( float flSpread , float flCycleTime, BOOL fUseAutoAim )
{
	if ( m_flLastFirstShot > UTIL_WeaponTimeBase() )
	{
		m_flLastFirstShot = UTIL_WeaponTimeBase() + 0.05;
		return;
	}

	if (m_iClip <= 0)
	{
		if (m_fFireOnEmpty)
		{
			PlayEmptySound();
			m_flNextPrimaryAttack = UTIL_WeaponTimeBase();// + 0.2;
		}

		return;
	}

	m_iClip--;

	m_pPlayer->pev->effects = (int)(m_pPlayer->pev->effects) | EF_MUZZLEFLASH;

	int flags;

#if defined( CLIENT_WEAPONS )
	flags = FEV_NOTHOST;
#else
	flags = 0;
#endif

	// player "shoot" animation
	m_pPlayer->SetAnimation( PLAYER_ATTACK1 );
	#ifndef CLIENT_DLL
    m_pPlayer->SnagInvis();
    #endif

	// silenced
	if (pev->body == 1)
	{
		m_pPlayer->m_iWeaponVolume = QUIET_GUN_VOLUME;
		m_pPlayer->m_iWeaponFlash = DIM_GUN_FLASH;
	}
	else
	{
		// non-silenced
		m_pPlayer->m_iWeaponVolume = NORMAL_GUN_VOLUME;
		m_pPlayer->m_iWeaponFlash = NORMAL_GUN_FLASH;
	}

	Vector vecSrc = m_pPlayer->GetGunPosition( );
	Vector vecAiming, vecAccur;
 
    if (m_pPlayer->pev->velocity.x + m_pPlayer->pev->velocity.y + m_pPlayer->pev->velocity.z > 0)
	    vecAccur = VECTOR_CONE_8DEGREES;
	else
        vecAccur = VECTOR_CONE_4DEGREES;

	vecAiming = gpGlobals->v_forward;

	Vector vecDir;
	vecDir = m_pPlayer->FireBulletsPlayer( 1, vecSrc, vecAiming, vecAccur, 8192, BULLET_PLAYER_EAGLE, 0, 0, m_pPlayer->pev, m_pPlayer->random_seed );

	PLAYBACK_EVENT_FULL( flags, m_pPlayer->edict(), m_usEagle, 0.0, (float *)&g_vecZero, (float *)&g_vecZero, vecDir.x, vecDir.y, 0, 0, ( m_iClip == 0 ) ? 1 : 0, 0 );
/*    if (m_pPlayer->m_rgAmmo[m_iPrimaryAmmoType] > 0)
	    SendWeaponAnim( EAGLE_SHOOT );
*/
	m_flNextPrimaryAttack = UTIL_WeaponTimeBase();// + flCycleTime;
	
	m_flTimeWeaponIdlem = UTIL_WeaponTimeBase() + UTIL_SharedRandomFloat( m_pPlayer->random_seed, 10, 15 );
	m_flNextPrimaryAttack = UTIL_WeaponTimeBase()+ 0.10;// + 0.5;

    m_flTimeWeaponIdle = UTIL_WeaponTimeBase() + 0.10;

	m_flLastFirstShot = UTIL_WeaponTimeBase() + 0.10;
    m_flLastRealShot = UTIL_WeaponTimeBase();
}


void CM92s::Reload( void )
{
	if ( m_pPlayer->m_rgAmmo[m_iPrimaryAmmoType] <= 0 )
		 return;

	if ( m_iClip == EAGLE_MAX_CLIP)
		return;

	if ( m_flTimeWeaponIdle > UTIL_WeaponTimeBase() )
		return;

	int iResult;

	iResult = DefaultReload( EAGLE_MAX_CLIP, EAGLE_RELOAD, 0.8 );
	
	if (iResult)
	{

		m_flTimeWeaponIdlem = UTIL_WeaponTimeBase() + UTIL_SharedRandomFloat( m_pPlayer->random_seed, 10, 15 );
	    m_flNextPrimaryAttack = UTIL_WeaponTimeBase()+ 2.0;// + 0.5;

        m_flTimeWeaponIdle = UTIL_WeaponTimeBase() + 2.0;

	    m_flLastFirstShot = UTIL_WeaponTimeBase() + 2.0;
        m_flLastRealShot = UTIL_WeaponTimeBase();

	    m_flNextSecondaryAttack = UTIL_WeaponTimeBase() + 2.00;
	    m_flNextPrimaryAttack = UTIL_WeaponTimeBase() + 2.00;

		m_pPlayer->SetAnimation( PLAYER_RELOAD );
	}
}

void CM92s::Holster( int skiplocal )
{
	m_pPlayer->m_flNextAttack = UTIL_WeaponTimeBase() + 0.5;
	
	SendWeaponAnim( EAGLE_HOLSTER );
}

void CM92s::WeaponIdle( void )
{
	//UpdateSpot( );	
	ResetEmptySound( );

	m_pPlayer->GetAutoaimVector( AUTOAIM_10DEGREES );

	if ( m_flTimeWeaponIdle > UTIL_WeaponTimeBase() )
		return;

	m_flLastFirstShot=m_flNextPrimaryAttack=UTIL_WeaponTimeBase();
	// only idle if the slid isn't back
	if ( m_pPlayer->m_rgAmmo[m_iPrimaryAmmoType] && m_flNextPrimaryAttack < UTIL_WeaponTimeBase())
	{
		int iAnim;
		float flRand = UTIL_SharedRandomFloat( m_pPlayer->random_seed, 0, 1 );
		if (flRand <= 0.75 && m_flTimeWeaponIdlem < UTIL_WeaponTimeBase())
		{
			iAnim = EAGLE_IDLE;
			m_flTimeWeaponIdlem = UTIL_WeaponTimeBase() + UTIL_SharedRandomFloat( m_pPlayer->random_seed, 10, 15 );// how long till we do this again.
		}
		else
		{
			iAnim = EAGLE_FIDGET;		
			m_flTimeWeaponIdlem = UTIL_WeaponTimeBase() + 3.0;
		}
		SendWeaponAnim( iAnim/*, 0, submodelset*/);
	}
}