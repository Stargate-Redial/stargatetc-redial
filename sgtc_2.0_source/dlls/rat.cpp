/***
*
*	Copyright (c) 1996-2002, Valve LLC. All rights reserved.
*	
*	This product contains software technology licensed from Id 
*	Software, Inc. ("Id Technology").  Id Technology (c) 1996 Id Software, Inc. 
*	All Rights Reserved.
*
*   This source code contains proprietary and confidential information of
*   Valve LLC and its suppliers.  Access to this code is restricted to
*   persons who have executed a written SDK license with Valve.  Any access,
*   use or distribution of this code by or to any unlicensed person is illegal.
*
****/
//=========================================================
// rat - environmental monster
//=========================================================

#include	"extdll.h"
#include	"util.h"
#include	"cbase.h"
#include	"monsters.h"
#include	"schedule.h"
#include    "weapons.h"
#include    "player.h"

extern int gmsgZatTouch;
extern int Endo_distance3d(Vector first, Vector second);
extern float Endo_distance1d(int first, int second);
extern float Endo_takefromlarger(int first, int second);
extern bool Endo_DirectLosCheck(Vector A, Vector B);

class CRat : public CBaseMonster
{
public:
	void Spawn( void );
	void Precache( void );
	void SetYawSpeed( void );
	void Think( void );
	int  Classify ( void );

	int x_spin, y_spin, z_spin;
	float effecttime, minsoundtime, attacksoundtime;
	int type, m_iBeam;
	bool fademode;
};
LINK_ENTITY_TO_CLASS( monster_skull, CRat );

//=========================================================
// Classify - indicates this monster's place in the 
// relationship table.
//=========================================================
int	CRat :: Classify ( void )
{
	return CLASS_NONE;
}

//=========================================================
// SetYawSpeed - allows each sequence to have a different
// turn rate associated with it.
//=========================================================
void CRat :: SetYawSpeed ( void )
{
	int ys;

	switch ( m_Activity )
	{
	case ACT_IDLE:
	default:
		ys = 45;
		break;
	}

	pev->yaw_speed = ys;
}

//=========================================================
// Spawn
//=========================================================
void CRat :: Spawn()
{
	Precache( );

	SET_MODEL(ENT(pev), "models/crane_rose.mdl");
	UTIL_SetSize( pev, Vector( -12, -12, 0 ), Vector( 12, 12, 24 ) );

	pev->solid			= SOLID_BBOX;
	pev->movetype		= MOVETYPE_NOCLIP;
	m_bloodColor		= DONT_BLEED;
	pev->health			= 50;
	pev->takedamage     = DAMAGE_AIM;
	pev->view_ofs		= Vector ( 0, 0, 6 );// position of the eyes relative to monster's origin.
	m_flFieldOfView		= 0.5;// indicates the width of this monster's forward view cone ( as a dotproduct result )
	m_MonsterState		= MONSTERSTATE_NONE;
    pev->rendermode     = kRenderTransAdd;
	pev->renderamt      = 100;
	pev->maxspeed       = 600;

	pev->nextthink = gpGlobals->time + 0.5;
	pMaster = NULL;
	pev->renderamt = RANDOM_LONG(120,200);
	//MonsterInit();
}

//=========================================================
// Precache - precaches all resources this monster needs
//=========================================================
void CRat :: Precache()
{
	PRECACHE_MODEL("models/crane_rose.mdl");

	PRECACHE_SOUND("misc/skull_attack1.wav");
	PRECACHE_SOUND("misc/skull_attack2.wav");

	PRECACHE_SOUND("misc/skull_idle1.wav");
	PRECACHE_SOUND("misc/skull_idle2.wav");
	PRECACHE_SOUND("misc/skull_idle3.wav");
	m_iBeam = PRECACHE_MODEL( "sprites/nargas.spr" );
}	

//=========================================================
// AI Schedules Specific to this monster
//=========================================================

