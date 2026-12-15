#include "STDIO.H"
#include "STDLIB.H"
#include "MATH.H"

#include "hud.h"
#include "cl_util.h"
#include "parsemsg.h"
#include <string.h>
#include "r_efx.h"

#include "vgui_TeamFortressViewport.h"

#define PORTRAIT_ONEIL		1
#define PORTRAIT_CARTER		2
#define PORTRAIT_JACKSON	3
#define PORTRAIT_TEALC		4
#define PORTRAIT_SOLDAT		5
#define PORTRAIT_MAITRE		6
#define PORTRAIT_ANUBIS		7
#define PORTRAIT_JAFFA		8
#define PORTRAIT_PRIMA		9
#define PORTRAIT_ESCLAVE	10
/*
CHudPortrait::CHudPortrait( int Portrait, int x, int y )
{
	port = Portrait;
	
	Xpos = x;
	Ypos = y;
}

int CHudPortrait::ChangePortrait( int Portrait )
{
	port = Portrait;
	return VidInit();
}

int CHudPortrait::Draw( float flTime )
{
	int r, g, b;
	if ( !m_HudPortrait )
		return 0;

	gHUD.DrawHudString(Xpos, Ypos - 16, Xpos + 72, nom, 168, 211, 255 );
	m_PortSpr = gHUD.GetSprite( m_HudPortrait );

	SPR_Set(m_PortSpr, 125, 125, 125 );
	SPR_DrawAdditive( 0, Xpos, Ypos, m_prcspr);
	float w = vie /100;
	w=(w>1) ? 1 : w;
	w=(w<0) ? 0 : w;
	
	(w<=0.2) ? UnpackRGB(r, g, b, RGB_REDISH) : UnpackRGB(r, g, b, RGB_GREENISH);
	FillRGBA(Xpos, Ypos+64+4, 1+w*64, 4, r, g, b, 255);

	return 1;
}

int CHudPortrait::Init( void )
{
	m_iFlags |= HUD_ACTIVE;
	vie=0;
	gHUD.AddHudElem(this);

	return 1;
}

int CHudPortrait::VidInit( void )
{
	//vie=0;

	switch ( port )
	{
	case PORTRAIT_ONEIL:
		m_HudPortrait=gHUD.GetSpriteIndex( "oneill" );
		break;
		
	case PORTRAIT_CARTER:
		m_HudPortrait=gHUD.GetSpriteIndex( "carter" );
		break;
	
	case PORTRAIT_JACKSON:
		m_HudPortrait=gHUD.GetSpriteIndex( "jackson" );
		break;
	
	case PORTRAIT_TEALC:
		m_HudPortrait=gHUD.GetSpriteIndex( "tealc" );
		break;

	case PORTRAIT_SOLDAT:
		m_HudPortrait=gHUD.GetSpriteIndex( "commander" );
		break;
		
	case PORTRAIT_MAITRE:
		m_HudPortrait=gHUD.GetSpriteIndex( "systemlord" );
		break;
	
	case PORTRAIT_ANUBIS:
		m_HudPortrait=gHUD.GetSpriteIndex( "anubis" );
		break;
	
	case PORTRAIT_JAFFA:
		m_HudPortrait=gHUD.GetSpriteIndex( "goauld3" );
		break;

	case PORTRAIT_PRIMA:
		m_HudPortrait=gHUD.GetSpriteIndex( "snakegoauld" );
		break;

	case PORTRAIT_ESCLAVE:
		m_HudPortrait=gHUD.GetSpriteIndex( "horus" );
		break;

	default:
		m_HudPortrait=gHUD.GetSpriteIndex( "inconnu" );
		break;
	}

	m_prcspr = &gHUD.GetSpriteRect( m_HudPortrait );
	return 1;
}

void CHudPortrait::SetVisible( bool valeur )
{
	IsVisible=valeur;
	if (!IsVisible)
		m_HudPortrait = 0;
	else
		VidInit();
}

DECLARE_MESSAGE(m_Portrait, AddPortrait)
DECLARE_MESSAGE(m_Portrait, Reset)
//DECLARE_MESSAGE(m_Portrait, RemPortrait)
DECLARE_MESSAGE(m_Portrait, AboutMe)
DECLARE_MESSAGE(m_Portrait, TogglePor)
DECLARE_MESSAGE(m_Portrait, SetRndTim)
DECLARE_MESSAGE(m_Portrait, NewRnd)

int CHudSGTCPortrait::Init(void)
{
	nbPortrait = 0;
	
	portIsVisible=true;

	HOOK_MESSAGE(AddPortrait);
	HOOK_MESSAGE(Reset);
	//HOOK_MESSAGE(RemPortrait);
	HOOK_MESSAGE(AboutMe);
	HOOK_MESSAGE(TogglePor);

	HOOK_MESSAGE(SetRndTim);
	HOOK_MESSAGE(NewRnd);
	
	m_iFlags |= HUD_ACTIVE;
	gHUD.AddHudElem(this);
	return 1;
}

int CHudSGTCPortrait::VidInit( void )
{

	int sprite;
	/*sprite=gHUD.GetSpriteIndex( "left_back" );
	m_rcLeftBack= &gHUD.GetSpriteRect( sprite );
	m_LeftBack = gHUD.GetSprite( sprite );
*/
/*	sprite=gHUD.GetSpriteIndex( "hud_left" );
	m_rcLeftFront = &gHUD.GetSpriteRect( sprite );
	m_LeftFront = gHUD.GetSprite( sprite );

	sprite=gHUD.GetSpriteIndex( "naquada" );
	m_rcNaquada = &gHUD.GetSpriteRect( sprite );
	m_Naquada = gHUD.GetSprite( sprite );

	sprite=gHUD.GetSpriteIndex( "port_left" );
	m_rcPortraitLeft = &gHUD.GetSpriteRect( sprite );
	m_PortraitLeft = gHUD.GetSprite( sprite );

	sprite=gHUD.GetSpriteIndex( "port_right" );
	m_rcPortraitRight = &gHUD.GetSpriteRect( sprite );
	m_PortraitRight = gHUD.GetSprite( sprite );

	sprite=gHUD.GetSpriteIndex( "port_mid" );
	m_rcPortraitMiddle = &gHUD.GetSpriteRect( sprite );
	m_PortraitMiddle = gHUD.GetSprite( sprite );

	/*sprite=gHUD.GetSpriteIndex( "right_back" );
	m_rcRightBack = &gHUD.GetSpriteRect( sprite );
	m_RightBack = gHUD.GetSprite( sprite );*/
	
