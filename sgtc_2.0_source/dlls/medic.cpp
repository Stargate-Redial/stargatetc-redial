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

enum medic_e {
	MEDIC_IDLE = 0,
	MEDIC_DRAW,
	MEDIC_SHOOT,
	MEDIC_SHOOT2
};

LINK_ENTITY_TO_CLASS( weapon_medic, CMedicx );

BOOL CMedicx::IsUseable( void )
{
		return TRUE;
}

void CMedicx::Spawn( void )
{
	pev->classname = MAKE_STRING("weapon_medic");
	Precache( );
	m_iId = WEAPON_MEDIC;
	SET_MODEL(ENT(pev), "models/w_medic.mdl");

	m_iDefaultAmmo = 200;

	FallInit();// get ready to fall down.
}

void CMedicx::Precache( void )
{
	PRECACHE_SOUND ("weapons/medic.wav");

	PRECACHE_MODEL("models/v_medic.mdl");
	PRECACHE_MODEL("models/w_medic.mdl");
	PRECACHE_MODEL("models/p_medic.mdl");
}

int CMedicx::GetItemInfo(ItemInfo *p)
{
	p->pszName = STRING(pev->classname);
	p->pszAmmo1 = "medgoo";
	p->iMaxAmmo1 = 200;
	p->pszAmmo2 = NULL;
	p->iMaxAmmo2 = -1;
	p->iMaxClip = WEAPON_NOCLIP;
	p->iSlot = 6;
	p->iPosition = 0;
	p->iFlags = 0;
	p->iId = m_iId = WEAPON_MEDIC;
	p->iWeight = 1;
	return 1;
}

BOOL CMedicx::Deploy( )
{
	#ifndef CLIENT_DLL
	m_pPlayer->WeapDispSet(2);
	#endif
	//onehanded
	return DefaultDeploy( "models/v_medic.mdl", "models/p_medic.mdl", MEDIC_DRAW, "onehanded", 0 );
}

void CMedicx::PrimaryAttack( void )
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

#ifndef CLIENT_DLL
		UTIL_MakeVectors( m_pPlayer->pev->angles );
		Vector vecSrc = m_pPlayer->GetGunPosition( );
		Vector vecAiming = gpGlobals->v_forward;

		TraceResult tr;
		UTIL_TraceLine ( vecSrc, vecSrc + vecAiming * 35, dont_ignore_monsters, ENT(m_pPlayer->pev), &tr );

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
			   EMIT_SOUND(ENT(m_pPlayer->pev), CHAN_WEAPON, "weapons/medic.wav", 1, ATTN_NORM);
			   m_pPlayer->m_rgAmmo[m_iPrimaryAmmoType]-=boxup;
			   m_pPlayer->stamina -= (boxup/2);

			   if (m_pPlayer->stamina < 1)
				   m_pPlayer->stamina = 0;
               m_pPlayer->UpdateStamina();
			   }
/*			   CBasePlayer *pObjectx = (CBasePlayer *)pObject;

	           EMIT_SOUND(ENT(m_pPlayer->pev), CHAN_WEAPON, "weapons/medic.wav", 1, ATTN_NORM);
			   m_pPlayer->m_rgAmmo[m_iPrimaryAmmoType]-=boxup;

			   if (pObjectx->pev->team == m_pPlayer->pev->team)
			   {
			       pObjectx->stamina = 100;
				   pObjectx->UpdateStamina();
			       pObjectx->TakeHealth( boxup, DMG_DROWNRECOVER );
                   pObjectx->snakehit = NULL;
			   }
			   else
			   {
			       pObjectx->stamina = 0;
				   pObjectx->UpdateStamina();
			       pObjectx->TakeDamage( pObject->pev, m_pPlayer->pev, boxup, DMG_POISON );
			   }*/
			}
		}

    m_pPlayer->SnagInvis();
    #endif

	SendWeaponAnim( MEDIC_SHOOT );
	pev->nextthink = gpGlobals->time + 0.7;
	m_flNextPrimaryAttack = UTIL_WeaponTimeBase() + 0.7;
}

void CMedicx::SecondaryAttack( void )
{
	if (m_pPlayer->gatetime > gpGlobals->time)
		return;

	if (!(m_pPlayer->pev->health < 100))
		return;

	if ((m_pPlayer->m_rgAmmo[m_iPrimaryAmmoType] < 1) || (m_flNextPrimaryAttack > UTIL_WeaponTimeBase()))
		return;

	int boxup;
			   if (m_pPlayer->m_rgAmmo[m_iPrimaryAmmoType] > 30)
				   boxup=30;
			   else
                   boxup=m_pPlayer->m_rgAmmo[m_iPrimaryAmmoType];

	           EMIT_SOUND(ENT(m_pPlayer->pev), CHAN_WEAPON, "weapons/medic.wav", 1, ATTN_NORM);
#ifndef CLIENT_DLL
			   m_pPlayer->TakeHealth( boxup, DMG_DROWNRECOVER );
			   m_pPlayer->stamina = 100;
               m_pPlayer->UpdateStamina();
#endif
	           m_pPlayer->m_rgAmmo[m_iPrimaryAmmoType]-=boxup;

	m_pPlayer->CuePortraitFresh = true;
	SendWeaponAnim( MEDIC_SHOOT2 );
	pev->nextthink = gpGlobals->time + 1.2;
	m_flNextPrimaryAttack = UTIL_WeaponTimeBase() + 1.2;
}

void CMedicx::WeaponIdle( void )
{
	if ( m_flNextPrimaryAttack > UTIL_WeaponTimeBase() )
		return;
	
	SendWeaponAnim( MEDIC_IDLE );
    pev->nextthink = gpGlobals->time + 0.1;
}
