#include "extdll.h"
#include "util.h"
#include "cbase.h"
#include "monsters.h"
#include "weapons.h"
#include "nodes.h"
#include "player.h"


#define	FLASHBANG_PRIMARY_VOLUME		450

enum gacgoa_e {
	GACGOA_IDLE = 0,
	GACGOA_FIDGET,
	GACGOA_PINPULL,
	GACGOA_THROW1,	// toss
	GACGOA_THROW2,	// medium
	GACGOA_THROW3,	// hard
	GACGOA_HOLSTER,
	GACGOA_DRAW,
	GACGOA_PINPULL2,
	GACGOA_ROU1,
	GACGOA_ROU2,
};

LINK_ENTITY_TO_CLASS( weapon_gacgoa, CGrenadeChoc );


void CGrenadeChoc::Spawn( )
{
	Precache( );
	m_iId = WEAPON_GACGOA;
	SET_MODEL(ENT(pev), "models/w_gacgoa.mdl");

#ifndef CLIENT_DLL
	pev->dmg = gSkillData.plrDmgGrenadeChoc;
#endif

	m_iDefaultAmmo = GACGOA_DEFAULT_GIVE;

	FallInit();// get ready to fall down.
}


void CGrenadeChoc::Precache( void )
{
	PRECACHE_MODEL("models/w_gacgoa.mdl");
	PRECACHE_MODEL("models/v_gacgoa.mdl");
	PRECACHE_MODEL("models/p_gacgoa.mdl");

	PRECACHE_SOUND ("weapons/gacgoa.wav");
	PRECACHE_SOUND ("weapons/gacencl.wav");
}

int CGrenadeChoc::GetItemInfo(ItemInfo *p)
{
	p->pszName = STRING(pev->classname);
	p->pszAmmo1 = "GrenadeChoc";
	p->iMaxAmmo1 = GACGOA_MAX_CARRY;
	p->pszAmmo2 = NULL;
	p->iMaxAmmo2 = -1;
	p->iMaxClip = WEAPON_NOCLIP;
	p->iSlot = 5;
	p->iPosition = 4;
	p->iId = m_iId = WEAPON_GACGOA;
	p->iWeight = GACGOA_WEIGHT;
	p->iFlags = ITEM_FLAG_LIMITINWORLD | ITEM_FLAG_EXHAUSTIBLE;

	return 1;
}


BOOL CGrenadeChoc::Deploy( )
{
	#ifndef CLIENT_DLL
	m_pPlayer->WeapDispSet(2);
	#endif
	m_flReleaseThrow = -1;
	//crowbar
	return DefaultDeploy( "models/v_gacgoa.mdl", "models/p_gacgoa.mdl", GACGOA_DRAW, "crowbar" );
}


void CGrenadeChoc::Holster( int skiplocal /* = 0 */ )
{
	m_pPlayer->m_flNextAttack = UTIL_WeaponTimeBase() + 0.5;

	if ( m_pPlayer->m_rgAmmo[ m_iPrimaryAmmoType ] )
	{
		SendWeaponAnim( GACGOA_HOLSTER );
	}
	else
	{
		// no more grenades!
		m_pPlayer->pev->weapons &= ~(1<<WEAPON_GACGOA);
		SetThink( &CBasePlayerItem::DestroyItem );
		pev->nextthink = gpGlobals->time + 0.1;
	}

	EMIT_SOUND(ENT(m_pPlayer->pev), CHAN_WEAPON, "common/null.wav", 1.0, ATTN_NORM);
}

