#include "extdll.h"
#include "util.h"
#include "cbase.h"
#include "monsters.h"
#include "weapons.h"
#include "nodes.h"
#include "player.h"
#include "gamerules.h"


#define	KNIFE_BODYHIT_VOLUME 128
#define	KNIFE_WALLHIT_VOLUME 512

LINK_ENTITY_TO_CLASS( weapon_knife, CKnife );

enum knife_e {
	KNIFE_IDLE = 0,
	KNIFE_TIR1,
	KNIFE_DRAW,
	KNIFE_FIDGET,
	KNIFE_TIR2
};

void CKnife::Spawn( )
{
	Precache( );
	m_iId = WEAPON_KNIFE;
	pev->classname = MAKE_STRING("weapon_knife");
	SET_MODEL(ENT(pev), "models/w_couteau.mdl");
	m_iClip = 1;

	FallInit();// get ready to fall down.
}


void CKnife::Precache( void )
{
	PRECACHE_MODEL("models/v_couteau.mdl");
	PRECACHE_MODEL("models/w_couteau.mdl");
	PRECACHE_MODEL("models/p_couteau.mdl");
	PRECACHE_SOUND("weapons/cbar_hit1.wav");
	PRECACHE_SOUND("weapons/cbar_hit2.wav");
	PRECACHE_SOUND("weapons/cbar_hitbod1.wav");
	PRECACHE_SOUND("weapons/cbar_hitbod2.wav");
	PRECACHE_SOUND("weapons/cbar_hitbod3.wav");
	PRECACHE_SOUND("weapons/cbar_miss1.wav");

	m_usKnife = PRECACHE_EVENT ( 1, "events/couteau.sc" );
}

int CKnife::GetItemInfo(ItemInfo *p)
{
	p->pszName = STRING(pev->classname);
	p->pszAmmo1 = NULL;
	p->iMaxAmmo1 = 1;
	p->pszAmmo2 = NULL;
	p->iMaxAmmo2 = -1;
	p->iMaxClip = 0;
	p->iSlot = 0;
	p->iPosition = 4;
	p->iId = WEAPON_KNIFE;
	p->iWeight = COUTEAU_WEIGHT;
	p->iFlags = ITEM_FLAG_EXHAUSTIBLE;
	return 1;
}

BOOL CKnife::Deploy( )
{
	#ifndef CLIENT_DLL
	m_pPlayer->WeapDispSet(2);
	#endif
	//crowbar
	donewith=false;
	throwme=false;
	m_pPlayer->m_rgAmmo[m_iPrimaryAmmoType] = 1;
	return DefaultDeploy( "models/v_couteau.mdl", "models/p_couteau.mdl", KNIFE_DRAW, "crowbar", 0, TeamNumberx());
}

BOOL CKnife::CanHolster( void )
{
	// can only holster when you have a knife
	return TRUE;
}

void CKnife::Holster( int skiplocal )
{
	m_pPlayer->m_flNextAttack = UTIL_WeaponTimeBase() + 0.5;

	if (m_pPlayer->m_rgAmmo[m_iPrimaryAmmoType] < 1)
	{
      #ifndef CLIENT_DLL
	  m_pPlayer->pev->weapons &= ~(1<<WEAPON_KNIFE);
      SetThink( &CBasePlayerItem::DestroyItem );
	  pev->nextthink = gpGlobals->time + 0.1;
	  m_pPlayer->SelectBestGun();
      #endif
   	}

    SendWeaponAnim( KNIFE_DRAW, 0, TeamNumberx());
}


void FindHullIntersection3( const Vector &vecSrc, TraceResult &tr, float *mins, float *maxs, edict_t *pEntity )
{
	int			i, j, k;
	float		distance;
	float		*minmaxs[2] = {mins, maxs};
	TraceResult tmpTrace;
	Vector		vecHullEnd = tr.vecEndPos;
	Vector		vecEnd;

	distance = 1e6f;

	vecHullEnd = vecSrc + ((vecHullEnd - vecSrc)*2);
	UTIL_TraceLine( vecSrc, vecHullEnd, dont_ignore_monsters, pEntity, &tmpTrace );
	if ( tmpTrace.flFraction < 1.0 )
	{
		tr = tmpTrace;
		return;
	}

	for ( i = 0; i < 2; i++ )
	{
		for ( j = 0; j < 2; j++ )
		{
			for ( k = 0; k < 2; k++ )
			{
				vecEnd.x = vecHullEnd.x + minmaxs[i][0];
				vecEnd.y = vecHullEnd.y + minmaxs[j][1];
				vecEnd.z = vecHullEnd.z + minmaxs[k][2];

				UTIL_TraceLine( vecSrc, vecEnd, dont_ignore_monsters, pEntity, &tmpTrace );
				if ( tmpTrace.flFraction < 1.0 )
				{
					float thisDistance = (tmpTrace.vecEndPos - vecSrc).Length();
					if ( thisDistance < distance )
					{
						tr = tmpTrace;
						distance = thisDistance;
					}
				}
			}
		}
	}
}


