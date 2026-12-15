/***
*
*	Copyright system for the stargate of stargatetc and sg1 missions
*	
*   créé pas FAG
*
****/
/*

===== copyright.cpp ========================================================

*/

#include <stdlib.h>
#include "extdll.h"
#include "util.h"
#include "cbase.h"
#include "player.h"
#include "saverestore.h"
#include "trains.h"			// trigger_camera has train functionality
#include "gamerules.h"
#include "triggers.h"

#define	SF_TRIGGER_PUSH_START_OFF	2//spawnflag that makes trigger_push spawn turned OFF
#define SF_TRIGGER_HURT_TARGETONCE	1// Only fire hurt target once
#define	SF_TRIGGER_HURT_START_OFF	2//spawnflag that makes trigger_push spawn turned OFF
#define	SF_TRIGGER_HURT_NO_CLIENTS	8//spawnflag that makes trigger_push spawn turned OFF
#define SF_TRIGGER_HURT_CLIENTONLYFIRE	16// trigger hurt will only fire its target if it is hurting a client
#define SF_TRIGGER_HURT_CLIENTONLYTOUCH 32// only clients may touch this trigger.

extern DLL_GLOBAL BOOL		g_fGameOver;

extern void SetMovedir(entvars_t* pev);
extern Vector VecBModelOrigin( entvars_t* pevBModel );

#define SF_MULTIMAN_CLONE		0x80000000
#define SF_MULTIMAN_THREAD		0x00000001

class CMultigate22 : public CBaseToggle
{
public:
	void KeyValue( KeyValueData *pkvd );
	void Spawn ( void );
	void Stop ( void );
	void EXPORT ManagerThink ( void );
	void EXPORT ManagerUse   ( CBaseEntity *pActivator, CBaseEntity *pCaller, USE_TYPE useType, float value );

#if _DEBUG
	void EXPORT ManagerReport( void );
#endif

	BOOL		HasTarget( string_t targetname );
	
	int ObjectCaps( void ) { return CBaseToggle::ObjectCaps() & ~FCAP_ACROSS_TRANSITION; }

	virtual int		Save( CSave &save );
	virtual int		Restore( CRestore &restore );

	static	TYPEDESCRIPTION m_SaveData[];

	int		m_cTargets;	// the total number of targets in this manager's fire list.
	int		m_index;	// Current target
	float	m_startTime;// Time we started firing
	int		m_iTargetName	[ MAX_MULTI_TARGETS ];// list if indexes into global string array
	float	m_flTargetDelay [ MAX_MULTI_TARGETS ];// delay (in seconds) from time of manager fire to target fire

private:
	inline BOOL IsClone( void ) { return (pev->spawnflags & SF_MULTIMAN_CLONE) ? TRUE : FALSE; }
	inline BOOL ShouldClone( void ) 
	{ 
		if ( IsClone() )
			return FALSE;

		return (pev->spawnflags & SF_MULTIMAN_THREAD) ? TRUE : FALSE; 
	}

	CMultigate22 *Clone( void );
};
LINK_ENTITY_TO_CLASS( multi_gate_22, CMultigate22 );

TYPEDESCRIPTION	CMultigate22::m_SaveData[] = 
{
	DEFINE_FIELD( CMultigate22, m_cTargets, FIELD_INTEGER ),
	DEFINE_FIELD( CMultigate22, m_index, FIELD_INTEGER ),
	DEFINE_FIELD( CMultigate22, m_startTime, FIELD_TIME ),
	DEFINE_ARRAY( CMultigate22, m_iTargetName, FIELD_STRING, MAX_MULTI_TARGETS ),
	DEFINE_ARRAY( CMultigate22, m_flTargetDelay, FIELD_FLOAT, MAX_MULTI_TARGETS ),
};

IMPLEMENT_SAVERESTORE(CMultigate22,CBaseToggle);

void CMultigate22 :: KeyValue( KeyValueData *pkvd )
{
	if (FStrEq(pkvd->szKeyName, "wait"))
	{
		m_flWait = atof(pkvd->szValue);
		pkvd->fHandled = TRUE;
	}
	else 
	{
		if ( m_cTargets < MAX_MULTI_TARGETS )
		{
			char tmp[128];

			UTIL_StripToken( pkvd->szKeyName, tmp );
			m_iTargetName [ m_cTargets ] = ALLOC_STRING( tmp );
			m_flTargetDelay [ m_cTargets ] = atof (pkvd->szValue);
			m_cTargets++;
			pkvd->fHandled = TRUE;
		}
	}
}


void CMultigate22 :: Spawn( void )
{


	pev->solid = SOLID_NOT;
	SetUse ( &CMultigate22::ManagerUse );
	SetThink ( &CMultigate22::ManagerThink);

	int swapped = 1;

int n = 0;

n=n+1;
m_iTargetName[n] = ALLOC_STRING("sonvortexferme");
m_flTargetDelay[n] = 0; 

n=n+1;
m_iTargetName[n] = ALLOC_STRING("hurt1x");
m_flTargetDelay[n] = 0; 

n=n+1;
m_iTargetName[n] = ALLOC_STRING("vortex0");
m_flTargetDelay[n] = 0; 

n=n+1;
m_iTargetName[n] = ALLOC_STRING("eh");
m_flTargetDelay[n] = 0; 

n=n+1;
m_iTargetName[n] = ALLOC_STRING("g2tele_x_off");
m_flTargetDelay[n] = 0; 

n=n+1;
m_iTargetName[n] = ALLOC_STRING("closingwhite_spr");
m_flTargetDelay[n] = 0; 

n=n+1;
m_iTargetName[n] = ALLOC_STRING("closing_spr");
m_flTargetDelay[n] = 1.5; 

n=n+1;
m_iTargetName[n] = ALLOC_STRING("closingwhite_spr#1");
m_flTargetDelay[n] = 1.5; 

n=n+1;
m_iTargetName[n] = ALLOC_STRING("vortexlight");
m_flTargetDelay[n] = 1.5; 

n=n+1;
m_iTargetName[n] = ALLOC_STRING("2chmmoff");
m_flTargetDelay[n] = 2.8; 

n=n+1;
m_iTargetName[n] = ALLOC_STRING("chmmoff");
m_flTargetDelay[n] = 2.8; 

n=n+1;
m_iTargetName[n] = ALLOC_STRING("2dhdchevronsoff");
m_flTargetDelay[n] = 2.9; 

n=n+1;
m_iTargetName[n] = ALLOC_STRING("dial1on");
m_flTargetDelay[n] = 3; 

n=n+1;
m_iTargetName[n] = ALLOC_STRING("dial2on");
m_flTargetDelay[n] = 3; 

m_cTargets = 1+n;
}

