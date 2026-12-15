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
// Zombie
//=========================================================

// UNDONE: Don't flinch every time you get hit

#include	"extdll.h"
#include	"util.h"
#include	"cbase.h"
#include	"monsters.h"
#include	"schedule.h"
#include	"player.h"
#include	"weapons.h"

//=========================================================
// Monster's Anim Events Go Here
//=========================================================
#define	JUMP		0x01
#define	THROW		0x02
#define	SCREAM		0x03

#define ZOMBIE_FLINCH_DELAY			2		// at most one flinch every n secs

extern bool Endo_DirectLosCheck(Vector A, Vector B);
extern int Endo_distance3d(Vector first, Vector second);

extern void FindHullIntersection2( const Vector &vecSrc, TraceResult &tr, float *mins, float *maxs, edict_t *pEntity );

extern void CopyToBodyQue(entvars_t* pev);

class CZombie : public CBaseMonster
{
public:
	void Spawn( void );
	void Precache( void );
	void SetYawSpeed( void );
	int Classify ( void );
	void HandleAnimEvent( MonsterEvent_t *pEvent );
	void Throw( Vector Target );
	int IgnoreConditions ( void );
	void RunAI( void );
	int Swing( void );

	void Killed( entvars_t *pevAttacker, int iGib );
	int IRelationship( CBaseEntity *pTarget );

	int NormalSpeed;
	float ZatMarkerTime;
	bool ZatMarker;
	int HasThrown;
	int AttackCycle;
	float AttackTime;

	int weapontype, m_spriteTexture;

	float m_flNextFlinch;
	float m_JumpedTime, m_Throwtime;

	void PainSound( void );
	void AlertSound( void );
	void IdleSound( void );
	void AttackSound( void );

	static const char *pAttackSounds[];
	static const char *pIdleSounds[];
	static const char *pAlertSounds[];
	static const char *pPainSounds[];
	static const char *pAttackHitSounds[];
	static const char *pAttackMissSounds[];

	// No range attacks
	BOOL CheckRangeAttack1 ( float flDot, float flDist ) { return FALSE; }
	BOOL CheckRangeAttack2 ( float flDot, float flDist ) { return FALSE; }
	int TakeDamage( entvars_t *pevInflictor, entvars_t *pevAttacker, float flDamage, int bitsDamageType );
	void TraceAttack( entvars_t *pevAttacker, float flDamage, Vector vecDir, TraceResult *ptr, int bitsDamageType);
};

LINK_ENTITY_TO_CLASS( monster_implanted, CZombie );

const char *CZombie::pAttackHitSounds[] = 
{
	"weapons/cbar_hitbod1.wav",
	"weapons/cbar_hitbod2.wav",
	"weapons/cbar_hitbod3.wav",
};

const char *CZombie::pAttackMissSounds[] = 
{
	"zombie/claw_miss1.wav",
	"zombie/claw_miss2.wav",
};

const char *CZombie::pAttackSounds[] = 
{
	"zombie/zo_attack1.wav",
	"zombie/zo_attack2.wav",
};

const char *CZombie::pIdleSounds[] = 
{
	"zombie/zo_idle1.wav",
	"zombie/zo_idle2.wav",
	"zombie/zo_idle3.wav",
	"zombie/zo_idle4.wav",
};

const char *CZombie::pAlertSounds[] = 
{
	"zombie/zo_alert10.wav",
	"zombie/zo_alert20.wav",
	"zombie/zo_alert30.wav",
};

const char *CZombie::pPainSounds[] = 
{
	"zombie/zo_pain1.wav",
	"zombie/zo_pain2.wav",
};

//=========================================================
// Classify - indicates this monster's place in the 
// relationship table.
//=========================================================
int	CZombie :: Classify ( void )
{
	return	CLASS_HUMAN_MILITARY;
}

//=========================================================
// SetYawSpeed - allows each sequence to have a different
// turn rate associated with it.
//=========================================================
void CZombie :: SetYawSpeed ( void )
{
	int ys;

	ys = 180;

#if 0
	switch ( m_Activity )
	{
	}
#endif

	pev->yaw_speed = ys;
}