void CKnife::PrimaryAttack()
{

	if (throwme && ((m_flNextPrimaryAttack - 0.2) < UTIL_WeaponTimeBase()) && !donewith)
        Throwit();
	if (!throwme && m_pPlayer->m_rgAmmo[m_iPrimaryAmmoType] > 0)
	{
		m_pPlayer->SetAnimation( PLAYER_IDLE );
		Swing(1);
	    m_pPlayer->SetAnimation( PLAYER_ATTACK1 );
	    SendWeaponAnim( KNIFE_TIR1, 0, TeamNumberx());
	}
		pev->nextthink = UTIL_WeaponTimeBase() + 0.3;
		m_flNextPrimaryAttack = UTIL_WeaponTimeBase() + 0.4;
}

void CKnife::SecondaryAttack()
{

	if (throwme && ((m_flNextPrimaryAttack - 0.2) < UTIL_WeaponTimeBase()) && !donewith)
        Throwit();
	if ( m_flLastFirstShot > UTIL_WeaponTimeBase() )
	{
		m_flLastFirstShot = UTIL_WeaponTimeBase() + 0.05;
		return;
	}
	if (!throwme && m_pPlayer->m_rgAmmo[m_iPrimaryAmmoType] > 0)
	{
	m_pPlayer->SetAnimation( PLAYER_ATTACK1 );
	SendWeaponAnim( KNIFE_TIR2, 0, TeamNumberx());
	throwme=true;
	EMIT_SOUND(ENT(m_pPlayer->pev), CHAN_ITEM, "weapons/cbar_miss1.wav", 1, ATTN_NORM);
	m_flNextPrimaryAttack = UTIL_WeaponTimeBase() + 0.5;
	m_flLastFirstShot = UTIL_WeaponTimeBase() + 0.5;
	}
	pev->nextthink = UTIL_WeaponTimeBase() + 0.4;
}

void CKnife::Throwit( )
{
if (m_pPlayer->m_rgAmmo[m_iPrimaryAmmoType] < 1)
   return;

#ifndef CLIENT_DLL

UTIL_MakeVectors( m_pPlayer->pev->v_angle );
Vector vecSrcx = m_pPlayer->GetGunPosition( );
Vector vecAimingx = gpGlobals->v_forward;

TraceResult trx;
UTIL_TraceLine ( vecSrcx, vecSrcx + vecAimingx * 1100, dont_ignore_monsters, ENT(m_pPlayer->pev), &trx );
CBaseEntity *pOtherx = CBaseEntity::Instance(trx.pHit);	

CBaseEntity *pThrowingKnife = Create( "weapon_knife", trx.vecEndPos, vecSrcx, pOtherx->edict() );
pThrowingKnife->pev->angles.y = m_pPlayer->pev->angles.y;
pThrowingKnife->pev->angles.x = m_pPlayer->pev->angles.x;
pThrowingKnife->pev->angles.z = m_pPlayer->pev->angles.z;
pThrowingKnife->pev->velocity = gpGlobals->v_forward * (100) + gpGlobals->v_forward * (30);

if (!FNullEnt(trx.pHit) && pOtherx->IsAlive() && pOtherx->IsPlayer())
{	
	   RadiusDamage( trx.vecEndPos, pOtherx->pev, m_pPlayer->pev, 30, 20, CLASS_NONE, DMG_CLUB );
				switch( RANDOM_LONG(0,2) )
				{
				case 0:
					EMIT_SOUND(ENT(pOtherx->pev), CHAN_ITEM, "weapons/cbar_hitbod1.wav", 1, ATTN_NORM); break;
				case 1:
					EMIT_SOUND(ENT(pOtherx->pev), CHAN_ITEM, "weapons/cbar_hitbod2.wav", 1, ATTN_NORM); break;
				case 2:
					EMIT_SOUND(ENT(pOtherx->pev), CHAN_ITEM, "weapons/cbar_hitbod3.wav", 1, ATTN_NORM); break;
				}
}
else
{
			switch( RANDOM_LONG(0,1) )
			{
			case 0:
				EMIT_SOUND_DYN(ENT(pThrowingKnife->pev), CHAN_ITEM, "weapons/cbar_hit1.wav", 1, ATTN_NORM, 0, 98 + RANDOM_LONG(0,3)); 
				break;
			case 1:
				EMIT_SOUND_DYN(ENT(pThrowingKnife->pev), CHAN_ITEM, "weapons/cbar_hit2.wav", 1, ATTN_NORM, 0, 98 + RANDOM_LONG(0,3)); 
				break;
			}
}
#endif
m_pPlayer->m_rgAmmo[m_iPrimaryAmmoType] -= 1;

	  throwme=false;
}

void CKnife::Smack( )
{
}

void CKnife::SwingAgain( void )
{
	Swing( 0 );
}