/*	sprite=gHUD.GetSpriteIndex( "hud_right" );
	m_rcRightFront = &gHUD.GetSpriteRect( sprite );
	m_RightFront = gHUD.GetSprite( sprite );
	
	return 1;

	
}

void CHudSGTCPortrait::SetVisible( int valeur )
{
	IsVisible=valeur;
}

int CHudSGTCPortrait::Draw( float flTime )
{
//	int sprite;
/*	sprite=gHUD.GetSpriteIndex( "oneill" );
	m_rcPortraitMiddle = &gHUD.GetSpriteRect( sprite );
	m_PortraitMiddle = gHUD.GetSprite( sprite );

	sprite=gHUD.GetSpriteIndex( "carter" );
	m_rcPortraitLeft = &gHUD.GetSpriteRect( sprite );
	m_PortraitLeft = gHUD.GetSprite( sprite );

	sprite=gHUD.GetSpriteIndex( "jackson" );
	m_rcPortraitRight = &gHUD.GetSpriteRect( sprite );
	m_PortraitRight = gHUD.GetSprite( sprite );
*/
/*
	int	nbPortraitDraw=0;
	int Ypos=0;
	int Xpos=0;
	for ( int i = 1; i <= nbPortrait; i++ )
		if (Portraits[i] && Portraits[i]->IsVisible)
		{
			nbPortraitDraw++;
			//int Xpos;//, Ypos;
			Xpos=ScreenWidth-(nbPortraitDraw*(64+16) + 16);
		//	Ypos=8;
			SPR_Set(m_PortraitMiddle, 125, 125, 125 );
		//	SPR_DrawHoles( 0, Xpos, Ypos, m_rcPortraitMiddle);
/*		}

	Xpos=ScreenWidth-(m_rcRightFront->right-m_rcRightFront->left);
	Ypos=ScreenHeight+(m_rcRightFront->top-m_rcRightFront->bottom);

//	SPR_Set(m_RightBack, 120, 120, 120);
//	SPR_DrawHoles( 0, Xpos, Ypos, m_rcRightBack);		

/*	SPR_Set(m_RightFront, 125, 125, 125);
	SPR_DrawHoles( 0, Xpos, Ypos, m_rcRightFront);

/*	Xpos=0;
	Ypos=ScreenHeight+(m_rcLeftFront->top-m_rcLeftFront->bottom);

//	SPR_Set(m_LeftBack, 120, 120, 120);
//	SPR_DrawHoles( 0, Xpos, Ypos, m_rcLeftBack);		

/*	SPR_Set(m_LeftFront, 128, 128, 125);
	SPR_DrawHoles( 0, Xpos, Ypos, m_rcLeftFront);


/*	if (monnumport && m_HudPortrait)
	{
		m_PortSpr = gHUD.GetSprite( m_HudPortrait );

		SPR_Set(m_PortSpr, 125, 125, 125 );
		SPR_DrawAdditive( 0, ScreenWidth-80, ScreenHeight-144, m_prcspr);


	}

	//Affichage du temps
		if ( !IsVisible )
		return 0;

	float timeleft=duree+debut-gEngfuncs.GetClientTime();
	
	int nbWidth = gHUD.GetSpriteRect(gHUD.m_HUD_number_0).right - gHUD.GetSpriteRect(gHUD.m_HUD_number_0).left;
	int nbHeight = gHUD.GetSpriteRect(gHUD.m_HUD_number_0).top - gHUD.GetSpriteRect(gHUD.m_HUD_number_0).bottom;

	int x=ScreenWidth/2;
	int y=0;
	if ( IsVisible == 1 )
	{
		x=28;
		y=ScreenHeight-142;//(+(nbHeight*3)/2);
	}
	else
	{
		y=-(nbHeight*3)/2;
	}

	gHUD.DrawHudNumber(x-(nbWidth*9)/4, y, DHN_DRAWZERO | DHN_2DIGITS, timeleft / 60, 168, 211, 255 );
	
	SPR_Set(gHUD.GetSprite(gHUD.GetSpriteIndex("2points") ), 168, 211, 255 );
	SPR_DrawAdditive( 0, x-(nbWidth)/8, y, &gHUD.GetSpriteRect(gHUD.GetSpriteIndex("2points")));

	gHUD.DrawHudNumber(x+(nbWidth*3)/8, y, DHN_DRAWZERO | DHN_2DIGITS | DHN_ALLNBS, (int)timeleft % 60, 168, 211, 255 );

	
	return 1;
	//Fin de l'affichage du temps

	if (!nbPortraitDraw)
		return 1;
	
	Ypos=0;
	Xpos=ScreenWidth-(nbPortraitDraw*(64+16) + 32);
//	Ypos=8;
	SPR_Set(m_PortraitLeft, 125, 125, 125 );
	SPR_DrawHoles( 0, Xpos, Ypos, m_rcPortraitLeft);

/*	Xpos=ScreenWidth-16;
	SPR_Set(m_PortraitRight, 125, 125, 125 );
	SPR_DrawHoles( 0, Xpos, Ypos, m_rcPortraitRight);

	//gHUD.m_HudRoundTime.Draw( flTime );
	
/*	return 1;
}

int CHudSGTCPortrait:: MsgFunc_AboutMe(const char *pszName,  int iSize, void *pbuf )
{
	BEGIN_READ( pbuf, iSize );
	mateam = READ_SHORT();
	monnom = READ_STRING();

	return 1;
}

int CHudSGTCPortrait:: MsgFunc_Reset(const char *pszName,  int iSize, void *pbuf )
{
	BEGIN_READ( pbuf, iSize );
	
	for ( int i = 1; i <= nbPortrait; i++ )
		Portraits[i]->SetVisible( false );
	
	nbPortrait = 0;

	return 1;
}

int CHudSGTCPortrait:: MsgFunc_TogglePor(const char *pszName,  int iSize, void *pbuf )
{
	BEGIN_READ( pbuf, iSize );
	
	portIsVisible=!portIsVisible;

	for ( int i = 1; i <= nbPortrait; i++ )
		Portraits[i]->SetVisible( portIsVisible );


	

	return 1;
}


char *CHudSGTCPortrait::LookupString( const char *msg, int *msg_dest ) // LookupString, c.f. CHudTextMessage
{
	if ( !msg )
		return "";

	if ( msg[0] == '#' ) 
	{
		client_textmessage_t *clmsg = TextMessageGet( msg+1 );
		if ( !clmsg || !(clmsg->pMessage) )
			return (char*)msg;
		if ( msg_dest )
			if ( clmsg->effect < 0 )
				*msg_dest = -clmsg->effect;

		return (char*)clmsg->pMessage;
	}
	else
		return (char*)msg;
}


int CHudSGTCPortrait:: MsgFunc_AddPortrait(const char *pszName,  int iSize, void *pbuf )
{

	BEGIN_READ( pbuf, iSize );
	int numport = READ_SHORT();
	float vie = READ_LONG();
	int team = READ_SHORT();
	int classe = READ_SHORT();
	char *nom=READ_STRING();
	
	if ( team==mateam && monnom) 
	{
		bool egal=true;
		int i=0;
		while (egal && i<50)
		{
			if (nom[i]!=monnom[i])
				egal=false;
			else if (nom[i]=='\0')
				break;

			i++;
		}
		if (!egal)
			AddPortrait( nom, numport, vie, team, classe );
		else
			UpdateMyPortrait( numport, vie );
	}
	return 1;
}

void CHudSGTCPortrait::UpdateMyPortrait( int Portrait, float vie )
{
	monnumport=Portrait;
	mavie=vie;

	switch ( monnumport )
	{
	case PORTRAIT_ONEIL:
		m_HudPortrait=gHUD.GetSpriteIndex( "oneill" );
		break;
		
	case PORTRAIT_CARTER:
		m_HudPortrait=gHUD.GetSpriteIndex( "carter" );
		break;
	
	case PORTRAIT_JACKSON:
		m_HudPortrait=gHUD.GetSpriteIndex( "jackson" );
		break;
	
	case PORTRAIT_TEALC:
		m_HudPortrait=gHUD.GetSpriteIndex( "tealc" );
		break;

	case PORTRAIT_SOLDAT:
		m_HudPortrait=gHUD.GetSpriteIndex( "commander" );
		break;
		
	case PORTRAIT_MAITRE:
		m_HudPortrait=gHUD.GetSpriteIndex( "systemlord" );
		break;
	
	case PORTRAIT_ANUBIS:
		m_HudPortrait=gHUD.GetSpriteIndex( "anubis" );
		break;
	
	case PORTRAIT_JAFFA:
		m_HudPortrait=gHUD.GetSpriteIndex( "goauld3" );
		break;

	case PORTRAIT_PRIMA:
		m_HudPortrait=gHUD.GetSpriteIndex( "snakegoauld" );
		break;

	case PORTRAIT_ESCLAVE:
		m_HudPortrait=gHUD.GetSpriteIndex( "horus" );
		break;

	default:
		m_HudPortrait=gHUD.GetSpriteIndex( "inconnu" );
		break;
	}

	m_prcspr = &gHUD.GetSpriteRect( m_HudPortrait );
}
*/
/*
void CHudSGTCPortrait::AddPortrait( char *Nom, int Portrait, float vie, int team, int classe )
{
	if ( nbPortrait >= MAX_PORTRAIT-1 )
		return;
	
	nbPortrait++;
	
	int x, y;
	
	x = ScreenWidth - (64 + 16) * ( nbPortrait );
	y = 20;
	if (nbPortInit > nbPortrait)
	{
		Portraits[nbPortrait]->ChangePortrait( Portrait );
		Portraits[nbPortrait]->SetVisible( portIsVisible );
	}
	else
	{
		Portraits[nbPortrait] = new CHudPortrait( Portrait, x, y );
		Portraits[nbPortrait]->Init( );
		Portraits[nbPortrait]->VidInit( );
		Portraits[nbPortrait]->SetVisible( portIsVisible );
		nbPortInit++;
	}
	char temp[128];	
	
	char *msg_text = LookupString( Nom );
	msg_text = strcpy( temp, msg_text );
		
	Portraits[nbPortrait]->nom=msg_text;
	Portraits[nbPortrait]->vie=vie;
	Portraits[nbPortrait]->classe=classe;
	Portraits[nbPortrait]->team=team;
}
*/

