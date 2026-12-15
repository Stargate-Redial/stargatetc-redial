/***
*   PSG1-Fichier de definition des classes de l'arme
*
*	Copyright (c) 2003-2004, Stargate-TC Team
*	Code de ** Colonel C4 **
*	
*	This product contains software technology licensed from Id 
*	Software, Inc. ("Id Technology").  Id Technology (c) 1996 Id Software, Inc. 
*	All Rights Reserved.
*	This product contains software technology licensed from
*	Valve LLC( "Valve").  Valve (c) 1996
*	All Rights Reserved.
*
*   Use, distribution, and modification of this source code and/or resulting
*   object code is restricted to non-commercial enhancements to products from
*   Valve LLC.  All other use, distribution, or modification is prohibited
*   without written permission from Valve LLC.
*
****/

#include "extdll.h"
#include "util.h"
#include "cbase.h"
#include "monsters.h"
#include "weapons.h"
#include "nodes.h"
#include "player.h"

LINK_ENTITY_TO_CLASS( weapon_psg1, CPsg1 );// Pour dire au moteur que le PSG1 est une entité

// liste des animations 
enum psg1_e 
{ 
    PSG1_IDLE1 = 0, 
//    PSG1_IDLE2, 
//    PSG1_IDLE3, 
    PSG1_DRAW,
    PSG1_SHOOT, 
//    PSG1_SHOOT_EMPTY, 
    PSG1_RELOAD,  
    PSG1_HOLSTER, 
};

// -------------------------------------------- 
// UseDecrement() - 
// -------------------------------------------- 
/*
BOOL CPsg1::UseDecrement( void );
*/
// -------------------------------------------- 
// iItemSlot() - retourne l'index du slot de 
// l'arme dans le HUD. 
// -------------------------------------------- 
/*
int CPsg1::iItemSlot( void ) 
{ 
    return 2;
} 

*/
// -------------------------------------------- 
// SecondaryAmmoIndex() - facultatif si on 
// utilise pas de second mode de tir. 
// -------------------------------------------- 

/*
int CPsg1::SecondaryAmmoIndex( void ) 
{ 
    return m_iSecondaryAmmoType; 
} 
*/

// -------------------------------------------- 
// SendWeaponAnim() - joue l'animation iAnim de 
// du modèle de l'arme. 
// -------------------------------------------- 
/*
void CPsg1::SendWeaponAnim( int iAnim, int skiplocal, int body ) 
{ 
#ifndef CLIENT_DLL
    MESSAGE_BEGIN( MSG_ONE, SVC_WEAPONANIM, NULL, m_pPlayer->pev ); 
        WRITE_BYTE( iAnim ); 
        WRITE_BYTE( body ); 
    MESSAGE_END(); 
#endif
}
*/
// -------------------------------------------- 
// Spawn() - Apparition de l'arme sur la map. 
// -------------------------------------------- 

void CPsg1::Spawn( void ) 
{ 
    // nom de l'entité 
    pev->classname = MAKE_STRING( "weapon_psg1" ); 

    // ID de l'arme 
    m_iId = WEAPON_PSG1; 

    // munitions que donne l'arme quand on la ramasse 
    m_iDefaultAmmo = PSG1_DEFAULT_GIVE; 

    // Précache des ressources nécessaires 
    Precache(); 

    // modèle "world" de l'arme 
    SET_MODEL( ENT(pev), "models/w_psg1.mdl" ); 

    // l'arme prête à tomber au sol (lorsque le joueur meurt) 
    FallInit(); 
}

// -------------------------------------------- 
// Precache() - Précache toutes les ressources 
// nécessaires. 
// -------------------------------------------- 

void CPsg1::Precache( void ) 
{ 
    // modèles de l'arme 
    PRECACHE_MODEL( "models/v_psg1.mdl" ); 
    PRECACHE_MODEL( "models/w_psg1.mdl" ); 
    PRECACHE_MODEL( "models/p_psg1.mdl" ); 

    // modèle douille 
    m_iShell = PRECACHE_MODEL( "models/shell.mdl" ); 

    // sons 
    PRECACHE_SOUND( "weapons/psg1_reload.wav" ); 
    PRECACHE_SOUND( "weapons/psg1_fire.wav" ); 
    PRECACHE_SOUND( "weapons/psg1_empty.wav" ); 

	// sprites
	/*
	PRECACHE_MODEL( "sprites/flash.spr" );
	*/

    // event 
    m_usPsg1 = PRECACHE_EVENT( 1, "events/psg1.sc" );

}

// -------------------------------------------- 
// GetItemInfo() - Récupère les infos de l'arme. 
// -------------------------------------------- 

