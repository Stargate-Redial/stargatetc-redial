#include "extdll.h"
#include "util.h"
#include "cbase.h"
#include "monsters.h"
#include "weapons.h"
#include "nodes.h"
#include "player.h"

enum zar_e {
	ZATARC_IDLE = 0,
	ZATARC_TIR1,
	ZATARC_DRAW,
	ZATARC_FIDGET,
};

#ifndef CLIENT_DLL
extern int Endo_distance3d(Vector first, Vector second);
#endif

LINK_ENTITY_TO_CLASS( weapon_zatarc, CZatarc );

void CZatarc::Spawn( )
{
	Precache( );
	m_iId = WEAPON_ZATARC;
	SET_MODEL(ENT(pev), "models/w_zar.mdl");

	m_iDefaultAmmo = ZATARC_DEFAULT_GIVE;

	FallInit();// get ready to fall down.
}


void CZatarc::Precache( void )
{
	PRECACHE_MODEL("models/v_zar.mdl");
	PRECACHE_MODEL("models/w_zar.mdl");
	PRECACHE_MODEL("models/p_zar.mdl");

	m_iBeam = PRECACHE_MODEL( "sprites/laserbeam.spr");
	PRECACHE_MODEL( "sprites/Muz1.spr" );
	PRECACHE_SOUND ("weapons/zar.wav");
	//PRECACHE_SOUND ("weapons/lancegoavide.wav");

	m_usZatarc = PRECACHE_EVENT( 1, "events/zatarc.sc" );
	
//	UTIL_PrecacheOther( "zatarc_proj" );
}

int CZatarc::GetItemInfo(ItemInfo *p)
{
	p->pszName = STRING(pev->classname);
	p->pszAmmo1 = "Energie5";
	p->iMaxAmmo1 = ZATARC_MAX_CARRY;
	p->pszAmmo2 = NULL;
	p->iMaxAmmo2 = -1;
	p->iMaxClip = WEAPON_NOCLIP;
	p->iSlot = 3;
	p->iPosition = 0;
	p->iFlags = 0;
	p->iId = m_iId = WEAPON_ZATARC;
	p->iWeight = ZATARC_WEIGHT;
	return 1;
}

BOOL CZatarc::Deploy( )
{
		#ifndef CLIENT_DLL
	m_pPlayer->WeapDispSet(1);
	#endif
	//onehanded
	return DefaultDeploy( "models/v_zar.mdl", "models/p_zar.mdl", ZATARC_DRAW, "hive", 0 );
}

BOOL CZatarc::IsUseable( void )
{
	return TRUE;
}

void CZatarc::PrimaryAttack( void )
{
	if (m_pPlayer->gatetime > gpGlobals->time)
		return;

	if (m_pPlayer->m_rgAmmo[m_iPrimaryAmmoType] <= 0)
	{
		return;
	}

	#ifndef CLIENT_DLL
    m_pPlayer->SnagInvis();
    #endif

	PLAYBACK_EVENT_FULL( FEV_NOTHOST | FEV_RELIABLE, m_pPlayer->edict(), m_usZatarc, 0.01, (float *)&m_pPlayer->pev->origin, (float *)&m_pPlayer->pev->angles, 0.0, 0.0, 0, 0, 0, 1 );

	m_pPlayer->SetAnimation( PLAYER_ATTACK1 );

	UTIL_MakeVectors( m_pPlayer->pev->v_angle );	
	Vector vecSrc = m_pPlayer->GetGunPosition( );
	Vector vecAiming = gpGlobals->v_forward;
    Vector  vecDir      = m_pPlayer->FireBulletsPlayer( 1, 
                                                        vecSrc, 
                                                        vecAiming, 
                                                        VECTOR_CONE_1DEGREES, 
                                                        8192, 
                                                        BULLET_PLAYER_ZATARC, 
                                                        0, 
                                                        0, 
                                                        m_pPlayer->pev, 
                                                        m_pPlayer->random_seed ); 
	TraceResult tr;
    UTIL_TraceLine ( vecSrc, vecSrc + vecAiming * 8192, dont_ignore_monsters, ENT(m_pPlayer->pev), &tr );
	#ifndef CLIENT_DLL
	
	CBaseEntity *pEntityxbb = NULL;
	while ((pEntityxbb = UTIL_FindEntityByClassname( pEntityxbb, "corpse_control" )) != NULL)
	{
		if (Endo_distance3d(pEntityxbb->pev->origin, tr.vecEndPos) < 30 && ((CCorpseController *)pEntityxbb))
			((CCorpseController *)pEntityxbb)->Burn = true;
	}

	CBaseEntity *pEntity = CBaseEntity::Instance(tr.pHit);
	if (pEntity && pEntity->IsPlayer())
		((CBasePlayer *)pEntity)->CorpseToBurn = true;
	
	CSprite *pSpr = CSprite::SpriteCreate( "sprites/Muz1.spr", tr.vecEndPos, TRUE );
    pSpr->AnimateAndDie( 20 );
    pSpr->SetTransparency(kRenderGlow, 255, 255, 255, 255, kRenderFxNoDissipation);

	switch ( RANDOM_LONG( 0, 2 ) )
	{
		case 0:	EMIT_SOUND(ENT(pSpr->pev), CHAN_VOICE, "weapons/debris1.wav", 0.9, ATTN_NORM);	break;
		case 1:	EMIT_SOUND(ENT(pSpr->pev), CHAN_VOICE, "weapons/debris2.wav", 0.9, ATTN_NORM);	break;
		case 2:	EMIT_SOUND(ENT(pSpr->pev), CHAN_VOICE, "weapons/debris3.wav", 0.9, ATTN_NORM);	break;
    }
    #endif
	m_flNextPrimaryAttack = UTIL_WeaponTimeBase() + 1.2;
	m_flTimeWeaponIdle = UTIL_WeaponTimeBase() + UTIL_SharedRandomFloat( m_pPlayer->random_seed, 10, 15 );
	m_pPlayer->m_rgAmmo[m_iPrimaryAmmoType]--;
	m_flRechargeTime = gpGlobals->time + 1.2;
}

