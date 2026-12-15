//Stargate TC

#include "extdll.h"
#include "util.h"
#include "cbase.h"
#include "monsters.h"
#include "weapons.h"
#include "nodes.h"
#include "player.h"
	/*
#ifdef CLIENT_DLL
#include "r_efx.h"
#include "event_api.h"
#include "event_args.h"
#endif*/

extern int Endo_distance3d(Vector first, Vector second);
#ifndef CLIENT_DLL
extern cvar_t oldzat;
#endif

enum zat_e {
	ZAT_IDLE = 0,
	ZAT_TIR1,
	ZAT_DRAW,
	ZAT_HOLSTER,
	ZAT_FIDGET,
};

//#ifndef CLIENT_DLL
class CZatProj : public CGrenade
{
public:
	void Spawn( void );
	void Precache( void );
	void EXPORT Think( void );
	void EXPORT ProjTouch( CBaseEntity *pOther );
	static CZatProj *CreateZatProj ( Vector vecOrigin, Vector vecAngles, CBaseEntity *pOwner, CZat *pLauncher );
	
	int m_iBeam, m_iBeam2;
	CZat *m_pLauncher;
	CBasePlayer	*m_pOwner;
	float waittime, reflaptime, NoCalTime;
	int m_iSpt;
	bool NullPoint;
	Vector InitSpot;
};
LINK_ENTITY_TO_CLASS( zat_proj, CZatProj );

CZatProj  *CZatProj::CreateZatProj ( Vector vecOrigin, Vector vecAngles, CBaseEntity *pOwner, CZat *pLauncher )
{
	CZatProj *pZatProj = GetClassPtr( (CZatProj *)NULL );

	UTIL_SetOrigin( pZatProj->pev, vecOrigin );

	pZatProj->InitSpot = vecOrigin;
	pZatProj->pev->angles = (vecAngles-vecOrigin);
	pZatProj->Spawn();
	pZatProj->SetTouch( &CZatProj::ProjTouch );
	pZatProj->m_pLauncher = pLauncher;
	pZatProj->pev->owner = pOwner->edict();
	if (pOwner->IsPlayer() )
		pZatProj->m_pOwner = (CBasePlayer *)pOwner;

	return pZatProj;
}

void CZatProj :: Spawn( void )
{
	Precache( );

	pev->movetype = MOVETYPE_BOUNCE;
	pev->solid = SOLID_BBOX;

	SET_MODEL(ENT(pev), "models/w_projreetou.mdl");
	UTIL_SetSize(pev, Vector( 0, 0, 0), Vector(0, 0, 0));
	UTIL_SetOrigin( pev, pev->origin );

	pev->classname = MAKE_STRING("zat_proj");

	SetThink( &CZatProj::Think );
	SetTouch( &CZatProj::ProjTouch );

	UTIL_MakeVectors( pev->angles );

	pev->velocity = pev->angles.Normalize() * 2000.0;
	pev->gravity = 0.01;

	pev->nextthink = gpGlobals->time + 0.008;
	pev->dmg = 0;

	pev->rendermode = kRenderTransAlpha;
	pev->renderamt = 0;

/*	#ifdef CLIENT_DLL
	dl = gEngfuncs.pEfxAPI->CL_AllocDlight(0);
	VectorCopy (pev->origin, dl->origin);
	dl->radius = 150;
	dl->color.r = 0; dl->color.g = 138; dl->color.b = 179;
	dl->die = gEngfuncs.GetClientTime() + 10.0;
	#endif*/
}

void CZatProj :: Think( void )
{
	/*#ifdef CLIENT_DLL
	if (!waittime)
		VectorCopy (pev->origin, dl->origin);
	#endif*/

	if (!waittime)
	{
	UTIL_MakeVectors( pev->v_angle );
	Vector vecSrc = pev->origin;
	Vector vecAiming = gpGlobals->v_forward;

	TraceResult tr;
	UTIL_TraceLine ( vecSrc, vecSrc + vecAiming * (80 + (NullPoint * 8000)), dont_ignore_monsters, ENT(pev), &tr );
	pev->origin = tr.vecEndPos;
	}

	pev->nextthink = gpGlobals->time + 0.008;
}

