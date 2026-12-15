#include "extdll.h"
#include "util.h"
#include "cbase.h"
#include "monsters.h"
#include "weapons.h"
#include "nodes.h"
#include "player.h"
#include "gamerules.h"
#include "decals.h"

enum lance_e {
	LANCE_IDLE = 0,
	LANCE_TIR1,
	LANCE_TIR2,
	LANCE_DRAW,
	LANCE_FIDGET,
	LANCE_HOLSTER,
};

#define	LANCE_BODYHIT_VOLUME 128
#define	LANCE_WALLHIT_VOLUME 512

extern int Endo_distance3d(Vector first, Vector second);
extern bool Endo_DirectLosCheck(Vector A, Vector B);
extern float Endo_takefromlarger(int first, int second);

CLanceProj  *CLanceProj::CreateLanceProj ( Vector vecOrigin, Vector vecVelocity, Vector vecAngles, CBaseEntity *pOwner, CLanceJaffa *pLauncher )
{
	CLanceProj *pLanceProj = GetClassPtr( (CLanceProj *)NULL );

	UTIL_SetOrigin( pLanceProj->pev, vecOrigin );
	pLanceProj->pev->angles = (vecAngles-vecOrigin);
	pLanceProj->Spawn();
	pLanceProj->SetTouch( &CLanceProj::ProjTouch );
	pLanceProj->m_pLauncher = pLauncher;// qui est ce qui m a tire deja?? 
	//pLanceProj->m_pLauncher->m_cActiveRockets++;// register this missile as active for the launcher
	pLanceProj->pev->owner = pOwner->edict();
	if (pOwner->IsPlayer() )
		pLanceProj->m_pOwner = (CBasePlayer *)pOwner;
	//pLanceProj->pev->gravity = 0.0;
    pLanceProj->pev->velocity = pLanceProj->pev->velocity + (vecVelocity * 1.5);
	pLanceProj->vecCorrection = vecVelocity;
	pLanceProj->pev->rendermode = kRenderTransAlpha;
	pLanceProj->pev->renderamt = 0;
	return pLanceProj;
}

CLanceProj  *CLanceProj::CreateTourrelleProj ( Vector vecOrigin, Vector vecAngles )
{
	CLanceProj *pLanceProj = GetClassPtr( (CLanceProj *)NULL );

	UTIL_SetOrigin( pLanceProj->pev, vecOrigin+vecAngles*20 );
	pLanceProj->pev->angles = vecAngles;
	
	pLanceProj->Spawn();
	pLanceProj->pev->velocity=vecAngles*250;
	pLanceProj->SetTouch( &CLanceProj::ProjTouch );

	return pLanceProj;
}


//=========================================================
//=========================================================
void CLanceProj :: Spawn( void )
{
	Precache( );

	pev->movetype = MOVETYPE_BOUNCE;
	pev->solid = SOLID_BBOX;

	SET_MODEL(ENT(pev), "models/proj.mdl");
	UTIL_SetSize(pev, Vector( 0, 0, 0), Vector(0, 0, 0));
	UTIL_SetOrigin( pev, pev->origin );

	pev->classname = MAKE_STRING("lance_proj");

	SetThink( &CLanceProj ::EffectThink );
	SetTouch( &CLanceProj ::LanceTouch );

//	pev->angles.x -= 30;
	UTIL_MakeVectors( pev->angles );
//	pev->angles.x = -(pev->angles.x + 30);

	pev->velocity = pev->angles.Normalize()*320.0;/*gpGlobals->v_forward * 125 + gpGlobals->v_up * -56;*/
	pev->gravity = 0.01;

	accel0=(pev->velocity);
	a0=(pev->velocity).Length();
	pev->nextthink = gpGlobals->time + 0.001;
	//Started = pev->origin;

	pev->dmg = gSkillData.plrDmgLanceJaffa;
}

