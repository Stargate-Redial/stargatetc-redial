#include "extdll.h"
#include "util.h"
#include "cbase.h"
#include "player.h"
#include "saverestore.h"
#include "trains.h"			// trigger_camera has train functionality
#include "gamerules.h"
#include "triggers.h"
#include "game.h"

extern bool hasplayed;
extern int GameModeSet;

class CTriggerRandom : public CTriggerMultiple
{
public:
	
	void KeyValue( KeyValueData *pkvd );

	void Spawn( void );
	void EXPORT RandomThink ( void );

	float maxperiod;
	float minperiod;
};

LINK_ENTITY_TO_CLASS( trigger_random, CTriggerRandom );

void CTriggerRandom::Spawn( void )
{
	m_flWait = -1;
	
	SetThink( &CTriggerRandom::RandomThink );
	CTriggerMultiple :: Spawn();
	pev->nextthink = gpGlobals->time + RANDOM_FLOAT(minperiod,maxperiod);
	SetThink( &CTriggerRandom::RandomThink );
}

void CTriggerRandom::RandomThink( void )
{	
	if (!FStringNull(pev->noise))
		EMIT_SOUND(ENT(pev), CHAN_VOICE, (char*)STRING(pev->noise), 1, ATTN_NORM);

// don't trigger again until reset
// pev->takedamage = DAMAGE_NO;


	SUB_UseTargets( this, USE_TOGGLE, 0 );


	pev->nextthink = gpGlobals->time + RANDOM_FLOAT(minperiod,maxperiod);
}

void CTriggerRandom::KeyValue( KeyValueData *pkvd )
{
	if (FStrEq(pkvd->szKeyName, "minperiod"))
	{
		minperiod = atof( pkvd->szValue );
		pkvd->fHandled = TRUE;
	}
	else if (FStrEq(pkvd->szKeyName, "maxperiod"))
	{
		maxperiod = atof( pkvd->szValue );
		pkvd->fHandled = TRUE;
	}
	else
		CBaseTrigger::KeyValue( pkvd );
}

class CTriggerGoal : public CBaseTrigger
{
public:
	void EXPORT GoalTouch ( CBaseEntity *pOther );
	void Spawn( void );

	void KeyValue( KeyValueData *pkvd );

	int m_team;
};

LINK_ENTITY_TO_CLASS( trigger_goal, CTriggerGoal );

void CTriggerGoal :: Spawn( void )
{
	pev->solid = SOLID_TRIGGER;
	pev->movetype = MOVETYPE_NONE;
	SET_MODEL(ENT(pev), STRING(pev->model));// set size and link into world
	pev->model = NULL;
	pev->modelindex = 0;
	SetTouch( &CTriggerGoal ::GoalTouch );
}

void CTriggerGoal :: GoalTouch( CBaseEntity *pOther )
{
	if (!UTIL_IsMasterTriggered(m_sMaster,pOther))
		return;

	if (hasplayed || GameModeSet == 2)
		return;

	int x_team=0;

	if (m_team == 1)
		x_team = 2;
	else if (m_team == 2)
		x_team = 1;

	if (m_team)
	{
		if ( pOther->IsPlayer() && pOther->IsAlive())
		{
			if ( pOther->pev->team == m_team  )
				return;

			g_pGameRules->Goal( x_team );
		}
	}
}

void CTriggerGoal::KeyValue( KeyValueData *pkvd )
{
	if (FStrEq(pkvd->szKeyName, "m_team"))
	{
		m_team = atoi( pkvd->szValue );
		pkvd->fHandled = TRUE;
	}
	else
		CBaseTrigger::KeyValue( pkvd );
}



