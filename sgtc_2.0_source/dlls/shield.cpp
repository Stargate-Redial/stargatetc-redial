#include	"extdll.h"
#include	"util.h"
#include	"cbase.h"
#include	"schedule.h"

LINK_ENTITY_TO_CLASS( effect_shield, CShield );

int	CShield :: Classify ( void )
{
	return CLASS_NONE;
}

void CShield :: Think( void )
{
if (pev->health==100)
    pev->renderamt = 130;
if (pev->health==80)
    pev->renderamt = 200;

if (!pev->owner)
    UTIL_Remove( this );

if (m_nextscan < gpGlobals->time)
{
CBaseEntity *pOwner=NULL;
bool Cleared;
while ((pOwner = UTIL_FindEntityByClassname( pOwner, "player" )) != NULL)
{
    if (pev->owner == pOwner->edict())
		Cleared = true;
}

if (!Cleared)
    UTIL_Remove( this );

m_nextscan = gpGlobals->time + 1.0;
}

pev->nextthink = gpGlobals->time + 0.1;
}

void CShield :: Spawn( void )
{
	SET_MODEL(ENT(pev), "models/shield.mdl");
	UTIL_SetSize( pev, Vector( 0, 0, 0 ), Vector( 0, 0, 0 ) );

	pev->solid			= SOLID_NOT;
	pev->movetype		= MOVETYPE_NONE;
	pev->health			= 100;
	pev->view_ofs		= Vector ( 0, 0, 0 );
	pev->origin.z      -= 40;
    pev->renderamt      = 130;
	pev->rendermode     = kRenderTransAdd;
	
	m_nextscan = gpGlobals->time + 1.0;
	SetThink(&CShield::Think);
	m_nextscan = gpGlobals->time + 1.0;
    Think();
}