void CKnife::WeaponIdle( void )
{
	if (m_pPlayer->m_rgAmmo[m_iPrimaryAmmoType] < 1)
	{	
      #ifndef CLIENT_DLL
	  m_pPlayer->pev->weapons &= ~(1<<WEAPON_KNIFE);
      SetThink( &CBasePlayerItem::DestroyItem );
	  pev->nextthink = gpGlobals->time + 0.1;
	  g_pGameRules->GetNextBestWeapon( m_pPlayer, this );
      #endif
   	}
	if (throwme && ((m_flNextPrimaryAttack - 0.2) < UTIL_WeaponTimeBase()) && !donewith)
        Throwit();
	if ((!throwme && m_flNextPrimaryAttack < UTIL_WeaponTimeBase()) && m_pPlayer->m_rgAmmo[m_iPrimaryAmmoType] > 0)
	    SendWeaponAnim( KNIFE_IDLE, 0, TeamNumberx());

	pev->nextthink = UTIL_WeaponTimeBase() + 0.1;
}

int CKnife::Swing( int fFirst )
{
	if (throwme || m_pPlayer->m_rgAmmo[m_iPrimaryAmmoType] < 1)
	  return 0;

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
				FindHullIntersection3( vecSrc, tr, VEC_DUCK_HULL_MIN, VEC_DUCK_HULL_MAX, m_pPlayer->edict() );
			vecEnd = tr.vecEndPos;	// This is the point on the actual surface (the hull could have hit space)
		}
	}
#endif
	PLAYBACK_EVENT_FULL( FEV_NOTHOST, m_pPlayer->edict(), m_usKnife, 
	0.0, (float *)&g_vecZero, (float *)&g_vecZero, 0, 0, 0,
	0.0, 0, 0.0 );
//SendWeaponAnim( KNIFE_TIR1, 0, TeamNumberx());

	if ( tr.flFraction >= 1.0 )
	{
		if (fFirst)
		{
			// miss
		m_flNextPrimaryAttack = UTIL_WeaponTimeBase() + 0.5;
		pev->nextthink = UTIL_WeaponTimeBase() + 0.5;
			
			// player "shoot" animation
			//m_pPlayer->SetAnimation( 1 );
		}
	}
	else
	{
		//m_pPlayer->SetAnimation( 1 );
		
#ifndef CLIENT_DLL
		// hit
		fDidHit = TRUE;
		CBaseEntity *pEntity = CBaseEntity::Instance(tr.pHit);

		ClearMultiDamage( );

		if ( (m_flNextPrimaryAttack < UTIL_WeaponTimeBase() ) || g_pGameRules->IsMultiplayer() )
		{
			// first swing does full damage
			pEntity->TraceAttack(m_pPlayer->pev, gSkillData.plrDmgCouteau / 2, gpGlobals->v_forward, &tr, DMG_SLASH ); 
		}
		else
		{
			// subsequent swings do half
			pEntity->TraceAttack(m_pPlayer->pev, gSkillData.plrDmgCouteau / 2, gpGlobals->v_forward, &tr, DMG_SLASH ); 
		}	
		ApplyMultiDamage( m_pPlayer->pev, m_pPlayer->pev );

		// play thwack, smack, or dong sound
		float flVol = 1.0;
		int fHitWorld = TRUE;
        DecalGunshot( &m_trHit, BULLET_PLAYER_COUTEAU );
		if (pEntity)
		{
			if ( pEntity->Classify() != CLASS_NONE && pEntity->Classify() != CLASS_MACHINE )
			{
				// play thwack or smack sound
				switch( RANDOM_LONG(0,2) )
				{
				case 0:
					EMIT_SOUND(ENT(m_pPlayer->pev), CHAN_ITEM, "weapons/cbar_hitbod1.wav", 1, ATTN_NORM); break;
				case 1:
					EMIT_SOUND(ENT(m_pPlayer->pev), CHAN_ITEM, "weapons/cbar_hitbod2.wav", 1, ATTN_NORM); break;
				case 2:
					EMIT_SOUND(ENT(m_pPlayer->pev), CHAN_ITEM, "weapons/cbar_hitbod3.wav", 1, ATTN_NORM); break;
				}
				m_pPlayer->m_iWeaponVolume = KNIFE_BODYHIT_VOLUME;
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
			float fvolbar = TEXTURETYPE_PlaySound(&tr, vecSrc, vecSrc + (vecEnd-vecSrc)*2, BULLET_PLAYER_COUTEAU);

			if ( g_pGameRules->IsMultiplayer() )
			{
				// override the volume here, cause we don't play texture sounds in multiplayer, 
				// and fvolbar is going to be 0 from the above call.

				fvolbar = 1;
			}

			// also play crowbar strike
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

		m_pPlayer->m_iWeaponVolume = flVol * KNIFE_WALLHIT_VOLUME;
#endif
		//m_flNextPrimaryAttack = UTIL_WeaponTimeBase() + 0.25;
		m_flNextPrimaryAttack = UTIL_WeaponTimeBase() + 0.5;
		pev->nextthink = UTIL_WeaponTimeBase() + 0.5;
		Smack();
		//pev->nextthink = UTIL_WeaponTimeBase() + 0.2;

	}
	return fDidHit;
}