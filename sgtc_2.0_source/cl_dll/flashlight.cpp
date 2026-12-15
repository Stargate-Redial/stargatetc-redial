/***
*
*	Copyright (c) 1996-2001, Valve LLC. All rights reserved.
*	
*	This product contains software technology licensed from Id 
*	Software, Inc. ("Id Technology").  Id Technology (c) 1996 Id Software, Inc. 
*	All Rights Reserved.
*
*   Use, distribution, and modification of this source code and/or resulting
*   object code is restricted to non-commercial enhancements to products from
*   Valve LLC.  All other use, distribution, or modification is prohibited
*   without written permission from Valve LLC.
*
****/
//
// flashlight.cpp
//
// implementation of CHudFlashlight class
//

#include "hud.h"
#include "cl_util.h"
#include "parsemsg.h"
#include "r_efx.h"

#include "cvardef.h"
//#include "windows.h"
#include "in_defs.h"
//#include "const.h"
#include "cl_entity.h"

#include <string.h>
#include <stdio.h>

//extern int g_iTeamNumber;

float lastflash;

DECLARE_MESSAGE(m_Flash, FlashBat)
DECLARE_MESSAGE(m_Flash, Flashlight)

#define BAT_NAME "sprites/%d_Flashlight.spr"

cvar_t	*nv_color;
cvar_t	*nv_refresh;

extern int classe;

int CHudFlashlight::Init(void)
{
	m_fFade = 0;
	m_fOn = 0;

	HOOK_MESSAGE(Flashlight);
	HOOK_MESSAGE(FlashBat);

	m_iFlags |= HUD_ACTIVE;

	gHUD.AddHudElem(this);
    
	nv_color = gEngfuncs.pfnRegisterVariable ( "nv_color", "1", 0 );
	nv_refresh = gEngfuncs.pfnRegisterVariable ( "nv_refresh", "3", 0 );

	return 1;
};

void CHudFlashlight::Reset(void)
{
	m_fFade = 0;
	m_fOn = 0;
    lastflash = 0;
	m_iBat = 1;
	nv_color->value = 1;
	nv_refresh->value = 3;
}

int CHudFlashlight::VidInit(void)
{
	int HUD_flash_empty = gHUD.GetSpriteIndex( "flash_empty" );
	int HUD_flash_full = gHUD.GetSpriteIndex( "flash_full" );
	int HUD_flash_beam = gHUD.GetSpriteIndex( "flash_beam" );

	m_hSprite1 = gHUD.GetSprite(HUD_flash_empty);
	m_hSprite2 = gHUD.GetSprite(HUD_flash_full);
	m_hBeam = gHUD.GetSprite(HUD_flash_beam);
    m_prc1 = &gHUD.GetSpriteRect(HUD_flash_empty);
	m_prc2 = &gHUD.GetSpriteRect(HUD_flash_full);
	m_prcBeam = &gHUD.GetSpriteRect(HUD_flash_beam);
	m_iWidth = m_prc2->right - m_prc2->left;

	return 1;
};

int CHudFlashlight:: MsgFunc_FlashBat(const char *pszName,  int iSize, void *pbuf )
{
	BEGIN_READ( pbuf, iSize );
	int x = READ_BYTE();
	m_iBat = x;
	m_flBat = ((float)x)/100.0;
	return 1;
}

int CHudFlashlight:: MsgFunc_Flashlight(const char *pszName,  int iSize, void *pbuf )
{

	BEGIN_READ( pbuf, iSize );
	m_fOn = READ_BYTE();
	int x = READ_BYTE();
	m_iBat = x;
	m_flBat = ((float)x)/100.0;
	return 1;
}

int CHudFlashlight::Draw(float flTime)
{
	/*if ( gHUD.m_iHideHUDDisplay & ( HIDEHUD_FLASHLIGHT | HIDEHUD_ALL ) )
		return 1;*/
    
	int r, g, b, x, y, a=255;
	wrect_t rc;

	if (!(gHUD.m_iWeaponBits & (1<<(WEAPON_SUIT)) ))
		return 1;

	if (m_fOn)
	{
	}
	else

	if (m_flBat < 0.20)
		UnpackRGB(r,g,b, RGB_REDISH);
	else
		UnpackRGB(r,g,b, /*RGB_YELLOWISH*/RGB_STARGATISH);

	ScaleColors(r, g, b, a);

	y = (m_prc1->bottom - m_prc2->top)/2;
	x = ScreenWidth;

	// Draw the flashlight casing
	//SPR_Set(m_hSprite1, r, g, b );
	//SPR_DrawAdditive( 0,  x, y, m_prc1);

	if ( m_fOn )
	{  // draw the flashlight beam
		x = ScreenWidth;

	//SPR_Set( m_hBeam, r, g, b );
	//SPR_DrawAdditive( 0, x, y, m_prcBeam );
	}

	// draw the flashlight energy level
	x = ScreenWidth - m_iWidth - m_iWidth/2 ;
	int iOffset = m_iWidth * (1.0 - m_flBat);
	if (iOffset < m_iWidth)
	{
		rc = *m_prc2;
		rc.left += iOffset;

	//SPR_Set(m_hSprite2, r, g, b );
	//SPR_DrawAdditive( 0, x + iOffset, y, &rc);
	 int nvcol;
	 int nvref;
     nvcol = nv_color->value;
	 nvref = nv_refresh->value;
     if (nvref > 9)
		 nvref = 9;
     if (nvref < 1)
		 nvref = 1;

	 if (m_fOn)
	 {
     if ((gEngfuncs.GetClientTime()-lastflash)> (nvref/10) )
	 {
	 cl_entity_t *player;
	 player = gEngfuncs.GetLocalPlayer();

	 dlight_t *dl = gEngfuncs.pEfxAPI->CL_AllocDlight (0);
	 VectorCopy (player->origin, dl->origin);
	 dl->radius = 6000;

	 if ((m_flBat < 0.2))
	 {
		switch (nvcol)
		{
		    case 0: dl->color.g = 0; dl->color.r = 0; dl->color.b = 0;
			    break;
			case 1: dl->color.g = (m_flBat * 255); dl->color.r = 0; dl->color.b = 0;
				break;
			case 2: dl->color.g = 0; dl->color.r = (m_flBat * 255); dl->color.b = 0;
				break;
			case 3: dl->color.g = 0; dl->color.r = 0; dl->color.b = (m_flBat * 255);
				break;
			case 4: dl->color.g = (m_flBat * 255); dl->color.r = (m_flBat * 255); dl->color.b = 0;
				break;
		}
	 }
	 else
	 {
		switch (nvcol)
		{
			case 0: dl->color.g = 0; dl->color.r = 0; dl->color.b = 0;
			    break;
			case 1: dl->color.g = 255; dl->color.r = 0; dl->color.b = 0;
                break;
			case 2: dl->color.g = 0; dl->color.r = 255; dl->color.b = 0;
                break;
			case 3: dl->color.g = 0; dl->color.r = 0; dl->color.b = 255;
                break;
			case 4: dl->color.g = 255; dl->color.r = 255; dl->color.b = 0;
                break;
		}
	 }
	 dl->die = gEngfuncs.GetClientTime() + ((nvref/10) + 0.1);
	 lastflash=gEngfuncs.GetClientTime();
	 }
	 }
	}

	return 1;
}