int CZombie :: TakeDamage( entvars_t *pevInflictor, entvars_t *pevAttacker, float flDamage, int bitsDamageType )
{
	if (pev->team == pevAttacker->team)
		return 0;

	if ((bitsDamageType & DMG_PARALYZE) && pevAttacker->team != pev->team)
	{
		ZatMarker=true;
		ZatMarkerTime=gpGlobals->time;
		pev->maxspeed = 60;
	}

	if (bitsDamageType & DMG_RADIATION)
		return 0;
	// Take 30% damage from bullets
	if ( bitsDamageType == DMG_BULLET )
	{
		Vector vecDir = pev->origin - (pevInflictor->absmin + pevInflictor->absmax) * 0.5;
		vecDir = vecDir.Normalize();
		float flForce = DamageForce( flDamage );
		pev->velocity = pev->velocity + vecDir * flForce;
		flDamage *= 0.3;
	}

	if ( IsAlive())
		PainSound();

	return CBaseMonster::TakeDamage( pevInflictor, pevAttacker, flDamage, bitsDamageType );
}

void CZombie :: TraceAttack( entvars_t *pevAttacker, float flDamage, Vector vecDir, TraceResult *ptr, int bitsDamageType)
{
	if (pev->team == pevAttacker->team)
		return;

	if (bitsDamageType & DMG_RADIATION)
		return;

    if (( bitsDamageType & DMG_STARGATE ) && flDamage == 0)
	{
		if (!IsAlive() || pev->deadflag == DEAD_DEAD || pev->deadflag == DEAD_DYING)
		{
			pev->takedamage = DAMAGE_NO;
	        pev->deadflag = DEAD_DEAD;
			UTIL_Remove( this );
			return;
		}

   		if ( ZatMarker )
			flDamage=80;
		else
			flDamage=10;

		if (!ZatMarker)
			EMIT_SOUND_DYN( ENT(pev), CHAN_BODY, "weapons/zatimpact.wav", 0.7, ATTN_NORM, 0, 100 + RANDOM_LONG(-5,5) );
		
		ZatMarker=true;
		ZatMarkerTime=gpGlobals->time;
		
		pev->renderfx = kRenderFxGlowShell; 
        pev->renderamt = 2; 
        pev->rendercolor.x = 0 ; //r 
        pev->rendercolor.y = 138 ; //g 
        pev->rendercolor.z = 179 ; //b

		pev->maxspeed=50;
        m_bloodColor		= DONT_BLEED;
	}
	else
		m_bloodColor = BLOOD_COLOR_RED;

	CBaseMonster :: TraceAttack( pevAttacker, flDamage, vecDir, ptr, bitsDamageType);
}

void CZombie :: PainSound( void )
{
/*	int pitch = 95 + RANDOM_LONG(0,9);

	if (RANDOM_LONG(0,5) < 2)
		EMIT_SOUND_DYN ( ENT(pev), CHAN_VOICE, pPainSounds[ RANDOM_LONG(0,ARRAYSIZE(pPainSounds)-1) ], 1.0, ATTN_NORM, 0, pitch );*/
}

void CZombie :: AlertSound( void )
{
/*	int pitch = 95 + RANDOM_LONG(0,9);

	EMIT_SOUND_DYN ( ENT(pev), CHAN_VOICE, pAlertSounds[ RANDOM_LONG(0,ARRAYSIZE(pAlertSounds)-1) ], 1.0, ATTN_NORM, 0, pitch );*/
}

void CZombie :: IdleSound( void )
{
/*	int pitch = 95 + RANDOM_LONG(0,9);

	// Play a random idle sound
	EMIT_SOUND_DYN ( ENT(pev), CHAN_VOICE, pIdleSounds[ RANDOM_LONG(0,ARRAYSIZE(pIdleSounds)-1) ], 1.0, ATTN_NORM, 0, 100 + RANDOM_LONG(-5,5) );*/
}

void CZombie :: AttackSound( void )
{
/*	// Play a random attack sound
	EMIT_SOUND_DYN ( ENT(pev), CHAN_VOICE, pAttackSounds[ RANDOM_LONG(0,ARRAYSIZE(pAttackSounds)-1) ], 1.0, ATTN_NORM, 0, 100 + RANDOM_LONG(-5,5) );*/
}