class CEnvParticule : public CBaseAnimating
{
public:
	void Spawn( void );
	void Reset( void );
	void SendValue( void );
	void SendValueTo( CBasePlayer *pPlayer );
	void KeyValue( KeyValueData *pkvd );
	void Use( CBaseEntity *pActivator, CBaseEntity *pCaller, USE_TYPE useType, float value );

public:
	int nombre;
	vec3_t acceleration;
	vec3_t v0;
	vec3_t ecart;
	vec_t taille[2];
	vec_t couleur[4];
	float tempsVie;
	float bounce;
	int sprite;
	int type;
	int idx;
};

LINK_ENTITY_TO_CLASS( env_particule, CEnvParticule );

extern int gmsgEnvParticule;
extern int gmsgChangeParticuleState;

void CEnvParticule :: Spawn( )
{
	pev->solid = SOLID_NOT;
	pev->movetype = MOVETYPE_NONE;
	SET_MODEL(ENT(pev), STRING(pev->model));// set size and link into world
	pev->model = NULL;
	pev->modelindex = 0;
	SaveInit();
}

void CEnvParticule :: Reset( )
{
	CBaseEntity::Reset( );
	MESSAGE_BEGIN( MSG_ALL, gmsgChangeParticuleState);
		WRITE_BYTE( idx );
		//if (!id || !pev->spawnflags)
	//		ALERT( at_console, "hl_id : %d spawn %d\n", id,pev->spawnflags);
		WRITE_BYTE( pev->spawnflags );
	MESSAGE_END();
}

void CEnvParticule :: Use( CBaseEntity *pActivator, CBaseEntity *pCaller, USE_TYPE useType, float value )
{
//	if (m_iStyle >= 32)
//	{
		if ( !ShouldToggle( useType, !FBitSet(pev->spawnflags, SF_PARTICULE_OFF) ) )
			return;

		if (FBitSet(pev->spawnflags, SF_PARTICULE_OFF))
		{
			ClearBits(pev->spawnflags, SF_PARTICULE_OFF);
		}
		else
		{
			SetBits(pev->spawnflags, SF_PARTICULE_OFF);
		}
//	}
	MESSAGE_BEGIN( MSG_ALL, gmsgChangeParticuleState );
		WRITE_BYTE( idx );
		WRITE_BYTE( pev->spawnflags);
	MESSAGE_END();
}

void CEnvParticule :: SendValueTo( CBasePlayer *pPlayer )
{
	MESSAGE_BEGIN( MSG_ONE, gmsgEnvParticule, NULL, pPlayer->pev);
		WRITE_COORD( pev->absmin.x );
		WRITE_COORD( pev->absmin.y );
		WRITE_COORD( pev->absmin.z );
		WRITE_COORD( pev->absmax.x );
		WRITE_COORD( pev->absmax.y );
		WRITE_COORD( pev->absmax.z );
		WRITE_COORD( acceleration.x );
		WRITE_COORD( acceleration.y );
		WRITE_COORD( acceleration.z );
		WRITE_COORD( v0.x );
		WRITE_COORD( v0.y );
		WRITE_COORD( v0.z );
		WRITE_COORD( ecart.x );
		WRITE_COORD( ecart.y );
		WRITE_COORD( ecart.z );
		WRITE_BYTE( couleur[0] );
		WRITE_BYTE( couleur[1] );
		WRITE_BYTE( couleur[2]);
		WRITE_BYTE( couleur[3] );
		WRITE_COORD( taille[0] );
		WRITE_COORD( taille[1] );
		WRITE_COORD( tempsVie );
		WRITE_COORD( bounce );
		WRITE_BYTE( sprite );
		WRITE_BYTE( type );
		WRITE_SHORT( nombre );
		WRITE_BYTE( idx );
	MESSAGE_END();
	//ALERT( at_console, "%d, %d, %d, %d\n", couleur[0], couleur[1], couleur[2], couleur[3]);
}

