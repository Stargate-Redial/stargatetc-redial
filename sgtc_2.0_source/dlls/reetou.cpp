#include "extdll.h"
#include "util.h"
#include "cbase.h"
#include "monsters.h"
#include "weapons.h"
#include "nodes.h"
#include "player.h"
#include "decals.h"

#define	INVIS_PRIMARY_VOLUME		450

extern int Endo_distance3d(Vector first, Vector second);

enum reetou_e {
	REETOU_IDLE = 0,
	REETOU_TIR1,
	REETOU_TIR1A,
	REETOU_TIR2,
	REETOU_DRAW,
	REETOU_FIDGET,
};

class CReetouProj : public CGrenade
{
public:
	void Spawn( void );
	void Precache( void );
	void EXPORT EffectThink( void );
	void EXPORT ProjTouch( CBaseEntity *pOther );
    void Explodera( TraceResult *pTrace, int bitsDamageType );
	static CReetouProj *CreateReetouProj ( Vector vecOrigin, Vector vecAngles, CBaseEntity *pOwner, CReetou *pLauncher );
	
	CReetou *m_pLauncher;
	CBasePlayer	*m_pOwner;
};

LINK_ENTITY_TO_CLASS( reetou_proj, CReetouProj );

CReetouProj  *CReetouProj::CreateReetouProj ( Vector vecOrigin, Vector vecAngles, CBaseEntity *pOwner, CReetou *pLauncher )
{
	CReetouProj *pReetouProj = GetClassPtr( (CReetouProj *)NULL );

	UTIL_SetOrigin( pReetouProj->pev, vecOrigin );
	
	pReetouProj->pev->angles = (vecAngles-vecOrigin);
	pReetouProj->Spawn();
	pReetouProj->SetTouch( &CReetouProj::ProjTouch );
	pReetouProj->m_pLauncher = pLauncher;
	pReetouProj->pev->owner = pOwner->edict();
	if (pOwner->IsPlayer() )
		pReetouProj->m_pOwner = (CBasePlayer *)pOwner;

	return pReetouProj;
}

void CReetouProj :: Spawn( void )
{
	Precache( );

	pev->movetype = MOVETYPE_BOUNCE;
	pev->solid = SOLID_BBOX;

	SET_MODEL(ENT(pev), "models/w_projreetou.mdl");
	UTIL_SetSize(pev, Vector( 0, 0, 0), Vector(0, 0, 0));
	UTIL_SetOrigin( pev, pev->origin );

	pev->classname = MAKE_STRING("reetou_proj");

	SetThink( &CReetouProj::EffectThink );
	SetTouch( &CReetouProj::ProjTouch );

	UTIL_MakeVectors( pev->angles );

	pev->velocity = pev->angles.Normalize() * 1600.0;
	pev->gravity = 0.01;

	pev->nextthink = gpGlobals->time + 0.1;

	pev->dmg = gSkillData.plrDmgReetou;

	pev->rendermode = kRenderTransAlpha;
	pev->renderamt = 100;

	pev->renderfx = kRenderFxGlowShell;
	pev->rendercolor.x = 120;
	pev->rendercolor.y = 0;
	pev->rendercolor.z = 255;
	pev->renderamt = 50;
}

void CReetouProj :: EffectThink( void  )
{
#ifndef CLIENT_DLL
MESSAGE_BEGIN( MSG_PVS, SVC_TEMPENTITY, pev->origin );
WRITE_BYTE( TE_SPRITE );
WRITE_COORD( pev->origin.x );
WRITE_COORD( pev->origin.y );
WRITE_COORD( pev->origin.z );
WRITE_SHORT( g_sModelIndexNarco );
WRITE_BYTE( (pev->dmg - 50) * 0.70 ); // scale * 10
WRITE_BYTE( 12 ); // framerate
MESSAGE_END();
#endif
pev->nextthink = gpGlobals->time + 0.1;
}