void CLanceProj :: EffectThink( void  )
{
	pev->effects |= EF_LIGHT;
	//m_flIgniteTime = gpGlobals->time;
	pev->nextthink = gpGlobals->time + 0.1;
	//Accelere( );

	UTIL_MakeVectors( pev->v_angle );
	Vector vecSrc = pev->origin;
	Vector vecAiming = gpGlobals->v_forward;

	TraceResult tr;	
	UTIL_TraceLine ( vecSrc, vecSrc + vecAiming * 25, dont_ignore_monsters, ENT(pev), &tr );
	pev->origin = tr.vecEndPos;

	pev->nextthink = gpGlobals->time + 0.008;
}

void CLanceProj::Accelere( void )
{
	if ( (pev->velocity).Length()< 2000 )
		pev->velocity = pev->velocity + (accel0*(1000/a0));

	while ( (pev->velocity).Length()> 2000 )
        pev->velocity = pev->velocity * 0.8;

	if ( ((pev->velocity).Length() > 300) && !(trickle > 0))
	{
		trickle++;
		pev->velocity = pev->velocity - (vecCorrection * 1.5);
	}
}

//=========================================================
//=========================================================
void CLanceProj :: ProjTouch ( CBaseEntity *pOther )
{
	if (pOther==m_pOwner)
		return;

	//LanceTouch( pOther );
	TraceResult tr;
	Vector		vecSpot;// trace starts here!

	pev->enemy = pOther->edict();

	vecSpot = pev->origin - pev->velocity.Normalize() * 32;
	UTIL_TraceLine( vecSpot, vecSpot + pev->velocity.Normalize() * 64, ignore_monsters, ENT(pev), &tr );

	//impact filters      
	CBaseEntity *pObject = CBaseEntity::Instance( tr.pHit );
	
	if (pObject)
	{
		if (pObject->IsPlayer())
		{
			CBasePlayer *pPlayer = (CBasePlayer *)pObject;
			if (pPlayer)
			{
			/*	if (pPlayer->m_IsShielded) // dont explode if player is shielded
					return;*/
				pPlayer->CorpseToBurn = true;
			}
		}
	}

	Exploder( &tr, DMG_NEVERGIB );
}

void CLanceProj::Exploder( TraceResult *pTrace, int bitsDamageType )
{
	#ifndef CLIENT_DLL
	float		flRndSound;// sound randomizer

	pev->model = iStringNull;//invisible
	pev->solid = SOLID_NOT;// intangible
    pev->dmg = gSkillData.plrDmgLanceJaffa;
	pev->takedamage = DAMAGE_NO;

	// Pull out of the wall a bit
	if ( pTrace->flFraction != 1.0 )
	{
		pev->origin = pTrace->vecEndPos + (pTrace->vecPlaneNormal * (pev->dmg - 24) * 0.6);
	}

	int iContents = UTIL_PointContents ( pev->origin );

	//new expldoe sound here
	entvars_t *pevOwner;
	if ( pev->owner )
		pevOwner = VARS( pev->owner );
	else
		pevOwner = NULL;

	pev->owner = NULL; // can't traceline attack owner if this is set
	
	if ( RANDOM_FLOAT( 0 , 1 ) < 0.5 )
	{
		UTIL_DecalTrace( pTrace, DECAL_SCORCH1 );
	}
	else
	{
		UTIL_DecalTrace( pTrace, DECAL_SCORCH2 );
	}

	if ( (pev->dmg!=60) && (pev->dmg!=50) )
	{
        RadiusDamage ( pev, pevOwner, pev->dmg, CLASS_NONE, bitsDamageType );
	}
	else
	{
        RadiusDamage ( pev, pevOwner, pev->dmg, CLASS_NONE, bitsDamageType );
	}
	flRndSound = RANDOM_FLOAT( 0 , 1 );

	CBaseEntity *pEntityxbb = NULL;
	while ((pEntityxbb = UTIL_FindEntityByClassname( pEntityxbb, "corpse_control" )) != NULL)
	{
		if (Endo_distance3d(pEntityxbb->pev->origin, pev->origin) < 30 && RANDOM_LONG(0,10) > 6 && ((CCorpseController *)pEntityxbb))
			((CCorpseController *)pEntityxbb)->Burn = true;
	}

	switch ( RANDOM_LONG( 0, 2 ) )
	{
		case 0:	EMIT_SOUND(ENT(pev), CHAN_VOICE, "weapons/debris1.wav", 0.9, ATTN_NORM);	break;
		case 1:	EMIT_SOUND(ENT(pev), CHAN_VOICE, "weapons/debris2.wav", 0.9, ATTN_NORM);	break;
		case 2:	EMIT_SOUND(ENT(pev), CHAN_VOICE, "weapons/debris3.wav", 0.9, ATTN_NORM);	break;
    }
	pev->effects |= EF_NODRAW;
	pev->velocity = g_vecZero;
	pev->nextthink = gpGlobals->time + 0.3;

	UTIL_Remove(this);
	#endif
}