void CRat :: Think( void )
{
	pev->movetype = MOVETYPE_NOCLIP;

	if (!x_spin)
		x_spin = RANDOM_LONG(1,2);
	if (!y_spin)
		y_spin = RANDOM_LONG(1,2);
	if (!z_spin)
		z_spin = RANDOM_LONG(1,2);
/*
	if (!type)
		type = RANDOM_FLOAT(1,3);*/
/*
	if (type == 2)
	{
		pev->maxspeed = 500;
		pev->rendercolor.x = 255;
		pev->rendercolor.y = 0;
		pev->rendercolor.z = 0;
	}*//*
	else if (type == 3)
	{*/
	type = 3;
//	}

		if (x_spin == 1) { pev->angles.x += 5; pev->v_angle.x += 5; }
		if (x_spin == 2) { pev->angles.x -= 5; pev->v_angle.x -= 5; }

		if (y_spin == 1) { pev->angles.y += 5; pev->v_angle.y += 5; }
		if (y_spin == 2) { pev->angles.y -= 5; pev->v_angle.y -= 5; }

		if (z_spin == 1) { pev->angles.z += 5; pev->v_angle.z += 5; }
		if (z_spin == 2) { pev->angles.z -= 5; pev->v_angle.z -= 5; }

	CBaseEntity *pMooz=NULL;
	CBaseEntity *pTarget=NULL;
	int closest=9000;
	bool scatter;

	if (effecttime < gpGlobals->time)
	{
    MESSAGE_BEGIN( MSG_PVS, SVC_TEMPENTITY, pev->origin );
    WRITE_BYTE( TE_SPRITE );
    WRITE_COORD( pev->origin.x );
    WRITE_COORD( pev->origin.y );
    WRITE_COORD( pev->origin.z );
    WRITE_SHORT( g_sModelIndexNarco );
    WRITE_BYTE( (100 - 50) * 0.70 ); // scale * 10
    WRITE_BYTE( 12 ); // framerate
    MESSAGE_END();

	MESSAGE_BEGIN( MSG_PVS, SVC_TEMPENTITY, pev->origin );  //push area lit
	WRITE_BYTE(TE_DLIGHT);
	WRITE_COORD(pev->origin.x);	// X
	WRITE_COORD(pev->origin.y);	// Y
	WRITE_COORD(pev->origin.z);	// Z
	WRITE_BYTE( 10 );		// radius * 0.1
	WRITE_BYTE( 204 );		// r
	WRITE_BYTE( 157 );		// g
	WRITE_BYTE( 255 );		// b
	WRITE_BYTE( 5 );		// time * 10
	WRITE_BYTE( 0 );		// decay * 0.1
	MESSAGE_END( );

	effecttime = gpGlobals->time + 0.3;

	if (fademode == 1 && pev->renderamt > 160)
		pev->renderamt-=5;
	if (fademode == 1 && pev->renderamt <= 160)
		fademode = 0;

	if (fademode == 0 && pev->renderamt < 230)
		pev->renderamt+=5;
	if (fademode == 0 && pev->renderamt >= 230)
		fademode = 1;
 
    while ((pMooz = UTIL_FindEntityByClassname( pMooz, "player" )) != NULL)
	{
		if (pMooz->IsAlive() && pMooz->IsPlayer())
		{
		//pev->owner = pMooz->edict();
        if (!((CBasePlayer *)pMooz)->inverter && !pMaster && Endo_distance3d(pev->origin, pMooz->pev->origin) < closest)
		{
            pTarget = pMooz;
            closest = Endo_distance3d(pev->origin, pMooz->pev->origin);
		}

		if (pKillThis && pKillThis == pMooz)
		{
			pTarget = pMooz;
			closest = 0;
		}

		if (Endo_distance3d(pev->origin, pMooz->pev->origin) < 20 && pMaster != (CBasePlayer *)pMooz && !(((CBasePlayer *)pMooz)->inverter))
		{
			if (pMaster)
			{
                pMooz->TakeDamage( pev, pMaster->pev, 30, DMG_BURN );
				//pMooz->TakeDamage( pev, pMaster->pev, 1, DMG_PARALYZE );
			}
			else
			{
                pMooz->TakeDamage( pev, pMooz->pev, 30, DMG_BURN );
				pMooz->TakeDamage( pev, pMooz->pev, 1, DMG_PARALYZE );
				pMooz->pev->rendermode = kRenderTransAdd;
				pMooz->pev->renderamt  = 100;
			}
            attacksoundtime = gpGlobals->time + 0.5;
            minsoundtime = gpGlobals->time + 0.01;
		}
		}
	}

	if (pKillThis && !pKillThis->IsAlive())
        pKillThis = NULL;

	if (pMaster)
		UTIL_SetSize( pev, Vector( 0, 0, 0 ), Vector( 0, 0, 0 ) );

	if (pTarget == NULL && pMaster)
	{
		if (Endo_distance3d(pev->origin, pMaster->pev->origin) < 20)
		{
			pev->velocity.x = RANDOM_LONG(0,220)-110;
		    pev->velocity.y = RANDOM_LONG(0,220)-110;
		    pev->velocity.z = RANDOM_LONG(0,220)-110;
		}
		else
			pTarget = (CBaseEntity *)pMaster;
	}
    
	if (!pMaster && (!pTarget || pTarget && !pTarget->IsAlive()))
		UTIL_Remove(this);

    if (pTarget != NULL)
	{
    int speeded;

	if (Endo_distance1d(pTarget->pev->origin.x, pev->origin.x) > pev->maxspeed)
	    speeded = pev->maxspeed;
	else
        speeded = (int)Endo_distance1d(pTarget->pev->origin.x, pev->origin.x);

	if (pTarget->pev->origin.x > pev->origin.x)
        pev->velocity.x = speeded;
    if (pTarget->pev->origin.x < pev->origin.x)
        pev->velocity.x = speeded - (speeded*2);

	if (Endo_distance1d(pTarget->pev->origin.y, pev->origin.y) > pev->maxspeed)
	    speeded = pev->maxspeed;
	else
        speeded = (int)Endo_distance1d(pTarget->pev->origin.y, pev->origin.y);

	if (pTarget->pev->origin.y > pev->origin.y)
        pev->velocity.y = speeded;
    if (pTarget->pev->origin.y < pev->origin.y)
        pev->velocity.y = speeded - (speeded*2);

	if (Endo_distance1d(pTarget->pev->origin.z, pev->origin.z) > pev->maxspeed)
	    speeded = pev->maxspeed;
	else
        speeded = (int)Endo_distance1d(pTarget->pev->origin.z, pev->origin.z);

	if (pTarget->pev->origin.z > pev->origin.z)
        pev->velocity.z = speeded;
    if (pTarget->pev->origin.z < pev->origin.z)
        pev->velocity.z = speeded - (speeded*2);
	}

	pMooz = NULL;
	while ((pMooz = UTIL_FindEntityByClassname( pMooz, "monster_skull" )) != NULL)
         if (pMooz != this && Endo_distance3d(pMooz->pev->origin, pev->origin) < 65)
			 scatter = true;

	if (scatter && pTarget == NULL)
	{
		pev->velocity.x = RANDOM_LONG(0,200)-100;
		pev->velocity.y = RANDOM_LONG(0,200)-100;
		pev->velocity.z = RANDOM_LONG(0,200)-100;
	}

    if (minsoundtime < gpGlobals->time)
	{
		if (attacksoundtime < gpGlobals->time)
		{
        switch (RANDOM_LONG(1,3))
		{
		case 1:
            EMIT_SOUND(ENT(pev), CHAN_BODY, "misc/skull_idle1.wav", 1, ATTN_NORM);
			minsoundtime = gpGlobals->time + 2.0;
			break;
		case 2:
            EMIT_SOUND(ENT(pev), CHAN_BODY, "misc/skull_idle2.wav", 1, ATTN_NORM);
			minsoundtime = gpGlobals->time + 2.0;
			break;
		case 3:
            EMIT_SOUND(ENT(pev), CHAN_BODY, "misc/skull_idle3.wav", 1, ATTN_NORM);
			minsoundtime = gpGlobals->time + 2.0;
			break;
		}
        minsoundtime += RANDOM_LONG(1,50)*0.1;
		}
		else
		{
			if (RANDOM_LONG(0,1) > 0)
			{
                EMIT_SOUND(ENT(pev), CHAN_BODY, "misc/skull_attack1.wav", 1, ATTN_NORM);
				minsoundtime = gpGlobals->time + 2.5;
			}
            else
			{
                EMIT_SOUND(ENT(pev), CHAN_BODY, "misc/skull_attack2.wav", 1, ATTN_NORM);
				minsoundtime = gpGlobals->time + 4.5;
			}
		}
	}
	}

    pev->nextthink = gpGlobals->time + 0.1;
}