void CEnvParticule :: SendValue( )
{
	MESSAGE_BEGIN( MSG_ALL, gmsgEnvParticule );
		WRITE_COORD( pev->absmin.x );
		WRITE_COORD( pev->absmin.y );
		WRITE_COORD( pev->absmin.z );
		WRITE_COORD( pev->absmax.x );
		WRITE_COORD( pev->absmax.y );
		WRITE_COORD( pev->absmax.z );
		WRITE_COORD( acceleration.x );
		WRITE_COORD( acceleration.y );
		WRITE_COORD( acceleration.z );
		WRITE_COORD( v0.x );
		WRITE_COORD( v0.y );
		WRITE_COORD( v0.z );
		WRITE_COORD( ecart.x );
		WRITE_COORD( ecart.y );
		WRITE_COORD( ecart.z );
		WRITE_BYTE( couleur[0] );
		WRITE_BYTE( couleur[1] );
		WRITE_BYTE( couleur[2]);
		WRITE_BYTE( couleur[3] );
		WRITE_COORD( taille[0] );
		WRITE_COORD( taille[1] );
		WRITE_COORD( tempsVie );
		WRITE_COORD( bounce );
		WRITE_BYTE( sprite );
		WRITE_BYTE( type );
		WRITE_SHORT( nombre );
		WRITE_BYTE( idx );
	MESSAGE_END();
}

void CEnvParticule::KeyValue( KeyValueData *pkvd )
{
	if (FStrEq(pkvd->szKeyName, "nombre"))
	{
		nombre = atoi( pkvd->szValue );
		pkvd->fHandled = TRUE;
	}
	if (FStrEq(pkvd->szKeyName, "id"))
	{
		idx = atoi( pkvd->szValue );
		pkvd->fHandled = TRUE;
	}
	else if (FStrEq(pkvd->szKeyName, "acceleration"))
	{
		float x, y, z;
		int j;
		j = sscanf( pkvd->szValue, "%f %f %f\n", &x, &y, &z);
		
		if (j == 3)
		{
			acceleration.x=x;
			acceleration.y=y;
			acceleration.z=z;
		}
		else
		{
			acceleration.x=0;
			acceleration.y=0;
			acceleration.z=-1;
		}

		pkvd->fHandled = TRUE;
	}
	else if (FStrEq(pkvd->szKeyName, "v0"))
	{
		float x, y, z;
		int j;
		j = sscanf( pkvd->szValue, "%f %f %f\n", &x, &y, &z);
		
		if (j == 3)
		{
			v0.x=x;
			v0.y=y;
			v0.z=z;
		}
		else
		{
			v0.x=0;
			v0.y=0;
			v0.z=-100;
		}

		pkvd->fHandled = TRUE;
	}
	else if (FStrEq(pkvd->szKeyName, "ecart"))
	{
		float x, y, z;
		int j;
		j = sscanf( pkvd->szValue, "%f %f %f\n", &x, &y, &z);
		
		if (j == 3)
		{
			ecart.x=x;
			ecart.y=y;
			ecart.z=z;
		}
		else
		{
			ecart.x=5.0;
			ecart.y=5.0;
			ecart.z=1.0;
		}

		pkvd->fHandled = TRUE;
	}
	else if (FStrEq(pkvd->szKeyName, "taille"))
	{
		int largeur, hauteur;
		int j;
		j = sscanf( pkvd->szValue, "%d %d\n", &largeur, &hauteur);
		
		if (j == 2)
		{
			taille[0]=largeur;
			taille[1]=hauteur;
		}
		else
		{
			taille[0]=3;
			taille[1]=3;
		}
//		ALERT( at_console, "taille %d, %d j: %d \n", taille[0], taille[1], j );
		pkvd->fHandled = TRUE;
	}
	else if (FStrEq(pkvd->szKeyName, "_couleur"))
	{
		int r, g, b, a;
		int j;
		j = sscanf( pkvd->szValue, "%d %d %d %d\n", &r, &g, &b, &a );
//		ALERT( at_console, "_couleur : %d, %d, %d, %d", r,g,b,a);
		if (j == 4)
		{
			couleur[0] = r;//( float(r) * 1.0/ 255.0 );
			couleur[1] = g;//( float(g) * 1.0/ 255.0 );
			couleur[2] = b;//( float(b) * 1.0/ 255.0 );
			couleur[3] = a;//( float(a) * 1.0/ 255.0 );// / 255.0
		}
//		ALERT( at_console, "couleur : %f, %f, %f, %f\n", couleur[0], couleur[1], couleur[2], couleur[3]);
		pkvd->fHandled = TRUE;
	}
	else if (FStrEq(pkvd->szKeyName, "vie"))
	{
		tempsVie = atof( pkvd->szValue );
		pkvd->fHandled = TRUE;
	}
	else if (FStrEq(pkvd->szKeyName, "bounce"))
	{
		bounce = atof( pkvd->szValue );
		pkvd->fHandled = TRUE;
	}
	else if (FStrEq(pkvd->szKeyName, "sprite"))
	{
		sprite = atoi( pkvd->szValue );
		pkvd->fHandled = TRUE;
	}
	else if (FStrEq(pkvd->szKeyName, "type"))
	{
		type = atoi( pkvd->szValue );
//		ALERT( at_console, "type %d\n", type );
		pkvd->fHandled = TRUE;
	}
	else
		CBaseAnimating::KeyValue( pkvd );
}

