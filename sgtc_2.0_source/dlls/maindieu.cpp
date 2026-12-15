#include "extdll.h"
#include "util.h"
#include "cbase.h"
#include "monsters.h"
#include "weapons.h"
#include "nodes.h"
#include "player.h"

extern int Endo_distance3d(Vector first, Vector second);

enum main_e {
	MAIN_IDLE = 0,
	MAIN_TIR1,
	MAIN_CONT,
	MAIN_TIR2,
	MAIN_FIDGET,
	MAIN_DRAW,
};

#define RANGE 100

LINK_ENTITY_TO_CLASS( weapon_main, CMainDieu );

void CMainDieu::Spawn( )
{
	//pev->classname = MAKE_STRING("weapon_main"); // hack to allow for old names
	Precache( );
	m_iId = WEAPON_MAIN;
	SET_MODEL(ENT(pev), "models/w_main.mdl");

	m_iDefaultAmmo = MAIN_DEFAULT_GIVE;

	FallInit();// get ready to fall down.
	isHiting=false;
}


void CMainDieu::Precache( void )
{
	PRECACHE_MODEL("models/v_main.mdl");
	PRECACHE_MODEL("models/w_main.mdl");
	PRECACHE_MODEL("models/p_main.mdl");

	m_spriteTextureX = PRECACHE_MODEL("sprites/handtir.spr");
	m_iSpriteTexture = PRECACHE_MODEL( "sprites/shockwave.spr" );

	PRECACHE_SOUND ("weapons/tirmain.wav");
	PRECACHE_SOUND ("weapons/tirmaincont.wav");
	PRECACHE_SOUND ("weapons/mainvide.wav");
	PRECACHE_SOUND ("empty.wav");

	m_usMain = PRECACHE_EVENT( 1, "events/main.sc" );
	m_usMainCont = PRECACHE_EVENT( 1, "events/mainc.sc" );
	m_usMain2 = PRECACHE_EVENT( 1, "events/main2.sc");
	m_usMainStop = PRECACHE_EVENT( 1, "events/mains.sc");
}

int CMainDieu::GetItemInfo(ItemInfo *p)
{
	p->pszName = STRING(pev->classname);
	p->pszAmmo1 = "Energie";
	p->iMaxAmmo1 = MAIN_MAX_CARRY;
	p->pszAmmo2 = NULL;
	p->iMaxAmmo2 = -1;
	p->iMaxClip = WEAPON_NOCLIP;
	p->iSlot = 3;
	p->iPosition = 1;
	p->iFlags = 0;
	p->iId = m_iId = WEAPON_MAIN;
	p->iWeight = MAIN_WEIGHT;
	return 1;
}

BOOL CMainDieu::Deploy( )
{
	#ifndef CLIENT_DLL
	m_pPlayer->WeapDispSet(1);
	#endif
	isHiting=false;
    hascont=false;
	//hive
	return DefaultDeploy( "models/v_main.mdl", "models/p_main.mdl", MAIN_DRAW, "hive", 0 );
}

BOOL CMainDieu::IsUseable( void )
{
	return TRUE;
}