int CPsg1::GetItemInfo( ItemInfo *p ) 
{ 
    p->pszName = STRING( pev->classname ); // nom de l'entité 
    p->pszAmmo1 = "psg1 clip"; // type de munitions pour le premier mode de tire 
    p->iMaxAmmo1 = PSG1_MAX_CARRY; // nombre maximum de munition type #1 
    p->pszAmmo2 = NULL; // type de munitions pour le second mode de tir 
    p->iMaxAmmo2 = -1; // nombre maximum de munition type #2 
    p->iMaxClip = PSG1_MAX_CLIP; // capacité maximale du chargeur 
    p->iSlot = 2; // slot dans le HUD 
    p->iPosition = 4; // position dans le slot 
    p->iFlags = 0; // drapeau d'état 
    p->iId = m_iId = WEAPON_PSG1; // ID de l'arme 
    p->iWeight = PSG1_WEIGHT; // priorité dans le choix automatique 

    return 1; // tout s'est bien passé, on retourne 1 
}

// -------------------------------------------- 
// AddToPlayer() - 
// -------------------------------------------- 

int CPsg1::AddToPlayer( CBasePlayer *pPlayer ) 
{ 
    if( CBasePlayerWeapon::AddToPlayer( pPlayer ) )
    { 
        MESSAGE_BEGIN( MSG_ONE, gmsgWeapPickup, NULL, pPlayer->pev ); 
            WRITE_BYTE( m_iId ); 
        MESSAGE_END(); 

        return TRUE; 
    } 

    return FALSE; 
}

// -------------------------------------------- 
// Deploy() - Déploiement de l'arme. 
// -------------------------------------------- 

BOOL CPsg1::Deploy( void ) 
{ 
	m_pPlayer->pev->fov = m_pPlayer->m_iFOV = 0;
	m_fInZoom = 0;
	#ifndef CLIENT_DLL
	m_pPlayer->WeapDispSet(2);
	#endif
	pev->nextthink = UTIL_WeaponTimeBase() + 0.01;
	m_flNextSecondaryAttack = UTIL_WeaponTimeBase() + 0.01;
	m_flNextPrimaryAttack = UTIL_WeaponTimeBase() + 0.01;
    return DefaultDeploy( "models/v_psg1.mdl", "models/p_psg1.mdl", PSG1_DRAW, "bow" ); 
} 


// -------------------------------------------- 
// Holster() - 
// -------------------------------------------- 

void CPsg1::Holster( int skiplocal /* = 0 */ ) 
{ 
	m_fInZoom = 0;
	m_pPlayer->m_flNextAttack = UTIL_WeaponTimeBase() + 0.5;
    SendWeaponAnim( PSG1_HOLSTER ); 
}

// -------------------------------------------- 
// PrimaryAttack() - Premier mode de tir. 
// -------------------------------------------- 

void CPsg1::PrimaryAttack( void ) 
{ 
	if (m_pPlayer->gatetime > gpGlobals->time)
		return;

	if ( m_flNextPrimaryAttack > UTIL_WeaponTimeBase() )
         return;

    if ( m_pPlayer->pev->waterlevel == 3 ) 
    { 
        // on empêche de tirer si l'on est sous l'eau 

        PlayEmptySound();
        m_flNextPrimaryAttack = UTIL_WeaponTimeBase() + 0.15; 
        return; 
    } 

    if ( m_iClip <= 0 ) 
    { 
        // on empêche de tirer si l'on est à court de munitions 

        PlayEmptySound(); 
        m_flNextPrimaryAttack = UTIL_WeaponTimeBase() + 0.15; 
        return; 
    }
    // volume du son/puissance du flash 
    m_pPlayer->m_iWeaponVolume  = NORMAL_GUN_VOLUME; 
    m_pPlayer->m_iWeaponFlash   = NORMAL_GUN_FLASH; 

    // on décrémente le compteur de munitions 
    m_iClip--; 

	#ifndef CLIENT_DLL
    m_pPlayer->SnagInvis();
    #endif
    // muzzleflash 
    m_pPlayer->pev->effects |= EF_MUZZLEFLASH; 

    // on force le modèle du joueur à jouer l'animation "shoot" 
    m_pPlayer->SetAnimation( PLAYER_ATTACK1 );

    ///////////////////////////////////////////////////////////////////////////////
	UTIL_MakeVectors( m_pPlayer->pev->v_angle );
	Vector vecSrc = m_pPlayer->GetGunPosition( );
	Vector vecAiming = gpGlobals->v_forward;
    Vector vecDir = m_pPlayer->FireBulletsPlayer( 1, vecSrc, vecAiming, VECTOR_CONE_1DEGREES, 8192, BULLET_PLAYER_PSG1, 0, 0, m_pPlayer->pev, m_pPlayer->random_seed ); 

    int flags; // flags pour le code coté client

#if defined( CLIENT_WEAPONS ) 
    flags = FEV_NOTHOST; 
#else 
    flags = 0; 
#endif 
 
    PLAYBACK_EVENT_FULL( flags,                      // drapeaux d'état 
                        m_pPlayer->edict(),      // *pInvoker 
                        m_usPsg1,             // index event 
                        0.0,                     // délai avant action de l'event 
                        (float *)&g_vecZero,     // origine 
                        (float *)&g_vecZero,     // angles 
                        0,                // paramètre #1 
                        0,                // paramètre #2 
                        m_iClip, m_pPlayer->m_rgAmmo[m_iPrimaryAmmoType], 0, 0 );            // Autres paramètres inutilisés 
     
	m_flNextPrimaryAttack = UTIL_WeaponTimeBase() + 0.95; 


    // on joue aléatoirement l'animation "idle" 
    m_flTimeWeaponIdle = UTIL_WeaponTimeBase() + UTIL_SharedRandomFloat( m_pPlayer->random_seed, 10, 15 ); 
}