class CEnvRain : public CEnvParticule
{
public:
	void SendValue( void );
	void SendValueTo( CBasePlayer *pPlayer );

	void KeyValue( KeyValueData *pkvd );

public:
	float densite;
};

LINK_ENTITY_TO_CLASS( env_rain, CEnvRain );

extern int gmsgEnvRain;

void CEnvRain::KeyValue( KeyValueData *pkvd )
{
	if (FStrEq(pkvd->szKeyName, "densite"))
	{
		densite = atoi( pkvd->szValue );
		pkvd->fHandled = TRUE;
	}
	else
		CEnvParticule::KeyValue( pkvd );
}

void CEnvRain :: SendValueTo( CBasePlayer *pPlayer )
{
	if (!nombre)
		nombre=densite*(pev->absmin.x-pev->absmax.x)*(pev->absmin.y-pev->absmax.y)*(pev->absmin.z-pev->absmax.z);

	if (nombre<0)
		nombre= -nombre;

	MESSAGE_BEGIN( MSG_ONE, gmsgEnvRain, NULL, pPlayer->pev);
		WRITE_COORD( pev->absmin.x );
		WRITE_COORD( pev->absmin.y );
		WRITE_COORD( pev->absmin.z );
		WRITE_COORD( pev->absmax.x );
		WRITE_COORD( pev->absmax.y );
		WRITE_COORD( pev->absmax.z );
		WRITE_BYTE( sprite );
		WRITE_SHORT( nombre );
	MESSAGE_END();
}

void CEnvRain :: SendValue( )
{
	if (!nombre)
		nombre=densite*(pev->absmin.x-pev->absmax.x)*(pev->absmin.y-pev->absmax.y)*(pev->absmin.z-pev->absmax.z);

	if (nombre<0)
		nombre= -nombre;

	MESSAGE_BEGIN( MSG_ALL, gmsgEnvRain );
		WRITE_COORD( pev->absmin.x );
		WRITE_COORD( pev->absmin.y );
		WRITE_COORD( pev->absmin.z );
		WRITE_COORD( pev->absmax.x );
		WRITE_COORD( pev->absmax.y );
		WRITE_COORD( pev->absmax.z );
		WRITE_BYTE( sprite );
		WRITE_SHORT( nombre );
	MESSAGE_END();
}

class CEnvFountain : public CEnvParticule
{
public:
	void SendValue( void );
	void SendValueTo( CBasePlayer *pPlayer );
	void Use( CBaseEntity *pActivator, CBaseEntity *pCaller, USE_TYPE useType, float value );
	void KeyValue( KeyValueData *pkvd );

public:
	int nombre;
	vec_t minAngle;
	vec_t maxAngle;
	vec_t minVelocity;
	vec_t maxVelocity;
	vec_t minRadius;
	vec_t maxRadius;
	vec3_t acceleration;
	vec3_t directeur;
	vec_t taille[2];
	vec_t couleur[4];
	float tempsVie;
	float bounce;
	int sprite;
	int type;
	//int id;
};