//=========================================================
//=========================================================
void CLanceProj :: Precache( void )
{
	PRECACHE_MODEL("models/proj.mdl");
	PRECACHE_SOUND ("weapons/rocket1.wav");
	//m_iTrail = PRECACHE_MODEL("sprites/smoke.spr");
}

LINK_ENTITY_TO_CLASS( lance_proj, CLanceProj );
LINK_ENTITY_TO_CLASS( weapon_lance, CLanceJaffa );

void CLanceJaffa::Spawn( )
{
	Precache( );
	m_iId = WEAPON_LANCE;
	SET_MODEL(ENT(pev), "models/w_lancegoa.mdl");

	m_iDefaultAmmo = LANCE_DEFAULT_GIVE;

	FallInit();// get ready to fall down.
}


void CLanceJaffa::Precache( void )
{
	PRECACHE_MODEL("models/v_lancegoa.mdl");
	PRECACHE_MODEL("models/w_lancegoa.mdl");
	PRECACHE_MODEL("models/p_lancegoa.mdl");

	PRECACHE_SOUND ("weapons/tirlancegoa.wav");
	PRECACHE_SOUND ("weapons/lancegoavide.wav");

	PRECACHE_SOUND("weapons/cbar_hit1.wav");
	PRECACHE_SOUND("weapons/cbar_hit2.wav");
	PRECACHE_SOUND("weapons/hitbody1.wav");
	PRECACHE_SOUND("weapons/hitbody2.wav");
	PRECACHE_SOUND("weapons/hitbody3.wav");
	PRECACHE_SOUND("weapons/swing1.wav");
	PRECACHE_SOUND("weapons/swing2.wav");
	PRECACHE_SOUND("weapons/swing3.wav");

	m_usLance = PRECACHE_EVENT( 1, "events/lance.sc" );
	m_usLance2 = PRECACHE_EVENT( 1, "events/lance2.sc" );
	m_iBeam = PRECACHE_MODEL( "sprites/laserbeam.spr");

	UTIL_PrecacheOther( "lance_proj" );
}

int CLanceJaffa::GetItemInfo(ItemInfo *p)
{
	p->pszName = STRING(pev->classname);
	p->pszAmmo1 = "Energie3";
	p->iMaxAmmo1 = LANCE_MAX_CARRY;
	p->pszAmmo2 = NULL;
	p->iMaxAmmo2 = -1;
	p->iMaxClip = WEAPON_NOCLIP;
	p->iSlot = 3;
	p->iPosition = 2;
	p->iFlags = 5;
	p->iId = m_iId = WEAPON_LANCE;
	p->iWeight = LANCE_WEIGHT;
	return 1;
}