//Booming Zat

class CZatBoom : public CBaseMonster
{
public:
	void Spawn( void );
	void Precache( void );
	void Think( void );

	int m_iSpriteTexture, m_spriteTexturex;
	float blowtime, arttimeA, arttimeB;
	bool tipped;
};

LINK_ENTITY_TO_CLASS( monster_zatboom, CZatBoom );

void CZatBoom :: Spawn()
{
	Precache( );

	SET_MODEL(ENT(pev), "models/w_zat.mdl");

	pev->solid			= SOLID_BBOX;
	pev->movetype		= MOVETYPE_TOSS;
	m_bloodColor		= DONT_BLEED;
	pev->health			= 50;
	pev->takedamage     = DAMAGE_NO;
	pev->view_ofs		= Vector ( 0, 0, 6 );// position of the eyes relative to monster's origin.
	m_flFieldOfView		= 0.5;// indicates the width of this monster's forward view cone ( as a dotproduct result )
	m_MonsterState		= MONSTERSTATE_NONE;
	            
	pev->renderfx = kRenderFxGlowShell; 
    pev->renderamt = 2; 
    pev->rendercolor.x = ZAT_COLOR_R; //r 
    pev->rendercolor.y = ZAT_COLOR_G; //g 
    pev->rendercolor.z = ZAT_COLOR_B; //b 

	pev->nextthink = gpGlobals->time + 0.2;
	blowtime = gpGlobals->time + 5.0;
	arttimeA = gpGlobals->time + 4.6;
	arttimeB = gpGlobals->time + 4.8;

	EMIT_SOUND_DYN( ENT(pev), CHAN_WEAPON, "weapons/zatoverload.wav", 0.7, ATTN_NORM, 0, 100 + RANDOM_LONG(-5,5) );
}

//=========================================================
// Precache - precaches all resources this monster needs
//=========================================================
void CZatBoom :: Precache()
{
	PRECACHE_MODEL("models/w_zat.mdl");
	PRECACHE_SOUND("items/weapondrop1.wav");
	PRECACHE_SOUND("weapons/zatoverload.wav");
	PRECACHE_SOUND("weapons/zatblow.wav");
	PRECACHE_SOUND("weapons/zatimpact.wav");
	m_iSpriteTexture = PRECACHE_MODEL( "sprites/zatimpact.spr" );
	m_spriteTexturex = PRECACHE_MODEL( "sprites/gammawave.spr" );
}	

//=========================================================
// AI Schedules Specific to this monster
//=========================================================