LINK_ENTITY_TO_CLASS( env_fountain, CEnvFountain );

extern int gmsgEnvFountain;

void CEnvFountain :: Use( CBaseEntity *pActivator, CBaseEntity *pCaller, USE_TYPE useType, float value )
{
//	if (m_iStyle >= 32)
//	{
		if ( !ShouldToggle( useType, !FBitSet(pev->spawnflags, SF_PARTICULE_OFF) ) )
			return;

		if (FBitSet(pev->spawnflags, SF_PARTICULE_OFF))
		{
			ClearBits(pev->spawnflags, SF_PARTICULE_OFF);
		}
		else
		{
			SetBits(pev->spawnflags, SF_PARTICULE_OFF);
		}
//	}
	MESSAGE_BEGIN( MSG_ALL, gmsgChangeParticuleState );
		WRITE_BYTE( idx );
		WRITE_BYTE( pev->spawnflags);
	MESSAGE_END();
//	ALERT( at_console, "send id %d flag : %d \n", id, pev->spawnflags );
}

void CEnvFountain::KeyValue( KeyValueData *pkvd )
{
	if (FStrEq(pkvd->szKeyName, "nombre"))
	{
		nombre = atoi( pkvd->szValue );
		pkvd->fHandled = TRUE;
	}
	if (FStrEq(pkvd->szKeyName, "id"))
	{
		idx = atoi( pkvd->szValue );
		pkvd->fHandled = TRUE;
	}
	else if (FStrEq(pkvd->szKeyName, "minAngle"))
	{
		minAngle = atof( pkvd->szValue );
		pkvd->fHandled = TRUE;
	}
	else if (FStrEq(pkvd->szKeyName, "maxAngle"))
	{
		maxAngle = atof( pkvd->szValue );
		pkvd->fHandled = TRUE;
	}
	else if (FStrEq(pkvd->szKeyName, "minRadius"))
	{
		minRadius = atof( pkvd->szValue );
		pkvd->fHandled = TRUE;
	}
	else if (FStrEq(pkvd->szKeyName, "maxRadius"))
	{
		maxRadius = atof( pkvd->szValue );
		pkvd->fHandled = TRUE;
	}
	else if (FStrEq(pkvd->szKeyName, "minVelocity"))
	{
		minVelocity = atof( pkvd->szValue );
		pkvd->fHandled = TRUE;
	}
	else if (FStrEq(pkvd->szKeyName, "maxVelocity"))
	{
		maxVelocity = atof( pkvd->szValue );
		pkvd->fHandled = TRUE;
	}

	else if (FStrEq(pkvd->szKeyName, "acceleration"))
	{
		float x, y, z;
		int j;
		j = sscanf( pkvd->szValue, "%f %f %f\n", &x, &y, &z);
		
		if (j == 3)
		{
			acceleration.x=x;
			acceleration.y=y;
			acceleration.z=z;
		}
		else
		{
			acceleration.x=0;
			acceleration.y=0;
			acceleration.z=-1;
		}

		pkvd->fHandled = TRUE;
	}
	else if (FStrEq(pkvd->szKeyName, "directeur"))
	{
		float x, y, z;
		int j;
		j = sscanf( pkvd->szValue, "%f %f %f\n", &x, &y, &z);
		
		if (j == 3)
		{
			directeur.x=x;
			directeur.y=y;
			directeur.z=z;
		}
		else
		{
			directeur.x=0;
			directeur.y=0;
			directeur.z=1;
		}

		pkvd->fHandled = TRUE;
	}

	else if (FStrEq(pkvd->szKeyName, "taille"))
	{
		int largeur, hauteur;
		int j;
		j = sscanf( pkvd->szValue, "%d %d\n", &largeur, &hauteur);
		
		if (j == 2)
		{
			taille[0]=largeur;
			taille[1]=hauteur;
		}
		else
		{
			taille[0]=3;
			taille[1]=3;
		}
//		ALERT( at_console, "taille %d, %d j: %d \n", taille[0], taille[1], j );
		pkvd->fHandled = TRUE;
	}
	else if (FStrEq(pkvd->szKeyName, "_couleur"))
	{
		int r, g, b, a;
		int j;
		j = sscanf( pkvd->szValue, "%d %d %d %d\n", &r, &g, &b, &a );
//		ALERT( at_console, "_couleur : %d, %d, %d, %d", r,g,b,a);
		if (j == 4)
		{
			couleur[0] = r;
			couleur[1] = g;
			couleur[2] = b;
			couleur[3] = a;
		}
//		ALERT( at_console, "couleur : %f, %f, %f, %f\n", couleur[0], couleur[1], couleur[2], couleur[3]);
		pkvd->fHandled = TRUE;
	}
	else if (FStrEq(pkvd->szKeyName, "vie"))
	{
		tempsVie = atof( pkvd->szValue );
		pkvd->fHandled = TRUE;
	}
	else if (FStrEq(pkvd->szKeyName, "bounce"))
	{
		bounce = atof( pkvd->szValue );
		pkvd->fHandled = TRUE;
	}
	else if (FStrEq(pkvd->szKeyName, "sprite"))
	{
		sprite = atoi( pkvd->szValue );
//		ALERT( at_console, "sprite %d\n", sprite );
		pkvd->fHandled = TRUE;
	}
	else if (FStrEq(pkvd->szKeyName, "type"))
	{
		type = atoi( pkvd->szValue );
//		ALERT( at_console, "type %d\n", type );
		pkvd->fHandled = TRUE;
	}
	else
		CBaseAnimating::KeyValue( pkvd );
};

