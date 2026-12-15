#include "extdll.h"
#include "util.h"
#include "cbase.h"
#include "monsters.h"
#include "weapons.h"
#include "nodes.h"
#include "player.h"
#include "soundent.h"
#include "gamerules.h"

enum p90_e
{
	P90_IDLE,
	P90_FIRE,
	P90_RELOAD,
	P90_DRAW,
	P90_HOLSTER,
	P90_FIDGET,
	P90_BEAM_IDLE,
	P90_BEAM_FIRE,
	P90_BEAM_RELOAD,
	P90_BEAM_DRAW,
	P90_BEAM_HOLSTER,
	P90_BEAM_FIDGET,
};

LINK_ENTITY_TO_CLASS( weapon_p90, CP90 );

#ifdef CLIENT_DLL
bool hascleansed = false;
#endif
//=========================================================
//=========================================================

void CP90::Spawn( )
{
	pev->classname = MAKE_STRING("weapon_p90"); // hack to allow for old names
	Precache( );
	SET_MODEL(ENT(pev), "models/w_p90.mdl");
	m_iId = WEAPON_P90;
	m_iDefaultAmmo = P90_DEFAULT_GIVE;
	
	bpb=false;
	FallInit();// get ready to fall down.
}


void CP90::Precache( void )
{
	PRECACHE_MODEL("models/v_p90.mdl");
	PRECACHE_MODEL("models/w_p90.mdl");
	PRECACHE_MODEL("models/p_p90.mdl");

	m_iShell = PRECACHE_MODEL ("models/rshell.mdl");// brass shellTE_MODEL

	PRECACHE_MODEL("models/w_9mmARclip.mdl");
	PRECACHE_SOUND("items/9mmclip1.wav");              

	PRECACHE_SOUND("items/clipinsert1.wav");
	PRECACHE_SOUND("items/cliprelease1.wav");

	PRECACHE_SOUND ("weapons/P90-1.wav");

	PRECACHE_SOUND ("weapons/P90recharge.wav");

	PRECACHE_SOUND ("weapons/357_cock1.wav");

	m_usP90 = PRECACHE_EVENT( 1, "events/p90.sc" );
	m_usP90l = PRECACHE_EVENT( 1, "events/p90l.sc" );
	m_usBeamFire = PRECACHE_EVENT( 1, "events/beam_fire.sc" );
	m_usBeamStop = PRECACHE_EVENT( 1, "events/beam_stop.sc" );
}

int CP90::GetItemInfo(ItemInfo *p)
{
	p->pszName = STRING(pev->classname);
	p->pszAmmo1 = "p90 ammo";
	p->iMaxAmmo1 = _P90_MAX_CARRY;
	p->iMaxClip = P90_MAX_CLIP;
	p->iSlot = 2;
	p->iPosition = 0;
	p->iFlags = 0;
	p->iId = m_iId = WEAPON_P90;
	p->iWeight = P90_WEIGHT;

	return 1;
}

int CP90::AddToPlayer( CBasePlayer *pPlayer )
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

BOOL CP90::Deploy( )
{
		#ifndef CLIENT_DLL
	m_pPlayer->WeapDispSet(2);
	#endif
		m_pPlayer->pev->fov = m_pPlayer->m_iFOV = 0;
		m_fInZoom = 0;
		bpb = false;

		#ifdef CLIENT_DLL
		hascleansed = false;
		#endif

	    return DefaultDeploy( "models/v_p90.mdl", "models/p_p90.mdl", P90_DRAW, "mp5"/*, NULL, 1 */);
}