void CMainDieu::PrimaryAttack( void )
{
	if (m_pPlayer->gatetime > gpGlobals->time)
		return;

int flags;
#if defined( CLIENT_WEAPONS )
	flags = FEV_NOTHOST;
#else
	flags = 0;
#endif

	if (m_pPlayer->m_rgAmmo[m_iPrimaryAmmoType] < 1)
	{
		PLAYBACK_EVENT( flags, m_pPlayer->edict(), m_usMainStop );
		EMIT_SOUND(ENT(m_pPlayer->pev), CHAN_WEAPON, "empty.wav", 1.0, ATTN_NORM);
		SendWeaponAnim( MAIN_IDLE );
		return;
	}

	m_flNextPrimaryAttack = UTIL_WeaponTimeBase() + 0.3;

	m_flNextSecondaryAttack = UTIL_WeaponTimeBase() + 1.0;

	m_flRechargeTime = gpGlobals->time + 0.3;
	m_flTimeWeaponIdle = UTIL_WeaponTimeBase() + 0.5 ;

	if (m_HeldTime == 0)
		m_HeldTime = gpGlobals->time + 0.5;

	if (!isHiting)
	{
		PLAYBACK_EVENT( flags, m_pPlayer->edict(), m_usMainStop );
		if (m_HeldTime < gpGlobals->time)
		    EMIT_SOUND(ENT(m_pPlayer->pev), CHAN_WEAPON, "empty.wav", 1.0, ATTN_NORM);
    	PLAYBACK_EVENT( flags, m_pPlayer->edict(), m_usMain );
		isHiting=true;
	}
	else
	{
        if (!hascont)
		{
		   //PLAYBACK_EVENT_FULL( FEV_NOTHOST | FEV_RELIABLE, m_pPlayer->edict(), m_usMainCont, 0.01, (float *)&m_pPlayer->pev->origin, (float *)&m_pPlayer->pev->angles, 0.0, 0.0, BeamRun, 0, 0, 1 );
    	   PLAYBACK_EVENT( flags, m_pPlayer->edict(), m_usMainCont );
		   EMIT_SOUND(ENT(m_pPlayer->pev), CHAN_WEAPON, "weapons/tirmaincont.wav", 1.0, ATTN_NORM);
		   SendWeaponAnim( MAIN_CONT );

		   hascont=true;
		}
	}
	#ifndef CLIENT_DLL
    m_pPlayer->SnagInvis();
    #endif
	m_pPlayer->SetAnimation( PLAYER_ATTACK1 );

#ifndef CLIENT_DLL
	UTIL_MakeVectors( m_pPlayer->pev->v_angle );
	Vector vecSrc = m_pPlayer->GetGunPosition( );
	Vector vecAiming = gpGlobals->v_forward;
//	Vector vecDir = m_pPlayer->FireBulletsPlayer( 1, vecSrc, vecAiming, Vector( 0.01, 0.01, 0.01
//		), 400, BULLET_PLAYER_MAIN, 0, 0, m_pPlayer->pev, m_pPlayer->random_seed );

	TraceResult trx;
	UTIL_TraceLine ( vecSrc, vecSrc + vecAiming * 85, dont_ignore_monsters, ENT(m_pPlayer->pev), &trx );
    CBaseEntity *pOtherx = CBaseEntity::Instance(trx.pHit);	
    //pOtherx->TakeDamage( pOtherx->pev, m_pPlayer->pev, 25, DMG_ENERGYBEAM );

	if (m_HeldTime < gpGlobals->time)
	{
		MESSAGE_BEGIN( MSG_PVS, SVC_TEMPENTITY, vecSrc );
		WRITE_BYTE(TE_DLIGHT);
		WRITE_COORD(trx.vecEndPos.x);	// X
		WRITE_COORD(trx.vecEndPos.y);	// Y
		WRITE_COORD(trx.vecEndPos.z);	// Z
		WRITE_BYTE( 10 );		// radius * 0.1
		WRITE_BYTE( 255 );		// r
		WRITE_BYTE( 50 );		// g
		WRITE_BYTE( 50 );		// b
		WRITE_BYTE( 7 );		// time * 10
		WRITE_BYTE( 0 );		// decay * 0.1
	    MESSAGE_END( );
	}

	if (pOtherx->IsPlayer() && pOtherx->pev->team != m_pPlayer->pev->team)
	{
		if (m_HeldTime < gpGlobals->time)
		{
		/*BeamRun = true;
		Targeted = pOtherx->pev->origin;
		Targeted.z += 30;*/
		pOtherx->pev->velocity = Vector(0,0,0);
		pOtherx->TakeDamage( pOtherx->pev, m_pPlayer->pev, 1, DMG_PARALYZE );
		pOtherx->TakeDamage( pOtherx->pev, m_pPlayer->pev, 18, DMG_SHOCK );
		CBasePlayer *pDude = (CBasePlayer*)pOtherx;
        pDude->stamina = 0;
        pDude->UpdateStamina();
		UTIL_ScreenFade( pDude, Vector(255,50,50), 3.0, 3.0, 245, 0x0000 );

		if ( !FBitSet( pDude->pev->flags, FL_DUCKING ))
		{
		MESSAGE_BEGIN( MSG_BROADCAST, SVC_TEMPENTITY );
		WRITE_BYTE( TE_BEAMPOINTS );
		WRITE_COORD(vecSrc.x);
		WRITE_COORD(vecSrc.y);
		WRITE_COORD(vecSrc.z - 5);
		WRITE_COORD(pDude->pev->origin.x);
		WRITE_COORD(pDude->pev->origin.y);
		WRITE_COORD(pDude->pev->origin.z + 30);
		WRITE_SHORT( m_spriteTextureX );
		WRITE_BYTE( 0 ); // framerate
		WRITE_BYTE( 0 ); // framerate
		WRITE_BYTE( 1 ); // life
		WRITE_BYTE( 30 );  // width
		WRITE_BYTE( 9 );   // noise
		WRITE_BYTE( 255 );   // r, g, b
		WRITE_BYTE( 50 );   // r, g, b
		WRITE_BYTE( 50 );   // r, g, b
		WRITE_BYTE( 128 );	// brightness
		WRITE_BYTE( 0 );		// speed
	    MESSAGE_END();
		}
		}
	}

#endif
	if (m_HeldTime < gpGlobals->time)
	    m_pPlayer->m_rgAmmo[m_iPrimaryAmmoType]--;

#ifndef CLIENT_DLL
	if (m_HeldTime < gpGlobals->time)
	{
	MESSAGE_BEGIN( MSG_PVS, SVC_TEMPENTITY, vecSrc );
		WRITE_BYTE(TE_DLIGHT);
		WRITE_COORD(vecSrc.x+gpGlobals->v_forward.x*10);	// X
		WRITE_COORD(vecSrc.y+gpGlobals->v_forward.y*10);	// Y
		WRITE_COORD(vecSrc.z+gpGlobals->v_forward.z*10);	// Z
		WRITE_BYTE( 10 );		// radius * 0.1
		WRITE_BYTE( 255 );		// r
		WRITE_BYTE( 50 );		// g
		WRITE_BYTE( 50 );		// b
		WRITE_BYTE( 7 );		// time * 10
		WRITE_BYTE( 0 );		// decay * 0.1
	MESSAGE_END( );
	}
#endif
}

