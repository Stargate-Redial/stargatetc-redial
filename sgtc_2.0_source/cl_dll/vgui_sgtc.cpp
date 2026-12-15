/*#include "vgui_int.h"
#include "VGUI_Font.h"
#include "VGUI_ScrollPanel.h"
#include "VGUI_TextImage.h"

#include "hud.h"
#include "cl_util.h"
#include "vgui_TeamFortressViewport.h"


#define SG_TOPLEFT_X					XRES(40)
#define SG_TOPLEFT_Y					YRES(32)
#define SG_BUTTON_X						XRES(80)
#define SG_BUTTON_Y						YRES(24)
#define SG_SEPAR_X						XRES(10)
#define SG_SEPAR_Y						YRES(30)
#define SG_TEXT_X						XRES(260)
#define SG_TEXT_Y						YRES(192)
*/
/*void SGExtTextPanel::Initialize( void )
{
	m_pValide = new CommandButton( CHudTextMessage::BufferedLocaliseTextString( "Accepter" ), m_pButtonx, m_pButtony, XRES(62), TEAMMENU_BUTTON_SIZE_Y);
	m_pValide->setParent( getParent() );
	m_pValide->addActionSignal( new CMenuHandler_TextWindow(HIDE_TEXTWINDOW) );
	m_pValide->setVisible( true );
}*/
/*
CSGTCMenu::CSGTCMenu( int iTrans, int iRemoveMe, int x, int y, int wide, int tall) : CMenuPanel(iTrans, iRemoveMe, x,y,wide,tall)
{
	// Get the scheme used for the Titles
	CSchemeManager *pSchemes = gViewPort->GetSchemeManager();

	// schemes
	SchemeHandle_t hTitleScheme = pSchemes->getSchemeHandle( "Title Font" );
	SchemeHandle_t hTeamWindowText = pSchemes->getSchemeHandle( "Briefing Text" );
		
	int r, g, b, a;
	char sz[256];
	
	//Cree les 4 panneaux
	m_pMapTr  = new CTransparentPanel( 255, SG_TEXT_X + 2*SG_TOPLEFT_X, SG_TOPLEFT_Y, SG_TEXT_X, SG_TEXT_Y );
	m_pEquipeTr = new CTransparentPanel( 255, SG_TOPLEFT_X, SG_TEXT_Y + 2*SG_TOPLEFT_Y, SG_TEXT_X, SG_TEXT_Y );
	m_pTeamTr[0] = new CTransparentPanel( 255, SG_TOPLEFT_X, SG_TOPLEFT_Y, SG_TEXT_X, SG_TEXT_Y );
	m_pTeamTr[1] = new CTransparentPanel( 255, SG_TEXT_X + 2*SG_TOPLEFT_X, SG_TEXT_Y + 2*SG_TOPLEFT_Y, SG_TEXT_X, SG_TEXT_Y );	

	m_pMapTr->setParent( this );
	m_pEquipeTr->setParent( this );
	m_pTeamTr[0]->setParent( this );
	m_pTeamTr[1]->setParent( this );

	m_pMapTr->setBorder( new LineBorder( Color(0,0,255,0 )) );
	m_pEquipeTr->setBorder( new LineBorder( Color(0,0,255,0 )) );
	m_pTeamTr[0]->setBorder( new LineBorder( Color(0,0,255,0 )) );
	m_pTeamTr[1]->setBorder( new LineBorder( Color(0,0,255,0 )) );
	
	// Creer les 4 zones de textes attachees
	m_pInfoMap = new TextPanel("", SG_SEPAR_X, SG_SEPAR_Y, SG_TEXT_X - 2 * SG_SEPAR_X, SG_TEXT_Y - YRES(40));
	m_pInfoEquipe = new TextPanel("", SG_SEPAR_X, SG_SEPAR_Y, SG_TEXT_X - 2 * SG_SEPAR_X, SG_TEXT_Y - YRES(40));
	m_pInfoTeam[0] = new TextPanel("", SG_SEPAR_X, SG_SEPAR_Y, SG_TEXT_X - 2 * SG_SEPAR_X, SG_TEXT_Y - YRES(40));
	m_pInfoTeam[1] = new TextPanel("", SG_SEPAR_X, SG_SEPAR_Y, SG_TEXT_X - 2 * SG_SEPAR_X, SG_TEXT_Y - YRES(40));

	Font *pTextFont = pSchemes->getFont( hTeamWindowText );
	m_pInfoMap->setFont( pTextFont );
	m_pInfoEquipe->setFont( pTextFont );
	m_pInfoTeam[0]->setFont( pTextFont );
	m_pInfoTeam[1]->setFont( pTextFont );

	pSchemes->getFgColor( hTeamWindowText, r, g, b, a );
	m_pInfoMap->setFgColor( r, g, b, a );
	m_pInfoEquipe->setFgColor( r, g, b, a );
	m_pInfoTeam[0]->setFgColor( r, g, b, a );
	m_pInfoTeam[1]->setFgColor( r, g, b, a );

	pSchemes->getBgColor( hTeamWindowText, r, g, b, a );
	m_pInfoMap->setBgColor( r, g, b, a );
	m_pInfoEquipe->setBgColor( r, g, b, a );
	m_pInfoTeam[0]->setBgColor( r, g, b, a );
	m_pInfoTeam[1]->setBgColor( r, g, b, a );

	m_pInfoMap->setText( gHUD.m_TextMessage.BufferedLocaliseTextString("Decription de map") );
	m_pInfoEquipe->setText( gHUD.m_TextMessage.BufferedLocaliseTextString("Hello.") );
	m_pInfoTeam[0]->setText( gHUD.m_TextMessage.BufferedLocaliseTextString("Team 1 : SG-1") );
	m_pInfoTeam[1]->setText( gHUD.m_TextMessage.BufferedLocaliseTextString("Team 2 : Goauld") );

	m_pInfoMap->setParent( m_pMapTr );
	m_pInfoEquipe->setParent( m_pEquipeTr );
	m_pInfoTeam[0]->setParent( m_pTeamTr[0] );
	m_pInfoTeam[1]->setParent( m_pTeamTr[1] );

	m_pInfoMap->setVisible( true );
	m_pInfoEquipe->setVisible( true );
	m_pInfoTeam[0]->setVisible( true );
	m_pInfoTeam[1]->setVisible( true );

	// Creer les boutons de selection d equipe
	sprintf(sz, "jointeam 1");
	m_pTeamButton[0] = new CommandButton( CHudTextMessage::BufferedLocaliseTextString( "Joindre" ), SG_TEXT_X + SG_TOPLEFT_X - XRES(90), SG_TEXT_Y, SG_BUTTON_X, SG_BUTTON_Y);
	m_pTeamButton[0]->setParent( this );
	m_pTeamButton[0]->addActionSignal( new CMenuHandler_TextWindow(HIDE_TEXTWINDOW) );
	m_pTeamButton[0]->setVisible( true );
	m_pTeamButton[0]->setContentAlignment( vgui::Label::a_center );
	m_pTeamButton[0]->addActionSignal( new CMenuHandler_StringCommandWatch( sz, true ) );
	m_pTeamButton[0]->addInputSignal( new CHandler_MenuButtonOver(this, 0) );

	sprintf(sz, "jointeam 2");
	m_pTeamButton[1] = new CommandButton( CHudTextMessage::BufferedLocaliseTextString( "Joindre" ), SG_TEXT_X + 2 * SG_TOPLEFT_X + XRES(10), 2 * SG_TEXT_Y + SG_TOPLEFT_Y, SG_BUTTON_X, SG_BUTTON_Y);
	m_pTeamButton[1]->setParent( this );
	m_pTeamButton[1]->addActionSignal( new CMenuHandler_TextWindow(HIDE_TEXTWINDOW) );
	m_pTeamButton[1]->setVisible( true );
	m_pTeamButton[1]->setContentAlignment( vgui::Label::a_center );
	m_pTeamButton[1]->addActionSignal( new CMenuHandler_StringCommandWatch( sz, true ) );
	m_pTeamButton[1]->addInputSignal( new CHandler_MenuButtonOver(this, 1) );

	// Les titres
		// get the Font used for the Titles
	Font *pTitleFont = pSchemes->getFont( hTitleScheme );
	
	// map title
	m_pMap = new Label( "", 0, YRES(10), SG_TEXT_X, YRES(20));
	m_pMap->setParent( m_pMapTr );
	m_pMap->setFont( pTitleFont );
	pSchemes->getFgColor( hTitleScheme, r, g, b, a );
	m_pMap->setFgColor( r, g, b, a );
	pSchemes->getBgColor( hTitleScheme, r, g, b, a );
	m_pMap->setBgColor( r, g, b, a );
	m_pMap->setContentAlignment( vgui::Label::a_center );
	m_pMap->setText(gHUD.m_TextMessage.BufferedLocaliseTextString("Nom de la map"));

	// equipe title
	m_pEquipe = new Label( "", 0, YRES(10), SG_TEXT_X, YRES(20));
	m_pEquipe->setParent( m_pEquipeTr );
	m_pEquipe->setFont( pTitleFont );
	pSchemes->getFgColor( hTitleScheme, r, g, b, a );
	m_pEquipe->setFgColor( r, g, b, a );
	pSchemes->getBgColor( hTitleScheme, r, g, b, a );
	m_pEquipe->setBgColor( r, g, b, a );
	m_pEquipe->setContentAlignment( vgui::Label::a_center );
	m_pEquipe->setText(gHUD.m_TextMessage.BufferedLocaliseTextString("L'equipe de StargateTC:"));

	// team 1 title
	m_pTeam[0] = new Label( "", 0, YRES(10), SG_TEXT_X, YRES(20));
	m_pTeam[0]->setParent( m_pTeamTr[0] );
	m_pTeam[0]->setFont( pTitleFont );
	pSchemes->getFgColor( hTitleScheme, r, g, b, a );
	m_pTeam[0]->setFgColor( r, g, b, a );
	pSchemes->getBgColor( hTitleScheme, r, g, b, a );
	m_pTeam[0]->setBgColor( r, g, b, a );
	m_pTeam[0]->setContentAlignment( vgui::Label::a_center );
	m_pTeam[0]->setText(gHUD.m_TextMessage.BufferedLocaliseTextString("SG 1"));

	// team 2 title
	m_pTeam[1] = new Label( "", 0, YRES(10), SG_TEXT_X, YRES(20));
	m_pTeam[1]->setParent( m_pTeamTr[1]);
	m_pTeam[1]->setFont( pTitleFont );
	pSchemes->getFgColor( hTitleScheme, r, g, b, a );
	m_pTeam[1]->setFgColor( r, g, b, a );
	pSchemes->getBgColor( hTitleScheme, r, g, b, a );
	m_pTeam[1]->setBgColor( r, g, b, a );
	m_pTeam[1]->setContentAlignment( vgui::Label::a_center );
	m_pTeam[1]->setText(gHUD.m_TextMessage.BufferedLocaliseTextString("Goa'ulds"));

	// Lit les infos dans les fichiers
	
	{
		sprintf(sz, "info/sg1.txt");
		char *pfile = (char *)gEngfuncs.COM_LoadFile( sz, 5, NULL );
		if (pfile)
			m_pInfoTeam[0]->setText( pfile );
	}
	{
		sprintf(sz, "info/goauld.txt");
		char *pfile = (char *)gEngfuncs.COM_LoadFile( sz, 5, NULL );
		if (pfile)
			m_pInfoTeam[1]->setText( pfile );
	}
	{
		sprintf(sz, "info/equipe.txt");
		char *pfile = (char *)gEngfuncs.COM_LoadFile( sz, 5, NULL );
		if (pfile)
			m_pInfoEquipe->setText( pfile );
	}
	Initialize();
}

/*void CSGTCMenu::Initialize( void )
{
	setVisible( false );
}*/
/*
void CSGTCMenu::Initialize( void )
{
	m_bUpdatedMapName = false;
	m_iCurrentInfo = 0;
//	m_pScrollPanel->setScrollValue( 0, 0 );
}

void CSGTCMenu::Update( void )
{
	// Set the Map Title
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
			m_pMap->setText( szTitle );
			*ch = '.';

			// Update the map briefing
			strcpy( sz, level );
			ch = strchr( sz, '.' );
			*ch = '\0';
			strcat( sz, ".txt" );
			char *pfile = (char*)gEngfuncs.COM_LoadFile( sz, 5, NULL );
			if (pfile)
			{
				m_pInfoMap->setText( pfile );

				// Get the total size of the Briefing text and resize the text panel
				//int iXSize, iYSize;
				//m_pInfoMap->getTextImage()->getTextSize( iXSize, iYSize );
				//m_pInfoMap->setSize( iXSize, iYSize );
			}

			m_bUpdatedMapName = true;
		}
	}
}

//=====================================
// Key inputs
bool CSGTCMenu::SlotInput( int iSlot )
{
	// Check for AutoAssign
	/*if ( iSlot == 5)
	{
		m_pButtons[5]->fireActionSignal();
		return true;
	}

	// Spectate
	/*if ( iSlot == 6)
	{
		m_pSpectateButton->fireActionSignal();
		return true;
	}*/

	// Otherwise, see if a particular team is selectable
	/*if ( (iSlot < 1) || (iSlot > gViewPort->GetNumberOfTeams()) )
		return false;
	if ( !m_pButtons[ iSlot ] )
		return false;

	// Is the button pushable?
	if ( m_pButtons[ iSlot ]->isVisible() )
	{
		m_pButtons[ iSlot ]->fireActionSignal();
		return true;
	}
	*/
	/*return true;
}

//======================================
// Update the Team menu before opening it
void CSGTCMenu::Open( void )
{
	Update();
	CMenuPanel::Open();
}

void CSGTCMenu::paintBackground()
{
	// make sure we get the map briefing up
	if ( !m_bUpdatedMapName )
		Update();

	CMenuPanel::paintBackground();
}

//======================================
// Mouse is over a team button, bring up the class info
void CSGTCMenu::SetActiveInfo( int iInput )
{
/*	// Remove all the Info panels and bring up the specified one
	m_pSpectateButton->setArmed( false );
	for (int i = 1; i <= 5; i++)
	{
		m_pButtons[i]->setArmed( false );
		m_pTeamInfoPanel[i]->setVisible( false );
	}

	// 6 is Spectate
	if (iInput == 6)
	{
		m_pSpectateButton->setArmed( true );
	}
	else
	{
		m_pButtons[iInput]->setArmed( true );
		m_pTeamInfoPanel[iInput]->setVisible( true );
	}

	m_iCurrentInfo = iInput;

	m_pScrollPanel->validate();
	*//*
}
*/