BOOL CLanceJaffa::Deploy( )
{
	#ifndef CLIENT_DLL
	m_pPlayer->WeapDispSet(1);
	#endif
	return DefaultDeploy( "models/v_lancegoa.mdl", "models/p_lancegoa.mdl", LANCE_DRAW, "rpg", 0 );
}

BOOL CLanceJaffa::IsUseable( void )
{
	return TRUE;
}

void CLanceJaffa::PrimaryAttack( void )
{
	if (m_pPlayer->gatetime > gpGlobals->time)
		return;

	if (m_pPlayer->m_rgAmmo[m_iPrimaryAmmoType] <= 0)
	{
		return;
	}
		//m_pPlayer->SetAnimation( PLAYER_ATTACK1 );
	
	//PLAYBACK_EVENT( 0, m_pPlayer->edict(), m_usLance );

int flags;
#if defined( CLIENT_WEAPONS )
	flags = FEV_NOTHOST;
#else
	flags = 0;
#endif
	PLAYBACK_EVENT( flags, m_pPlayer->edict(), m_usLance );
	
	#ifndef CLIENT_DLL
    m_pPlayer->SnagInvis();
    #endif
	m_pPlayer->SetAnimation( PLAYER_ATTACK1 );

/*#ifndef CLIENT_DLL
	UTIL_MakeVectors( m_pPlayer->pev->v_angle );
	Vector vecSrc = m_pPlayer->GetGunPosition( ) + gpGlobals->v_forward * 8 + gpGlobals->v_up * -16;//+ gpGlobals->v_right * 8 + gpGlobals->v_up * -8;
		
	CLanceProj *pLanceProj = CLanceProj::CreateLanceProj( vecSrc, m_pPlayer->pev->v_angle, m_pPlayer, this );
	
	UTIL_TraceLine ( vecSrc, vecSrc + vecAiming * 8192, dont_ignore_monsters, ENT(m_pPlayer->pev), &tr );
		
	UTIL_SetOrigin( m_pSpot->pev, tr.vecEndPos );


	UTIL_MakeVectors( m_pPlayer->pev->v_angle );
	//pLanceProj->pev->velocity = ((pLanceProj->pev->velocity ) + gpGlobals->v_forward * DotProduct( m_pPlayer->pev->velocity, gpGlobals->v_forward ))*2 + gpGlobals->v_up * -210 ;
	//pLanceProj->pev->velocity = (pLanceProj->pev->velocity + gpGlobals->v_up * -112 ) * 6 ;
#endif*/


#ifndef CLIENT_DLL
	UTIL_MakeVectors( m_pPlayer->pev->v_angle );
	Vector vecSrc = m_pPlayer->GetGunPosition( );
	Vector vecAiming = gpGlobals->v_forward;

	TraceResult tr;
	UTIL_TraceLine ( vecSrc, vecSrc + vecAiming * 8192, dont_ignore_monsters, ENT(m_pPlayer->pev), &tr );

	CLanceProj *pExy = CLanceProj::CreateLanceProj( vecSrc+vecAiming*20, m_pPlayer->pev->velocity, tr.vecEndPos, m_pPlayer, this );
	pExy->pev->v_angle = m_pPlayer->pev->v_angle;

			for (int mop = 1; mop < 3; mop++)
			{
			MESSAGE_BEGIN( MSG_BROADCAST, SVC_TEMPENTITY );
			WRITE_BYTE( TE_BEAMFOLLOW );
			WRITE_SHORT(pExy->entindex());	// entity
			WRITE_SHORT(m_iBeam );	// model
			WRITE_BYTE( 1 ); // life
			WRITE_BYTE( 5 );  // width
			WRITE_BYTE( 230 );   // r, g, b
			WRITE_BYTE( 115 );   // r, g, b
			WRITE_BYTE( 0 );   // r, g, b
			WRITE_BYTE( 255 );	// brightness
			MESSAGE_END(); 
			}
#endif

	/*m_flNextPrimaryAttack = UTIL_WeaponTimeBase() + 1.0;
	m_flTimeWeaponIdle = UTIL_WeaponTimeBase() + UTIL_SharedRandomFloat( m_pPlayer->random_seed, 10, 15 );
	m_pPlayer->m_rgAmmo[m_iPrimaryAmmoType]--;
	m_flRechargeTime = gpGlobals->time + 1.2;*/
	
	m_flNextPrimaryAttack = UTIL_WeaponTimeBase() + 0.6;
	m_flTimeWeaponIdle = UTIL_WeaponTimeBase() + UTIL_SharedRandomFloat( m_pPlayer->random_seed, 7, 10 );
	m_pPlayer->m_rgAmmo[m_iPrimaryAmmoType]--;
	m_flRechargeTime = gpGlobals->time + 0.8;
}

