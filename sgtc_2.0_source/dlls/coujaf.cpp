#include "extdll.h"
#include "util.h"
#include "cbase.h"
#include "monsters.h"
#include "weapons.h"
#include "nodes.h"
#include "player.h"
#include "gamerules.h"

#define	COUJAF_BODYHIT_VOLUME 128
#define	COUJAF_WALLHIT_VOLUME 512

LINK_ENTITY_TO_CLASS( weapon_coujaf, CCoujaf );

enum coujaf_e {
	COUJAF_IDLE = 0,
	COUJAF_TIR1,
	COUJAF_DRAW,
};

void CCoujaf::Spawn( )
{
	Precache( );
	m_iId = WEAPON_COUJAF;
	SET_MODEL(ENT(pev), "models/w_coujaf.mdl");
	m_iClip = -1;

	FallInit();// get ready to fall down.
}


void CCoujaf::Precache( void )
{
	PRECACHE_SOUND("weapons/nightstrike.wav");
	PRECACHE_MODEL("models/v_coujaf.mdl");
	PRECACHE_MODEL("models/w_coujaf.mdl");
	PRECACHE_MODEL("models/p_coujaf.mdl");
	PRECACHE_SOUND("weapons/coujafcorps.wav");
	PRECACHE_SOUND("weapons/hitbody1.wav");
	PRECACHE_SOUND("weapons/hitbody2.wav");
	PRECACHE_SOUND("weapons/hitbody3.wav");
	PRECACHE_SOUND("weapons/swing1.wav");
	PRECACHE_SOUND("weapons/swing2.wav");
	PRECACHE_SOUND("weapons/swing3.wav");
	m_iSpriteTexture = PRECACHE_MODEL( "sprites/shockwave.spr" );
	m_usCoujaf = PRECACHE_EVENT ( 1, "events/coujaf.sc" );
}

int CCoujaf::GetItemInfo(ItemInfo *p)
{
	p->pszName = STRING(pev->classname);
	p->pszAmmo1 = NULL;
	p->iMaxAmmo1 = -1;
	p->pszAmmo2 = NULL;
	p->iMaxAmmo2 = -1;
	p->iMaxClip = WEAPON_NOCLIP;
	p->iSlot = 0;
	p->iPosition = 0;
	p->iId = WEAPON_COUJAF;
	p->iWeight = COUJAF_WEIGHT;
	return 1;
}

BOOL CCoujaf::Deploy( )
{
	//coujaf
	#ifndef CLIENT_DLL
	m_pPlayer->WeapDispSet(2);
	#endif
	return DefaultDeploy( "models/v_coujaf.mdl", "models/p_coujaf.mdl", COUJAF_DRAW, "crowbar", 0, TeamNumberx() );
}

void CCoujaf::Holster( int skiplocal /* = 0 */ )
{
	//m_pPlayer->m_flNextAttack = UTIL_WeaponTimeBase() + 0.5;
	SendWeaponAnim( COUJAF_IDLE, 0, TeamNumberx() );
}


void FindHullIntersection( const Vector &vecSrc, TraceResult &tr, float *mins, float *maxs, edict_t *pEntity )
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