void CP90::PrimaryAttack()
{
	#ifdef CLIENT_DLL
	if (!hascleansed)
	{
		m_pPlayer->pev->fov = m_pPlayer->m_iFOV = 0;
		m_fInZoom = 0;
		bpb = false;
		hascleansed = true;
	}
	#endif
	
	if (m_pPlayer->gatetime > gpGlobals->time)
		return;

	if ( bpb && (m_flLastFirstShot > UTIL_WeaponTimeBase() && countshot >= 3) )
	{
		m_flLastFirstShot = UTIL_WeaponTimeBase() + 0.05;
		//m_flNextPrimaryAttack = UTIL_WeaponTimeBase() + 2.0;
		return;
	}
/*
	if (m_flNextPrimaryAttack > UTIL_WeaponTimeBase())
	    return;
*/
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
	shotroll++;
	if (shotroll > 7)
		shotroll = 1;

    m_pPlayer->pev->effects = (int)(m_pPlayer->pev->effects) | EF_MUZZLEFLASH;
	m_pPlayer->m_iWeaponVolume = NORMAL_GUN_VOLUME;
	m_pPlayer->m_iWeaponFlash = NORMAL_GUN_FLASH;

	//m_pPlayer->pev->effects |= EF_MUZZLEFLASH;

	m_iClip--;

/*	if (!m_iClip && !m_pPlayer->m_rgAmmo[m_iPrimaryAmmoType])
		PLAYBACK_EVENT_FULL( FEV_NOTHOST | FEV_RELIABLE, m_pPlayer->edict(), m_usBeamStop, 0.01, (float *)&m_pPlayer->pev->origin, (float *)&m_pPlayer->pev->angles, 0.0, 0.0, 0, 0, 0, 1 );
*/

	#ifndef CLIENT_DLL
    m_pPlayer->SnagInvis();
    #endif

	// player "shoot" animation
	Vector vecDir;
	Vector vecSrc;
	Vector vecAiming;

		m_pPlayer->SetAnimation( PLAYER_ATTACK1 );

		vecSrc	  = m_pPlayer->GetGunPosition( );
		vecAiming = m_pPlayer->GetAutoaimVector( AUTOAIM_5DEGREES );

		if (!bpb)
		  vecDir = m_pPlayer->FireBulletsPlayer( 1, vecSrc, vecAiming, VECTOR_CONE_6DEGREES, 8192, BULLET_PLAYER_P90, 2, 0, m_pPlayer->pev, m_pPlayer->random_seed );
		else
		  vecDir = m_pPlayer->FireBulletsPlayer( 1, vecSrc, vecAiming, VECTOR_CONE_2DEGREES, 8192, BULLET_PLAYER_P90, 2, 0, m_pPlayer->pev, m_pPlayer->random_seed );

	int flags;

#if defined( CLIENT_WEAPONS )
	flags = FEV_NOTHOST;
#else
	flags = 0;
#endif

	if (!bpb)
	    PLAYBACK_EVENT_FULL( flags, m_pPlayer->edict(), m_usP90, 0.0, (float *)&g_vecZero, (float *)&g_vecZero, vecDir.x, vecDir.y, shotroll, vecSrc.y, vecSrc.z, 0 );
    else
	    PLAYBACK_EVENT_FULL( flags, m_pPlayer->edict(), m_usP90l, 0.0, (float *)&g_vecZero, (float *)&g_vecZero, vecDir.x, vecDir.y, shotroll, vecSrc.y, vecSrc.z, 0 );

	m_flNextPrimaryAttack = UTIL_WeaponTimeBase() + 0.06;

	if (bpb)
        countshot++;

	if (!m_iClip && m_pPlayer->m_rgAmmo[m_iPrimaryAmmoType] <= 0)
		// HEV suit - indicate out of ammo condition
		m_pPlayer->SetSuitUpdate("!HEV_AMO0", FALSE, 0);

	m_flTimeWeaponIdle = UTIL_WeaponTimeBase() + 0.25;
	m_flLastFirstShot = UTIL_WeaponTimeBase() + 1.0;
}



void CP90::SecondaryAttack( void )
{
	if (m_pPlayer->pev->fov == 65)
	{
	    SendWeaponAnim( P90_IDLE );
		m_pPlayer->pev->fov = m_pPlayer->m_iFOV = 0;
		m_fInZoom = 0;
		bpb = false;
	}
	else if (m_pPlayer->pev->fov == 0)
	{
	    SendWeaponAnim( P90_BEAM_IDLE );
		m_pPlayer->pev->fov = m_pPlayer->m_iFOV = 65;
		m_fInZoom = 1;
		bpb = true;
	}

	countshot = 0;
	shotroll = 0;
	m_flNextSecondaryAttack = UTIL_WeaponTimeBase() + 1.0;
	m_flNextPrimaryAttack = UTIL_WeaponTimeBase() + 0.06;
	m_flTimeWeaponIdle = UTIL_WeaponTimeBase() + UTIL_SharedRandomFloat( m_pPlayer->random_seed, 10, 15 );
}