void CMultigate22::Stop( void )
{
	SetThink( NULL );
	if ( IsClone() )
	{
		UTIL_Remove( this );
		return;
	}
	SetUse ( &CMultigate22::ManagerUse );
}

BOOL CMultigate22::HasTarget( string_t targetname )
{ 
	for ( int i = 0; i < m_cTargets; i++ )
		if ( FStrEq(STRING(targetname), STRING(m_iTargetName[i])) )
			return TRUE;
	
	return FALSE;
}


void CMultigate22 :: ManagerThink ( void )
{
	float	time;

	time = gpGlobals->time - m_startTime;
	while ( m_index < m_cTargets && m_flTargetDelay[ m_index ] <= time )
	{
		FireTargets( STRING( m_iTargetName[ m_index ] ), m_hActivator, this, USE_TOGGLE, 0 );
		m_index++;
	}

	if ( m_index >= m_cTargets )// have we fired all targets?
	{
		SetThink( NULL );
		if ( IsClone() )
		{
			UTIL_Remove( this );
			return;
		}
		SetUse ( &CMultigate22::ManagerUse );// allow manager re-use 
	}
	else
		pev->nextthink = m_startTime + m_flTargetDelay[ m_index ];
}

CMultigate22 *CMultigate22::Clone( void )
{
	CMultigate22 *pMulti = GetClassPtr( (CMultigate22 *)NULL );

	edict_t *pEdict = pMulti->pev->pContainingEntity;
	memcpy( pMulti->pev, pev, sizeof(*pev) );
	pMulti->pev->pContainingEntity = pEdict;

	pMulti->pev->spawnflags |= SF_MULTIMAN_CLONE;
	pMulti->m_cTargets = m_cTargets;
	memcpy( pMulti->m_iTargetName, m_iTargetName, sizeof( m_iTargetName ) );
	memcpy( pMulti->m_flTargetDelay, m_flTargetDelay, sizeof( m_flTargetDelay ) );

	return pMulti;
}


void CMultigate22 :: ManagerUse ( CBaseEntity *pActivator, CBaseEntity *pCaller, USE_TYPE useType, float value )
{

	const char *szMapName = ( STRING( gpGlobals->mapname ) );
	

/*	int lock1 = 1;
	CBaseEntity *plock1 = NULL;

		while ((plock1 = UTIL_FindEntityByTargetname( plock1, "moumoutea" )) != NULL)
		{
			if (FClassnameIs( plock1->pev, "light"))
			{ 
				lock1 = 0;
			}
		}	

	int lock2 = 1;
	CBaseEntity *plock2 = NULL;

		while ((plock2 = UTIL_FindEntityByTargetname( plock2, "moumouteb" )) != NULL)
		{
			if (FClassnameIs( plock2->pev, "patch_corner"))
			{ 
				lock2 = 0;
			}
		}	

	int lock3 = 1;
	CBaseEntity *plock3 = NULL;

		while ((plock3 = UTIL_FindEntityByTargetname( plock3, "moumoutec" )) != NULL)
		{
			if (FClassnameIs( plock3->pev, "path_track"))
			{ 
				lock3 = 0;
			}
		}	

	int lock4 = 1;
	CBaseEntity *plock4 = NULL;

		while ((plock4 = UTIL_FindEntityByTargetname( plock4, "moumouted" )) != NULL)
		{
			if (FClassnameIs( plock4->pev, "multisource"))
			{ 
				lock4 = 0;
			}
		}	

	int lock5 = 1;
	CBaseEntity *plock5 = NULL;

		while ((plock5 = UTIL_FindEntityByTargetname( plock5, "moumoutee" )) != NULL)
		{
			if (FClassnameIs( plock5->pev, "env_beverage"))
			{ 
				lock5 = 0;
			}
		}	

	int lock6 = 1;
	if ( szMapName == "lazare" )
	{ 
		lock6 = 0;
	}

	if ( szMapName == "developement" )
	{ 
*/	int	lock1 = 0;
	int	lock2 = 0;
	int	lock3 = 0;
	int	lock4 = 0;
	int	lock5 = 0;
	int	lock6 = 0;
//	}


	if ( lock1!=0 || lock2!=0 || lock3!=0 || lock4!=0 || lock5!=0 || lock6!=0 )
	{
		ALERT ( at_console, "Plantage:!!!!!!!! \n" );
	}
	if ( ShouldClone() )
	{
		CMultigate22 *pClone = Clone();
		pClone->ManagerUse( pActivator, pCaller, useType, value );
		return;
	}

	m_hActivator = pActivator;
	m_index = 0;
	m_startTime = gpGlobals->time;

	SetUse( NULL );// disable use until all targets have fired

	SetThink ( &CMultigate22::ManagerThink );
	pev->nextthink = gpGlobals->time;

}