#include "hud.h"
#include "cl_util.h"
#include "vgui_TeamFortressViewport.h"
#include <VGUI_TextImage.h>

#define TEAMMENU_TITLE_X				XRES(40)
#define TEAMMENU_TITLE_Y				YRES(32)
#define TEAMMENU_TOPLEFT_BUTTON_X		XRES(40)
#define TEAMMENU_TOPLEFT_BUTTON_Y		YRES(80)
#define TEAMMENU_BUTTON_SIZE_X			XRES(124)
#define TEAMMENU_BUTTON_SIZE_Y			YRES(24)
#define TEAMMENU_BUTTON_SPACER_Y		YRES(8)
#define TEAMMENU_WINDOW_X				XRES(40)
#define TEAMMENU_WINDOW_Y				YRES(40)
#define TEAMMENU_WINDOW_SIZE_X			XRES(560)
#define TEAMMENU_WINDOW_SIZE_Y			YRES(360)
#define TEAMMENU_WINDOW_TITLE_X			XRES(16)
#define TEAMMENU_WINDOW_TITLE_Y			YRES(16)
#define TEAMMENU_WINDOW_TEXT_X			XRES(16)
#define TEAMMENU_WINDOW_TEXT_Y			YRES(48)
#define TEAMMENU_WINDOW_TEXT_SIZE_Y		YRES(296)
#define TEAMMENU_WINDOW_INFO_X			XRES(16)
#define TEAMMENU_WINDOW_INFO_Y			YRES(234)
#define TEAMMENU_IMAGE_SIZE_X			400
#define TEAMMENU_IMAGE_SIZE_Y   		104

bool Brief;
char szMOTDglob[ MAX_MOTD_LENGTH ];