void CZatBoom :: Think( void )
{
	if (!tipped && (pev->flags & FL_ONGROUND))
	{
		EMIT_SOUND(edict(), CHAN_BODY, "items/weapondrop1.wav", 1.0, ATTN_NORM);
		tipped = true;
	}

	if (arttimeA < gpGlobals->time && arttimeA) //BlastWave
	{
	EMIT_SOUND_DYN( ENT(pev), CHAN_BODY, "weapons/zatblow.wav", 1.0, ATTN_NORM, 0, 100 + RANDOM_LONG(-5,5) );
	RadiusDamage( pev->origin, pev, VARS(pev->owner), 80, CLASS_NONE, DMG_STARGATE );

	MESSAGE_BEGIN( MSG_PAS, SVC_TEMPENTITY, pev->origin );
	   WRITE_BYTE( TE_BEAMCYLINDER );
	   WRITE_COORD( pev->origin.x);
	   WRITE_COORD( pev->origin.y);
	   WRITE_COORD( pev->origin.z);
       WRITE_COORD( pev->origin.x);
	   WRITE_COORD( pev->origin.y);
	   WRITE_COORD( pev->origin.z + 24 + ( 110 / 2 ) / .3);
	   WRITE_SHORT( m_iSpriteTexture );
	   WRITE_BYTE( 0 ); // startframe
	   WRITE_BYTE( 25 ); // framerate
	   WRITE_BYTE( 6 ); // life
	   WRITE_BYTE( 200 ); // width
	   WRITE_BYTE( 300 ); // noise
	   WRITE_BYTE( 255 );		// r
	   WRITE_BYTE( 255 );		// g
	   WRITE_BYTE( 255 );		// b
	   WRITE_BYTE( 200 ); //brightness
	   WRITE_BYTE( 0 ); // speed
	MESSAGE_END();
	
	EMIT_SOUND_DYN( ENT(pev), CHAN_BODY, "weapons/zatblow.wav", 1.0, ATTN_NORM, 0, 100 + RANDOM_LONG(-5,5) );
	MESSAGE_BEGIN( MSG_PAS, SVC_TEMPENTITY, pev->origin );
	   WRITE_BYTE( TE_BEAMCYLINDER );
	   WRITE_COORD( pev->origin.x);
	   WRITE_COORD( pev->origin.y);
	   WRITE_COORD( pev->origin.z);
       WRITE_COORD( pev->origin.x);
	   WRITE_COORD( pev->origin.y);
	   WRITE_COORD( pev->origin.z + 25 + ( 110 / 2 ) / .3);
	   WRITE_SHORT( m_spriteTexturex );
	   WRITE_BYTE( 0 ); // startframe
	   WRITE_BYTE( 8 ); // framerate
	   WRITE_BYTE( 4 ); // life
	   WRITE_BYTE( 180 ); // width
	   WRITE_BYTE( 300 ); // noise
	   WRITE_BYTE( ZAT_COLOR_R );		// r
	   WRITE_BYTE( ZAT_COLOR_G );		// g
	   WRITE_BYTE( ZAT_COLOR_B );		// b
	   WRITE_BYTE( 200 ); //brightness
	   WRITE_BYTE( 0 ); // speed
	MESSAGE_END();
	arttimeA = 0;
	}

	if (arttimeB < gpGlobals->time && arttimeB)
	{
	MESSAGE_BEGIN( MSG_PAS, SVC_TEMPENTITY, pev->origin );
	   WRITE_BYTE( TE_BEAMCYLINDER );
	   WRITE_COORD( pev->origin.x);
	   WRITE_COORD( pev->origin.y);
	   WRITE_COORD( pev->origin.z);
       WRITE_COORD( pev->origin.x);
	   WRITE_COORD( pev->origin.y);
	   WRITE_COORD( pev->origin.z + 25 + ( 110 / 2 ) / .3);
	   WRITE_SHORT( m_spriteTexturex );
	   WRITE_BYTE( 0 ); // startframe
	   WRITE_BYTE( 8 ); // framerate
	   WRITE_BYTE( 4 ); // life
	   WRITE_BYTE( 300 ); // width
	   WRITE_BYTE( 200 ); // noise
	   WRITE_BYTE( ZAT_COLOR_R );		// r
	   WRITE_BYTE( ZAT_COLOR_G );		// g
	   WRITE_BYTE( ZAT_COLOR_B );		// b
	   WRITE_BYTE( 200 ); //brightness
	   WRITE_BYTE( 0 ); // speed
	MESSAGE_END();
	arttimeB = 0;

	CBaseEntity *pEntityxbb = NULL;
	while ((pEntityxbb = UTIL_FindEntityByClassname( pEntityxbb, "corpse_control" )) != NULL)
	{
		if (Endo_distance3d(pEntityxbb->pev->origin, pev->origin) < 150 && ((CCorpseController *)pEntityxbb))
			((CCorpseController *)pEntityxbb)->Zatted = true;
	}
	}

	if (blowtime < gpGlobals->time) //ZatWave
	{
	MESSAGE_BEGIN( MSG_PAS, SVC_TEMPENTITY, pev->origin );
	   WRITE_BYTE( TE_BEAMCYLINDER );
	   WRITE_COORD( pev->origin.x);
	   WRITE_COORD( pev->origin.y);
	   WRITE_COORD( pev->origin.z);
       WRITE_COORD( pev->origin.x);
	   WRITE_COORD( pev->origin.y);
	   WRITE_COORD( pev->origin.z + 30 + ( 100 / 2 ) / .2);
	   WRITE_SHORT( m_spriteTexturex );
	   WRITE_BYTE( 0 ); // startframe
	   WRITE_BYTE( 8 ); // framerate
	   WRITE_BYTE( 5 ); // life
	   WRITE_BYTE( 300 ); // width
	   WRITE_BYTE( 100 ); // noise
	   WRITE_BYTE( ZAT_COLOR_R );		// r
	   WRITE_BYTE( ZAT_COLOR_G );		// g
	   WRITE_BYTE( ZAT_COLOR_B );		// b
	   WRITE_BYTE( 200 ); //brightness
	   WRITE_BYTE( 0 ); // speed
	MESSAGE_END();

	//RadiusDamage( pev->origin, pev, VARS(pev->owner), 70, CLASS_NONE, DMG_SHOCK );
	//EMIT_SOUND_DYN( ENT(pev), CHAN_BODY, "weapons/zatblow.wav", 1.0, ATTN_NORM, 0, 100 + RANDOM_LONG(-5,5) );
	CBaseEntity *pEntityxbb = NULL;
    while ((pEntityxbb = UTIL_FindEntityInSphere( pEntityxbb, pev->origin, 150 )) != NULL)
		if (pEntityxbb->IsPlayer() && pEntityxbb->IsAlive())
			((CBasePlayer *)pEntityxbb)->Zat(VARS(pev->owner));

    UTIL_Remove(this);
	blowtime = gpGlobals->time + 3.0;
	}
	else
	{
		CBaseEntity *pEntityxbb = NULL;
		if (VARS(pev->owner))
    	while ((pEntityxbb = UTIL_FindEntityByClassname( pEntityxbb, "player" )) != NULL)
		{
			if (Endo_distance3d(pEntityxbb->pev->origin, pev->origin) < 300 && (VARS(pev->owner))->team != pEntityxbb->pev->team && (Endo_takefromlarger(pEntityxbb->pev->origin.z, pev->origin.z) < 200))
			{
                CBasePlayer *pOther = (CBasePlayer *)pEntityxbb;
				if (!pOther->m_IsShielded && pOther->pev->team > 0 && pOther->ZatMarqueurTime + 3.0 < gpGlobals->time && !pOther->ZatMarqueur)
				{
					EMIT_SOUND_DYN( ENT(pOther->pev), CHAN_BODY, "weapons/zatimpact.wav", 0.7, ATTN_NORM, 0, 100 + RANDOM_LONG(-5,5) );
					MESSAGE_BEGIN(MSG_ONE, gmsgZatTouch, NULL, pOther->pev);
					MESSAGE_END();
				
				    pOther->ZatMarqueur=true;
				    pOther->ZatMarqueurTime=gpGlobals->time;
					RadiusDamage( pOther->pev->origin, pev, ((CBaseEntity *)VARS(pev->owner))->pev, 10, CLASS_NONE, DMG_SHOCK );

	            pOther->pev->renderfx = kRenderFxGlowShell; 
                pOther->pev->renderamt = 2; 
                pOther->pev->rendercolor.x = ZAT_COLOR_R ; //r 
                pOther->pev->rendercolor.y = ZAT_COLOR_G ; //g 
                pOther->pev->rendercolor.z = ZAT_COLOR_B ; //b 

				pOther->IsInvis = false;
				pOther->SnagInvis();

				pOther->pev->maxspeed=50;
				pOther->stamina = 0;
                pOther->UpdateStamina();

		        UTIL_ScreenFade( pOther, Vector(0,138,179), 0.5, 1.0, 100, 0x0000 );
				
				MESSAGE_BEGIN( MSG_BROADCAST, SVC_TEMPENTITY );  //beam effect on fire
		        WRITE_BYTE( TE_BEAMPOINTS );
		        WRITE_COORD(pev->origin.x);
		        WRITE_COORD(pev->origin.y);
		        WRITE_COORD(pev->origin.z);
		        WRITE_COORD(pOther->pev->origin.x);
		        WRITE_COORD(pOther->pev->origin.y);
		        WRITE_COORD(pOther->pev->origin.z);
				WRITE_SHORT(m_spriteTexturex );
		        WRITE_BYTE( 0 ); // framerate
		        WRITE_BYTE( 0 ); // framerate
		        WRITE_BYTE( 3 ); // life
				WRITE_BYTE( 15 );  // width
		        WRITE_BYTE( 50 );   // noise
				WRITE_BYTE( ZAT_COLOR_R );		// r
				WRITE_BYTE( ZAT_COLOR_G );		// g
				WRITE_BYTE( ZAT_COLOR_B );		// b
		        WRITE_BYTE( 255);	// brightness
		        WRITE_BYTE( 0 );		// speed
	            MESSAGE_END();
				}
			}
		}
	}
	pev->nextthink = gpGlobals->time + 0.2;
}