void CLanceJaffa::SecondaryAttack( void )
{
	if (m_pPlayer->gatetime > gpGlobals->time)
		return;

	if (! Swing( 1 ) && m_flNextSecondaryAttack < UTIL_WeaponTimeBase())
	{
		SwingAgain();
		pev->nextthink = gpGlobals->time + 0.1;
	    #ifndef CLIENT_DLL
        m_pPlayer->SnagInvis();
        #endif
	}
}

void CLanceJaffa::Reload( void )
{
	if (m_pPlayer->m_rgAmmo[m_iPrimaryAmmoType] >= LANCE_MAX_CARRY)
		return;

	while (m_pPlayer->m_rgAmmo[m_iPrimaryAmmoType] < LANCE_MAX_CARRY && m_flRechargeTime < gpGlobals->time)
	{
		m_pPlayer->m_rgAmmo[m_iPrimaryAmmoType]++;
		m_flRechargeTime += 2.0;
	}
}

void CLanceJaffa::WeaponIdle( void )
{
	Reload( );
	ResetEmptySound( );
	if ( m_flTimeWeaponIdle > UTIL_WeaponTimeBase() )
		return;

	int iAnim;
	float flRand = UTIL_SharedRandomFloat( m_pPlayer->random_seed, 0, 1 );
	if (flRand <= 0.75)
	{
		iAnim = LANCE_IDLE;
		m_flTimeWeaponIdle = UTIL_WeaponTimeBase() + UTIL_SharedRandomFloat( m_pPlayer->random_seed, 10, 15 );// how long till we do this again.
	}
	else 
	{
		iAnim = LANCE_FIDGET;
		m_flTimeWeaponIdle = UTIL_WeaponTimeBase() + 75.0 / 30.0;
	}
	SendWeaponAnim( iAnim );

}

void CLanceJaffa::Holster( int skiplocal )
{
	m_pPlayer->m_flNextAttack = UTIL_WeaponTimeBase() + 0.5;
	if ( m_pPlayer->m_rgAmmo[m_iPrimaryAmmoType] == 0)
		m_pPlayer->m_rgAmmo[m_iPrimaryAmmoType]++;
	SendWeaponAnim( LANCE_HOLSTER );
}

void CLanceJaffa::Smack( )
{
	//DecalGunshot( &m_trHit, BULLET_PLAYER_COUJAF );
}


void CLanceJaffa::SwingAgain( void )
{
	Swing( 0 );
}


