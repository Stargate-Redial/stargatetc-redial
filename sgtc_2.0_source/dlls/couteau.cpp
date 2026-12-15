#include "extdll.h"
#include "util.h"
#include "cbase.h"
#include "monsters.h"
#include "weapons.h"
#include "nodes.h"
#include "player.h"
#include "gamerules.h"
#include "game.h"

#define	COUTEAU_BODYHIT_VOLUME 128
#define	COUTEAU_WALLHIT_VOLUME 512

LINK_ENTITY_TO_CLASS( weapon_couteau, CCouteau );

enum couteau_e {
	COUTEAU_IDLE = 0,
	COUTEAU_TIR1,
	COUTEAU_DRAW,
	COUTEAU_FIDGET,
	COUTEAU_TIR2
};

void CCouteau::Spawn( )
{
	Precache( );
	m_iId = WEAPON_KNIFE;
	pev->classname = MAKE_STRING("weapon_couteau");
	SET_MODEL(ENT(pev), "models/w_couteau.mdl");
	m_iClip = 3;
	m_iDefaultAmmo = 3;

	FallInit();// get ready to fall down.
}


void CCouteau::Precache( void )
{
	PRECACHE_MODEL("models/v_couteau.mdl");
	PRECACHE_MODEL("models/w_couteau.mdl");
	PRECACHE_MODEL("models/p_couteau.mdl");
	PRECACHE_SOUND("weapons/cbar_hit1.wav");
	PRECACHE_SOUND("weapons/cbar_hit2.wav");
	PRECACHE_SOUND("weapons/hitbody1.wav");
	PRECACHE_SOUND("weapons/hitbody2.wav");
	PRECACHE_SOUND("weapons/hitbody3.wav");
	PRECACHE_SOUND("weapons/swing1.wav");
	PRECACHE_SOUND("weapons/swing2.wav");
	PRECACHE_SOUND("weapons/swing3.wav");

	m_usCouteau = PRECACHE_EVENT ( 1, "events/couteau.sc" );
}

int CCouteau::GetItemInfo(ItemInfo *p)
{
	p->pszName = STRING(pev->classname);
	p->pszAmmo1 = NULL;
	p->iMaxAmmo1 = 3;
	p->pszAmmo2 = NULL;
	p->iMaxAmmo2 = -1;
	p->iMaxClip = 0;
	p->iSlot = 0;
	p->iPosition = 1;
	p->iId = WEAPON_KNIFE;
	p->iWeight = COUTEAU_WEIGHT;
	p->iFlags = 0;
	return 1;
}

BOOL CCouteau::Deploy( )
{
	#ifndef CLIENT_DLL
	m_pPlayer->WeapDispSet(2);
	#endif
    m_launchtime = m_recover = NULL;
	if (m_pPlayer->knifedone == 2)
		m_pPlayer->knifedone = 0;
	blockthrow = 0;
	return DefaultDeploy( "models/v_couteau.mdl", "models/p_couteau.mdl", COUTEAU_DRAW, "crowbar"/*, 0, TeamNumberx()*/);
}

BOOL CCouteau::CanHolster( void )
{
	return TRUE;
}

void CCouteau::Holster( int skiplocal )
{
m_launchtime = m_recover = NULL;
}


void FindHullIntersection2( const Vector &vecSrc, TraceResult &tr, float *mins, float *maxs, edict_t *pEntity )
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