//TrapBox

class CTrapBox : public CBaseMonster
{
public:
	void Spawn( void );
	void Precache( void );
	void Think( void );
	virtual int TakeDamage( entvars_t *pevInflictor, entvars_t *pevAttacker, float flDamage, int bitsDamageType );

	CTrapBox *pBuddy;
	float LastEffect, WarmUp;
	bool Dud, hadbud, isbuddy;
	int m_spriteTexturex;
};

LINK_ENTITY_TO_CLASS( monster_trapbox, CTrapBox );

void CTrapBox :: Spawn()
{
	Precache( );

	SET_MODEL(ENT(pev), "models/trapbox.mdl");
	UTIL_SetSize(pev, Vector(-3, -3, -3), Vector(3, 3, 3) );

	pev->solid			= SOLID_BBOX;
	pev->movetype		= MOVETYPE_FLY;
	m_bloodColor		= DONT_BLEED;
	pev->health			= 50;
	pev->takedamage     = DAMAGE_AIM;
	pev->view_ofs		= Vector ( 0, 0, 6 );// position of the eyes relative to monster's origin.
	m_flFieldOfView		= 0.5;// indicates the width of this monster's forward view cone ( as a dotproduct result )
	m_MonsterState		= MONSTERSTATE_NONE;
	
	EMIT_SOUND(ENT(pev), CHAN_VOICE, "weapons/place.wav", 1.0, ATTN_NORM);
	pev->nextthink = gpGlobals->time + 0.2;
}