void CEnvFountain :: SendValueTo( CBasePlayer *pPlayer )
{
	MESSAGE_BEGIN( MSG_ONE, gmsgEnvFountain, NULL, pPlayer->pev);
		WRITE_COORD( pev->origin.x );
		WRITE_COORD( pev->origin.y );
		WRITE_COORD( pev->origin.z );
		WRITE_COORD( minRadius );
		WRITE_COORD( maxRadius );
		WRITE_COORD( directeur.x );
		WRITE_COORD( directeur.y );
		WRITE_COORD( directeur.z );
		WRITE_COORD( minAngle );
		WRITE_COORD( maxAngle );
		WRITE_COORD( minVelocity );
		WRITE_COORD( maxVelocity );
		WRITE_COORD( acceleration.x );
		WRITE_COORD( acceleration.y );
		WRITE_COORD( acceleration.z );
		WRITE_BYTE( couleur[0] );
		WRITE_BYTE( couleur[1] );
		WRITE_BYTE( couleur[2] );
		WRITE_BYTE( couleur[3] );
		WRITE_BYTE( taille[0] );
		WRITE_BYTE( taille[1] );
		WRITE_COORD( tempsVie );
		WRITE_COORD( bounce );
		WRITE_BYTE( sprite );
		WRITE_BYTE( type );
		WRITE_SHORT( nombre );
		WRITE_BYTE( idx );
	MESSAGE_END();
}