//=========================================================
// HandleAnimEvent - catches the monster-specific messages
// that occur when tagged animation frames are played.
//=========================================================
void CZombie :: HandleAnimEvent( MonsterEvent_t *pEvent )
{
/*	switch( pEvent->event )
	{

		default:*/
			CBaseMonster::HandleAnimEvent( pEvent );
		/*	break;
	}*/
}
//=========================================================
// Spawn
//=========================================================
void CZombie :: Spawn()
{
	Precache( );

	SET_MODEL( ENT(pev), "models/player/commander/commander.mdl");

	UTIL_SetSize( pev, Vector(-16,-16, -36), Vector(16, 16, 36) );

    pev->classname      = MAKE_STRING( "monster_implanted" );
	pev->solid			= SOLID_SLIDEBOX;
	pev->movetype		= MOVETYPE_STEP;
	m_bloodColor		= BLOOD_COLOR_RED;
	pev->health			= 80;
	pev->view_ofs		= VEC_VIEW;// position of the eyes relative to monster's origin.
	m_flFieldOfView		= 1.0;// indicates the width of this monster's forward view cone ( as a dotproduct result )
	m_MonsterState		= MONSTERSTATE_NONE;
	m_afCapability		= bits_CAP_CUSTOM | bits_CAP_CLIMB | bits_CAP_STRAFE | bits_CAP_JUMP | bits_CAP_DUCK | bits_CAP_SWIM | bits_CAP_TURN_HEAD | bits_CAP_HEAR | bits_CAP_DOORS_GROUP;
    pev->gravity        = 1.0;
	pev->team           = 1;

	MonsterInit();

//	NormalSpeed = pev->maxspeed;
}

//=========================================================
// Precache - precaches all resources this monster needs
//=========================================================
void CZombie :: Precache()
{
	int i;

	//PRECACHE_MODEL("models/player/oneill/oneill.mdl" );
	//PRECACHE_MODEL("models/player/carter/carter.mdl" );
	//PRECACHE_MODEL("models/player/jackson/jackson.mdl" );
	//PRECACHE_MODEL("models/player/commander/commander.mdl");
	//PRECACHE_SOUND ("weapons/zar.wav");
    //m_spriteTexture = PRECACHE_MODEL( "sprites/lgtning.spr" );

	for ( i = 0; i < ARRAYSIZE( pAttackHitSounds ); i++ )
		PRECACHE_SOUND((char *)pAttackHitSounds[i]);

	for ( i = 0; i < ARRAYSIZE( pAttackMissSounds ); i++ )
		PRECACHE_SOUND((char *)pAttackMissSounds[i]);

	for ( i = 0; i < ARRAYSIZE( pAttackSounds ); i++ )
		PRECACHE_SOUND((char *)pAttackSounds[i]);

	for ( i = 0; i < ARRAYSIZE( pIdleSounds ); i++ )
		PRECACHE_SOUND((char *)pIdleSounds[i]);

	for ( i = 0; i < ARRAYSIZE( pAlertSounds ); i++ )
		PRECACHE_SOUND((char *)pAlertSounds[i]);

	for ( i = 0; i < ARRAYSIZE( pPainSounds ); i++ )
		PRECACHE_SOUND((char *)pPainSounds[i]);
}	

//=========================================================
// AI Schedules Specific to this monster
//=========================================================
int CZombie::IRelationship( CBaseEntity *pTarget )
{
	return R_HT;
	if ( pTarget->pev->team != pev->team )
		return CBaseMonster::IRelationship( pTarget );

	return CBaseMonster::IRelationship( pTarget );
}

void CZombie :: Killed( entvars_t *pevAttacker, int iGib )
{
		ZatMarker=false;
		pev->maxspeed=NormalSpeed;
		pev->renderfx = kRenderFxNone; 
	    pev->renderamt = 255; 
        pev->rendercolor.x = 0 ; //r 
        pev->rendercolor.y = 0 ; //g 
        pev->rendercolor.z = 0 ; //b

		m_bloodColor = BLOOD_COLOR_RED;

        CBaseMonster :: Killed( pevAttacker, iGib );
}