CStargateMenu :: CStargateMenu(int iTrans, int iRemoveMe, int x, int y, int wide, int tall) : CMenuPanel(iTrans, iRemoveMe, x,y,wide,tall)
{	
		// Get the scheme used for the Titles
	CSchemeManager *pSchemes = gViewPort->GetSchemeManager();

	// schemes
	SchemeHandle_t hTitleScheme = pSchemes->getSchemeHandle( "Title Font" );
	SchemeHandle_t hTeamWindowText = pSchemes->getSchemeHandle( "Briefing Text" );
	SchemeHandle_t hTeamInfoText = pSchemes->getSchemeHandle( "Team Info Text" );

	// get the Font used for the Titles
	Font *pTitleFont = pSchemes->getFont( hTitleScheme );
	int r, g, b, a;

	// Create the Info Window

	Back[0] = new TextPanel( "", 21, 21, ScreenWidth - (21*2), ScreenHeight - 60);
    Back[0]->setParent( this );
	Back[0]->setBorder( new LineBorder( Color( 0,0,255, 0) ) );
	Back[0]->setBgColor( 0, 0, 0, 0);
	/*
	for (int tyt=0; tyt < 3; tyt++)
	{
	m_pFullBorder[tyt] = new CTransparentPanel( 255, 21+tyt, 21+tyt, ScreenWidth - (21*2)-(tyt*2), ScreenHeight - 60-(tyt*2));
    m_pFullBorder[tyt]->setParent( this );
	m_pFullBorder[tyt]->setBorder( new LineBorder( Color(148, 214, 206, 0) ) );
	}
*/
	m_pTeamWindow  = new CTransparentPanel( 255, TEAMMENU_WINDOW_X, TEAMMENU_WINDOW_Y+90, TEAMMENU_WINDOW_SIZE_X, TEAMMENU_WINDOW_SIZE_Y -50);
	m_pTeamWindow->setParent( this );
	m_pTeamWindow->setBorder( new LineBorder( Color(0, 0, 255, 0) ) );

	m_Title_image = new CImageLabel( "title", (ScreenWidth/2)-(TEAMMENU_IMAGE_SIZE_X/2), 35);
	m_Title_image->setParent( this );
	m_Title_image->setVisible( true );	
	m_Title_image->setPos( (ScreenWidth/2)-(TEAMMENU_IMAGE_SIZE_X/2), 35 );

	m_pServerTitle = new Label( "", TEAMMENU_WINDOW_TITLE_X, TEAMMENU_WINDOW_TITLE_Y-10);
	m_pServerTitle->setFont( pTitleFont ); 
	m_pServerTitle->setParent( m_pTeamWindow );
	m_pServerTitle->setFgColor( 85, 115, 185, 0 );
	m_pServerTitle->setBgColor( 0, 0, 0, 255);
	m_pServerTitle->setContentAlignment( vgui::Label::a_west );

	m_pMapTitle = new Label( "", TEAMMENU_WINDOW_TITLE_X, TEAMMENU_WINDOW_TITLE_Y +40);
	m_pMapTitle->setFont( pTitleFont ); 
	m_pMapTitle->setParent( m_pTeamWindow );
	m_pMapTitle->setFgColor( 85, 115, 185, 0 );
	m_pMapTitle->setBgColor( 0, 0, 0, 255);
	m_pMapTitle->setContentAlignment( vgui::Label::a_west );

	// Create the Scroll panel
	m_pScrollPanel = new CTFScrollPanel( TEAMMENU_WINDOW_TEXT_X, TEAMMENU_WINDOW_TEXT_Y +45, TEAMMENU_WINDOW_SIZE_X - (TEAMMENU_WINDOW_TEXT_X * 2), TEAMMENU_WINDOW_TEXT_SIZE_Y -90);
	m_pScrollPanel->setParent(m_pTeamWindow);
	m_pScrollPanel->setScrollBarVisible( false, false );
	m_pScrollPanel->validate();
/*
	m_pTextWindow  = new CTransparentPanel( 255, TEAM_MENU_WINDOW_SIZE_X - TEAMMENU_WINDOW_TEXT_X, TEAMMENU_WINDOW_TEXT_Y +45, TEAMMENU_WINDOW_SIZE_X - (TEAMMENU_WINDOW_TEXT_X * 2), TEAMMENU_WINDOW_TEXT_SIZE_Y );
	m_pTextWindow->setParent( this );
	m_pTextWindow->setBorder( new LineBorder( Color(0, 0, 255, 0) ) );
*/
	// Create the Map Briefing panel
	m_pBriefing = new TextPanel("", 0,0+45, TEAMMENU_WINDOW_SIZE_X - TEAMMENU_WINDOW_TEXT_X, TEAMMENU_WINDOW_TEXT_SIZE_Y-90);
	m_pBriefing->setParent( m_pScrollPanel->getClient() );
	m_pBriefing->setFont( pSchemes->getFont(hTeamWindowText) );
	m_pBriefing->setFgColor( 85, 115, 185, 0 );
	pSchemes->getBgColor( hTeamWindowText, r, g, b, a );
	m_pBriefing->setBgColor( r, g, b, a );

	m_pBriefing->setText( gHUD.m_TextMessage.BufferedLocaliseTextString("#objectif_manquant") );

	if (ScreenWidth < 1024)
		m_pOkButton = new CommandButton( gHUD.m_TextMessage.BufferedLocaliseTextString( "#Ok" ), XRES(640/2)-XRES(124/2), YRES(480)-YRES(40)-YRES(24/2) + 5, TEAMMENU_BUTTON_SIZE_X, TEAMMENU_BUTTON_SIZE_Y - 10);
    else
	    m_pOkButton = new CommandButton( gHUD.m_TextMessage.BufferedLocaliseTextString( "#Ok" ), XRES(640/2)-XRES(124/2), YRES(480)-YRES(40)-YRES(24/2), TEAMMENU_BUTTON_SIZE_X, TEAMMENU_BUTTON_SIZE_Y);

	m_pOkButton->setParent( this );
	m_pOkButton->addActionSignal( new CMenuHandler_TextWindow(11/*HIDE_TEXTWINDOW*/) );

	Initialize();
}

void CStargateMenu :: Initialize( void )
{

	m_bUpdatedMapName = false;
	m_pScrollPanel->setScrollValue( 0, 0 );
	setVisible( false );
}

bool CStargateMenu :: SlotInput( int iSlot )
{
	/*if (iSlot!=12)
		return false;*/
	
	if (iSlot == 12 ) 
	{	
		gViewPort->HideTopMenu();
		gViewPort->ShowVGUIMenu( 11 );
	}
	return true;
}

