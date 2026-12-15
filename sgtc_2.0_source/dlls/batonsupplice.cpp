#include "extdll.h"
#include "util.h"
#include "cbase.h"
#include "monsters.h"
#include "weapons.h"
#include "nodes.h"
#include "player.h"
#include "gamerules.h"
#include "effects.h"

#define	BATSUP_BODYHIT_VOLUME 128
#define	BATSUP_WALLHIT_VOLUME 512

#ifndef CLIENT_DLL
extern void DoSpark(entvars_t *pev, const Vector &location );
#endif

LINK_ENTITY_TO_CLASS( weapon_batsup, CBatonSupplice );

enum batsup_e {
	BATSUP_FIDGET = 0,
	BATSUP_HOLSTER,
	BATSUP_DRAW,
	BATSUP_IDLE,
	BATSUP_TIR1,
	BATSUP_CONT
};

void CBatonSupplice::Spawn( )
{
	Precache( );
	m_iId = WEAPON_BATSUP;
	SET_MODEL(ENT(pev), "models/w_batsup.mdl");
	m_iClip = -1;
	isHiting=false;
	FallInit();// get ready to fall down.
}

void CBatonSupplice::Precache( void )
{
	PRECACHE_MODEL("models/v_batsup.mdl");
	PRECACHE_MODEL("models/w_batsup.mdl");
	PRECACHE_MODEL("models/p_batsup.mdl");
	PRECACHE_SOUND("weapons/coujafcorps.wav");
	PRECACHE_SOUND("weapons/hitbody1.wav");
	PRECACHE_SOUND("weapons/hitbody2.wav");
	PRECACHE_SOUND("weapons/hitbody3.wav");
	PRECACHE_SOUND("weapons/swing1.wav");
	PRECACHE_SOUND("weapons/swing2.wav");
	PRECACHE_SOUND("weapons/swing3.wav");
	
	m_usBatsup = PRECACHE_EVENT ( 1, "events/batsup.sc" );
	m_usBatsup2 = PRECACHE_EVENT ( 1, "events/batsup2.sc" );
}

int CBatonSupplice::GetItemInfo(ItemInfo *p)
{
	p->pszName = STRING(pev->classname);
	p->pszAmmo1 = NULL;
	p->iMaxAmmo1 = -1;
	p->pszAmmo2 = NULL;
	p->iMaxAmmo2 = -1;
	p->iMaxClip = WEAPON_NOCLIP;
	p->iSlot = 0;
	p->iPosition = 2;
	p->iId = WEAPON_BATSUP;
	p->iWeight = BATSUP_WEIGHT;
	return 1;
}

BOOL CBatonSupplice::Deploy( )
{
	#ifndef CLIENT_DLL
	m_pPlayer->WeapDispSet(2);
	#endif
	isHiting=false;
	return DefaultDeploy( "models/v_batsup.mdl", "models/p_batsup.mdl", BATSUP_DRAW, "hive" );
}

void CBatonSupplice::WeaponIdle( )
{
	if ( m_flTimeWeaponIdle > UTIL_WeaponTimeBase() )
		return;
	
	if (isHiting)
	{
		isHiting=false;
		m_flNextPrimaryAttack = UTIL_WeaponTimeBase() + 0.5;
	}

	int iAnim;
	float flRand = UTIL_SharedRandomFloat( m_pPlayer->random_seed, 0, 1 );
	if (flRand <= 0.75)
	{
		iAnim = BATSUP_IDLE;
		m_flTimeWeaponIdle = UTIL_WeaponTimeBase() + UTIL_SharedRandomFloat( m_pPlayer->random_seed, 10, 15 );// how long till we do this again.
	}
	else 
	{
		iAnim = BATSUP_FIDGET;
		m_flTimeWeaponIdle = UTIL_WeaponTimeBase() + 75.0 / 30.0;
	}
	SendWeaponAnim( iAnim );
}

void CBatonSupplice::PrimaryAttack()
{
	if (m_pPlayer->gatetime > gpGlobals->time)
		return;
	if (m_pPlayer->IsObserver())
		return;


	if (! Swing( 1 ) && m_flNextPrimaryAttack < UTIL_WeaponTimeBase())
	{
//		isHiting=true;
		SwingAgain();
		pev->nextthink = gpGlobals->time + 0.1;
		#ifndef CLIENT_DLL
	    m_pPlayer->SnagInvis();
        #endif
	}

	m_flTimeWeaponIdle = UTIL_WeaponTimeBase() + 0.75;
}