void CCouteau::PrimaryAttack()
{
	if (m_pPlayer->gatetime > gpGlobals->time)
		return;

	if (m_pPlayer->IsObserver())
		return;

	WeaponIdle();

	if (m_recover < gpGlobals->time && m_pPlayer->knifedone == 2)
		m_pPlayer->knifedone = 0;

	if (blockthrow)
	{
	if (m_launchtime && m_launchtime < gpGlobals->time && !m_pPlayer->knifedone)
		Throwit();
	}

	bool runafter=false;
	if (m_recover && m_recover < gpGlobals->time && !m_pPlayer->knifedone)
	{
        SendWeaponAnim( COUTEAU_DRAW/*, 0, TeamNumberx()*/);
	    m_flNextPrimaryAttack = UTIL_WeaponTimeBase() + 0.5;
	    pev->nextthink = UTIL_WeaponTimeBase() + 0.4;
        m_recover = NULL;
		m_pPlayer->knifedone = true;
		blockthrow = 0;
		runafter=true;
	}


	if (m_recover/* || m_pPlayer->knifedone*/)
		return;
	/*
		else if (m_launchtime < gpGlobals->time)
		    Throwit();*/

        if (runafter)
			blockthrow = 0;

		if (!m_launchtime && m_flNextPrimaryAttack < UTIL_WeaponTimeBase())
		{
        #ifndef CLIENT_DLL
	    m_pPlayer->SnagInvis();
        #endif
		//m_pPlayer->SetAnimation( PLAYER_IDLE );
		Swing(1);
	    //m_pPlayer->SetAnimation( PLAYER_ATTACK1 );
		//SendWeaponAnim( COUTEAU_IDLE);
	    //SendWeaponAnim( COUTEAU_TIR1);
	  /*  switch (RANDOM_LONG(1,3))
		{
	    case 1: EMIT_SOUND(ENT(m_pPlayer->pev), CHAN_WEAPON, "weapons/swing1.wav", 0.9, ATTN_NORM);  break;
	    case 2: EMIT_SOUND(ENT(m_pPlayer->pev), CHAN_WEAPON, "weapons/swing2.wav", 0.9, ATTN_NORM);  break;
	    case 3: EMIT_SOUND(ENT(m_pPlayer->pev), CHAN_WEAPON, "weapons/swing3.wav", 0.9, ATTN_NORM);  break;
		}*/
		pev->nextthink = UTIL_WeaponTimeBase() + 0.3;
		m_flNextPrimaryAttack = UTIL_WeaponTimeBase() + 0.4;
			if (m_pPlayer->talenttime > gpGlobals->time && m_pPlayer->pev->team == 2 && m_pPlayer->classe == 4)
			{
				m_flNextPrimaryAttack = UTIL_WeaponTimeBase() + 0.15;		//m_flNextPrimaryAttack = UTIL_WeaponTimeBase() + 0.5;
				pev->nextthink = UTIL_WeaponTimeBase() + 0.15;	
			}
		}

}

void CCouteau::SecondaryAttack()
{
	if (m_pPlayer->gatetime > gpGlobals->time)
		return;

	if (m_pPlayer->IsObserver())
		return;
	
	if (m_recover < gpGlobals->time && m_pPlayer->knifedone == 2)
		m_pPlayer->knifedone = 0;

	if (m_launchtime && m_launchtime < gpGlobals->time && !m_pPlayer->knifedone)
		Throwit();
	else
	{
	
	if (m_recover && m_recover < gpGlobals->time && !m_pPlayer->knifedone)
	{
        SendWeaponAnim( COUTEAU_DRAW/*, 0, TeamNumberx()*/);
	    m_flNextPrimaryAttack = UTIL_WeaponTimeBase() + 0.5;
	    pev->nextthink = UTIL_WeaponTimeBase() + 0.4;
        m_recover = NULL;
		m_pPlayer->knifedone = true;
		blockthrow = 0;
	}

	if (m_flNextPrimaryAttack < UTIL_WeaponTimeBase())
	    SendWeaponAnim( COUTEAU_IDLE/*, 0, TeamNumberx()*/);
	}

	if (m_recover || m_pPlayer->knifedone)
		return;

	if (!m_launchtime && !m_pPlayer->knifedone)
	{
	m_launchtime = gpGlobals->time + 0.7;
	m_pPlayer->SetAnimation( PLAYER_ATTACK1 );
	SendWeaponAnim( COUTEAU_TIR2/*, 0, TeamNumberx()*/);
	switch (RANDOM_LONG(1,3))
	{
	case 1: EMIT_SOUND(ENT(m_pPlayer->pev), CHAN_ITEM, "weapons/swing1.wav", 0.9, ATTN_NORM);  break;
	case 2: EMIT_SOUND(ENT(m_pPlayer->pev), CHAN_ITEM, "weapons/swing2.wav", 0.9, ATTN_NORM);  break;
	case 3: EMIT_SOUND(ENT(m_pPlayer->pev), CHAN_ITEM, "weapons/swing3.wav", 0.9, ATTN_NORM);  break;
	}
	m_flNextPrimaryAttack = UTIL_WeaponTimeBase() + 0.7;
	pev->nextthink = UTIL_WeaponTimeBase() + 0.7;
	}
	else if (m_launchtime < gpGlobals->time)
		Throwit();
}