void CEnvFountain :: SendValue( )
{
	MESSAGE_BEGIN( MSG_ALL, gmsgEnvFountain );
		WRITE_COORD( pev->origin.x );
		WRITE_COORD( pev->origin.y );
		WRITE_COORD( pev->origin.z );
		WRITE_COORD( minRadius );
		WRITE_COORD( maxRadius );
		WRITE_COORD( directeur.x );
		WRITE_COORD( directeur.y );
		WRITE_COORD( directeur.z );
		WRITE_COORD( minAngle );
		WRITE_COORD( maxAngle );
		WRITE_COORD( minVelocity );
		WRITE_COORD( maxVelocity );
		WRITE_COORD( acceleration.x );
		WRITE_COORD( acceleration.y );
		WRITE_COORD( acceleration.z );
		WRITE_BYTE( couleur[0] );
		WRITE_BYTE( couleur[1] );
		WRITE_BYTE( couleur[2] );
		WRITE_BYTE( couleur[3] );
		WRITE_BYTE( taille[0] );
		WRITE_BYTE( taille[1] );
		WRITE_COORD( tempsVie );
		WRITE_COORD( bounce );
		WRITE_BYTE( sprite );
		WRITE_BYTE( type );
		WRITE_SHORT( nombre );
		WRITE_BYTE( idx );
	MESSAGE_END();
}

struct lensrings
{
	float facteur;
	float depart;
	vec_t taille[2];
};

#define MAX_LENS_RINGS			32

class CEnvLensFlare : public CEnvParticule
{
public:
	void SendValue( void );
	void SendValueTo( CBasePlayer *pPlayer );
	void KeyValue( KeyValueData *pkvd );

public:
	lensrings lensFlareRings[MAX_LENS_RINGS];
	char	lensSprites[MAX_LENS_RINGS][128];

	int		lastId;
	bool	useOrigine;
	vec3_t	origine;
	vec_t	couleur[4];
};

LINK_ENTITY_TO_CLASS( env_lensflare, CEnvLensFlare );

void CEnvLensFlare::KeyValue( KeyValueData *pkvd )
{
	if (!strncmp(pkvd->szKeyName, "id",2))//(FStrEq(pkvd->szKeyName, "id"))
	{
		lastId = atoi( pkvd->szValue );
		//ALERT( at_console, "id %d ", lastId);
		pkvd->fHandled = TRUE;
	}
	if (FStrEq(pkvd->szKeyName, "useorigine"))
	{
		useOrigine = atoi( pkvd->szValue ) ? true: false;
		pkvd->fHandled = TRUE;
	}
	
	else if (FStrEq(pkvd->szKeyName, "origine"))
	{
		float x, y, z;
		int j;
		j = sscanf( pkvd->szValue, "%f %f %f\n", &x, &y, &z);
		
		if (j == 3)
		{
			origine.x=x;
			origine.y=y;
			origine.z=z;
			useOrigine=true;
		}
		else
			useOrigine=false;

		pkvd->fHandled = TRUE;
	}
	else if (!strncmp(pkvd->szKeyName, "sprite",6))//(FStrEq(pkvd->szKeyName, "sprite"))	
	{
		strcpy( lensSprites[lastId], pkvd->szValue );
		//ALERT( at_console, "sprite %s ", lensSprites[lastId]);
		pkvd->fHandled = TRUE;
	}
	else if (!strncmp(pkvd->szKeyName, "taille",6))//(FStrEq(pkvd->szKeyName, "taille"))
	{
		float x, y;
		int j;
		j = sscanf( pkvd->szValue, "%f %f\n", &x, &y);
		if (j == 2)
		{
			lensFlareRings[lastId].taille[0]=x;
			lensFlareRings[lastId].taille[1]=y;
		}
		else
		{
			lensFlareRings[lastId].taille[0]=30;
			lensFlareRings[lastId].taille[1]=30;
		}
		pkvd->fHandled = TRUE;
	}
	else if (!strncmp(pkvd->szKeyName, "facteur",7))//(FStrEq(pkvd->szKeyName, "facteur"))
	{
		lensFlareRings[lastId].facteur = atof( pkvd->szValue );
		//ALERT( at_console,"facteur %f ",lensFlareRings[lastId].facteur);
		pkvd->fHandled = TRUE;
	}
	else if (!strncmp(pkvd->szKeyName, "depart",6))//(FStrEq(pkvd->szKeyName, "depart"))
	{
		lensFlareRings[lastId].depart = atof( pkvd->szValue );
		//ALERT( at_console,"depart %f ",lensFlareRings[lastId].depart);
		pkvd->fHandled = TRUE;
	}
	else if (FStrEq(pkvd->szKeyName, "_couleur"))
	{
		int r, g, b, a;
		int j;
		j = sscanf( pkvd->szValue, "%d %d %d %d\n", &r, &g, &b, &a );
	//	ALERT( at_console, "_couleur : %d, %d, %d, %d", r,g,b,a);
		if (j == 4)
		{
			couleur[0] = r;
			couleur[1] = g;
			couleur[2] = b;
			couleur[3] = a;
		}
	//	ALERT( at_console, "couleur : %f, %f, %f, %f\n", couleur[0], couleur[1], couleur[2], couleur[3]);
		pkvd->fHandled = TRUE;
	}
	else
		CBaseAnimating::KeyValue( pkvd );
}