void CMainDieu::SecondaryAttack( void )
{
	if (m_pPlayer->gatetime > gpGlobals->time)
		return;

	m_HeldTime = 0;
	hascont=false;
	isHiting=false;
	if (m_pPlayer->m_rgAmmo[m_iPrimaryAmmoType] < 5)
		return;

	//m_pPlayer->m_iWeaponVolume = QUIET_GUN_VOLUME;
	//EMIT_SOUND(ENT(m_pPlayer->pev), CHAN_WEAPON, "weapons/mainvide.wav", 0.8, ATTN_NORM);
	int flags;
#if defined( CLIENT_WEAPONS )
	flags = FEV_NOTHOST;
#else
	flags = 0;
#endif
	PLAYBACK_EVENT( flags, m_pPlayer->edict(), m_usMain2 );
	m_pPlayer->SetAnimation( PLAYER_ATTACK1 );

	UTIL_MakeVectors( m_pPlayer->pev->v_angle );
	Vector vecSrc = m_pPlayer->GetGunPosition( );
	Vector vecAiming = gpGlobals->v_forward;
	Vector vecDir = m_pPlayer->FireBulletsPlayer( 1, vecSrc, vecAiming, Vector( 0.01, 0.01, 0.01
		), RANGE, BULLET_PLAYER_MAIN2, 0, 0, m_pPlayer->pev, m_pPlayer->random_seed );

	m_flRechargeTime = gpGlobals->time + 0.5;
	
#ifndef CLIENT_DLL
	MESSAGE_BEGIN( MSG_PVS, SVC_TEMPENTITY, vecSrc );  //user lit
		WRITE_BYTE(TE_DLIGHT);
		WRITE_COORD(vecSrc.x);	// X
		WRITE_COORD(vecSrc.y);	// Y
		WRITE_COORD(vecSrc.z);	// Z
		WRITE_BYTE( 10 );		// radius * 0.1
		WRITE_BYTE( 255 );		// r
		WRITE_BYTE( 50 );		// g
		WRITE_BYTE( 50 );		// b
		WRITE_BYTE( 7 );		// time * 10
		WRITE_BYTE( 0 );		// decay * 0.1
	    MESSAGE_END( );

// shockwave
	#ifndef CLIENT_DLL
    m_pPlayer->SnagInvis();
    m_pPlayer->IsInvis = false;
    #endif

    CBaseEntity *pEntityx=NULL;
	bool skipit=false;
	while ((pEntityx = UTIL_FindEntityInSphere( pEntityx, vecSrc + gpGlobals->v_forward * RANGE, RANGE)) != NULL)
	{
	   skipit=false;
       if (pEntityx->IsPlayer())
	   {
		   CBasePlayer *pDude = (CBasePlayer*)pEntityx;
		   if ((pDude == m_pPlayer) || (pDude->IsObserver()) || (m_pPlayer->pev->team == pDude->pev->team))
			   skipit=true;

		   if (!skipit)
		   {
		      pDude->stamina -= ((RANGE*2) - Endo_distance3d(pEntityx->pev->origin, m_pPlayer->pev->origin));
		      if (pDude->stamina < 0)
                  pDude->stamina = 0;
              pDude->UpdateStamina();
		   	  pDude->SetActivity( ACT_DIEBACKWARD );
		   }
	   }

	   if (!skipit)
	   {
          if ( (pEntityx->IsPlayer() || pEntityx->IsGrenade()) && !pEntityx->IsTac())
		  { 
			  pEntityx->pev->velocity = (gpGlobals->v_forward * (((RANGE*2) - Endo_distance3d(pEntityx->pev->origin, m_pPlayer->pev->origin))*10));
			  pEntityx->pev->velocity.z = pEntityx->pev->velocity.z + (((RANGE*2) - Endo_distance3d(pEntityx->pev->origin, m_pPlayer->pev->origin))*3);
			    
			    MESSAGE_BEGIN( MSG_PVS, SVC_TEMPENTITY, pEntityx->pev->origin );  //push area lit
		  		WRITE_BYTE(TE_DLIGHT);
		  		WRITE_COORD(pEntityx->pev->origin.x);	// X
		  		WRITE_COORD(pEntityx->pev->origin.y);	// Y
		  		WRITE_COORD(pEntityx->pev->origin.z);	// Z
		  		WRITE_BYTE( 10 );		// radius * 0.1
		  		WRITE_BYTE( 255 );		// r
		  		WRITE_BYTE( 50 );		// g
		  		WRITE_BYTE( 50 );		// b
		  		WRITE_BYTE( 7 );		// time * 10
		  		WRITE_BYTE( 0 );		// decay * 0.1
	            MESSAGE_END( );
		  }
		  if (pEntityx->pev->takedamage != DAMAGE_NO)
               pEntityx->TakeDamage( pEntityx->pev, m_pPlayer->pev, 35, DMG_CRUSH );
	   }
	}

#endif

	m_pPlayer->m_rgAmmo[m_iPrimaryAmmoType] -= 5;
	m_flNextPrimaryAttack = m_flNextSecondaryAttack = UTIL_WeaponTimeBase() + 0.7;
	m_flTimeWeaponIdle = UTIL_WeaponTimeBase() + 0.5;
}