void CGrenadeChoc::PrimaryAttack()
{
	if (m_pPlayer->gatetime > gpGlobals->time)
		return;

    if (!m_pPlayer->inverter)
	{
	if ( !m_flStartThrow && m_pPlayer->m_rgAmmo[ m_iPrimaryAmmoType ] > 0 )
	{
		m_flStartThrow = gpGlobals->time;
		m_flReleaseThrow = 0;

		SendWeaponAnim( GACGOA_PINPULL );

		m_pPlayer->m_iWeaponVolume = QUIET_GUN_VOLUME;
		EMIT_SOUND(ENT(m_pPlayer->pev), CHAN_WEAPON, "weapons/gacencl.wav", 0.8, ATTN_NORM);

		m_flTimeWeaponIdle = UTIL_WeaponTimeBase() + 0.5;
		launchSlide = FALSE;
	}
	}
	else
	{
		#ifndef CLIENT_DLL
		UTIL_MakeVectors( pev->angles );
		Vector vecSrc = m_pPlayer->GetGunPosition( );
		Vector vecAiming = gpGlobals->v_forward;

		TraceResult tr;
		UTIL_TraceLine ( vecSrc, vecSrc + vecAiming * 8192, dont_ignore_monsters, ENT(m_pPlayer->pev), &tr );
		CBaseEntity *pObject = CBaseEntity::Instance( tr.pHit );

		if (pObject && pObject->IsPlayer() && pObject->IsAlive() && pObject->pev->team != m_pPlayer->pev->team)
		{
			CBaseEntity *pEntity=NULL;
            while ((pEntity = UTIL_FindEntityByClassname( pEntity, "monster_skull" )) != NULL)
			{
				if (pEntity->pMaster && pEntity->pMaster == m_pPlayer)
					pEntity->pKillThis = pObject;
			}
		}
        #endif
		m_flNextPrimaryAttack = UTIL_WeaponTimeBase() + 0.1;
		m_flNextSecondaryAttack = UTIL_WeaponTimeBase() + 0.1;
	}
}

void CGrenadeChoc::SecondaryAttack( void )
{
	if (m_pPlayer->gatetime > gpGlobals->time)
		return;

    if (!m_pPlayer->inverter)
	{
	if ( !m_flStartThrow && m_pPlayer->m_rgAmmo[ m_iPrimaryAmmoType ] > 0 )
	{
		m_flStartThrow = gpGlobals->time;
		m_flReleaseThrow = 0;

		SendWeaponAnim( GACGOA_PINPULL2 );

				m_pPlayer->m_iWeaponVolume = QUIET_GUN_VOLUME;
		EMIT_SOUND(ENT(m_pPlayer->pev), CHAN_WEAPON, "weapons/gacencl.wav", 0.8, ATTN_NORM);
		m_flTimeWeaponIdle = UTIL_WeaponTimeBase() + 0.5;
		launchSlide=TRUE;
	}
	}
	else
	{
		#ifndef CLIENT_DLL
		UTIL_MakeVectors( pev->angles );
		Vector vecSrc = m_pPlayer->GetGunPosition( );
		Vector vecAiming = gpGlobals->v_forward;

		TraceResult tr;
		UTIL_TraceLine ( vecSrc, vecSrc + vecAiming * 80, ignore_monsters, ENT(m_pPlayer->pev), &tr );
		
		CBaseEntity *pSqueak = (CBaseEntity *)CBaseEntity::Create( "monster_skull", tr.vecEndPos, vecAiming );
		pSqueak->pMaster = m_pPlayer;
		pSqueak->pev->takedamage = DAMAGE_NO;
		#endif
		m_flNextPrimaryAttack = UTIL_WeaponTimeBase() + 0.5;
		m_flNextSecondaryAttack = UTIL_WeaponTimeBase() + 0.5;
	}
}