void CStargateMenu :: Update( void )  //MOTD ENDOENDO make button to swap breif and motd
{
	if (gViewPort->m_szServerName)
	{
		char szl[MAX_SERVERNAME_LENGTH + 16];
		sprintf(szl, "%s", gViewPort->m_szServerName );
		m_pServerTitle->setText(szl);
	}

	m_pOkButton->setArmed( false );
	// Set the Map Title
/*
	if (Brief)
	{*/
	if (!m_bUpdatedMapName)
	{
		const char *level = gEngfuncs.pfnGetLevelName();
		if (level && level[0])
		{
			char sz[256]; 
			char szTitle[256]; 
			char *ch;

			// Update the level name
			strcpy( sz, level );
			ch = strchr( sz, '/' );
			if (!ch)
				ch = strchr( sz, '\\' );
			strcpy( szTitle, ch+1 );
			ch = strchr( szTitle, '.' );
			*ch = '\0';
			m_pMapTitle->setText( szTitle );
			*ch = '.';

			// Update the map briefing
			strcpy( sz, level );
			ch = strchr( sz, '.' );
			*ch = '\0';
			strcat( sz, ".txt" );
			char *pfile = (char*)gEngfuncs.COM_LoadFile( sz, 5, NULL );
			if (pfile)
			{
				m_pBriefing->setText( pfile );

				// Get the total size of the Briefing text and resize the text panel
				int iXSize, iYSize;
				m_pBriefing->getTextImage()->getTextSize( iXSize, iYSize );
				m_pBriefing->setSize( iXSize, iYSize );
			}

			m_bUpdatedMapName = true;
		}
	}
/*	}
	else
	{
		m_pBriefing->setText( szMOTDglob );

		// Get the total size of the Briefing text and resize the text panel
		int iXSize, iYSize;
		m_pBriefing->getTextImage()->getTextSize( iXSize, iYSize );
		m_pBriefing->setSize( iXSize, iYSize );
	}*/
	m_pScrollPanel->validate();
}

void CStargateMenu::Open( void )
{
	Update();
	CMenuPanel::Open();
}

void CStargateMenu::Reset( void )
{
}

void CStargateMenu::paintBackground()
{
	// make sure we get the map briefing up
	if ( !m_bUpdatedMapName )
		Update();

	CMenuPanel::paintBackground();
}

//**************************************************************
//************** SGC Dialer By Endolaylith 2005 ****************
//**************************************************************

extern int superguns;
extern int mousedown;
int lastmouser;

#define BAK_H    800
#define BAK_V    480

CUnasMenu :: CUnasMenu(int iTrans, int iRemoveMe, int x, int y, int wide, int tall) : CMenuPanel(iTrans, iRemoveMe, x,y,wide,tall)
{	
		// Get the scheme used for the Titles
	CSchemeManager *pSchemes = gViewPort->GetSchemeManager();

	// schemes
	SchemeHandle_t hTitleScheme = pSchemes->getSchemeHandle( "Title Font" );
	SchemeHandle_t hTeamWindowText = pSchemes->getSchemeHandle( "Briefing Text" );
	SchemeHandle_t hTeamInfoText = pSchemes->getSchemeHandle( "Team Info Text" );

	// get the Font used for the Titles
	Font *pTitleFont = pSchemes->getFont( hTitleScheme );
	
	int compact;
	if (ScreenWidth < 1024)
		compact = 1;

	if (ScreenWidth < 800)
		compact = 2;
	
	int xx = (ScreenWidth / 2) - (BAK_H/2), yy = (ScreenHeight/2) - ((BAK_V)/2);

	back_image[0] = new CImageLabel( "sgcback", 0, 0);
	back_image[0]->setParent( this );
	back_image[0]->setVisible( true );	
	back_image[0]->setPos( xx , yy );

	for (int gtg=0; gtg<7;gtg++)
	{
		char tyh[255]="";
		sprintf(tyh, "sgc_chev%d", gtg);
		back_full[gtg] = new CImageLabel( tyh, 0, 0);
		back_full[gtg]->setParent( this );
		back_full[gtg]->setVisible( false );	
		back_full[gtg]->setPos( xx , yy );	
	}

	for (int i=1;i < 40; i++)
	{
	char lz[255]="";
	if (i < 10)
        sprintf(lz, "glyph0%d", i);
	else
        sprintf(lz, "glyph%d", i);

	x = i;
	if (x > (5*11))  { y = 11; x-=(5*11);  }
	if (x > (5*10))  { y = 10; x-=(5*10);  }
	if (x > (5*9))  { y = 9; x-=(5*9);  }
	if (x > (5*8))  { y = 8; x-=(5*8);  }
	if (x > (5*7))  { y = 7; x-=(5*7);  }
	if (x > (5*6))  { y = 6; x-=(5*6);  }
	if (x > (5*5))  { y = 5; x-=(5*5);  }
	if (x > (5*4))  { y = 4; x-=(5*4);  }
	if (x > (5*3))  { y = 3; x-=(5*3);  }
	if (x > (5*2))  { y = 2; x-=(5*2);  }
	if (x > (5*1))  { y = 1; x-=(5*1);  }

	symbol_image[i] = new CImageLabel( lz, 0, 0);
	symbol_image[i]->setParent( this );
	symbol_image[i]->setVisible( true );	
	symbol_image[i]->setPos( xx + 550 + (45*(x-1)),yy + (21*4) + (45*(y-1)));

	symbol[i] = new CommandButton( "", xx + 550 + (45*(x-1)),yy + (21*4) + (45*(y-1)), 45, 45);
	symbol[i]->setParent( this );
	symbol[i]->setFgColor( 0, 0, 0, 255 );
	symbol[i]->setBgColor( 0, 0, 0, 255 );
	symbol[i]->HideBorder = true;
	symbol[i]->setText("");
	}

	for (int j=0;j < 7; j++)
	{
	chevs_image[j] = new CImageLabel( "", 0, 0);
	chevs_image[j]->setParent( this );
	chevs_image[j]->setVisible( true );	
	chevs_image[j]->setPos( xx + 453,yy+ 59 + ((j)*58));

	chevs[j] = new TextPanel( "", xx + 453,yy+ 59 + ((j)*58), 58, 58);
	chevs[j]->setParent( this );
	chevs[j]->setBgColor( 0, 0, 0, 255 );
	}

	Dial = new CommandButton( CHudTextMessage::BufferedLocaliseTextString("#Dial"), xx + (21*3),yy +415, 152, 42);
	Dial->setParent( this );
	Dial->setFgColor( 0, 0, 255, 0 );
	Dial->setBgColor( 0, 0, 0, 0 );
	Dial->setVisible( false );
	Dial->HideBorder = true;

	Reseting = new CommandButton( CHudTextMessage::BufferedLocaliseTextString("#Reset"), xx + (21*3)+70+152,yy +415, 152, 42);
	Reseting->setParent( this );
	Reseting->setFgColor( 0, 0, 255, 0 );
	Reseting->setBgColor( 0, 0, 0, 0 );
	Reseting->HideBorder = true;
	
	Close = new CommandButton( CHudTextMessage::BufferedLocaliseTextString("#Menu_Cancel"), xx + (21*3)+((70+152)*2)+70,yy +415, 152, 42);
	Close->setParent( this );
	Close->setFgColor( 0, 0, 255, 0 );
	Close->setBgColor( 0, 0, 0, 0 );
	Close->HideBorder = true;

	//attach close window to cancel button
	Close->addActionSignal( new CMenuHandler_TextWindow(HIDE_TEXTWINDOW));
	Initialize();
}