void CCoujaf::PrimaryAttack()
{
	if (m_pPlayer->IsObserver())
		return;

	if (m_pPlayer->special && m_pPlayer->inverter)
	{
        #ifndef CLIENT_DLL
        if (pCarry)
		{
			pCarry = NULL;
			pev->nextthink = gpGlobals->time + 0.5;
		    m_flNextPrimaryAttack = UTIL_WeaponTimeBase() + 0.5;
			return;
		}

		UTIL_MakeVectors( pev->angles );
		Vector vecSrc = m_pPlayer->GetGunPosition( );
		Vector vecAiming = gpGlobals->v_forward;

		TraceResult tr;
		UTIL_TraceLine ( vecSrc, vecSrc + vecAiming * 8192, dont_ignore_monsters, ENT(m_pPlayer->pev), &tr );
		CBaseEntity *pObject = CBaseEntity::Instance( tr.pHit );

        if (pObject && pObject->IsPlayer())
		{
			CBasePlayer *pObjectPlr;
			if (pObject->pev->team != m_pPlayer->pev->team)
				pCarry = (CBasePlayer *)pObject;
	        else if (pObject->pev->maxspeed != 1000)
			{
			pObjectPlr = (CBasePlayer *)pObject;
			pObjectPlr->stamina = 100;
			pObjectPlr->UpdateStamina();
			pObjectPlr->maxarmor = pObjectPlr->pev->armorvalue = 100;
            pObjectPlr->pev->maxspeed = 1000;
			pObjectPlr->pev->health = 100;
		    pObjectPlr->pev->rendermode = kRenderTransAdd;
	        pObjectPlr->pev->renderamt  = 100;
			pObjectPlr->pev->rendercolor.x = 255;
			pObjectPlr->pev->rendercolor.y = 0;
			pObjectPlr->pev->rendercolor.z = 0;
			pObjectPlr->colorglow = Vector(255, 255, 255);
			pObjectPlr->pev->takedamage = DAMAGE_NO;

	   MESSAGE_BEGIN( MSG_PAS, SVC_TEMPENTITY, tr.vecEndPos );
	   WRITE_BYTE( TE_BEAMCYLINDER );
	   WRITE_COORD( pObjectPlr->pev->origin.x);
	   WRITE_COORD( pObjectPlr->pev->origin.y);
	   WRITE_COORD( pObjectPlr->pev->origin.z - 15);
       WRITE_COORD( pObjectPlr->pev->origin.x);
	   WRITE_COORD( pObjectPlr->pev->origin.y);
	   WRITE_COORD( pObjectPlr->pev->origin.z + 15 + ( 100 / 2 ) / .2);
	   WRITE_SHORT( m_iSpriteTexture );
	   WRITE_BYTE( 0 ); // startframe
	   WRITE_BYTE( 0 ); // framerate
	   WRITE_BYTE( 5 ); // life
	   WRITE_BYTE( 100 ); // width
	   WRITE_BYTE( 10 ); // noise
       WRITE_BYTE( 255 ); //r
	   WRITE_BYTE( 0 ); //g
	   WRITE_BYTE( 0 ); //b
	   WRITE_BYTE( 200 ); //brightness
	   WRITE_BYTE( 0 ); // speed
	   MESSAGE_END();
			}

		}
        #endif
		pev->nextthink = gpGlobals->time + 0.3;
		m_flNextPrimaryAttack = UTIL_WeaponTimeBase() +0.3;
	}
	else if (!Swing( 1 ) && m_flNextPrimaryAttack < UTIL_WeaponTimeBase())
	{
		SwingAgain();
		pev->nextthink = gpGlobals->time + 0.1;
	}
	
}
/*
void CCoujaf::SecondaryAttack()
{
	if (m_pPlayer->special && m_pPlayer->inverter)
	{
        #ifndef CLIENT_DLL
        if (pCarry && pCarry->IsAlive())
		{
			CBaseEntity *pEnt = CBaseEntity::Create( "monster_mine", pCarry->pev->origin, Vector(0,0,0), m_pPlayer->edict() );
			pCarry = NULL;
			pev->nextthink = gpGlobals->time + 0.5;
		    m_flNextPrimaryAttack = UTIL_WeaponTimeBase() + 0.5;
			return;
		}
		#endif
	}
	pev->nextthink = gpGlobals->time + 0.5;
	m_flNextPrimaryAttack = UTIL_WeaponTimeBase() + 0.5;
}
*/
void CCoujaf::Smack( )
{
	//DecalGunshot( &m_trHit, BULLET_PLAYER_COUJAF );
}

void CCoujaf::SwingAgain( void )
{
	Swing( 0 );
}