// -------------------------------------------- 
// SecondaryAttack() - Second mode de tir. 
// -------------------------------------------- 

void CPsg1::SecondaryAttack( void ) 
{ 
	if (m_pPlayer->gatetime > gpGlobals->time)
		return;
	
	if ( m_pPlayer->pev->fov == 20 )
	{
		m_pPlayer->pev->fov = m_pPlayer->m_iFOV = 0; // 0 means reset to default fov
		m_fInZoom = 0;
	}
	else if ( m_pPlayer->pev->fov == 40 )
	{
		m_pPlayer->pev->fov = m_pPlayer->m_iFOV = 20;
		m_fInZoom = 1;
	}
	else if ( m_pPlayer->pev->fov == 0 )
	{
		m_pPlayer->pev->fov = m_pPlayer->m_iFOV = 40;
		m_fInZoom = 1;
	}
	
	pev->nextthink = UTIL_WeaponTimeBase() + 0.1;
	m_flNextPrimaryAttack = UTIL_WeaponTimeBase() + 0.20;
	m_flNextSecondaryAttack = UTIL_WeaponTimeBase() + 1.00;
    m_flTimeWeaponIdle = UTIL_WeaponTimeBase() + UTIL_SharedRandomFloat( m_pPlayer->random_seed, 10, 15 ); 
} 

// -------------------------------------------- 
// Reload() - Recharge l'arme. 
// -------------------------------------------- 

void CPsg1::Reload( void ) 
{ 
    if( m_pPlayer->ammo_psg1 <= 0 ) 
        return; 

	if (m_iClip == PSG1_MAX_CLIP)
		return;

	if (m_flNextSecondaryAttack > UTIL_WeaponTimeBase())
		return;

	if ( m_pPlayer->pev->fov != 0 )
	{
		m_pPlayer->pev->fov = m_pPlayer->m_iFOV = 0; // 0 means reset to default fov
		m_fInZoom = 0;
	}

    // on recharge m_iClip 
    int resulted = DefaultReload( PSG1_MAX_CLIP, PSG1_RELOAD, 1.5 );

	if (resulted)
	{
	   m_flNextSecondaryAttack = UTIL_WeaponTimeBase() + 1.7;
	   m_pPlayer->SetAnimation( PLAYER_RELOAD );
	}
}

// -------------------------------------------- 
// WeaponIdle() - 
// -------------------------------------------- 

void CPsg1::WeaponIdle( void ) 
{ 
    ResetEmptySound(); 

    m_pPlayer->GetAutoaimVector( AUTOAIM_5DEGREES ); 

	if ( m_pPlayer->pev->fov != 0 )
		m_fInZoom = 1;
	else
        m_fInZoom = 0;

    if (m_pPlayer->gatetime > gpGlobals->time)
	{
		m_pPlayer->pev->fov = m_pPlayer->m_iFOV = 0; // 0 means reset to default fov
		m_fInZoom = 0;
	}

    if( m_flTimeWeaponIdle > UTIL_WeaponTimeBase() ) 
        return; 


    switch( RANDOM_LONG( 0, 2 ) ) 
    { 
        // on joue une animation "idle" au hasard 
        default: 
        case 0: SendWeaponAnim( PSG1_IDLE1 ); break; 
        case 1: SendWeaponAnim( PSG1_IDLE1 ); break; 
        case 2: SendWeaponAnim( PSG1_IDLE1 ); break; 
    } 

    // temps aléatoire avant de rappeler cette fonction 
    m_flTimeWeaponIdle = UTIL_WeaponTimeBase() + UTIL_SharedRandomFloat( m_pPlayer->random_seed, 10, 15 ); 
}

// ============================================ 
// CPsg1AmmoClip - Chargeur
// ============================================ 

class CPsg1AmmoClip : public CBasePlayerAmmo 
{ 
    void Spawn( void ) 
    { 
        Precache(); 
        SET_MODEL( ENT(pev), "models/w_9mm.mdl" ); 
        CBasePlayerAmmo::Spawn(); 
    } 

    void Precache( void ) 
    { 
        PRECACHE_MODEL( "models/w_9mm.mdl" ); 
        PRECACHE_SOUND( "items/9mmclip1.wav" ); 
    } 

    BOOL AddAmmo( CBaseEntity *pOther ) 
    { 
        int bResult = (pOther->GiveAmmo( AMMO_PSG1_GIVE, "psg1 clip", PSG1_MAX_CARRY ) != -1); 

        if( bResult ) 
            EMIT_SOUND( ENT(pev), CHAN_ITEM, "items/9mmclip1.wav", 1, ATTN_NORM ); 

        return bResult; 
    } 
}; 

LINK_ENTITY_TO_CLASS( ammo_psg1, CPsg1AmmoClip );