void CZombie:: RunAI ( void )
{
	CBaseMonster :: RunAI();

	if (weapontype == 0)
	{
		if (RANDOM_LONG(1,3) == 1)
			weapontype = 2;
		else
			weapontype = 1;
	}
		

	if ( ZatMarker && ( gpGlobals->time - ZatMarkerTime > 3.0) )
	{
		ZatMarker=false;
		pev->maxspeed=NormalSpeed;
		pev->renderfx = kRenderFxNone; 
	    pev->renderamt = 255; 
        pev->rendercolor.x = 0 ; //r 
        pev->rendercolor.y = 0 ; //g 
        pev->rendercolor.z = 0 ; //b 
		m_bloodColor = BLOOD_COLOR_RED;
	}

	if (pev->deadflag == DEAD_DEAD)
	{
		pev->takedamage = DAMAGE_NO;
		UTIL_Remove( this );
	}

	if (!IsAlive() || pev->deadflag == DEAD_DEAD || pev->deadflag == DEAD_DYING)
		return;

	if (ZatMarker && !( gpGlobals->time - ZatMarkerTime > 3.0))
		return;

	CBaseEntity *pEntityx = NULL;
	CBasePlayer *pEnemy = NULL;
    int Nearist = 9000;
	int Crouchset;

	while ((pEntityx = UTIL_FindEntityByClassname( pEntityx, "player" )) != NULL)
        if (Endo_distance3d(pEntityx->pev->origin, pev->origin) < Nearist)
		{
			if (pEntityx->IsAlive() && pEntityx->pev->team != pev->team)
			{
			Nearist = Endo_distance3d(pEntityx->pev->origin, pev->origin);
			pEnemy = (CBasePlayer *)pEntityx;
			m_hEnemy = pEntityx;
			}
		}

	Vector Headview = pev->origin;
	Headview.z += 30;

	if (pEnemy != NULL && !Endo_DirectLosCheck(Headview, pEnemy->pev->origin))
		pEnemy = NULL;

    if (pEnemy != NULL)
	{
		int Run=false;
		if (weapontype == 1 || (weapontype == 2 /*&& (Nearist > 3000 || Nearist < 200)*/))
		{
		if (m_MonsterState == MONSTERSTATE_IDLE || m_MonsterState == MONSTERSTATE_NONE)
            Run = CBaseMonster::MoveToEnemy( ACT_RUN, 0.0 );
		}

		if (!Run || Nearist < 50) //melee stuff
		{
			m_MonsterState = MONSTERSTATE_IDLE;

			if (AttackCycle == 0 && Nearist < 50)
			{
				MakeIdealYaw(Headview);
				ChangeYaw(pev->yaw_speed);
			    pev->sequence = LookupSequence( "ref_shoot_crowbar" );
                pev->frame = 0;
				ResetSequenceInfo( );
				AttackCycle = 1;
				AttackTime = gpGlobals->time + 0.3;
			}
		}


	    //jumping stuff
			if (!( pev->flags & FL_ONGROUND ) && m_IdealActivity == ACT_HOP && pEnemy->pev->origin.z - pev->velocity.z > 300 && pev->velocity.z > 0)
                 Crouchset = 1;
 /*           if (m_JumpedTime < gpGlobals->time && ( pev->flags & FL_ONGROUND ) && ( pEnemy->pev->flags & FL_ONGROUND ))
			{
			    if ((pEnemy->pev->origin.z > pev->origin.z + 10 && Nearist < 500) || (!(pEnemy->pev->flags & FL_DUCKING) && pEnemy->pev->origin.z < pev->origin.z - 10 && Nearist < 1000))
				{
					MakeIdealYaw(Headview);
				    ChangeYaw(pev->yaw_speed);
					Vector Normalized = pEnemy->pev->origin;
                    Normalized.z = pev->origin.z;
					Vector Point = UTIL_VecToAngles(pev->origin - Normalized); 
	                Point.y += 180;
	                UTIL_MakeVectors( Point ); 
          	        Vector JumpAngle = gpGlobals->v_forward;
		            pev->velocity = pev->velocity + JumpAngle * 200;
					pev->velocity.z += 380 - ((pEnemy->pev->origin.z > pev->origin.z + 10)*100);
		            m_JumpedTime = gpGlobals->time + 1.5 + (RANDOM_LONG(0,10)/10);   
					m_IdealActivity = ACT_HOP;
				}
			}*/
			else if (m_IdealActivity == ACT_HOP && m_IdealActivity == ACT_CROUCH && ( pev->flags & FL_ONGROUND ))
			{
				m_IdealActivity = ACT_LAND;
				MakeIdealYaw(Headview);
				ChangeYaw(pev->yaw_speed);
				m_hEnemy = (CBaseEntity *)pEnemy;
			}


		if (AttackTime < gpGlobals->time && AttackCycle == 1) // more melee stuff
		{
				    MakeIdealYaw(Headview);
				    ChangeYaw(pev->yaw_speed);
				    AttackCycle = 0;
					if (!phOwner)
	                    phOwner = edict();
                    Swing();
					m_movementActivity = ACT_IDLE;
		}

		if (weapontype == 1) //throw knife
		{
		if (HasThrown == 2 && m_Throwtime && m_Throwtime < gpGlobals->time)
                HasThrown = 0;
		if (HasThrown == 1 && m_Throwtime && m_Throwtime < gpGlobals->time)
		{
			    m_movementActivity = ACT_IDLE;
				MakeIdealYaw(Headview);
				ChangeYaw(pev->yaw_speed);
                Throw( pEnemy->pev->origin );
				HasThrown++;
                m_Throwtime = gpGlobals->time + 60*2;
				m_hEnemy = (CBaseEntity *)pEnemy;
		}
		if (!HasThrown && Endo_DirectLosCheck(pev->origin, pEnemy->pev->origin) && Nearist < 600 && Nearist > 120 && m_Throwtime < gpGlobals->time)
		{
				if (RANDOM_LONG(1,4+((m_movementActivity != ACT_IDLE)*6)) == 1)
				{
				if ( m_IdealActivity == ACT_CROUCH )
			    pev->sequence = LookupSequence( "crouch_shoot_crowbar" );
		        else
			    pev->sequence = LookupSequence( "ref_shoot_crowbar" );
                pev->frame = 0;
				ResetSequenceInfo( );
				m_Throwtime = gpGlobals->time + 0.4;
				MakeIdealYaw(Headview);
				ChangeYaw(pev->yaw_speed);
				pev->angles.z = 0; pev->angles.x = 0;
				HasThrown++;
				}
				else
			        m_Throwtime = gpGlobals->time + 5.0 + (RANDOM_LONG(0,50)/10);
		}
		}
		
		if (weapontype == 2) // zatarc beam
		{
		if (HasThrown == 2 && m_Throwtime && m_Throwtime < gpGlobals->time)
                HasThrown = 0;
		if (HasThrown == 1 && m_Throwtime && m_Throwtime < gpGlobals->time)
		{
			    m_movementActivity = ACT_IDLE;
			    m_hEnemy = pEnemy;
				MakeIdealYaw(Headview);
				ChangeYaw(pev->yaw_speed);
                if (!phOwner)
	                phOwner = edict();

				Vector vecSrc = pev->origin + gpGlobals->v_forward * 8;

				MESSAGE_BEGIN( MSG_BROADCAST, SVC_TEMPENTITY );  //beam effect on fire
		        WRITE_BYTE( TE_BEAMPOINTS );
		        WRITE_COORD(vecSrc.x);
		        WRITE_COORD(vecSrc.y);
		        WRITE_COORD(vecSrc.z);
		        WRITE_COORD(pEnemy->pev->origin.x);
		        WRITE_COORD(pEnemy->pev->origin.y);
		        WRITE_COORD(pEnemy->pev->origin.z);
				WRITE_SHORT(m_spriteTexture );
		        WRITE_BYTE( 0 ); // framerate
		        WRITE_BYTE( 0 ); // framerate
		        WRITE_BYTE( 2 ); // life
				WRITE_BYTE( 5 );  // width
		        WRITE_BYTE( 0 );   // noise
		        WRITE_BYTE( 255 );   // r, g, b
		        WRITE_BYTE( 0 );   // r, g, b
		        WRITE_BYTE( 0 );   // r, g, b
		        WRITE_BYTE( 220);	// brightness
		        WRITE_BYTE( 0 );		// speed
	            MESSAGE_END();
	            m_hEnemy->TakeDamage( pEnemy->pev, VARS(phOwner), 30, DMG_ENERGYBEAM );

                EMIT_SOUND_DYN(ENT(pev), CHAN_BODY, "weapons/zar.wav", 1, ATTN_NORM, 0, 98 + RANDOM_LONG(0,3));

				HasThrown++;
                m_Throwtime = gpGlobals->time + 2.0;
				m_hEnemy = (CBaseEntity *)pEnemy;
		}
		if (!HasThrown && Endo_DirectLosCheck(pev->origin, pEnemy->pev->origin) && Nearist < 6000 && Nearist > 200 && m_Throwtime < gpGlobals->time)
		{
				if ( m_IdealActivity == ACT_CROUCH )
			        pev->sequence = LookupSequence( "crouch_shoot_hive" );
		        else
			        pev->sequence = LookupSequence( "ref_shoot_hive" );

                pev->frame = 0;
				ResetSequenceInfo( );
				m_hEnemy = pEnemy;
				m_Throwtime = gpGlobals->time;
				MakeIdealYaw(Headview);
				ChangeYaw(pev->yaw_speed);
				pev->angles.z = 0; pev->angles.x = 0;
				HasThrown++;
		}
		}
	}

	if (m_IdealActivity == ACT_CROUCH && m_JumpedTime > gpGlobals->time && pev->velocity.z < 0 && !( pev->flags & FL_ONGROUND ))
		Crouchset = 2;

	if (Crouchset == 2)
	{
		pev->origin.z += 17;
		m_IdealActivity = ACT_IDLE;
	    UTIL_SetSize( pev, Vector(-16,-16, -36), Vector(16, 16, 36) );
	}
	else if (Crouchset == 1)
	{
		m_IdealActivity = ACT_CROUCH;
		UTIL_SetSize( pev, VEC_DUCK_HULL_MIN, VEC_DUCK_HULL_MAX );
	}
    Crouchset = 0;
}


