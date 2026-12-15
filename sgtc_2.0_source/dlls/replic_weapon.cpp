#include "extdll.h"
#include "util.h"
#include "cbase.h"
#include "monsters.h"
#include "weapons.h"
#include "nodes.h"
#include "player.h"
#include "soundent.h"
#include "gamerules.h"

void EXPORT RepliThink( void );
float derniereRegeneration;
/*
void CRepliWeapon::RepliThink ( void )
{
	if (gpGlobals->time - derniereRegeneration > 1.0 )
	{
		derniereRegeneration = gpGlobals->time;
		m_pPlayer->TakeHealth( 5, 0);
	}
}
*/