void CReetouProj :: ProjTouch( CBaseEntity *pOther )
{
		if (pOther==m_pOwner)
		return;

	TraceResult tr;
	Vector		vecSpot;// trace starts here!

	pev->enemy = pOther->edict();

	vecSpot = pev->origin - pev->velocity.Normalize() * 32;
	UTIL_TraceLine( vecSpot, vecSpot + pev->velocity.Normalize() * 64, ignore_monsters, ENT(pev), &tr );

	CReetouProj::Explodera( &tr, DMG_NEVERGIB );
}

void CReetouProj::Explodera( TraceResult *pTrace, int bitsDamageType )
{
	#ifndef CLIENT_DLL
	float		flRndSound;// sound randomizer

	pev->model = iStringNull;//invisible
	pev->solid = SOLID_NOT;// intangible
    pev->dmg = gSkillData.plrDmgReetou;
	pev->takedamage = DAMAGE_NO;

	// Pull out of the wall a bit
	if ( pTrace->flFraction != 1.0 )
	{
		pev->origin = pTrace->vecEndPos + (pTrace->vecPlaneNormal * (pev->dmg - 24) * 0.6);
	}

	int iContents = UTIL_PointContents ( pev->origin );
	
	if (pev->dmg > 10)
	{
		CSprite *pSprx = CSprite::SpriteCreate( "sprites/xfireball3.spr", pev->origin, TRUE );
        pSprx->pev->frame = 1;
		pSprx->AnimateAndDie( 28 );
		pSprx->pev->scale += 2.7;
        pSprx->SetTransparency(kRenderTransAdd, 120, 80, 255, 255, kRenderFxNoDissipation);
	}

	//new expldoe sound here
	entvars_t *pevOwner;
	if ( pev->owner )
		pevOwner = VARS( pev->owner );
	else
		pevOwner = NULL;

	pev->owner = NULL; // can't traceline attack owner if this is set

	if ( (pev->dmg!=60) && (pev->dmg!=50) )
        RadiusDamage ( pev, pevOwner, pev->dmg, CLASS_NONE, bitsDamageType );
	else
        RadiusDamage ( pev, pevOwner, pev->dmg, CLASS_NONE, bitsDamageType );

	flRndSound = RANDOM_FLOAT( 0 , 1 );
	
	CBaseEntity *pEntityxbb = NULL;
	while ((pEntityxbb = UTIL_FindEntityByClassname( pEntityxbb, "corpse_control" )) != NULL)
	{
		if (Endo_distance3d(pEntityxbb->pev->origin, pev->origin) < 65 && ((CCorpseController *)pEntityxbb))
			((CCorpseController *)pEntityxbb)->Gore = true;
	}

	switch ( RANDOM_LONG( 0, 2 ) )
	{
		case 0:	EMIT_SOUND(ENT(pev), CHAN_VOICE, "weapons/terblast1.wav", 1.0, ATTN_NORM);	break;
		case 1:	EMIT_SOUND(ENT(pev), CHAN_VOICE, "weapons/terblast2.wav", 1.0, ATTN_NORM);	break;
		case 2:	EMIT_SOUND(ENT(pev), CHAN_VOICE, "weapons/terblast3.wav", 1.0, ATTN_NORM);	break;
    }
	pev->effects |= EF_NODRAW;
	pev->velocity = g_vecZero;
	pev->nextthink = gpGlobals->time + 0.3;

	UTIL_Remove(this);
    #endif
}

void CReetouProj :: Precache( void )
{
	PRECACHE_MODEL("models/w_projreetou.mdl");
    PRECACHE_MODEL("sprites/xfireball3.spr");
	PRECACHE_SOUND("weapons/terblast1.wav");
	PRECACHE_SOUND("weapons/terblast2.wav");
	PRECACHE_SOUND("weapons/terblast3.wav");
}



LINK_ENTITY_TO_CLASS( weapon_reetou, CReetou );

void CReetou::Spawn( )
{
	Precache( );
	m_iId = WEAPON_REETOU;
	SET_MODEL(ENT(pev), "models/w_reetou.mdl");
	m_iClip = -1;
	m_iDefaultAmmo = 10;
	
	SetThink( &CReetou::WeaponIdle );
	isActive = false;

	FallInit();// get ready to fall down.
}