int CZombie::IgnoreConditions ( void )
{
	int iIgnore = CBaseMonster::IgnoreConditions();

	if ((m_Activity == ACT_MELEE_ATTACK1) || (m_Activity == ACT_MELEE_ATTACK1))
	{
#if 0
		if (pev->health < 20)
			iIgnore |= (bits_COND_LIGHT_DAMAGE|bits_COND_HEAVY_DAMAGE);
		else
#endif			
		if (m_flNextFlinch >= gpGlobals->time)
			iIgnore |= (bits_COND_LIGHT_DAMAGE|bits_COND_HEAVY_DAMAGE);
	}

	if ((m_Activity == ACT_SMALL_FLINCH) || (m_Activity == ACT_BIG_FLINCH))
	{
		if (m_flNextFlinch < gpGlobals->time)
			m_flNextFlinch = gpGlobals->time + ZOMBIE_FLINCH_DELAY;
	}

	return iIgnore;
	
}

void CZombie::Throw( Vector Target )
{

if (!phOwner)
	phOwner = edict();

Vector Point = UTIL_VecToAngles(Target - pev->origin);
UTIL_MakeVectors( Point );
Vector vecAimingx = gpGlobals->v_forward;
Vector vecSrcx = pev->origin + vecAimingx * 8;

TraceResult trx;
UTIL_TraceLine( vecSrcx, vecSrcx + vecAimingx * (Endo_distance3d(Target, pev->origin)-8), dont_ignore_monsters, ENT(pev), &trx );
//CBaseEntity *pOtherx = CBaseEntity::Instance(trx.pHit);	
 
CBaseEntity *pThrowingKnife = Create( "weapon_couteau", trx.vecEndPos, vecSrcx, CBaseEntity :: Instance(phOwner)->edict() );
pThrowingKnife->pev->angles.y = pev->angles.y;
pThrowingKnife->pev->angles.x = pev->angles.x;
pThrowingKnife->pev->angles.z = pev->angles.z;
pThrowingKnife->pev->velocity = gpGlobals->v_forward * (100) + gpGlobals->v_forward * (30);

CBaseEntity *pOtherx = NULL;
CBaseEntity *pTargeted = NULL;
while ((pOtherx = UTIL_FindEntityByClassname( pOtherx, "player" )) != NULL)
        if (Endo_distance3d(trx.vecEndPos, pOtherx->pev->origin) < 12)
            pTargeted = pOtherx;

if (pTargeted && pTargeted != NULL && pTargeted->IsAlive())
{	
	   pTargeted->TakeDamage( pTargeted->pev, VARS(phOwner), 40, DMG_CLUB );

				switch( RANDOM_LONG(0,2) )
				{
				case 0:
					EMIT_SOUND(ENT(pTargeted->pev), CHAN_ITEM, "weapons/cbar_hitbod1.wav", 1, ATTN_NORM); break;
				case 1:
					EMIT_SOUND(ENT(pTargeted->pev), CHAN_ITEM, "weapons/cbar_hitbod2.wav", 1, ATTN_NORM); break;
				case 2:
					EMIT_SOUND(ENT(pTargeted->pev), CHAN_ITEM, "weapons/cbar_hitbod3.wav", 1, ATTN_NORM); break;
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

}

int CZombie::Swing( void )
{
	TraceResult tr;
  
	UTIL_MakeVectors(pev->v_angle);
	Vector vecSrc	= GetGunPosition( );
	Vector vecEnd	= vecSrc + gpGlobals->v_forward * 32;

	UTIL_TraceLine( vecSrc, vecEnd, dont_ignore_monsters, ENT( pev ), &tr );

	if ( tr.flFraction >= 1.0 )
	{
		UTIL_TraceHull( vecSrc, vecEnd, dont_ignore_monsters, head_hull, ENT( pev ), &tr );
		if ( tr.flFraction < 1.0 )
		{
			// Calculate the point of intersection of the line (or hull) and the object we hit
			// This is and approximation of the "best" intersection
			CBaseEntity *pHit = CBaseEntity::Instance( tr.pHit );
			if ( !pHit || pHit->IsBSPModel() )
				FindHullIntersection2( vecSrc, tr, VEC_DUCK_HULL_MIN, VEC_DUCK_HULL_MAX, edict() );
			vecEnd = tr.vecEndPos;	// This is the point on the actual surface (the hull could have hit space)
		}
	}

	if (!( tr.flFraction >= 1.0 ))
	{
		CBaseEntity *pEntity = CBaseEntity::Instance(tr.pHit);

		if (!phOwner)
	        phOwner = edict();

        //pEntity->TraceAttack( VARS(phOwner), gSkillData.plrDmgCouteau / 2, gpGlobals->v_forward, &tr, DMG_SLASH ); 
          pEntity->TakeDamage( VARS(phOwner), pEntity->pev, gSkillData.plrDmgCouteau / 2, DMG_CLUB );
		if (pEntity->IsPlayer())
		{
				switch( RANDOM_LONG(0,2) )
				{
				case 0:
					EMIT_SOUND(ENT(pev), CHAN_BODY, "weapons/cbar_hitbod1.wav", 1, ATTN_NORM); break;
				case 1:
					EMIT_SOUND(ENT(pev), CHAN_BODY, "weapons/cbar_hitbod2.wav", 1, ATTN_NORM); break;
				case 2:
					EMIT_SOUND(ENT(pev), CHAN_BODY, "weapons/cbar_hitbod3.wav", 1, ATTN_NORM); break;
				}
		}
        else
		{
/*			switch( RANDOM_LONG(0,1) )
			{
			case 0:
				EMIT_SOUND_DYN(ENT(pev), CHAN_BODY, "weapons/cbar_hit1.wav", 1, ATTN_NORM, 0, 98 + RANDOM_LONG(0,3)); 
				break;
			case 1:
				EMIT_SOUND_DYN(ENT(pev), CHAN_BODY, "weapons/cbar_hit2.wav", 1, ATTN_NORM, 0, 98 + RANDOM_LONG(0,3)); 
				break;
			}*/
		}
        return TRUE;
	}

	return FALSE;
}