void CGrenadeChoc::WeaponIdle( void )
{
	if ( m_flReleaseThrow == 0 && m_flStartThrow )
		 m_flReleaseThrow = gpGlobals->time;

	if ( m_flTimeWeaponIdle > UTIL_WeaponTimeBase() )
		return;

	if ( m_flStartThrow )
	{
		Vector angThrow = m_pPlayer->pev->v_angle + m_pPlayer->pev->punchangle;

		if ( angThrow.x < 0 )
			angThrow.x = -10 + angThrow.x * ( ( 90 - 10 ) / 90.0 );
		else
			angThrow.x = -10 + angThrow.x * ( ( 90 + 10 ) / 90.0 );

		float flVel = ( 90 - angThrow.x ) * 4;
		if ( flVel > 500 )
			flVel = 500;

		UTIL_MakeVectors( angThrow );

		Vector vecSrc = m_pPlayer->pev->origin + m_pPlayer->pev->view_ofs + gpGlobals->v_forward * 16;

		Vector vecThrow = gpGlobals->v_forward * flVel + m_pPlayer->pev->velocity;

		// alway explode 3 seconds after the pin was pulled
		float time = m_flStartThrow - gpGlobals->time + 3.0;
		if (time < 0)
			time = 0;

		#ifndef CLIENT_DLL
        m_pPlayer->SnagInvis();
        #endif

		if ( launchSlide )
		{
#ifndef CLIENT_DLL
			Vector vecSrc = m_pPlayer->pev->origin;

			Vector vecThrow = gpGlobals->v_forward * 274 + m_pPlayer->pev->velocity;
			CBaseEntity *pGrenade = (CBaseEntity *)CGrenade::ShootFlash( m_pPlayer->pev, vecSrc, vecThrow, time, m_iId );
//#ifndef CLIENT_DLL
			//CBaseEntity *pSatchel = Create( "monster_satchel", vecSrc, Vector( 0, 0, 0), m_pPlayer->edict() );
			pGrenade->pev->movetype = MOVETYPE_FLY;
			pGrenade->pev->team = m_pPlayer->pev->team;
			pGrenade->pev->owner = m_pPlayer->edict();
			pGrenade->pev->origin = vecSrc;
			pGrenade->pev->angles = Vector( 0, 0, 0);

			pGrenade->pev->velocity = vecThrow;
			pGrenade->pev->avelocity.y = 400;
#endif

			if ( flVel < 750 )
			{
				SendWeaponAnim( GACGOA_ROU1 );
			}
			else
			{
				SendWeaponAnim( GACGOA_ROU2 );
			}
		}
		else
		{
			#ifndef CLIENT_DLL
			CBaseEntity *pGrenadex = (CBaseEntity *)CGrenade::ShootFlash( m_pPlayer->pev, vecSrc, vecThrow, time, m_iId );
            //#ifndef CLIENT_DLL
			pGrenadex->pev->owner = m_pPlayer->edict();
			pGrenadex->pev->team = m_pPlayer->pev->team;
            #endif
			//CGrenade *pGrenade=CGrenade::ShootFlash( m_pPlayer->pev, vecSrc, vecThrow, time, m_iId );

			if ( flVel < 500 )
			{
				SendWeaponAnim( GACGOA_THROW1 );
			}
			else if ( flVel < 1000 )
			{
				SendWeaponAnim( GACGOA_THROW2 );
			}
			else
			{
				SendWeaponAnim( GACGOA_THROW3 );
			}

		}


		// player "shoot" animation
		m_pPlayer->SetAnimation( PLAYER_ATTACK1 );
		launchSlide = FALSE;
		m_flReleaseThrow = 0;
		m_flStartThrow = 0;
		m_flNextPrimaryAttack = UTIL_WeaponTimeBase() + 0.5;
		m_flTimeWeaponIdle = UTIL_WeaponTimeBase() + 0.5;

		m_pPlayer->m_rgAmmo[ m_iPrimaryAmmoType ]--;

		if ( !m_pPlayer->m_rgAmmo[ m_iPrimaryAmmoType ] )
		{
			// just threw last grenade
			// set attack times in the future, and weapon idle in the future so we can see the whole throw
			// animation, weapon idle will automatically retire the weapon for us.
			m_flTimeWeaponIdle = m_flNextSecondaryAttack = m_flNextPrimaryAttack = UTIL_WeaponTimeBase() + 0.5;// ensure that the animation can finish playing
		}
		return;
	}
	else if ( m_flReleaseThrow > 0 )
	{
		// we've finished the throw, restart.
		m_flStartThrow = 0;

		if ( m_pPlayer->m_rgAmmo[ m_iPrimaryAmmoType ] )
		{
			SendWeaponAnim( GACGOA_DRAW );
		}
		else
		{
			RetireWeapon();
			return;
		}

		m_flTimeWeaponIdle = UTIL_WeaponTimeBase() + UTIL_SharedRandomFloat( m_pPlayer->random_seed, 10, 15 );
		m_flReleaseThrow = -1;
		return;
	}

	if ( m_pPlayer->m_rgAmmo[m_iPrimaryAmmoType] )
	{
		int iAnim;
		float flRand = UTIL_SharedRandomFloat( m_pPlayer->random_seed, 0, 1 );
		if (flRand <= 0.75)
		{
			iAnim = GACGOA_IDLE;
			m_flTimeWeaponIdle = UTIL_WeaponTimeBase() + UTIL_SharedRandomFloat( m_pPlayer->random_seed, 10, 15 );// how long till we do this again.
		}
		else 
		{
			iAnim = GACGOA_FIDGET;
			m_flTimeWeaponIdle = UTIL_WeaponTimeBase() + 75.0 / 30.0;
		}

		SendWeaponAnim( iAnim );
	}
}