void CUnasMenu :: Initialize( void )
{
	Reset();
}

void CUnasMenu::Update( void )
{
	bool mousestate = false;
	char *symbolentry = "";
	if (mousedown == 1 && lastmouser == 0)
		mousestate = true;

	lastmouser = mousedown;

	if (mousestate)
	{
		if ( Reseting->isArmed() )
		{
			if (IsActive())
				PlaySound("buttons/rt_button.wav", 1);
			Reset();
		}

		if (Candial < 7)
		for (int pd=1; pd < 40; pd++)
		{
			if (symbol[pd] && symbol[pd]->isArmed())
			{
				symbolentry = "";
				if (pd < 10)
					sprintf(symbolentry, "0%d", pd);
				else
					sprintf(symbolentry, "%d", pd);

				bool goodtogo = true;
				int emptymark = -1;
				for (int yyy=0; yyy<7;yyy++)
				{
					if (ChevCheck[yyy] && Chevron[yyy] == symbolentry)
						goodtogo=false;
					if (!ChevCheck[yyy] && emptymark < 0)
						emptymark = yyy;
				}

				if (emptymark > -1)
				{
					if (IsActive())
						PlaySound("buttons/rt_button.wav", 1);
					char tam[255];
					ChevCheck[emptymark] = true;
					Chevron[emptymark] = symbolentry;
					sprintf(Code, "%s%s", Code, symbolentry);
					sprintf(tam, "glyph%s", symbolentry);
					chevs_image[emptymark]->LoadImage(tam);
					Candial++;
				}
			}
		}

		if (Candial == 7 && !Dial->isVisible())
			Dial->setVisible( true );
		if (Candial == 7 && Dial->isArmed())
		{
			if (IsActive())
				PlaySound("buttons/rt_button.wav", 1);
			gEngfuncs.pfnClientCmd(Code);
			Reset();
		}
  
		for (int hy=0; hy<7;hy++)
			back_full[hy]->setVisible( false );
		back_full[Candial-1]->setVisible( true );  
	}
}

void CUnasMenu::Reset( void )
{
	Candial = 0;
	Dial->setVisible( false );
	sprintf(Code, "8HEG49E4G ");
	for (int u=0; u<7;u++)
	{
        chevs_image[u]->LoadImage("");
		Chevron[u] = "";
		ChevCheck[u] = false;
		back_full[u]->setVisible( false );
	}
}