void CZatProj :: ProjTouch( CBaseEntity *pOther )
{
	if (!pOther)
		return;

	if (pOther->pev->classname == MAKE_STRING("zat_proj"))
		return;

	if (pOther==m_pOwner)
		return;

	if (!pOther->IsAlive() && !pOther->IsPlayer() && (SpecialSettings[9] == 1 || NoCalTime > gpGlobals->time))
	{
		SpecialSettings[9] = 0;
		NoCalTime = gpGlobals->time + 0.0;
		return;
	}

	if (!waittime)
	{
		pev->velocity = Vector(0,0,0);
		#ifndef CLIENT_DLL
		//zateffectshere
		CBaseEntity *pObject = NULL;
		pObject = UTIL_FindEntityInSphere( pObject, pev->origin, 20 );

	    //RadiusDamage( pev->origin, pObject->pev, m_pOwner->pev, 3, CLASS_NONE, DMG_BURN );
     	
		if (pOther->IsPlayer() && pOther->IsAlive())
			((CBasePlayer *)pOther)->Zat(m_pOwner->pev);

		//burn corpse
        CBaseEntity *pEntityxbb = NULL;
		while ((pEntityxbb = UTIL_FindEntityByClassname( pEntityxbb, "corpse_control" )) != NULL)
		{
			if (Endo_distance3d(pEntityxbb->pev->origin, pev->origin) < 40 && ((CCorpseController *)pEntityxbb))
				((CCorpseController *)pEntityxbb)->Zatted = true;
		}
		pEntityxbb = NULL;
		while ((pEntityxbb = UTIL_FindEntityByClassname( pEntityxbb, "monster_tac" )) != NULL)
		{
			if (Endo_distance3d(pEntityxbb->pev->origin, pev->origin) < 25 && pEntityxbb->pev->team != m_pOwner->pev->team)
		        UTIL_Remove( pEntityxbb );
		}
		pEntityxbb = NULL;
		while ((pEntityxbb = UTIL_FindEntityByClassname( pEntityxbb, "monster_mine" )) != NULL)
		{
			if (Endo_distance3d(pEntityxbb->pev->origin, pev->origin) < 25 && pEntityxbb->pev->team != m_pOwner->pev->team)
		        UTIL_Remove( pEntityxbb );
		}
		pEntityxbb = NULL;
		while ((pEntityxbb = UTIL_FindEntityByClassname( pEntityxbb, "monster_satchel" )) != NULL)
		{
			if (Endo_distance3d(pEntityxbb->pev->origin, pev->origin) < 25 && pEntityxbb->pev->team != m_pOwner->pev->team && pEntityxbb->pev->takedamage != DAMAGE_NO)
		        UTIL_Remove( pEntityxbb );
		}
        //
	/*	if (!pObject)
		{*/
		CSprite *pSpr = CSprite::SpriteCreate( "sprites/zatimpact.spr", pev->origin, TRUE );
        pSpr->AnimateAndDie( 15 );
        pSpr->SetTransparency(kRenderGlow, ZAT_COLOR_R, ZAT_COLOR_G, ZAT_COLOR_B, 255, kRenderFxNoDissipation);
		
		EMIT_SOUND_DYN( ENT(pSpr->pev), CHAN_BODY, "weapons/zatimpact.wav", 0.7, ATTN_NORM, 0, 100 + RANDOM_LONG(-5,5) );

		MESSAGE_BEGIN( MSG_PVS, SVC_TEMPENTITY, pev->origin);  //light effect on fire
		WRITE_BYTE(TE_DLIGHT);
		WRITE_COORD(pev->origin.x);	// X
		WRITE_COORD(pev->origin.y);	// Y
		WRITE_COORD(pev->origin.z);	// Z
		WRITE_BYTE( 10 );		// radius * 0.1
		WRITE_BYTE( ZAT_COLOR_R );   // r, g, b
		WRITE_BYTE( ZAT_COLOR_G );   // r, g, b
		WRITE_BYTE( ZAT_COLOR_B );   // r, g, b
		WRITE_BYTE( 12 );		// time * 10
		WRITE_BYTE( 0 );		// decay * 0.1
	    MESSAGE_END( );

		if (NullPoint)
		{
			for (int mop = 1; mop < 5; mop++)
			{
	            MESSAGE_BEGIN( MSG_BROADCAST, SVC_TEMPENTITY );  //beam effect on fire
		        WRITE_BYTE( TE_BEAMPOINTS );
		        WRITE_COORD(pev->origin.x);
		        WRITE_COORD(pev->origin.y);
		        WRITE_COORD(pev->origin.z);
		        WRITE_COORD(InitSpot.x);
		        WRITE_COORD(InitSpot.y);
		        WRITE_COORD(InitSpot.z);
				WRITE_SHORT(m_iBeam );
		        WRITE_BYTE( 10 ); // framerate
		        WRITE_BYTE( 10 ); // framerate
		        WRITE_BYTE( 1 ); // life
				WRITE_BYTE( 50 );  // width
		        WRITE_BYTE( 0 );   // noise
		        WRITE_BYTE( ZAT_COLOR_R );   // r, g, b
		        WRITE_BYTE( ZAT_COLOR_G );   // r, g, b
		        WRITE_BYTE( ZAT_COLOR_B );   // r, g, b
		        WRITE_BYTE( 255);	// brightness
		        WRITE_BYTE( 0 );		// speed
	            MESSAGE_END();
			}
		}

		//}
	//	#else
	//	dl->die = gEngfuncs.GetClientTime() + 0.001; //kill dynamic light source
		#endif
		waittime = gpGlobals->time + 0.5;
	}
	if (waittime && waittime < gpGlobals->time)
		UTIL_Remove( this );
}