void CMainDieu::Reload( void )
{
	if (m_pPlayer->m_rgAmmo[m_iPrimaryAmmoType] >= MAIN_MAX_CARRY)
		return;

	while (m_pPlayer->m_rgAmmo[m_iPrimaryAmmoType] < MAIN_MAX_CARRY && m_flRechargeTime < gpGlobals->time)
	{
		m_pPlayer->m_rgAmmo[m_iPrimaryAmmoType]++;
		m_flRechargeTime += 0.6;
	}
}

void CMainDieu::WeaponIdle( void )
{
	/*if ( FlashActif && ( ( gpGlobals->time - FlashTime > 0.5 ) && ( gpGlobals->time - FlashInitTime > 1.5 ) ) )
	{
		FlashActif = false;
		//UTIL_ScreenFade( m_pPlayer, Vector (150,50,75),1.0,1.0,120,0x0000);
	}
	else if ( ( FlashActif ) && (gpGlobals->time - FlashTime > 0.4) )
	{
		m_flNextPrimaryAttack = UTIL_WeaponTimeBase() + 1.0;
	}

	if ( FlashActif && ( gpGlobals->time - FlashInitTime > 1.5) && (gpGlobals->time - FlashTime < 0.5) )
	{
		//UTIL_ScreenFade( m_pPlayer, Vector (150,50,75),5.0,2.5,120,0x0004);
	}*/

	Reload( );
	ResetEmptySound( );
    
	m_HeldTime = 0;

	int flags;
#if defined( CLIENT_WEAPONS )
	flags = FEV_NOTHOST;
#else
	flags = 0;
#endif

	if (hascont)
	{
		EMIT_SOUND(ENT(m_pPlayer->pev), CHAN_WEAPON, "empty.wav", 1.0, ATTN_NORM);
	  	PLAYBACK_EVENT( flags, m_pPlayer->edict(), m_usMainStop );
	}

	if ( m_flTimeWeaponIdle > UTIL_WeaponTimeBase() )
		return;

	isHiting=false;
	hascont=false;

	int iAnim;
	float flRand = UTIL_SharedRandomFloat( m_pPlayer->random_seed, 0, 1 );
	if (flRand <= 0.75)
	{
		iAnim = MAIN_IDLE;
		m_flTimeWeaponIdle = UTIL_WeaponTimeBase() + UTIL_SharedRandomFloat( m_pPlayer->random_seed, 10, 15 );// how long till we do this again.
	}
	else 
	{
		iAnim = MAIN_FIDGET;
		m_flTimeWeaponIdle = UTIL_WeaponTimeBase() + 75.0 / 30.0;
	}
	SendWeaponAnim( iAnim );
}

void CMainDieu::Holster( int skiplocal )
{
	/*Vector Couleur=Vector (150,50,75);
	if ( FlashActif )
		//UTIL_ScreenFade( m_pPlayer, Couleur,1.5,1.5,120,0x0000);
*/
  int flags;
#if defined( CLIENT_WEAPONS )
	flags = FEV_NOTHOST;
#else
	flags = 0;
#endif
/*
	FlashActif = false;*/
	m_pPlayer->m_flNextAttack = UTIL_WeaponTimeBase() + 0.5;
	if ( m_pPlayer->m_rgAmmo[m_iPrimaryAmmoType] == 0)
		m_pPlayer->m_rgAmmo[m_iPrimaryAmmoType]++;
//	SendWeaponAnim( MAIN_HOLSTER );
	PLAYBACK_EVENT( flags, m_pPlayer->edict(), m_usMainStop );
	EMIT_SOUND(ENT(m_pPlayer->pev), CHAN_WEAPON, "empty.wav", 1.0, ATTN_NORM);
}