//=========================================================
// Precache - precaches all resources this monster needs
//=========================================================
void CTrapBox :: Precache()
{
	PRECACHE_MODEL("models/trapbox.mdl");
	PRECACHE_SOUND("weapons/place.wav");
	PRECACHE_SOUND("weapons/trapbox.wav");
	m_spriteTexturex = PRECACHE_MODEL( "sprites/plasma.spr" );
}	

//=========================================================
// AI Schedules Specific to this monster
//=========================================================

void CTrapBox :: Think( void )
{
	pev->nextthink = gpGlobals->time + 2.0;
	if (Dud)
	{
		if (((CBasePlayer *)CBaseEntity:: Instance(pev->owner)))
			((CBasePlayer *)CBaseEntity:: Instance(pev->owner))->talentcount = 0;
		CBaseEntity *pShield=NULL;
		while ((pShield = UTIL_FindEntityByClassname( pShield, "monster_trapbox" )) != NULL)
		if (pShield->pev->owner == pev->owner)
			UTIL_Remove( pShield );
		return;
	}

	if (LastEffect < gpGlobals->time && SpecialSettings[4] == 1 && isbuddy)
	{
		EMIT_SOUND(ENT(pev), CHAN_BODY, "weapons/trapbox.wav", 0.8, ATTN_NORM);
		LastEffect = gpGlobals->time + 0.3;
	}

	if (SpecialSettings[4] == 2)
	{
		if (!pBuddy)
		{
			if (hadbud)
			{
				Dud = true;
				return;
			}
			CBaseEntity *pEntityxbb = NULL;
    		while ((pEntityxbb = UTIL_FindEntityByClassname( pEntityxbb, "monster_trapbox" )) != NULL)
				if (pEntityxbb->pev->owner == pev->owner && pEntityxbb->SpecialSettings[4] == 1 && pEntityxbb != (CBaseEntity *)this)
					pBuddy = (CTrapBox *)pEntityxbb;

			if (Endo_distance3d(pBuddy->pev->origin, pev->origin) > 500)
				Dud = true;
			if (Endo_takefromlarger(pBuddy->pev->origin.z, pev->origin.z) > 200)
				Dud = true;
			if (!Endo_DirectLosCheck(pBuddy->pev->origin, pev->origin))
				Dud = true;
			if (!Dud)
			{
				hadbud=true;
				pBuddy->isbuddy = true;
				WarmUp = gpGlobals->time + 3.0;
			}
		}
		else if (WarmUp < gpGlobals->time)
		{
			if (LastEffect < gpGlobals->time)
			{
				MESSAGE_BEGIN( MSG_BROADCAST, SVC_TEMPENTITY );  //beam effect on fire
		        WRITE_BYTE( TE_BEAMPOINTS );
		        WRITE_COORD(pev->origin.x);
		        WRITE_COORD(pev->origin.y);
		        WRITE_COORD(pev->origin.z);
		        WRITE_COORD(pBuddy->pev->origin.x);
		        WRITE_COORD(pBuddy->pev->origin.y);
		        WRITE_COORD(pBuddy->pev->origin.z);
				WRITE_SHORT(m_spriteTexturex );
		        WRITE_BYTE( 0 ); // framerate
		        WRITE_BYTE( 0 ); // framerate
		        WRITE_BYTE( 4 ); // life
				WRITE_BYTE( 15 );  // width
		        WRITE_BYTE( 50 );   // noise
				WRITE_BYTE( 255 );		// r
				WRITE_BYTE( 173 );		// g
				WRITE_BYTE( 24 );		// b
		        WRITE_BYTE( 255);	// brightness
		        WRITE_BYTE( 0 );		// speed
	            MESSAGE_END();
				
				MESSAGE_BEGIN( MSG_BROADCAST, SVC_TEMPENTITY );  //beam effect on fire
		        WRITE_BYTE( TE_BEAMPOINTS );
		        WRITE_COORD(pev->origin.x);
		        WRITE_COORD(pev->origin.y);
		        WRITE_COORD(pev->origin.z);
		        WRITE_COORD(pBuddy->pev->origin.x);
		        WRITE_COORD(pBuddy->pev->origin.y);
		        WRITE_COORD(pBuddy->pev->origin.z);
				WRITE_SHORT(m_spriteTexturex );
		        WRITE_BYTE( 1 ); // framerate
		        WRITE_BYTE( 12 ); // framerate
		        WRITE_BYTE( 4 ); // life
				WRITE_BYTE( 30 );  // width
		        WRITE_BYTE( 0 );   // noise
				WRITE_BYTE( 255 );		// r
				WRITE_BYTE( 0 );		// g
				WRITE_BYTE( 0 );		// b
		        WRITE_BYTE( 255);	// brightness
		        WRITE_BYTE( 0 );		// speed
	            MESSAGE_END();
				EMIT_SOUND(ENT(pev), CHAN_BODY, "weapons/trapbox.wav", 0.8, ATTN_NORM);
				LastEffect = gpGlobals->time + 0.3;
			}
			int Distance = Endo_distance3d(pBuddy->pev->origin, pev->origin);

            Vector orig, origB;
			orig.x = SpecialSettings[5];
			orig.y = SpecialSettings[6];
			orig.z = SpecialSettings[7];
			origB.x = pBuddy->SpecialSettings[5];
			origB.y = pBuddy->SpecialSettings[6];
			origB.z = pBuddy->SpecialSettings[7];
			Vector VecSet = UTIL_VecToAngles(orig - origB);
			VecSet.x = 360 - VecSet.x;
			VecSet.z += 360;
			if (VecSet.z > 360)
				VecSet.z -=360 ;

			for (int u = 0; u < 7; u++)
			{
			orig.x = SpecialSettings[5];
			orig.y = SpecialSettings[6];
			orig.z = SpecialSettings[7];
			origB.x = pBuddy->SpecialSettings[5];
			origB.y = pBuddy->SpecialSettings[6];
			origB.z = pBuddy->SpecialSettings[7];
			if (u == 1)
			{
				orig.z += 20;
				origB.z += 20;
			}
			if (u == 2)
			{
				orig.z -= 20;
				origB.z += 20;
			}
			if (u == 3)
			{
				orig.x += 20;
				origB.x += 20;
			}
			if (u == 4)
			{
				orig.x -= 20;
				origB.x -= 20;
			}
			if (u == 5)
			{
				orig.y += 20;
				origB.y += 20;
			}
			if (u == 6)
			{
				orig.y -= 20;
				origB.y -= 20;
			}

			if (VecSet.x > 360)
				VecSet.x -= 360;

			UTIL_MakeVectors( VecSet );
			Vector vecAiming = gpGlobals->v_forward;

			TraceResult trm;
			UTIL_TraceLine ( origB, origB + vecAiming * Endo_distance3d(orig, origB), dont_ignore_monsters, NULL, &trm );
			CBaseEntity *pOther = CBaseEntity ::Instance( trm.pHit );
			if (pOther && pOther->IsAlive() && pOther->IsPlayer())
				pOther->TakeDamage(pOther->pev, VARS(pev->owner), 1000, DMG_BURN);
			}
		}
	}
	pev->nextthink = gpGlobals->time + 0.05;
}

