//sgtc

#include "extdll.h"
#include "util.h"
#include "cbase.h"
#include "monsters.h"
#include "weapons.h"
#include "nodes.h"
#include "player.h"
#include "soundent.h"
#include "gamerules.h"

enum m_replic_e{
	REPLICMONSTER_IDLE1 = 0,
	REPLICMONSTER_IDLE2,
	REPLICMONSTER_IDLE3,
	REPLICMONSTER_WALK,
	REPLICMONSTER_RUN,
	REPLICMONSTER_ANGRY,
	REPLICMONSTER_FLINCH,
	REPLICMONSTER_DIEBACK,
	REPLICMONSTER_180_LEFT,
	REPLICMONSTER_180_RIGHT,
	REPLICMONSTER_JUMP,
	REPLICMONSTER_JUMPVAR1,
	REPLICMONSTER_JUMPVAR2,
	REPLICMONSTER_YAWADJUST,
	REPLICMONSTER_HCRAB1,
	REPLICMONSTER_HCRAB2,
	REPLICMONSTER_HEADIDLE,
	REPLICMONSTER_CRASHIDLE,
	REPLICMONSTER_CRASH,
	REPLICMONSTER_STRUGGLEIDLE,
	REPLICMONSTER_STRUGGLE
};

#ifndef CLIENT_DLL

class CReplicMonster : public CBaseMonster
{
	void Spawn( void );
	void Precache( void );
	int  Classify( void );
	void EXPORT SuperBounceTouch( CBaseEntity *pOther );
	void EXPORT HuntThink( void );
	int  BloodColor( void ) { return DONT_BLEED; }
	void Killed( entvars_t *pevAttacker, int iGib );
	void GibMonster( void );
	CBaseEntity *BestVisibleEnemy ( void );

	virtual int		Save( CSave &save ); 
	virtual int		Restore( CRestore &restore );
	
	static	TYPEDESCRIPTION m_SaveData[];

	static float m_flNextBounceSoundTime;

	// CBaseEntity *m_pTarget;
	float m_flDie;
	Vector m_vecTarget;
	float m_flNextHunt;
	float m_flNextHit;
	Vector m_posPrev;
	EHANDLE m_hOwner;
	int  m_iMyClass;
	float nextflinch;
	int lives;
};

float CReplicMonster::m_flNextBounceSoundTime = 0;

LINK_ENTITY_TO_CLASS( monster_replic, CReplicMonster );
TYPEDESCRIPTION	CReplicMonster::m_SaveData[] = 
{
	DEFINE_FIELD( CReplicMonster, m_flDie, FIELD_TIME ),
	DEFINE_FIELD( CReplicMonster, m_vecTarget, FIELD_VECTOR ),
	DEFINE_FIELD( CReplicMonster, m_flNextHunt, FIELD_TIME ),
	DEFINE_FIELD( CReplicMonster, m_flNextHit, FIELD_TIME ),
	DEFINE_FIELD( CReplicMonster, m_posPrev, FIELD_POSITION_VECTOR ),
	DEFINE_FIELD( CReplicMonster, m_hOwner, FIELD_EHANDLE ),
};

IMPLEMENT_SAVERESTORE( CReplicMonster, CBaseMonster );

#define replic_DEATH_DELAY	20.0

int CReplicMonster :: Classify ( void )
{
	if (m_iMyClass != 0)
		return m_iMyClass; // protect against recursion

	if (m_hEnemy != NULL)
	{
		m_iMyClass = CLASS_INSECT; // no one cares about it
		switch( m_hEnemy->Classify( ) )
		{
			case CLASS_PLAYER:
			case CLASS_HUMAN_PASSIVE:
			case CLASS_HUMAN_MILITARY:
				m_iMyClass = 0;
				return CLASS_ALIEN_MILITARY; // barney's get mad, grunts get mad at it
		}
		m_iMyClass = 0;
	}

	return CLASS_ALIEN_BIOWEAPON;
}

void CReplicMonster :: Spawn( void )
{
	Precache( );
	// motor
    pev->classname = MAKE_STRING("monster_replic");
	SET_MODEL(ENT(pev), "models/replic.mdl");
	pev->movetype = MOVETYPE_STEP;
	pev->solid = SOLID_SLIDEBOX;
	pev->takedamage		= DAMAGE_YES;
	UTIL_SetSize(pev, Vector( -16, -16, 0), Vector(16, 16, 16));
	UTIL_SetOrigin( pev, pev->origin );

	SetTouch( &CReplicMonster ::SuperBounceTouch );
	SetThink( &CReplicMonster ::HuntThink );
	pev->nextthink = gpGlobals->time + 0.1;
	m_flNextHunt = gpGlobals->time + 1E6;

	pev->flags |= FL_MONSTER;
	pev->takedamage		= DAMAGE_YES;
	pev->health			= 30;
	pev->gravity		= 0.5;
	pev->friction		= 0.5;
    pev->maxspeed       = 40;
	pev->dmg = 75;
	pev->team = 10;

	m_flFieldOfView = 0; // 180 degrees

	if ( pev->owner )
		m_hOwner = Instance( pev->owner );

	m_flNextBounceSoundTime = gpGlobals->time;// reset each time a snark is spawned.

	pev->sequence = REPLICMONSTER_IDLE1;
	ResetSequenceInfo( );
}