void CZatProj :: Precache( void )
{
	PRECACHE_MODEL("models/w_projreetou.mdl");
	m_iBeam = PRECACHE_MODEL( "sprites/zatwave.spr");
	m_iSpt = PRECACHE_MODEL( "sprites/gammawave.spr");
}

//#endif

LINK_ENTITY_TO_CLASS( weapon_zat, CZat );

BOOL CZat::IsUseable( void )
{
		return TRUE;
}

void CZat::Spawn( )
{
	//pev->classname = MAKE_STRING("weapon_zat"); // hack to allow for old names
	Precache( );
	m_iId = WEAPON_ZAT;
	SET_MODEL(ENT(pev), "models/w_zat.mdl");

	m_iDefaultAmmo = ZAT_DEFAULT_GIVE;

	FallInit();// get ready to fall down.
}


void CZat::Precache( void )
{
	PRECACHE_MODEL("models/v_zat.mdl");
	PRECACHE_MODEL("models/w_zat.mdl");
	PRECACHE_MODEL("models/p_zat.mdl");

	PRECACHE_SOUND ("weapons/zatvide.wav");
	//PRECACHE_SOUND ("weapons/zatmad.wav");
	PRECACHE_SOUND ("weapons/zatimpact.wav");

	PRECACHE_MODEL("sprites/zatimpact.spr");
	PRECACHE_MODEL("sprites/zatwave.spr");

//	UTIL_PrecacheOther( "impact_sprite" );

	m_iBeam = PRECACHE_MODEL( "sprites/zatwave.spr");

	m_usZata = PRECACHE_EVENT( 1, "events/zata.sc" );
	m_usZatb = PRECACHE_EVENT( 1, "events/zatb.sc" );
}