int CTrapBox :: TakeDamage( entvars_t *pevInflictor, entvars_t *pevAttacker, float flDamage, int bitsDamageType )
{
    if (bitsDamageType == DMG_BURN)
		return 0;
    if (bitsDamageType == DMG_STARGATE)
	{
		UTIL_Remove(this);
		return 0;
	}
	if (pevAttacker->team == (CBaseEntity:: Instance(pev->owner))->pev->team)
		return 0;

	return CBaseMonster::TakeDamage( pevInflictor, pevAttacker, flDamage, bitsDamageType );
}

LINK_ENTITY_TO_CLASS( corpse_control, CCorpseController );

void CCorpseController :: Spawn()
{
	Precache( );

	pev->solid			= SOLID_NOT;
	pev->movetype		= MOVETYPE_FLY;
	
	pev->nextthink = gpGlobals->time + 0.1;
}

//=========================================================
// Precache - precaches all resources this monster needs
//=========================================================
void CCorpseController :: Precache()
{
	PRECACHE_SOUND("common/bodysplat.wav");
}	

//=========================================================
// AI Schedules Specific to this monster
//=========================================================

void CCorpseController :: Think( void )
{
	if (!pCorpse || pCorpse == NULL)
	{
		if (pCorpse)
			STOP_SOUND( ENT(pCorpse), CHAN_STATIC, "ambience/burning3.wav" );
		if (pSprx)
			UTIL_Remove(pSprx);
		UTIL_Remove(this);
		return;
	}

	if (ZatStep == 3 || Gored)
	{
		if (pCorpse)
			STOP_SOUND( ENT(pCorpse), CHAN_STATIC, "ambience/burning3.wav" );
		if (pSprx)
			UTIL_Remove(pSprx);
		UTIL_Remove(this);
		return;
	}

	if (Gore && !Zatted)
	{
		pCorpse->effects |= EF_NODRAW;
		if (pCorpse)
			STOP_SOUND( ENT(pCorpse), CHAN_STATIC, "ambience/burning3.wav" );

		if (pSprx)
			UTIL_Remove(pSprx);

		if (pOwnager)
			IsUnas = pOwnager->Unas;

		CGib::SpawnHeadGib( pCorpse );
		CGib::SpawnRandomGibs( pCorpse, RANDOM_LONG(4,7), !IsUnas );

		EMIT_SOUND(ENT(pev), CHAN_WEAPON, "common/bodysplat.wav", 1, ATTN_NORM);		

		Gored = true;
	}

	if (pCorpse->waterlevel)
		Burn = false;

	if (pCorpse->origin != pev->origin)
		pev->origin = pCorpse->origin;
	
	if (Burn)
	{
		if (!BurnStep)
		{
			CSprite *pSpr = CSprite::SpriteCreate( "sprites/flames.spr", pCorpse->origin, TRUE );
			pSpr->pev->origin.z -= 6;
			pSpr->pev->framerate = 15;
			pSpr->TurnOn();
			pSpr->SetTransparency(kRenderGlow, 255, 255, 255, 255, kRenderFxNoDissipation);
			pSprx = (CBaseEntity *)pSpr;
			EMIT_SOUND(ENT(pCorpse), CHAN_STATIC, "ambience/burning3.wav", 0.7, ATTN_NORM);		
			BurnStep = 1;
		}
		if (BurnStep == 1)
		{
			if (NextBurn < gpGlobals->time)
			{
				Vector Sept = pev->origin; Sept.z -= 6;
				if (!pSprx)
					BurnStep = 0;
				else if (pSprx->pev->origin != Sept)
					pSprx->pev->origin = Sept;

				MESSAGE_BEGIN( MSG_PVS, SVC_TEMPENTITY, pCorpse->origin);
				WRITE_BYTE(TE_DLIGHT);
				WRITE_COORD(pCorpse->origin.x);	// X
				WRITE_COORD(pCorpse->origin.y);	// Y
				WRITE_COORD(pCorpse->origin.z);	// Z
				WRITE_BYTE( 14 );		// radius * 0.1
				WRITE_BYTE( 255 );   // r, g, b
				WRITE_BYTE( 140 );   // r, g, b
				WRITE_BYTE( 20 );   // r, g, b
				WRITE_BYTE( 5 );		// time * 10
				WRITE_BYTE( 0 );		// decay * 0.1
				MESSAGE_END( );

				RadiusDamage( pCorpse->origin, pev, pev, 12, 45, CLASS_NONE, DMG_BURN );
				NextBurn = gpGlobals->time + 0.2;
			}

			if (pCorpse && (pCorpse->rendermode != kRenderNormal || Zatted || Gore || Gored )) //changed last 5th Feb 2006
			{
				STOP_SOUND( ENT(pCorpse), CHAN_STATIC, "ambience/burning3.wav" );
				BurnStep = 3;
				if (pSprx)
					UTIL_Remove(pSprx);
			}
		}
	}
	else if (pSprx)
		UTIL_Remove(pSprx);

	if (Zatted)
	{
		if (!ZatStep)
		{
			pCorpse->renderfx = kRenderFxGlowShell; 
			pCorpse->renderamt = 2; 
			pCorpse->rendercolor.x = ZAT_COLOR_R; //r 
			pCorpse->rendercolor.y = ZAT_COLOR_G; //g 
			pCorpse->rendercolor.z = ZAT_COLOR_B; //b
			pCorpse->rendermode = kRenderTransAlpha;
			if (pCorpse)
				STOP_SOUND( ENT(pCorpse), CHAN_STATIC, "ambience/burning3.wav" );

			ZatStep = 1;
		}

		if (ZatStep == 1)
		{
			if (!ZatTime)
				ZatTime = gpGlobals->time + 1.3;

			if (pCorpse->renderamt < 15)
				pCorpse->renderamt += RANDOM_LONG(0,7);
			if (pCorpse->renderamt > 14)
				pCorpse->renderamt -= RANDOM_LONG(0,7);
			
			if (ZatTime && ZatTime < gpGlobals->time)
			{
				ZatStep = 2;
				pCorpse->renderfx = kRenderFxNone;
				pCorpse->renderamt = 0;
			}

			if (pCorpse->renderamt < 0)
				pCorpse->renderamt = 0;
		}
	//pev->renderfx = kRenderFxNone; 
	}
	//postfix
	pCorpse->controller[0] = 127;
	pCorpse->controller[1] = 127;
	pCorpse->controller[2] = 127;
	pCorpse->controller[3] = 127;
	//end postfix
	pev->nextthink = gpGlobals->time + 0.05;
}