/*int CHudSGTCPortrait:: MsgFunc_RemPortrait(const char *pszName,  int iSize, void *pbuf )
{
	BEGIN_READ( pbuf, iSize );
	int x = READ_SHORT();
	if (x)
		RemovePortrait(x);
	
	return 1;

}
void CHudSGTCPortrait::RemovePortrait( int Portrait )
{
	int i;

	if ( Portrait > nbPortrait )
		return;

	for (i=nbPortrait; i >= Portrait; i--)
	{
		Portraits[i]->ChangePortrait(Portraits[i+1]->port);
		Portraits[i]->nom=Portraits[i+1]->nom;
	}
	
	nbPortrait--;
}*/
/*
int CHudSGTCPortrait::MsgFunc_SetRndTim(const char *pszName,  int iSize, void *pbuf )
{
	BEGIN_READ( pbuf, iSize );
	duree = READ_SHORT();
	
	debut = gEngfuncs.GetClientTime();

	SetVisible( READ_BYTE() );

	return 1;
}

int CHudSGTCPortrait::MsgFunc_NewRnd(const char *pszName,  int iSize, void *pbuf )
{
	if (gViewPort)
		gViewPort->ResetDeadCol();
	BEGIN_READ( pbuf, iSize );
	for (int i=0; i<=255; i++)
		gEngfuncs.pEfxAPI->R_DecalRemoveAll( i );
	
	return 1;
}
*/