int CCoujaf::Swing( int fFirst )
{
	int fDidHit = FALSE;

	if (SpecialSettings[3] == 1 && !m_pPlayer->IsInvis)
		SpecialSettings[3] = 0;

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

	PLAYBACK_EVENT_FULL( FEV_NOTHOST, m_pPlayer->edict(), m_usCoujaf, 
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
		SendWeaponAnim( COUJAF_TIR1, 0, TeamNumberx() );
		m_pPlayer->SetAnimation( PLAYER_ATTACK1 );
		
#ifndef CLIENT_DLL

		// hit
		fDidHit = TRUE;
		CBaseEntity *pEntity = CBaseEntity::Instance(tr.pHit);

		ClearMultiDamage( );

		if (SpecialSettings[3] == 1 && pEntity && pEntity->IsAlive() && pEntity->pev->team != m_pPlayer->pev->team)
		{
			SendWeaponAnim( COUJAF_TIR1, 0, TeamNumberx() );
			EMIT_SOUND(ENT(m_pPlayer->pev), CHAN_ITEM, "weapons/nightstrike.wav",0.8 ,ATTN_NORM);
			pEntity->pev->effects = EF_NODRAW;
			m_flNextPrimaryAttack = UTIL_WeaponTimeBase() + 0.5;
			pEntity->TraceAttack(m_pPlayer->pev, gSkillData.plrDmgCoujaf + 1000, gpGlobals->v_forward, &tr, DMG_SLASH ); 
		}
		SpecialSettings[3] = 0;

		if ( (m_flNextPrimaryAttack + 1 < UTIL_WeaponTimeBase() ) || g_pGameRules->IsMultiplayer() )
		{
			// first swing does full damage
			pEntity->TraceAttack(m_pPlayer->pev, gSkillData.plrDmgCoujaf, gpGlobals->v_forward, &tr, DMG_SLASH ); 
		}
		else
		{
			// subsequent swings do half
			pEntity->TraceAttack(m_pPlayer->pev, gSkillData.plrDmgCoujaf / 2, gpGlobals->v_forward, &tr, DMG_SLASH ); 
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

			if (SpecialSettings[3] != 1)
			switch (RANDOM_LONG(1,3))
			{
			case 1: EMIT_SOUND_DYN(ENT(m_pPlayer->pev), CHAN_ITEM, "weapons/hitbody1.wav", fvolbar, ATTN_NORM, 0, 98 + RANDOM_LONG(0,3)); break;
			case 2: EMIT_SOUND_DYN(ENT(m_pPlayer->pev), CHAN_ITEM, "weapons/hitbody2.wav", fvolbar, ATTN_NORM, 0, 98 + RANDOM_LONG(0,3)); break;
			case 3: EMIT_SOUND_DYN(ENT(m_pPlayer->pev), CHAN_ITEM, "weapons/hitbody3.wav", fvolbar, ATTN_NORM, 0, 98 + RANDOM_LONG(0,3)); break;
			}				
			    m_pPlayer->m_iWeaponVolume = COUJAF_BODYHIT_VOLUME;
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

			if (SpecialSettings[3] != 1)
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

		m_pPlayer->m_iWeaponVolume = flVol * COUJAF_WALLHIT_VOLUME;
#endif
        m_flNextPrimaryAttack = UTIL_WeaponTimeBase() + 0.28;		//m_flNextPrimaryAttack = UTIL_WeaponTimeBase() + 0.5;
		
		Smack();
		pev->nextthink = UTIL_WeaponTimeBase() + 0.28;

		
	}
	return fDidHit;
}

void CCoujaf::WeaponIdle( void )
{
	if (m_flNextPrimaryAttack > UTIL_WeaponTimeBase())
		return;

	if (SpecialSettings[3] == 1 && !m_pPlayer->IsInvis)
		SpecialSettings[3] = 0;
	if (SpecialSettings[3] == 1)
	{
		if (!Swing( 1 ))
		{
			SwingAgain();
			pev->nextthink = gpGlobals->time + 0.1;
		}
	}

	#ifndef CLIENT_DLL
	if (pCarry && !pCarry->IsAlive())
        pCarry = NULL;
	if (pCarry != NULL)
	{
			UTIL_MakeVectors( pev->angles );
			Vector vecSrc = m_pPlayer->GetGunPosition( );
			Vector vecAiming = gpGlobals->v_forward;

			TraceResult tr;
			UTIL_TraceLine ( vecSrc, vecSrc + vecAiming * 8192, dont_ignore_monsters, ENT(m_pPlayer->pev), &tr );

			pCarry->stamina = 0;
			pCarry->UpdateStamina();
			pCarry->SnagInvis();
			pCarry->pev->armorvalue = 0;
 		    TraceResult trl;
		    UTIL_TraceLine( vecSrc, vecSrc + vecAiming * 120, ignore_monsters, ENT(m_pPlayer->pev), &trl );
            pCarry->pev->origin = trl.vecEndPos;
			pCarry->pev->maxspeed = 0;
			pCarry->pev->velocity = Vector(0,0,0);
	}
    #endif
	SendWeaponAnim( COUJAF_IDLE, 0, TeamNumberx() );
	pev->nextthink = UTIL_WeaponTimeBase() + 0.15;
}