void CP90::Reload( void )
{
	#ifdef CLIENT_DLL
	if (!hascleansed)
	{
		m_pPlayer->pev->fov = m_pPlayer->m_iFOV = 0;
		m_fInZoom = 0;
		bpb = false;
		hascleansed = true;
	}
	#endif

	if ( m_pPlayer->ammo_p90 <= 0 )
		return;

	if ( m_iClip == P90_MAX_CLIP)
		return;

	if (countshot > 0 && countshot < 3 && bpb)
		m_flNextPrimaryAttack = UTIL_WeaponTimeBase() + 2.0;

    countshot = 0;
	shotroll = 0;

	m_flNextSecondaryAttack = UTIL_WeaponTimeBase() + 2.60;
	m_flNextPrimaryAttack = UTIL_WeaponTimeBase() + 2.60;
	m_flTimeWeaponIdle = UTIL_WeaponTimeBase() + UTIL_SharedRandomFloat( m_pPlayer->random_seed, 10, 15 );
	
	if (m_iClip < P90_MAX_CLIP)
		EMIT_SOUND(ENT(m_pPlayer->pev), CHAN_WEAPON, "weapons/P90recharge.wav", 1.0, ATTN_NORM);
	int resulted;

	if (!bpb)
		resulted = DefaultReload( P90_MAX_CLIP, P90_RELOAD, 1.5 );
    else
        resulted = DefaultReload( P90_MAX_CLIP, P90_BEAM_RELOAD, 1.5 );

	if (resulted)
	   m_pPlayer->SetAnimation( PLAYER_RELOAD );
}

void CP90::Holster( int skiplocal )
{
	m_pPlayer->m_flNextAttack = UTIL_WeaponTimeBase() + 0.5;
	
	if (!bpb)
	    SendWeaponAnim( P90_HOLSTER );
	else
	    SendWeaponAnim( P90_BEAM_HOLSTER );
/*
	if (!m_iClip && m_pPlayer->m_rgAmmo[m_iPrimaryAmmoType] <= 0)
	{

	}*/

		m_pPlayer->pev->fov = m_pPlayer->m_iFOV = 0;
		m_fInZoom = 0;
		bpb = false;
		#ifdef CLIENT_DLL
		hascleansed = false;
		#endif
}

void CP90::WeaponIdle( void )
{
	#ifdef CLIENT_DLL
	if (!hascleansed)
	{
		m_pPlayer->pev->fov = m_pPlayer->m_iFOV = 0;
		m_fInZoom = 0;
		bpb = false;
		hascleansed = true;
	}
	#endif

	shotroll=0;
	ResetEmptySound( );

 	if (countshot > 0 && countshot < 3 && bpb)
		m_flNextPrimaryAttack = UTIL_WeaponTimeBase() + 2.0;

   countshot = 0;

	m_pPlayer->GetAutoaimVector( AUTOAIM_5DEGREES );

	if ( m_flTimeWeaponIdle > UTIL_WeaponTimeBase() )
		return;

	m_flLastFirstShot=m_flNextPrimaryAttack=UTIL_WeaponTimeBase();
	int iAnim;
	float flRand = UTIL_SharedRandomFloat( m_pPlayer->random_seed, 0, 1 );
	if (flRand <= 0.75)
	{
		if (!bpb)
		    iAnim = P90_IDLE;
		else
		    iAnim = P90_BEAM_IDLE;

		m_flTimeWeaponIdle = UTIL_WeaponTimeBase() + UTIL_SharedRandomFloat( m_pPlayer->random_seed, 10, 15 );// how long till we do this again.
	}
	else 
	{
		if (!bpb)
		    iAnim = P90_FIDGET;
		else
		    iAnim = P90_BEAM_FIDGET;

		m_flTimeWeaponIdle = UTIL_WeaponTimeBase() + 75.0 / 30.0;
	}
	SendWeaponAnim( iAnim );
}
