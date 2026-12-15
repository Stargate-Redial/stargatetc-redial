//Stargate TC

#include "extdll.h"
#include "util.h"
#include "cbase.h"
#include "monsters.h"
#include "weapons.h"
#include "nodes.h"
#include "player.h"
#include "soundent.h"
#include "gamerules.h"

enum goaregen_e {
	GOAREGEN_IDLE = 0,
	GOAREGEN_SHOOT,
	GOAREGEN_DRAW
};

LINK_ENTITY_TO_CLASS( weapon_goaregen, CMedicxgoa );

BOOL CMedicxgoa::IsUseable( void )
{
		return TRUE;
}

void CMedicxgoa::Spawn( void )
{
	pev->classname = MAKE_STRING("weapon_goaregen");
	Precache( );
	m_iId = WEAPON_MEDICGOA;
	SET_MODEL(ENT(pev), "models/w_goaregen.mdl");

	m_iDefaultAmmo = 150;

	FallInit();// get ready to fall down.
}

void CMedicxgoa::Precache( void )
{
	PRECACHE_SOUND ("weapons/goaregen.wav");

	PRECACHE_MODEL("models/v_goaregen.mdl");
	PRECACHE_MODEL("models/w_goaregen.mdl");
	PRECACHE_MODEL("models/p_goaregen.mdl");
}

int CMedicxgoa::GetItemInfo(ItemInfo *p)
{
	p->pszName = STRING(pev->classname);
	p->pszAmmo1 = "goaregen";
	p->iMaxAmmo1 = 150;
	p->pszAmmo2 = NULL;
	p->iMaxAmmo2 = -1;
	p->iMaxClip = WEAPON_NOCLIP;
	p->iSlot = 3;
	p->iPosition = 4;
	p->iFlags = 0;
	p->iId = m_iId = WEAPON_MEDICGOA;
	p->iWeight = COUJAF_WEIGHT;
	return 1;
}

BOOL CMedicxgoa::Deploy( )
{
	#ifndef CLIENT_DLL
	m_pPlayer->WeapDispSet(1);
	#endif
	//onehanded
	return DefaultDeploy( "models/v_goaregen.mdl", "models/p_goaregen.mdl", GOAREGEN_DRAW, "hive", 0 );
}

void CMedicxgoa::PrimaryAttack( void )
{
	if (m_pPlayer->gatetime > gpGlobals->time)
		return;

	if ((m_pPlayer->m_rgAmmo[m_iPrimaryAmmoType] < 1) || (m_flNextPrimaryAttack > UTIL_WeaponTimeBase()))
		return;
	
	int boxup;
			   if (m_pPlayer->m_rgAmmo[m_iPrimaryAmmoType] > 30)
				   boxup=30;
			   else
                   boxup=m_pPlayer->m_rgAmmo[m_iPrimaryAmmoType];

	SendWeaponAnim( GOAREGEN_SHOOT );
	m_pPlayer->SetAnimation( PLAYER_ATTACK1 );
	#ifndef CLIENT_DLL
    m_pPlayer->SnagInvis();
    #endif

#ifndef CLIENT_DLL
		UTIL_MakeVectors( m_pPlayer->pev->angles );
		Vector vecSrc = m_pPlayer->GetGunPosition( );
		Vector vecAiming = gpGlobals->v_forward;

		TraceResult tr;
		UTIL_TraceLine ( vecSrc, vecSrc + vecAiming * 50, dont_ignore_monsters, ENT(m_pPlayer->pev), &tr );

		MESSAGE_BEGIN( MSG_PVS, SVC_TEMPENTITY, vecSrc );
		WRITE_BYTE(TE_DLIGHT);
		WRITE_COORD(vecSrc.x);	// X
		WRITE_COORD(vecSrc.y);	// Y
		WRITE_COORD(vecSrc.z);	// Z
		WRITE_BYTE( 8 );		// radius * 0.1
		WRITE_BYTE( 148 + RANDOM_LONG(-15, 15));		// r
		WRITE_BYTE( 0 );		// g
		WRITE_BYTE( 236 + RANDOM_LONG(-15, 15));		// b
		WRITE_BYTE( 7 );		// time * 10
		WRITE_BYTE( 0 );		// decay * 0.1
	    MESSAGE_END( );

        EMIT_SOUND(ENT(m_pPlayer->pev), CHAN_WEAPON, "weapons/goaregen.wav", 1, ATTN_NORM);

		CBaseEntity *pObject = CBaseEntity::Instance( tr.pHit );
        if (pObject != NULL)
		{
			if (pObject->IsPlayer())
			{
               CBasePlayer *pObjectx = (CBasePlayer *)pObject;

			   int makedrain = false;

			   if (pObjectx->pev->team == m_pPlayer->pev->team)
			   {
				   if (pObjectx->pev->health < 100)
					   makedrain = true;
			       pObjectx->stamina = 100;
				   pObjectx->UpdateStamina();
			       pObjectx->TakeHealth( boxup, DMG_DROWNRECOVER );
                   pObjectx->snakehit = NULL;
			   }
			   else
			   {
				   if (pObjectx->pev->health > 0)
					   makedrain = true;
			       pObjectx->stamina = 0;
				   pObjectx->UpdateStamina();
			       pObjectx->TakeDamage( pObject->pev, m_pPlayer->pev, boxup, DMG_POISON );
			   }

			   if (makedrain)
			   {
			   m_pPlayer->m_rgAmmo[m_iPrimaryAmmoType]-=boxup;
			   m_pPlayer->stamina -= (boxup/2);

			   if (m_pPlayer->stamina < 1)
				   m_pPlayer->stamina = 0;
               m_pPlayer->UpdateStamina();
			   }

			}
		}
#endif
	pev->nextthink = gpGlobals->time + 0.7;
	m_flNextPrimaryAttack = UTIL_WeaponTimeBase() + 0.7;
}

void CMedicxgoa::WeaponIdle( void )
{
	if ( m_flNextPrimaryAttack > UTIL_WeaponTimeBase() )
		return;
	
	SendWeaponAnim( GOAREGEN_IDLE );
    pev->nextthink = gpGlobals->time + 0.1;
}