int CLanceJaffa::Swing( int fFirst )
{
	int fDidHit = FALSE;

	TraceResult tr;

	UTIL_MakeVectors (m_pPlayer->pev->v_angle);
	Vector vecSrc	= m_pPlayer->GetGunPosition( );
	Vector vecEnd	= vecSrc + gpGlobals->v_forward * 32;

	UTIL_TraceLine( vecSrc, vecEnd, dont_ignore_monsters, ENT( m_pPlayer->pev ), &tr );

	m_pPlayer->SetAnimation( PLAYER_ATTACK2 );
	SendWeaponAnim( LANCE_TIR2 );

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

	PLAYBACK_EVENT_FULL( FEV_NOTHOST, m_pPlayer->edict(), m_usLance2, 
	0.0, (float *)&g_vecZero, (float *)&g_vecZero, 0, 0, 0,
	0.0, 0, 0.0 );

	if ( tr.flFraction >= 1.0 )
	{
		if (fFirst)
		{
			// miss
			m_flNextSecondaryAttack = UTIL_WeaponTimeBase() + 0.5;
			
			// player "shoot" animation
			//m_pPlayer->SetAnimation( PLAYER_ATTACK1 );
		}
	}
	else
	{
		/*switch( ((m_iSwing++) % 2) + 1 )
		{
		case 0:
			SendWeaponAnim( Coujaf_ATTACK1HIT ); break;
		case 1:
			SendWeaponAnim( Coujaf_ATTACK2HIT ); break;
		case 2:
			SendWeaponAnim( Coujaf_ATTACK3HIT ); break;
		}*/

		// player "shoot" animation
		
#ifndef CLIENT_DLL

		// hit
		fDidHit = TRUE;
		CBaseEntity *pEntity = CBaseEntity::Instance(tr.pHit);

		ClearMultiDamage( );
		int morepain=0;
		if (m_pPlayer->talenttime > gpGlobals->time && m_pPlayer->pev->team == 2 && m_pPlayer->classe == 4)
			morepain = 70;

		if ( (m_flNextSecondaryAttack + 1 < UTIL_WeaponTimeBase() ) || g_pGameRules->IsMultiplayer() )
		{
			// first swing does full damage
			pEntity->TraceAttack(m_pPlayer->pev, gSkillData.plrDmgLance2+morepain, gpGlobals->v_forward, &tr, DMG_CLUB ); 
		}
		else
		{
			// subsequent swings do half
			pEntity->TraceAttack(m_pPlayer->pev, (gSkillData.plrDmgLance2 / 2)+morepain, gpGlobals->v_forward, &tr, DMG_CLUB ); 
		}	
		ApplyMultiDamage( m_pPlayer->pev, m_pPlayer->pev );

		// play thwack, smack, or dong sound
		float flVol = 1.0;
		int fHitWorld = TRUE;

		if (pEntity)
		{
			if ( pEntity->Classify() != CLASS_NONE && pEntity->Classify() != CLASS_MACHINE )
			{
				// play thwack or smack sound
				switch( RANDOM_LONG(0,2) )
				{
				case 0:
					EMIT_SOUND(ENT(m_pPlayer->pev), CHAN_ITEM, "weapons/hitbody1.wav", 1, ATTN_NORM); break;
				case 1:
					EMIT_SOUND(ENT(m_pPlayer->pev), CHAN_ITEM, "weapons/hitbody2.wav", 1, ATTN_NORM); break;
				case 2:
					EMIT_SOUND(ENT(m_pPlayer->pev), CHAN_ITEM, "weapons/hitbody3.wav", 1, ATTN_NORM); break;
				}
				//EMIT_SOUND(ENT(m_pPlayer->pev), CHAN_ITEM, "weapons/coujafcorps.wav", 1, ATTN_NORM);
				m_pPlayer->m_iWeaponVolume = LANCE_BODYHIT_VOLUME;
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

		m_pPlayer->m_iWeaponVolume = flVol * LANCE_WALLHIT_VOLUME;
#endif
		m_flNextSecondaryAttack = UTIL_WeaponTimeBase() + 0.25;

		if (m_pPlayer->talenttime > gpGlobals->time && m_pPlayer->pev->team == 2 && m_pPlayer->classe == 4)
			m_flNextSecondaryAttack = UTIL_WeaponTimeBase() + 0.15;		//m_flNextPrimaryAttack = UTIL_WeaponTimeBase() + 0.5;
		
		Smack();
		pev->nextthink = UTIL_WeaponTimeBase() + 0.2;

		
	}
	return fDidHit;
}