void CReplicMonster::Precache( void )
{
	PRECACHE_MODEL("models/replic.mdl");
	//PRECACHE_SOUND("");
}


void CReplicMonster :: Killed( entvars_t *pevAttacker, int iGib )
{
	pev->nextthink = gpGlobals->time + 5.0;
	pev->sequence = REPLICMONSTER_DIEBACK;
	pev->velocity = Vector(0,0,0);

	//remove this line to enable legal reps
  /*  int i=0;
	while (i == 0) {}*/


	lives++;
	if (lives > 3)
	{		
	pev->nextthink = gpGlobals->time + 0.1;
	SetThink( &CBaseEntity::SUB_Remove );
	SetTouch( NULL );
	pev->takedamage = DAMAGE_NO;
	if (m_hOwner != NULL)
		pev->owner = m_hOwner->edict();
	CBaseMonster :: Killed( pevAttacker, GIB_NEVER );
	}
}

void CReplicMonster :: GibMonster( void )
{
	//EMIT_SOUND_DYN(ENT(pev), CHAN_VOICE, "common/bodysplat.wav", 0.75, ATTN_NORM, 0, 200);		
}



void CReplicMonster::HuntThink( void )
{
	// ALERT( at_console, "think\n" );
	// ALERT( at_console, "%s\n", ( (CBasePlayer *)Instance( VARS(pev->owner) ))->m_szTeamName );

	if (!IsInWorld())
	{
		SetTouch( NULL );
		UTIL_Remove( this );
		return;
	}
	
	StudioFrameAdvance( );
	pev->nextthink = gpGlobals->time + 0.1;

	// float
	if (pev->waterlevel != 0)
	{
		pev->velocity = pev->velocity * 0.9;
		pev->velocity.z += 8.0;
	}

	// return if not time to hunt
	if (m_flNextHunt > gpGlobals->time)
		return;

	m_flNextHunt = gpGlobals->time + 2.0;
	
	CBaseEntity *pOther = NULL;
	Vector vecDir;
	TraceResult tr;

	Vector vecFlat = pev->velocity;
	vecFlat.z = 0;
	vecFlat = vecFlat.Normalize( );

	UTIL_MakeVectors( pev->angles );

	if (m_hEnemy == NULL || !m_hEnemy->IsAlive())
	{
		// find target, bounce a bit towards it.
		Look( 512 );
		m_hEnemy = BestVisibleEnemy( );
	}

	// squeek if it's about time blow up
	if ((m_flDie - gpGlobals->time <= 0.5) && (m_flDie - gpGlobals->time >= 0.3))
	{
		//EMIT_SOUND_DYN(ENT(pev), CHAN_VOICE, "weapons/replic1.wav", 1, ATTN_NORM, 0, 100 + RANDOM_LONG(0,0x3F));
		//CSoundEnt::InsertSound ( bits_SOUND_COMBAT, pev->origin, 256, 0.25 );
	}

	// higher pitch as squeeker gets closer to detonation time
	float flpitch = 155.0 - 60.0 * ((m_flDie - gpGlobals->time) / replic_DEATH_DELAY);
	if (flpitch < 80)
		flpitch = 80;

	if (m_hEnemy != NULL)
	{
		if (FVisible( m_hEnemy ))
		{
			vecDir = m_hEnemy->EyePosition() - pev->origin;
			m_vecTarget = vecDir.Normalize( );
		}

		float flVel = pev->velocity.Length();
		/*float flAdj = 50.0 / (flVel + 10.0);

		if (flAdj > 1.2)
			flAdj = 1.2;*/
		
		// ALERT( at_console, "think : enemy\n");

		// ALERT( at_console, "%.0f %.2f %.2f %.2f\n", flVel, m_vecTarget.x, m_vecTarget.y, m_vecTarget.z );

		pev->velocity = pev->velocity /** flAdj*/ + m_vecTarget * (pev->maxspeed*2);
	}

	if (pev->flags & FL_ONGROUND)
	{
		pev->avelocity = Vector( 0, 0, 0 );
	}
	else
	{
		if (pev->avelocity == Vector( 0, 0, 0))
		{
			pev->avelocity.x = RANDOM_FLOAT( -5, 5 );
			pev->avelocity.z = RANDOM_FLOAT( -5, 5 );
		}
	}

	if ((pev->origin - m_posPrev).Length() < 1.0)
	{
		pev->velocity.x = RANDOM_FLOAT( -100, 100 );
		pev->velocity.y = RANDOM_FLOAT( -100, 100 );
	}
	m_posPrev = pev->origin;

	pev->angles = UTIL_VecToAngles( pev->velocity );
	pev->angles.z = 0;
	pev->angles.x = 0;

	if ((pev->flags & FL_ONGROUND) && pev->velocity.x != 0 && pev->velocity.y != 0 && pev->velocity.z != 0)
		pev->sequence = REPLICMONSTER_WALK;
	else
	{
		if (RANDOM_LONG(10,0) < 4)
		{
			if (nextflinch < gpGlobals->time)
               pev->sequence = REPLICMONSTER_IDLE3;
			else
			pev->sequence = REPLICMONSTER_IDLE1;
		}
		else
		pev->sequence = REPLICMONSTER_IDLE1;
		
		nextflinch = gpGlobals->time + RANDOM_LONG(10,15);
	}
}