void CBatonSupplice::Smack( )
{
	DecalGunshot( &m_trHit, BULLET_PLAYER_COUJAF );
}


void CBatonSupplice::SwingAgain( void )
{
	Swing( 0 );
}


int CBatonSupplice::Swing( int fFirst )
{
	int fDidHit = FALSE;

	TraceResult tr;

	UTIL_MakeVectors (m_pPlayer->pev->v_angle);
	Vector vecSrc	= m_pPlayer->GetGunPosition( );
	Vector vecEnd	= vecSrc + gpGlobals->v_forward * 32;

	UTIL_TraceLine( vecSrc, vecEnd, dont_ignore_monsters, ENT( m_pPlayer->pev ), &tr );

#ifndef CLIENT_DLL
	if ( tr.flFraction >= 1.0 )
	{
		UTIL_TraceHull( vecSrc, vecEnd, dont_ignore_monsters, head_hull, ENT( m_pPlayer->pev ), &tr );
		if ( tr.flFraction < 1.0 )
		{
			// Calculate the point of intersection of the line (or hull) and the object we hit
			// This is and approximation of the "best" intersection
			CBaseEntity *pHit = CBaseEntity::Instance( tr.pHit );
			if ( !pHit || pHit->IsBSPModel() )
				FindHullIntersection( vecSrc, tr, VEC_DUCK_HULL_MIN, VEC_DUCK_HULL_MAX, m_pPlayer->edict() );
			vecEnd = tr.vecEndPos;	// This is the point on the actual surface (the hull could have hit space)
		}
	}
#endif
	if (isHiting)
		PLAYBACK_EVENT_FULL( FEV_NOTHOST, m_pPlayer->edict(), m_usBatsup2, 
			0.0, (float *)&g_vecZero, (float *)&g_vecZero, 0, 0, 0,
			0.0, 0, 0.0 );
	else
		PLAYBACK_EVENT_FULL( FEV_NOTHOST, m_pPlayer->edict(), m_usBatsup, 
			0.0, (float *)&g_vecZero, (float *)&g_vecZero, 0, 0, 0,
			0.0, 0, 0.0 );


	if ( tr.flFraction >= 1.0 )
	{
		if (fFirst)
		{
			// miss
			m_flNextPrimaryAttack = UTIL_WeaponTimeBase() + 0.5;
			//SendWeaponAnim( BATSUP_TIR1 );
			// player "shoot" animation
			m_pPlayer->SetAnimation( PLAYER_ATTACK1 );
			if (isHiting)
				SendWeaponAnim( BATSUP_CONT );
			else
				SendWeaponAnim( BATSUP_TIR1 );

		#ifndef CLIENT_DLL
	    DoSpark( pev, vecSrc + gpGlobals->v_forward * 32);
        #endif

		}
		isHiting=true;
	}
	else
	{
			// player "shoot" animation
		#ifndef CLIENT_DLL
	    DoSpark( pev, m_trHit.vecEndPos );
        #endif

		if (isHiting)
			SendWeaponAnim( BATSUP_CONT );
		else
			SendWeaponAnim( BATSUP_TIR1 );

		m_pPlayer->SetAnimation( PLAYER_ATTACK1 );

		isHiting=true;

#ifndef CLIENT_DLL
		// hit
		fDidHit = TRUE;
		CBaseEntity *pEntity = CBaseEntity::Instance(tr.pHit);

		ClearMultiDamage( );

		CBasePlayer *pEntityx;

		if (pEntity->IsPlayer())
		    pEntityx = (CBasePlayer *)pEntity;

		if ( (m_flNextPrimaryAttack + 1 < UTIL_WeaponTimeBase() ) || g_pGameRules->IsMultiplayer() )
		{
			// first swing does full damage
			pEntity->TraceAttack(m_pPlayer->pev, gSkillData.plrDmgCoujaf, gpGlobals->v_forward, &tr, DMG_CLUB ); 
			if (pEntity->IsPlayer() && !g_pGameRules->PlayerRelationship( pEntity, m_pPlayer ))
			{
			    pEntityx->stamina -= 30;
			    pEntityx->UpdateStamina();
			}
		}
		else
		{
			// subsequent swings do half
			pEntity->TraceAttack(m_pPlayer->pev, gSkillData.plrDmgCoujaf / 2, gpGlobals->v_forward, &tr, DMG_CLUB ); 
			if (pEntity->IsPlayer() && !g_pGameRules->PlayerRelationship( pEntity, m_pPlayer ))
			{
			    pEntityx->stamina -= 30;
			    pEntityx->UpdateStamina();
			}
		}	
		ApplyMultiDamage( m_pPlayer->pev, m_pPlayer->pev );

		// play thwack, smack, or dong sound
		float flVol = 1.0;
		int fHitWorld = TRUE;

		if (pEntity)
		{
			if ( pEntity->Classify() != CLASS_NONE && pEntity->Classify() != CLASS_MACHINE )
			{
			float fvolbar = 1;
				// play thwack or smack sound
			switch (RANDOM_LONG(1,3))
			{
			case 1: EMIT_SOUND_DYN(ENT(m_pPlayer->pev), CHAN_ITEM, "weapons/hitbody1.wav", fvolbar, ATTN_NORM, 0, 98 + RANDOM_LONG(0,3)); break;
			case 2: EMIT_SOUND_DYN(ENT(m_pPlayer->pev), CHAN_ITEM, "weapons/hitbody2.wav", fvolbar, ATTN_NORM, 0, 98 + RANDOM_LONG(0,3)); break;
			case 3: EMIT_SOUND_DYN(ENT(m_pPlayer->pev), CHAN_ITEM, "weapons/hitbody3.wav", fvolbar, ATTN_NORM, 0, 98 + RANDOM_LONG(0,3)); break;
			}				
			    m_pPlayer->m_iWeaponVolume = BATSUP_BODYHIT_VOLUME;
				if ( !pEntity->IsAlive() )
					  return TRUE;
				else
					  flVol = 0.1;

				fHitWorld = FALSE;
			}
		}

		// play texture hit sound
		// UNDONE: Calculate the correct point of intersection when we hit with the hull instead of the line

		if (fHitWorld)
		{
			float fvolbar = TEXTURETYPE_PlaySound(&tr, vecSrc, vecSrc + (vecEnd-vecSrc)*2, BULLET_PLAYER_COUJAF);

			if ( g_pGameRules->IsMultiplayer() )
			{
				// override the volume here, cause we don't play texture sounds in multiplayer, 
				// and fvolbar is going to be 0 from the above call.

				fvolbar = 1;
			}

			// also play Coujaf strike


			switch( RANDOM_LONG(0,1) )
			{
			case 0:
				EMIT_SOUND_DYN(ENT(m_pPlayer->pev), CHAN_ITEM, "weapons/cbar_hit1.wav", fvolbar, ATTN_NORM, 0, 98 + RANDOM_LONG(0,3)); 
				break;
			case 1:
				EMIT_SOUND_DYN(ENT(m_pPlayer->pev), CHAN_ITEM, "weapons/cbar_hit2.wav", fvolbar, ATTN_NORM, 0, 98 + RANDOM_LONG(0,3)); 
				break;
			}
			// delay the decal a bit
			m_trHit = tr;
		}

		m_pPlayer->m_iWeaponVolume = flVol * BATSUP_WALLHIT_VOLUME;
#endif
		m_flNextPrimaryAttack = UTIL_WeaponTimeBase() + 0.25;
		
		Smack();
		pev->nextthink = UTIL_WeaponTimeBase() + 0.2;

		
	}
	return fDidHit;
}

void CBatonSupplice::Holster( int skiplocal )
{
	/*Vector Couleur=Vector (150,50,75);
	if ( FlashActif )
		//UTIL_ScreenFade( m_pPlayer, Couleur,1.5,1.5,120,0x0000);

	FlashActif = false;*/
	m_pPlayer->m_flNextAttack = UTIL_WeaponTimeBase() + 0.5;
	isHiting=false;
	CBasePlayerWeapon::Holster( skiplocal );
}

