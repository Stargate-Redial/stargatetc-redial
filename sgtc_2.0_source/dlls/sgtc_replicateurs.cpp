#include	"extdll.h"
#include	"util.h"
#include	"cbase.h"
#include	"monsters.h"
#include	"schedule.h"
#include	"game.h"


class CReplicateurMonster : public CBaseMonster
{
public:
	void Spawn( void );
	void Precache( void );
	void SetYawSpeed ( void );
	Vector Center( void );
	Vector BodyTarget( const Vector &posSrc );
	int  Classify ( void );
	void EXPORT ReplicateurThink( void );
};
LINK_ENTITY_TO_CLASS( monster_replicateur, CReplicateurMonster );
//====//
//BIG //
//====//
void CReplicateurMonster :: ReplicateurThink( void )
{
	CBaseEntity *plr = UTIL_FindEntityByClassname( NULL, "info_player_deathmatch" );
	
//	pev->velocity.x=50;
//	pev->velocity.y=50;
//	pev->velocity.z=5;
	pev->velocity=(pev->origin - plr->pev->origin).Normalize() * 50;
	pev->velocity.z=5;
	pev->nextthink += 0.1;
	
	/*if ( !plr )
	return;*/
	/*CBasePlayer *BestPlayer = NULL;
	for ( int i = 1; i <= gpGlobals->maxClients; i++ )
	{
		CBaseEntity *plr = UTIL_PlayerByIndex( i );
		if ( plr ) 
		{

			pev->velocity.x=50;
			pev->velocity.y=50;
			pev->velocity.z=5;
			//(pev->origin - plr->pev->origin).Normalize() * 200;
			pev->nextthink += RANDOM_FLOAT(0.1, 0.4);
		}
		else
		{
			pev->velocity.x=-50;
			pev->velocity.y=-50;
			pev->velocity.z=5;
			//(pev->origin - plr->pev->origin).Normalize() * 200;
			pev->nextthink += RANDOM_FLOAT(0.1, 0.4);
		}

	}*/
}

//=========================================================
// Classify - indicates this monster's place in the 
// relationship table.
//=========================================================
int	CReplicateurMonster :: Classify ( void )
{
	return	CLASS_REPLICATEUR;
}

//=========================================================
// Center - returns the real center of the headcrab.  The 
// bounding box is much larger than the actual creature so 
// this is needed for targeting
//=========================================================
Vector CReplicateurMonster :: Center ( void )
{
	return Vector( pev->origin.x, pev->origin.y, pev->origin.z + 6 );
}


Vector CReplicateurMonster :: BodyTarget( const Vector &posSrc ) 
{ 
	return Center( );
}

//=========================================================
// SetYawSpeed - allows each sequence to have a different
// turn rate associated with it.
//=========================================================
void CReplicateurMonster :: SetYawSpeed ( void )
{
	int ys;

	switch ( m_Activity )
	{
	case ACT_IDLE:			
		ys = 30;
		break;
	case ACT_RUN:			
	case ACT_WALK:			
		ys = 20;
		break;
	case ACT_TURN_LEFT:
	case ACT_TURN_RIGHT:
		ys = 60;
		break;
	case ACT_RANGE_ATTACK1:	
		ys = 30;
		break;
	default:
		ys = 30;
		break;
	}

	pev->yaw_speed = ys;
}

//=========================================================
// Spawn
//=========================================================
void CReplicateurMonster :: Spawn()
{
	Precache( );

	SET_MODEL(ENT(pev), "models/headcrab.mdl");
	UTIL_SetSize(pev, Vector(-12, -12, 0), Vector(12, 12, 24));

	pev->solid			= SOLID_SLIDEBOX;
	pev->movetype		= MOVETYPE_STEP;
	m_bloodColor		= DONT_BLEED;
	pev->effects		= 0;
	pev->health			= gSkillData.headcrabHealth;
	pev->view_ofs		= Vector ( 0, 0, 20 );// position of the eyes relative to monster's origin.
	pev->yaw_speed		= 5;//!!! should we put this in the monster's changeanim function since turn rates may vary with state/anim?
	m_flFieldOfView		= 0.5;// indicates the width of this monster's forward view cone ( as a dotproduct result )
	m_MonsterState		= MONSTERSTATE_NONE;

	SetThink( &CReplicateurMonster ::ReplicateurThink );
	SetThink( &CBaseMonster::MonsterInitThink );
	//MonsterInit();
	
	//if (!g_pGameRules->FAllowMonsters())
	//{
	//	pev->flags |= FL_KILLME;		// Post this because some monster code modifies class data after calling this function
//		REMOVE_ENTITY(ENT(pev));
	//	return;
	//}

	// Set fields common to all monsters
	pev->effects		= 0;
	pev->takedamage		= DAMAGE_AIM;
	pev->ideal_yaw		= pev->angles.y;
	pev->max_health		= pev->health;
	pev->deadflag		= DEAD_NO;
	m_IdealMonsterState	= MONSTERSTATE_IDLE;// Assume monster will be idle, until proven otherwise

	m_IdealActivity = ACT_IDLE;

	SetBits (pev->flags, FL_MONSTER);
	if ( pev->spawnflags & SF_MONSTER_HITMONSTERCLIP )
		pev->flags |= FL_MONSTERCLIP;
	
	ClearSchedule();
	RouteClear();
	InitBoneControllers( ); // FIX: should be done in Spawn

	m_iHintNode			= -1;

	m_afMemory			= MEMORY_CLEAR;

	m_hEnemy			= NULL;

	m_flDistTooFar		= 1024.0;
	m_flDistLook		= 2048.0;

	// set eye position
	SetEyePosition();

	//SetThink( MonsterInitThink );
	pev->nextthink = gpGlobals->time + 0.1;
	SetUse ( &CBaseMonster::MonsterUse );
}

//=========================================================
// Precache - precaches all resources this monster needs
//=========================================================
void CReplicateurMonster :: Precache()
{
	PRECACHE_MODEL("models/headcrab.mdl");
}	
