// Endolaylith 2004

#include	"extdll.h"
#include	"util.h"
#include	"cbase.h"
#include	"player.h"
#include	"weapons.h"
#include	"gamerules.h"
#include	"teamplay_gamerules.h"
#include	"game.h"
#include	"func_break.h"

int CLC_Nextmap;
float NextMapInit;
/*
void VoteNext( vote )
{
	if (NextMapInit < gpGlobals->time && CLC_Nextmap > 0)
		return;

	CLC_Nextmap++;
    NextMapInit = gpGlobals->time + 20;
}*/