extern int gmsgEnvNewLens;
extern int gmsgEnvAddRing;


void CEnvLensFlare::SendValueTo( CBasePlayer *pPlayer )
{
	MESSAGE_BEGIN( MSG_ONE, gmsgEnvNewLens, NULL, pPlayer->pev);
				useOrigine=false;
		if (!useOrigine)
		{
			WRITE_COORD( pev->origin.x );
			WRITE_COORD( pev->origin.y );
			WRITE_COORD( pev->origin.z );
		}
		else
		{
			WRITE_COORD( origine.x );
			WRITE_COORD( origine.y );
			WRITE_COORD( origine.z );
		}		
		WRITE_BYTE( couleur[0] );
		WRITE_BYTE( couleur[1] );	
		WRITE_BYTE( couleur[2] );
		WRITE_BYTE( couleur[3] );
	MESSAGE_END();
	int i=0;
	while (i<MAX_LENS_RINGS)
	{
		if (lensFlareRings[i].taille[0] && lensFlareRings[i].taille[1])
		{
			MESSAGE_BEGIN( MSG_ONE, gmsgEnvAddRing, NULL, pPlayer->pev);
				WRITE_COORD( lensFlareRings[i].taille[0] );
				WRITE_COORD( lensFlareRings[i].taille[1] );
				WRITE_COORD( lensFlareRings[i].facteur );
				WRITE_COORD( lensFlareRings[i].depart );
				WRITE_STRING( lensSprites[i] );
			//	ALERT( at_console, "sprite envoye : %s\n", lensSprites[i]);
			MESSAGE_END();
		}
		i++;
	}	
}

void CEnvLensFlare::SendValue( void )
{
	MESSAGE_BEGIN( MSG_ALL, gmsgEnvNewLens );
		if (useOrigine)
		{
			WRITE_COORD( pev->origin.x );
			WRITE_COORD( pev->origin.y );
			WRITE_COORD( pev->origin.z );
		}
		else
		{
			WRITE_COORD( origine.x );
			WRITE_COORD( origine.y );
			WRITE_COORD( origine.z );
		}		
		WRITE_BYTE( couleur[0] );
		WRITE_BYTE( couleur[1] );	
		WRITE_BYTE( couleur[2] );
		WRITE_BYTE( couleur[3] );
	MESSAGE_END();
	int i=0;
	while (i<MAX_LENS_RINGS)
	{
		if (lensFlareRings[i].taille[0] && lensFlareRings[i].taille[1])
		{
			MESSAGE_BEGIN( MSG_ALL, gmsgEnvAddRing);
				WRITE_COORD( lensFlareRings[i].taille[0] );
				WRITE_COORD( lensFlareRings[i].taille[1] );
				WRITE_COORD( lensFlareRings[i].facteur );
				WRITE_COORD( lensFlareRings[i].depart );
				WRITE_STRING( lensSprites[i] );
			MESSAGE_END();
		}
		i++;
	}
}
