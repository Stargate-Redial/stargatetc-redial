#include "STDIO.H"
#include "STDLIB.H"
#include "MATH.H"

#include "hud.h"
#include "cl_util.h"
#include "parsemsg.h"
#include <string.h>
#include "r_efx.h"

#include "vgui_TeamFortressViewport.h"
/*
DECLARE_MESSAGE(m_HudRoundTime, SetRndTim)
DECLARE_MESSAGE(m_HudRoundTime, NewRnd)

int CHudRoundTime::Init( void )
{
	HOOK_MESSAGE(SetRndTim);
	HOOK_MESSAGE(NewRnd);
	m_iFlags |= HUD_ACTIVE;
	gHUD.AddHudElem(this);

	return 1;
}

int CHudRoundTime::VidInit( void )
{
	return 1;
}

void CHudRoundTime::SetVisible( int valeur )
{
	IsVisible=valeur;
}

int CHudRoundTime::Draw( float flTime )
{
	if ( !IsVisible )
		return 0;

	float timeleft=duree+debut-gEngfuncs.GetClientTime();
	
	int nbWidth = gHUD.GetSpriteRect(gHUD.m_HUD_number_0).right - gHUD.GetSpriteRect(gHUD.m_HUD_number_0).left;
	int nbHeight = gHUD.GetSpriteRect(gHUD.m_HUD_number_0).top - gHUD.GetSpriteRect(gHUD.m_HUD_number_0).bottom;

	int x=ScreenWidth/2;
	int y=0;

	x=32;
    y=ScreenHeight-144;//(+(nbHeight*3)/2);


	gHUD.DrawHudNumber(x-(nbWidth*9)/4, y, DHN_DRAWZERO | DHN_2DIGITS, timeleft / 60, 168, 211, 255 );
	
	SPR_Set(gHUD.GetSprite(gHUD.GetSpriteIndex("2points") ), 168, 211, 255 );
	SPR_DrawAdditive( 0, x-(nbWidth)/8, y, &gHUD.GetSpriteRect(gHUD.GetSpriteIndex("2points")));

	gHUD.DrawHudNumber(x+(nbWidth*3)/8, y, DHN_DRAWZERO | DHN_2DIGITS | DHN_ALLNBS, (int)timeleft % 60, 168, 211, 255 );

	
	return 1;
}

int CHudRoundTime::MsgFunc_SetRndTim(const char *pszName,  int iSize, void *pbuf )
{
	BEGIN_READ( pbuf, iSize );
	duree = READ_SHORT();
	
	debut = gEngfuncs.GetClientTime();

	SetVisible( READ_BYTE() );

	return 1;
}

int CHudRoundTime::MsgFunc_NewRnd(const char *pszName,  int iSize, void *pbuf )
{
	if (gViewPort)
		gViewPort->ResetDeadCol();
	BEGIN_READ( pbuf, iSize );
	for (int i=0; i<=255; i++)
		gEngfuncs.pEfxAPI->R_DecalRemoveAll( i );
	
	return 1;
}

*/