void CReetou::Precache( void )
{
	PRECACHE_MODEL("models/w_reetou.mdl");
	PRECACHE_MODEL("models/v_reetou.mdl");
	PRECACHE_MODEL("models/p_reetou.mdl");

	PRECACHE_SOUND("weapons/invis.wav");
	PRECACHE_SOUND("weapons/invisdec.wav");
		
	UTIL_PrecacheOther( "reetou_proj" );
		
	m_usReetou = PRECACHE_EVENT( 1, "events/reetou.sc" );
	m_usReetou2 = PRECACHE_EVENT( 1, "events/reetou2.sc");
}

int CReetou::GetItemInfo(ItemInfo *p)
{
	p->pszName = STRING(pev->classname);
	p->pszAmmo1 = "TER";
	p->iMaxAmmo1 = 10;
	p->pszAmmo2 = NULL;
	p->iMaxAmmo2 = -1;
	p->iMaxClip = WEAPON_NOCLIP;
	p->iSlot = 4;
	p->iPosition = 4;
	p->iId = m_iId = WEAPON_REETOU;
	p->iWeight = REETOU_WEIGHT;
	p->iFlags = 5;

	return 1;
}


BOOL CReetou::Deploy( )
{
		#ifndef CLIENT_DLL
	m_pPlayer->WeapDispSet(1);
	#endif
	isActive=false;
	SetThink( &CReetou::WeaponIdle );

	return DefaultDeploy( "models/v_reetou.mdl", "models/p_reetou.mdl", REETOU_DRAW, "gauss", 0, TeamNumberx() );
}

void CReetou::Holster( int skiplocal /* = 0 */ )
{
	if (isActive)
		SecondaryAttack();
	
	isActive=false;
	m_pPlayer->m_flNextAttack = UTIL_WeaponTimeBase() + 0.3;
	pev->nextthink = gpGlobals->time + 0.1;
	
}

void CReetou::PrimaryAttack( void )
{
	if (m_pPlayer->gatetime > gpGlobals->time)
		return;

	if (m_pPlayer->m_rgAmmo[m_iPrimaryAmmoType] <= 0)
	{
		m_flNextPrimaryAttack = 0.15;
		return;
	}

int flags;
#if defined( CLIENT_WEAPONS )
	flags = FEV_NOTHOST;
#else
	flags = 0;
#endif
	PLAYBACK_EVENT( flags, m_pPlayer->edict(), m_usReetou );
	m_pPlayer->SetAnimation( PLAYER_ATTACK1 );


	#ifndef CLIENT_DLL
    m_pPlayer->SnagInvis();
    #endif


#ifndef CLIENT_DLL
	UTIL_MakeVectors( m_pPlayer->pev->v_angle );
	Vector vecSrc = m_pPlayer->GetGunPosition( );
	Vector vecAiming = gpGlobals->v_forward;

	TraceResult tr;
	UTIL_TraceLine ( vecSrc, vecSrc + vecAiming * 8192, dont_ignore_monsters, ENT(m_pPlayer->pev), &tr );

	CReetouProj::CreateReetouProj( vecSrc+vecAiming*20, tr.vecEndPos, m_pPlayer, this );

#endif

	m_pPlayer->m_rgAmmo[m_iPrimaryAmmoType]--;

	m_flNextSecondaryAttack = UTIL_WeaponTimeBase() + 0.3;
	m_flNextPrimaryAttack = UTIL_WeaponTimeBase() + 1.0;
}

BOOL CReetou::IsUseable( void )
{
	return TRUE;
}