void CZatarc::SecondaryAttack( void )
{
    if (m_pPlayer->gatetime > gpGlobals->time)
	    return;

	if ( m_pPlayer->pev->fov == 35 )
	{
		m_pPlayer->pev->fov = m_pPlayer->m_iFOV = 0; // 0 means reset to default fov
		m_fInZoom = 0;
	}
	else if ( m_pPlayer->pev->fov == 50 )
	{
		m_pPlayer->pev->fov = m_pPlayer->m_iFOV = 35;
		m_fInZoom = 1;
	}
	else if ( m_pPlayer->pev->fov == 0 )
	{
		m_pPlayer->pev->fov = m_pPlayer->m_iFOV = 50;
		m_fInZoom = 1;
	}
	
	pev->nextthink = UTIL_WeaponTimeBase() + 0.1;
	m_flNextSecondaryAttack = UTIL_WeaponTimeBase() + 0.5;
}

void CZatarc::Reload( void )
{
	if (m_pPlayer->m_rgAmmo[m_iPrimaryAmmoType] >= ZATARC_MAX_CARRY)
		return;

	while (m_pPlayer->m_rgAmmo[m_iPrimaryAmmoType] < ZATARC_MAX_CARRY && m_flRechargeTime < gpGlobals->time)
	{
		m_pPlayer->m_rgAmmo[m_iPrimaryAmmoType]++;
		m_flRechargeTime += 2.0;
	}
}

void CZatarc::WeaponIdle( void )
{
	Reload( );
	ResetEmptySound( );
	
    if (m_pPlayer->gatetime > gpGlobals->time)
	{
		m_pPlayer->pev->fov = m_pPlayer->m_iFOV = 0; // 0 means reset to default fov
		m_fInZoom = 0;
	}

	if ( m_flTimeWeaponIdle > UTIL_WeaponTimeBase() )
		return;

	int iAnim;
	float flRand = UTIL_SharedRandomFloat( m_pPlayer->random_seed, 0, 1 );
	if (flRand <= 0.75)
	{
		iAnim = ZATARC_IDLE;
		m_flTimeWeaponIdle = UTIL_WeaponTimeBase() + UTIL_SharedRandomFloat( m_pPlayer->random_seed, 10, 15 );// how long till we do this again.
	}
	else 
	{
		iAnim = ZATARC_FIDGET;
		m_flTimeWeaponIdle = UTIL_WeaponTimeBase() + 75.0 / 30.0;
	}
	SendWeaponAnim( iAnim );

}

void CZatarc::Holster( int skiplocal )
{
	m_pPlayer->m_flNextAttack = UTIL_WeaponTimeBase() + 0.5;
	if ( m_pPlayer->m_rgAmmo[m_iPrimaryAmmoType] == 0)
		m_pPlayer->m_rgAmmo[m_iPrimaryAmmoType]++;

	m_pPlayer->pev->fov = 0;
}