int CZat::GetItemInfo(ItemInfo *p)
{
	p->pszName = STRING(pev->classname);
	p->pszAmmo1 = "Energie2";
	p->iMaxAmmo1 = ZAT_MAX_CARRY;
	p->pszAmmo2 = NULL;
	p->iMaxAmmo2 = -1;
	p->iMaxClip = WEAPON_NOCLIP;
	p->iSlot = 1;
	p->iPosition = 2;
	p->iFlags = 5;
	p->iId = m_iId = WEAPON_ZAT;
	p->iWeight = ZAT_WEIGHT;
	return 1;
}

BOOL CZat::Deploy( )
{
	//onehanded
	#ifndef CLIENT_DLL
	m_pPlayer->WeapDispSet(1);
	#endif
    m_pPlayer->ammomode = 1;
	m_pPlayer->maxammo = ZAT_MAX_CARRY;
	return DefaultDeploy( "models/v_zat.mdl", "models/p_zat.mdl", ZAT_DRAW, "onehanded", 0, TeamNumberx() );
}

void CZat::PrimaryAttack( void )
{
	if (m_pPlayer->gatetime > gpGlobals->time)
		return;

	if (m_flNextPrimaryAttack > UTIL_WeaponTimeBase())
		return;

	#ifndef CLIENT_DLL
	if (m_pPlayer->pev->team == 2 && m_pPlayer->classe == 2 && m_pPlayer->talentcount == 1)
	{
		RetireWeapon();
		m_pPlayer->m_rgAmmo[m_iPrimaryAmmoType] = 0;
		m_pPlayer->pev->weapons &= ~(1<<WEAPON_ZAT);
		SetThink( &CBasePlayerItem::DestroyItem );
		pev->nextthink = gpGlobals->time + 0.1;
		m_pPlayer->talentcount = 2;
	}
	#endif


	if (m_pPlayer->inverter)
	{
		#ifndef CLIENT_DLL
		for (int lop = 0; lop < 20; lop++)
		{
			Vector dplace = m_pPlayer->pev->origin;
			dplace.z += 100 + (20 * lop);
	        CBaseEntity *pSqueak = CBaseEntity::Create( "monster_larve", dplace, m_pPlayer->pev->v_angle, m_pPlayer->edict() );
	    	pSqueak->pev->velocity.z = 300;
	        pSqueak->pev->velocity.y = RANDOM_LONG(0,300);
	        pSqueak->pev->velocity.z = RANDOM_LONG(0,300);
		}
		#endif
	    m_flRechargeTime = gpGlobals->time + 0.8;
	    m_flNextPrimaryAttack = UTIL_WeaponTimeBase() + 0.5;
	    m_flTimeWeaponIdle = UTIL_WeaponTimeBase() + UTIL_SharedRandomFloat( m_pPlayer->random_seed, 10, 15 );
		return;
	}
	//CBaseEntity *pNew = CBaseEntity::Create( "monster_implanted", pev->origin, pev->v_angle );

	if (m_pPlayer->m_rgAmmo[m_iPrimaryAmmoType] < 5)
	{
		m_pPlayer->m_iWeaponVolume = QUIET_GUN_VOLUME;
		EMIT_SOUND(ENT(m_pPlayer->pev), CHAN_WEAPON, "weapons/zatvide.wav", 0.8, ATTN_NORM);
		m_flNextPrimaryAttack = UTIL_WeaponTimeBase() + 0.5;
		return;
	}
    Vector AimSet=m_pPlayer->pev->v_angle;
    //int m_zatoffset = CVAR_GET_FLOAT("mp_zatoffset");
/*
	if (RANDOM_LONG(0,1) > 0)
		AimSet.x += (RANDOM_LONG(0,3)/15);
    else
		AimSet.x -= (RANDOM_LONG(0,3)/15);

	if (RANDOM_LONG(0,1) > 0)
		AimSet.y += (RANDOM_LONG(0,3)/15);
    else
		AimSet.y -= (RANDOM_LONG(0,3)/15);

	if (RANDOM_LONG(0,1) > 0)
		AimSet.z += (RANDOM_LONG(0,3)/15);
    else
		AimSet.z -= (RANDOM_LONG(0,3)/15);
*/
		int flags;
    #if defined( CLIENT_WEAPONS )
	    flags = FEV_NOTHOST;
    #else
	    flags = 0;
    #endif

	UTIL_MakeVectors( AimSet );
	Vector vecSrc = m_pPlayer->GetGunPosition( );
	Vector vecAiming = gpGlobals->v_forward;
	Vector vecDir = m_pPlayer->FireBulletsPlayer( 1, vecSrc, vecAiming, Vector( 0.01, 0.01, 0.01
		), 8192, BULLET_PLAYER_ZAT, 0, 0, m_pPlayer->pev, m_pPlayer->random_seed );

	Vector AimSetalt;
	AimSetalt.x = m_pPlayer->pev->angles.x;
	AimSetalt.y = AimSet.y;
	AimSetalt.z = AimSet.z;
/*
	#ifndef CLIENT_DLL
    if (Primed < 1)
	   PLAYBACK_EVENT_FULL( FEV_NOTHOST | FEV_RELIABLE, m_pPlayer->edict(), m_usZata, 0.01, (float *)&vecSrc, (float *)&AimSetalt, oldzat.value, oldzat.value, (int)oldzat.value, (int)oldzat.value, (int)oldzat.value, 1 );
    else
	   PLAYBACK_EVENT_FULL( FEV_NOTHOST | FEV_RELIABLE, m_pPlayer->edict(), m_usZatb, 0.01, (float *)&vecSrc, (float *)&AimSetalt, oldzat.value, oldzat.value, (int)oldzat.value, (int)oldzat.value, (int)oldzat.value, 1 );
	#else*/
    if (Primed < 1)
	   PLAYBACK_EVENT_FULL( FEV_NOTHOST | FEV_RELIABLE, m_pPlayer->edict(), m_usZata, 0.01, (float *)&vecSrc, (float *)&AimSetalt, 0.0, 0.0, 0, 0, 0, 1 );
    else
	   PLAYBACK_EVENT_FULL( FEV_NOTHOST | FEV_RELIABLE, m_pPlayer->edict(), m_usZatb, 0.01, (float *)&vecSrc, (float *)&AimSetalt, 0.0, 0.0, 0, 0, 0, 1 );
//	#endif

	Primed = 5;
	m_pPlayer->SetAnimation( PLAYER_ATTACK1 );

	m_pPlayer->m_rgAmmo[m_iPrimaryAmmoType]-=5;
		
	if (m_pPlayer->pev->flags & FL_INWATER)  //if player is in water when they fire zap them also
	{
		#ifndef CLIENT_DLL
		MESSAGE_BEGIN( MSG_PVS, SVC_TEMPENTITY, m_pPlayer->pev->origin);
		WRITE_BYTE(TE_DLIGHT);
		WRITE_COORD(m_pPlayer->pev->origin.x);	// X
		WRITE_COORD(m_pPlayer->pev->origin.y);	// Y
		WRITE_COORD(m_pPlayer->pev->origin.z);	// Z
		WRITE_BYTE( 10 );		// radius * 0.1
		WRITE_BYTE( ZAT_COLOR_R );		// r
		WRITE_BYTE( ZAT_COLOR_G );		// g
		WRITE_BYTE( ZAT_COLOR_B );		// b
		WRITE_BYTE( 12 );		// time * 10
		WRITE_BYTE( 0 );		// decay * 0.1
	    MESSAGE_END( );
        #endif
        m_flNextPrimaryAttack = UTIL_WeaponTimeBase() + 0.5;
		m_pPlayer->TakeDamage( m_pPlayer->pev, m_pPlayer->pev, 30, DMG_SHOCK );
	}

#ifndef CLIENT_DLL
		UTIL_MakeVectors( AimSet );
		vecSrc = m_pPlayer->GetGunPosition( );
		vecAiming = gpGlobals->v_forward;

		TraceResult tr;
		UTIL_TraceLine ( vecSrc, vecSrc + vecAiming * 8192, dont_ignore_monsters, ENT(m_pPlayer->pev), &tr );
/*
		if (!oldzat.value)
		{*/
		CZatProj *pZatProj = CZatProj::CreateZatProj( vecSrc+vecAiming*20, tr.vecEndPos, m_pPlayer, this );
		pZatProj->pev->v_angle = m_pPlayer->pev->v_angle;
		if (oldzat.value)
			pZatProj->NullPoint = true;

			for (int mop = 1; mop < 5; mop++)
			{
			MESSAGE_BEGIN( MSG_BROADCAST, SVC_TEMPENTITY );
			WRITE_BYTE( TE_BEAMFOLLOW );
			WRITE_SHORT(pZatProj->entindex());	// entity
			WRITE_SHORT(m_iBeam );	// model
			WRITE_BYTE( 1 ); // life
			WRITE_BYTE( 8 );  // width
			WRITE_BYTE( ZAT_COLOR_R );   // r, g, b
			WRITE_BYTE( ZAT_COLOR_G );   // r, g, b
			WRITE_BYTE( ZAT_COLOR_B );   // r, g, b
			WRITE_BYTE( 255 );	// brightness
			MESSAGE_END(); 
			}
	/*	}
		else 
		{
		CBaseEntity *pObject = CBaseEntity::Instance( tr.pHit );
	    RadiusDamage( tr.vecEndPos, pObject->pev, m_pPlayer->pev, 3, 20, CLASS_NONE, DMG_BURN );
     	
		pEntityxbb = NULL;
		while ((pEntityxbb = UTIL_FindEntityByClassname( pEntityxbb, "monster_tac" )) != NULL)
		{
			if (Endo_distance3d(pEntityxbb->pev->origin, tr.vecEndPos) < 25 && pEntityxbb->pev->team != m_pPlayer->pev->team)
		        UTIL_Remove( pEntityxbb );
		}
		pEntityxbb = NULL;
		while ((pEntityxbb = UTIL_FindEntityByClassname( pEntityxbb, "monster_mine" )) != NULL)
		{
			if (Endo_distance3d(pEntityxbb->pev->origin, tr.vecEndPos) < 25 && pEntityxbb->pev->team != m_pPlayer->pev->team)
		        UTIL_Remove( pEntityxbb );
		}
		pEntityxbb = NULL;
		while ((pEntityxbb = UTIL_FindEntityByClassname( pEntityxbb, "monster_satchel" )) != NULL)
		{
			if (Endo_distance3d(pEntityxbb->pev->origin, tr.vecEndPos) < 25 && pEntityxbb->pev->team != m_pPlayer->pev->team && pEntityxbb->pev->takedamage != DAMAGE_NO)
		        UTIL_Remove( pEntityxbb );
		}
        //
		if (!pObject || !pObject->IsAlive())
		{
		CSprite *pSpr = CSprite::SpriteCreate( "sprites/zatimpact.spr", tr.vecEndPos, TRUE );
        pSpr->AnimateAndDie( 12 );
        pSpr->SetTransparency(kRenderGlow, 60 + (RANDOM_LONG(0,20) - 10), 60 + (RANDOM_LONG(0,20) - 10), 255, 200, kRenderFxNoDissipation);
		
		EMIT_SOUND_DYN( ENT(pSpr->pev), CHAN_BODY, "weapons/zatimpact.wav", 0.7, ATTN_NORM, 0, 100 + RANDOM_LONG(-5,5) );
		
		MESSAGE_BEGIN( MSG_PVS, SVC_TEMPENTITY, pSpr->pev->origin);
		WRITE_BYTE(TE_DLIGHT);
		WRITE_COORD(pSpr->pev->origin.x);	// X
		WRITE_COORD(pSpr->pev->origin.y);	// Y
		WRITE_COORD(pSpr->pev->origin.z);	// Z
		WRITE_BYTE( 10 );		// radius * 0.1
		WRITE_BYTE( 60 + (RANDOM_LONG(0,20) - 10) );		// r
		WRITE_BYTE( 60 + (RANDOM_LONG(0,20) - 10) );		// g
		WRITE_BYTE( 255 );		// b
		WRITE_BYTE( 12 );		// time * 10
		WRITE_BYTE( 0 );		// decay * 0.1
	    MESSAGE_END( );
		}

        }*/
		m_pPlayer->SnagInvis();
#endif

	m_flRechargeTime = gpGlobals->time + 0.8;
	m_flNextPrimaryAttack = UTIL_WeaponTimeBase() + 0.52;

	m_flTimeWeaponIdle = UTIL_WeaponTimeBase() + UTIL_SharedRandomFloat( m_pPlayer->random_seed, 10, 15 );
}