void CReetou::SecondaryAttack( void )
{
	if (m_pPlayer->gatetime > gpGlobals->time)
		return;

	isActive=!isActive;
	int flags;
#if defined( CLIENT_WEAPONS )
	flags = FEV_NOTHOST;
#else
	flags = 0;
#endif
	PLAYBACK_EVENT( flags, m_pPlayer->edict(), m_usReetou2 );


	EMIT_SOUND(ENT(m_pPlayer->pev), CHAN_WEAPON, "weapons/invisdec.wav", 1.0, ATTN_NORM);
	nextbuzz = gpGlobals->time + 1.0;

	m_flNextSecondaryAttack = UTIL_WeaponTimeBase() + 3.0;
	m_flNextPrimaryAttack = UTIL_WeaponTimeBase() + 1.0;
	
	if (isActive)
		SetThink( &CReetou::SearchInvisible );
	else
		SetThink( &CReetou::WeaponIdle );

	pev->nextthink = gpGlobals->time + 0.3;
}

void CReetou::SearchInvisible( void )
{
	if (m_pPlayer->gatetime > gpGlobals->time)
		return;

	if (m_pPlayer->m_rgAmmo[m_iPrimaryAmmoType] < 10 && m_Rechargen < gpGlobals->time)
	{
	    m_pPlayer->m_rgAmmo[m_iPrimaryAmmoType]++;
	    m_Rechargen = gpGlobals->time + 2.25;
	}

#ifndef CLIENT_DLL
	    int maxreach = 600;
		int radial = 60;
		int plz;
		char *classer;

		UTIL_MakeVectors( m_pPlayer->pev->v_angle );
		Vector vecSrc = m_pPlayer->GetGunPosition( );
		Vector vecAiming = gpGlobals->v_forward;
        CBaseEntity *pScaned = NULL;
		TraceResult tr;

		if (nextbuzz < gpGlobals->time)
		{
		    EMIT_SOUND(ENT(m_pPlayer->pev), CHAN_WEAPON, "weapons/invisdec.wav", 1.0, ATTN_NORM);
            nextbuzz = gpGlobals->time + 1.0;
		}

		for (int i=0 ; i<(maxreach / radial) ; i++)
		{
		UTIL_TraceLine ( vecSrc, vecSrc + vecAiming * (i*radial), dont_ignore_monsters, ENT(m_pPlayer->pev), &tr );

		CBaseEntity *pObject = CBaseEntity::Instance( tr.pHit );
		radial = radial * 1.06;
	    RadiusDamage( tr.vecEndPos, pObject->pev, m_pPlayer->pev, 3, radial, CLASS_NONE, DMG_RADIATION );
		
		for (plz=0 ; plz < 2; plz++)
		{
		   if (plz == 0)
               classer = "monster_mine"; 
		   else
			   classer = "monster_tac";
        
		pScaned = NULL;
		while ((pScaned = UTIL_FindEntityByClassname( pScaned, classer )) != NULL)
		{
           if (pScaned->pev->renderamt < 200 && Endo_distance3d(tr.vecEndPos, pScaned->pev->origin) < radial)
			   pScaned->pev->renderamt = 200;
		}
		}
		}
#endif	
		
		pev->nextthink = gpGlobals->time + 0.15;
}

void CReetou::WeaponIdle( void )
{
	if (m_pPlayer->m_rgAmmo[m_iPrimaryAmmoType] < 10 && m_Rechargen < gpGlobals->time)
	{
		m_pPlayer->m_rgAmmo[m_iPrimaryAmmoType]++;
		m_Rechargen = gpGlobals->time + 2.0;
	}

	if ( m_flTimeWeaponIdle > UTIL_WeaponTimeBase() )
		return;

	int iAnim;
	float flRand = UTIL_SharedRandomFloat( m_pPlayer->random_seed, 0, 1 );
	if (flRand <= 0.75)
	{
		iAnim = REETOU_IDLE;
		m_flTimeWeaponIdle = UTIL_WeaponTimeBase() + UTIL_SharedRandomFloat( m_pPlayer->random_seed, 10, 15 );// how long till we do this again.
	}
	else 
	{
		iAnim = REETOU_FIDGET;
		m_flTimeWeaponIdle = UTIL_WeaponTimeBase() + 75.0 / 30.0;
	}
	SendWeaponAnim( iAnim, 0, TeamNumberx() );

	pev->nextthink = gpGlobals->time + 0.15;
}