void CCouteau::Throwit( )
{
if (blockthrow)
    return;
blockthrow = 1;
#ifndef CLIENT_DLL
m_pPlayer->SnagInvis();

UTIL_MakeVectors( m_pPlayer->pev->v_angle );
Vector vecSrcx = m_pPlayer->GetGunPosition( );
Vector vecAimingx = gpGlobals->v_forward;

TraceResult trx;
UTIL_TraceLine ( vecSrcx, vecSrcx + vecAimingx * 1100, dont_ignore_monsters, ENT(m_pPlayer->pev), &trx );
CBaseEntity *pOtherx = CBaseEntity::Instance(trx.pHit);

CBaseEntity *pThrowingKnife = Create( "weapon_couteau", trx.vecEndPos, vecSrcx, m_pPlayer->edict() );
pThrowingKnife->pev->angles.y = m_pPlayer->pev->angles.y;
pThrowingKnife->pev->angles.x = m_pPlayer->pev->angles.x;
pThrowingKnife->pev->angles.z = m_pPlayer->pev->angles.z;
//bounce back
pThrowingKnife->pev->velocity = pThrowingKnife->pev->velocity - gpGlobals->v_forward * (40);

if (pOtherx && !FNullEnt(trx.pHit) && pOtherx->IsAlive() && pOtherx->IsPlayer())
{	
	   RadiusDamage( trx.vecEndPos, pOtherx->pev, m_pPlayer->pev, 30, 30, CLASS_NONE, DMG_CLUB );
				switch( RANDOM_LONG(0,2) )
				{
				case 0:
					EMIT_SOUND(ENT(pOtherx->pev), CHAN_ITEM, "weapons/hitbody1.wav", 1, ATTN_NORM); break;
				case 1:
					EMIT_SOUND(ENT(pOtherx->pev), CHAN_ITEM, "weapons/hitbody2.wav", 1, ATTN_NORM); break;
				case 2:
					EMIT_SOUND(ENT(pOtherx->pev), CHAN_ITEM, "weapons/hitbody3.wav", 1, ATTN_NORM); break;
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
m_recover = gpGlobals->time + 0.3;
m_launchtime = NULL;
}

void CCouteau::Smack( )
{
	//DecalGunshot( &m_trHit, BULLET_PLAYER_COUTEAU );
}


void CCouteau::SwingAgain( void )
{
	Swing( 0 );
}

void CCouteau::WeaponIdle( void )
{
	if (m_recover < gpGlobals->time && m_pPlayer->knifedone == 2)
		m_pPlayer->knifedone = 0;

	if (m_launchtime && m_launchtime < gpGlobals->time && !m_pPlayer->knifedone)
		Throwit();
	else
	{
	
	if (m_recover && m_recover < gpGlobals->time && !m_pPlayer->knifedone)
	{
        SendWeaponAnim( COUTEAU_DRAW/*, 0, TeamNumberx()*/);
	    m_flNextPrimaryAttack = UTIL_WeaponTimeBase() + 0.5;
	    pev->nextthink = UTIL_WeaponTimeBase() + 0.4;
        m_recover = NULL;
		m_pPlayer->knifedone = true;
		blockthrow = 0;
	}

	if (m_flNextPrimaryAttack < UTIL_WeaponTimeBase())
	    SendWeaponAnim( COUTEAU_IDLE/*, 0, TeamNumberx()*/);
	}

	pev->nextthink = UTIL_WeaponTimeBase() + 0.1;
}

int CCouteau::Swing( int fFirst )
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

	PLAYBACK_EVENT_FULL( FEV_NOTHOST, m_pPlayer->edict(), m_usCouteau, 
	0.0, (float *)&g_vecZero, (float *)&g_vecZero, 0, 0, 0,
	0.0, 0, 0.0 );


	if ( tr.flFraction >= 1.0 )
	{
		if (fFirst)
		{
			// miss
			m_flNextPrimaryAttack = UTIL_WeaponTimeBase() + 0.5;
			
			// player "shoot" animation
			m_pPlayer->SetAnimation( PLAYER_ATTACK1 );
			switch (RANDOM_LONG(1,3))
			{
				case 1: EMIT_SOUND(ENT(m_pPlayer->pev), CHAN_WEAPON, "weapons/swing1.wav", 0.9, ATTN_NORM);  break;
				case 2: EMIT_SOUND(ENT(m_pPlayer->pev), CHAN_WEAPON, "weapons/swing2.wav", 0.9, ATTN_NORM);  break;
				case 3: EMIT_SOUND(ENT(m_pPlayer->pev), CHAN_WEAPON, "weapons/swing3.wav", 0.9, ATTN_NORM);  break;
			}	
			SendWeaponAnim( COUTEAU_TIR1, 0, TeamNumberx() );
		}
	}
	else
	{
		/*switch( ((m_iSwing++) % 2) + 1 )
		{
		case 0:
			SendWeaponAnim( Coujaf_ATTACK1HIT, 0, TeamNumberx() ); break;
		case 1:
			SendWeaponAnim( Coujaf_ATTACK2HIT, 0, TeamNumberx() ); break;
		case 2:
			SendWeaponAnim( Coujaf_ATTACK3HIT, 0, TeamNumberx() ); break;
		}*/

		// player "shoot" animation
		SendWeaponAnim( COUTEAU_TIR1, 0, TeamNumberx() );
		m_pPlayer->SetAnimation( PLAYER_ATTACK1 );
		switch (RANDOM_LONG(1,3))
		{
	    case 1: EMIT_SOUND(ENT(m_pPlayer->pev), CHAN_WEAPON, "weapons/swing1.wav", 0.9, ATTN_NORM);  break;
	    case 2: EMIT_SOUND(ENT(m_pPlayer->pev), CHAN_WEAPON, "weapons/swing2.wav", 0.9, ATTN_NORM);  break;
	    case 3: EMIT_SOUND(ENT(m_pPlayer->pev), CHAN_WEAPON, "weapons/swing3.wav", 0.9, ATTN_NORM);  break;
		}
#ifndef CLIENT_DLL

		// hit
		fDidHit = TRUE;
		CBaseEntity *pEntity = CBaseEntity::Instance(tr.pHit);

		ClearMultiDamage( );

		// play thwack, smack, or dong sound
		float flVol = 1.0;
		int fHitWorld = TRUE;

		if (pEntity)
		{
		int super =0;
		if (m_pPlayer->talenttime > gpGlobals->time && m_pPlayer->pev->team == 2 && m_pPlayer->classe == 4)
			super = 70;

		if ( (m_flNextPrimaryAttack + 1 < UTIL_WeaponTimeBase() ) || g_pGameRules->IsMultiplayer() )
		{
			// first swing does full damage
			pEntity->TraceAttack(m_pPlayer->pev, gSkillData.plrDmgCoujaf+super, gpGlobals->v_forward, &tr, DMG_SLASH ); 
		}
		else
		{
			// subsequent swings do half
			pEntity->TraceAttack(m_pPlayer->pev, (gSkillData.plrDmgCoujaf / 2)+super, gpGlobals->v_forward, &tr, DMG_SLASH ); 
		}	
		ApplyMultiDamage( m_pPlayer->pev, m_pPlayer->pev );

			if ( pEntity->Classify() != CLASS_NONE && pEntity->Classify() != CLASS_MACHINE )
			{
			float fvolbar = 1;

			switch (RANDOM_LONG(1,3))
			{
			case 1: EMIT_SOUND_DYN(ENT(m_pPlayer->pev), CHAN_ITEM, "weapons/hitbody1.wav", fvolbar, ATTN_NORM, 0, 98 + RANDOM_LONG(0,3)); break;
			case 2: EMIT_SOUND_DYN(ENT(m_pPlayer->pev), CHAN_ITEM, "weapons/hitbody2.wav", fvolbar, ATTN_NORM, 0, 98 + RANDOM_LONG(0,3)); break;
			case 3: EMIT_SOUND_DYN(ENT(m_pPlayer->pev), CHAN_ITEM, "weapons/hitbody3.wav", fvolbar, ATTN_NORM, 0, 98 + RANDOM_LONG(0,3)); break;
			}				
			    m_pPlayer->m_iWeaponVolume = COUTEAU_BODYHIT_VOLUME;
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

		m_pPlayer->m_iWeaponVolume = flVol * COUTEAU_WALLHIT_VOLUME;
#endif			
        m_flNextPrimaryAttack = UTIL_WeaponTimeBase() + 0.35;		//m_flNextPrimaryAttack = UTIL_WeaponTimeBase() + 0.5;
		Smack();
		pev->nextthink = UTIL_WeaponTimeBase() + 0.35;	

		if (m_pPlayer->talenttime > gpGlobals->time && m_pPlayer->pev->team == 2 && m_pPlayer->classe == 4)
		{
			m_flNextPrimaryAttack = UTIL_WeaponTimeBase() + 0.15;		//m_flNextPrimaryAttack = UTIL_WeaponTimeBase() + 0.5;
			pev->nextthink = UTIL_WeaponTimeBase() + 0.15;	
		}
	}
	return fDidHit;
}