CBaseEntity *CReplicMonster :: BestVisibleEnemy ( void )
{
	CBaseEntity	*pReturn;
	CBaseEntity	*pNextEnt;
	int			iNearest;
	int			iDist;
	int			iBestRelationship;

	iNearest = 8192;// so first visible entity will become the closest.
	pNextEnt = m_pLink;
	pReturn = NULL;
	iBestRelationship = R_NO;

	while ( pNextEnt != NULL )
	{
		if ( pNextEnt->IsAlive() )
		{
				iDist = ( pNextEnt->pev->origin - pev->origin ).Length();
				
				if ( iDist <= iNearest )
				{
					iNearest = iDist;
					iBestRelationship = IRelationship ( pNextEnt );
					pReturn = pNextEnt;
				}
		}

		pNextEnt = pNextEnt->m_pLink;
	}

	return pReturn;
}

void CReplicMonster::SuperBounceTouch( CBaseEntity *pOther )
{
	TraceResult tr = UTIL_GetGlobalTrace( );

	// don't hit other replicators
	if ( pOther->pev->classname == pev->classname)
		return;

	// at least until we've bounced once
	//pev->owner = NULL;

	pev->angles.x = 0;
	pev->angles.z = 0;

	// avoid bouncing too much
	if (m_flNextHit > gpGlobals->time)
		return;

	if ( pOther->pev->takedamage && m_flNextAttack < gpGlobals->time )
	{
		// attack!

		// make sure it's me who has touched them
		if (tr.pHit == pOther->edict())
		{
			// and it's not another squeakgrenade
			if (tr.pHit->v.modelindex != pev->modelindex)
			{
				// ALERT( at_console, "hit enemy\n");
				ClearMultiDamage( );
				pOther->TraceAttack(pev, /*gSkillData.snarkDmgBite replic dmg*/ 60, gpGlobals->v_forward, &tr, DMG_SLASH ); 
				if (m_hOwner != NULL)
					ApplyMultiDamage( pev, m_hOwner->pev );
				else
					ApplyMultiDamage( pev, pev );


				pev->dmg += gSkillData.snarkDmgPop; // add more explosion damage
				// m_flDie += 2.0; // add more life

				// make bite sound
		        float flRndSound = RANDOM_FLOAT ( 0 , 1 );

		        if ( flRndSound <= 0.50 )
			        //EMIT_SOUND_DYN(ENT(pev), CHAN_VOICE, "weapons/replic1.wav", 1, ATTN_NORM, 0, (int)flpitch);		
		        //else 
			        //EMIT_SOUND_DYN(ENT(pev), CHAN_VOICE, "weapons/replic2.wav", 1, ATTN_NORM, 0, (int)flpitch);
				//EMIT_SOUND_DYN(ENT(pev), CHAN_WEAPON, "squeek/sqk_deploy1.wav", 1.0, ATTN_NORM, 0, (int)flpitch);
				m_flNextAttack = gpGlobals->time + 0.5;
			}
		}
		else
		{
			// ALERT( at_console, "been hit\n");
		}
	}

	m_flNextHit = gpGlobals->time + 0.1;
	m_flNextHunt = gpGlobals->time;

	if ( g_pGameRules->IsMultiplayer() )
	{
		// in multiplayer, we limit how often snarks can make their bounce sounds to prevent overflows.
		if ( gpGlobals->time < m_flNextBounceSoundTime )
		{
			// too soon!
			return;
		}
	}

	if (!(pev->flags & FL_ONGROUND))
	{
		// play bounce sound
		float flRndSound = RANDOM_FLOAT ( 0 , 1 );

		//if ( flRndSound <= 0.50 )
			//EMIT_SOUND_DYN(ENT(pev), CHAN_VOICE, "weapons/replic1.wav", 1, ATTN_NORM, 0, (int)flpitch);		
		//else 
			//EMIT_SOUND_DYN(ENT(pev), CHAN_VOICE, "weapons/replic2.wav", 1, ATTN_NORM, 0, (int)flpitch);
		//CSoundEnt::InsertSound ( bits_SOUND_COMBAT, pev->origin, 256, 0.25 );
	}
	else
	{
		// skittering sound
		//CSoundEnt::InsertSound ( bits_SOUND_COMBAT, pev->origin, 100, 0.1 );
	}

	m_flNextBounceSoundTime = gpGlobals->time + 0.5;// half second.
}

#endif