void CZat::Reload( void )
{
	#ifndef CLIENT_DLL
	if (m_pPlayer->pev->team == 2 && m_pPlayer->classe == 2 && m_pPlayer->talentcount == 1)
	{
		RetireWeapon();
		m_pPlayer->m_rgAmmo[m_iPrimaryAmmoType] = 0;
		m_pPlayer->pev->weapons &= ~(1<<WEAPON_ZAT);
		SetThink( &CBasePlayerItem::DestroyItem );
		pev->nextthink = gpGlobals->time + 0.1;
		m_pPlayer->talentcount = 2;
	}
	#endif

	if (m_pPlayer->m_rgAmmo[m_iPrimaryAmmoType] >= ZAT_MAX_CARRY)
		return;

    if (Primed > 0 && (m_flRechargeTime < gpGlobals->time))
		Primed--;

	while (m_pPlayer->m_rgAmmo[m_iPrimaryAmmoType] < ZAT_MAX_CARRY && m_flRechargeTime < gpGlobals->time)
	{
		m_pPlayer->m_rgAmmo[m_iPrimaryAmmoType]+=2;
		m_flRechargeTime += 0.4;
	}
}

void CZat::WeaponIdle( void )
{
	#ifndef CLIENT_DLL
	if (m_pPlayer->pev->team == 2 && m_pPlayer->classe == 2 && m_pPlayer->talentcount == 1)
	{
		RetireWeapon();
		m_pPlayer->m_rgAmmo[m_iPrimaryAmmoType] = 0;
		m_pPlayer->pev->weapons &= ~(1<<WEAPON_ZAT);
		SetThink( &CBasePlayerItem::DestroyItem );
		pev->nextthink = gpGlobals->time + 0.1;
		m_pPlayer->talentcount = 2;
	}
	#endif

	Reload( );
	ResetEmptySound( );

	if ( m_flTimeWeaponIdle > UTIL_WeaponTimeBase() )
		return;
	
	if ( m_pPlayer->m_rgAmmo[m_iPrimaryAmmoType] )
	{
		int iAnim;
		float flRand = UTIL_SharedRandomFloat( m_pPlayer->random_seed, 0, 1 );
		if (flRand <= 0.75)
		{
			iAnim = ZAT_IDLE;
			m_flTimeWeaponIdle = UTIL_WeaponTimeBase() + UTIL_SharedRandomFloat( m_pPlayer->random_seed, 10, 15 );// how long till we do this again.
		}
		else 
		{
			iAnim = ZAT_FIDGET;
			m_pPlayer->m_iWeaponVolume = QUIET_GUN_VOLUME;
			//EMIT_SOUND(ENT(m_pPlayer->pev), CHAN_WEAPON, "weapons/zatmad.wav", 0.8, ATTN_NORM);
		
			m_flTimeWeaponIdle = UTIL_WeaponTimeBase() + 75.0 / 30.0;
		}

		SendWeaponAnim( iAnim, 0, TeamNumberx() );
	}
	//SendWeaponAnim( ZAT_IDLE );
}
