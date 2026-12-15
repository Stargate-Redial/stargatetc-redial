#include "vgui_int.h"
#include "VGUI_Font.h"
#include "VGUI_ScrollPanel.h"
#include "VGUI_TextImage.h"

#include "hud.h"
#include "cl_util.h"
#include "vgui_TeamFortressViewport.h"

#define SG_SEPARE_X						XRES(21)
#define SG_SEPARE_Y						YRES(21)
#define SG_TEXT_LARGEUR					XRES(210)
#define SG_TEXT_HAUTEUR					YRES(241)
#define SG_EQUIPE_Y						YRES(367)
#define SG_EQUIPE_HAUTEUR				YRES(76)
#define SG_TEXT_Y						YRES(105)
#define SG_CLASSTEXT_X					XRES(409)
#define SG_IMAGE_X						XRES(252)
#define	SG_IMAGE_Y						YRES(42)
#define SG_IMAGE_LARGEUR				XRES(136)
#define SG_IMAGE_HAUTEUR				YRES(304)
#define SG_TORRI_X						XRES(126)
#define SG_GOAULD_X						XRES(409)
#define SG_TEAMBUTTON_Y					YRES(42)
#define SG_TEAMBUTTON_LARGEUR			XRES(105)
#define SG_TEAMBUTTON_HAUTEUR			YRES(42)
#define SG_CLASSBUTTON_HAUTEUR			YRES(25)
#define SG_CLASSBUTTON_LARGEUR			XRES(120)
#define SG_TEAMIMAGE_Y					YRES(10)
#define SG_GOAULDIMAGE_X				XRES(535) //XRES(514)

ScrollPanel			*m_pScrollPanel;
ScrollPanel			*m_pScrollPanel2;

CSGTCMenu::CSGTCMenu( int iTrans, int iRemoveMe, int x, int y, int wide, int tall) : CMenuPanel(iTrans, iRemoveMe, x,y,wide,tall)
{
	memset( centrale, 0, sizeof(centrale) );
	int r=0, g=0, b=255, a;
	char sz[256];

	// Get the scheme used for the Titles
	CSchemeManager *pSchemes = gViewPort->GetSchemeManager();

	// schemes
	SchemeHandle_t hTitleScheme = pSchemes->getSchemeHandle( "Title Font" );
	SchemeHandle_t hTeamWindowText = pSchemes->getSchemeHandle( "Briefing Text" );
		
	// title
	Font *pTitleFont = pSchemes->getFont( hTitleScheme );
	titre = new Label( "Identifiez-vous", 0, 0, XRES(640), YRES(21) );
	titre->setParent( this );
	//titre->setTextAlignment( vgui::Label::a_center );
	titre->setFont( pTitleFont );
	titre->setFgColor( 140, 140, 240, 0 );
	titre->setBgColor( 0, 0, 80, 255);

	
	Back[0] = new TextPanel( "", 21, 21, ScreenWidth - (21*2), ScreenHeight - 21);
    Back[0]->setParent( this );
	Back[0]->setBorder( new LineBorder( Color( 0,0,255, 0) ) );
	Back[0]->setBgColor( 0, 0, 50, 100);
	/*
	for (int tyt=0; tyt < 3; tyt++)
	{
	m_pFullBorder[tyt] = new CTransparentPanel( 255, 21+tyt, 21+tyt, ScreenWidth - (21*2)-(tyt*2), ScreenHeight -21-(tyt*2));
    m_pFullBorder[tyt]->setParent( this );
	m_pFullBorder[tyt]->setBorder( new LineBorder( Color(148, 214, 206, 0) ) );
	}
	*/
	//Cree les panneaux
//	imageTr = new CTransparentPanel( 255, SG_IMAGE_X, SG_IMAGE_Y, SG_IMAGE_LARGEUR, SG_IMAGE_HAUTEUR);
	infoTeamTr[0] = new CTransparentPanel( 255, SG_SEPARE_X, SG_TEXT_Y, SG_TEXT_LARGEUR, SG_TEXT_HAUTEUR);
	infoTeamTr[1] = new CTransparentPanel( 255, SG_SEPARE_X, SG_TEXT_Y, SG_TEXT_LARGEUR, SG_TEXT_HAUTEUR);
	for ( int i=0; i<5; i++)
	for ( int j=0; j<2; j++)
	infoClassTr[i][j] = new CTransparentPanel( 255, SG_CLASSTEXT_X, SG_TEXT_Y, SG_TEXT_LARGEUR, SG_TEXT_HAUTEUR);

	equipeTr = new CTransparentPanel( 255, SG_SEPARE_X, SG_EQUIPE_Y-YRES(10), XRES(640)-2*SG_SEPARE_X, SG_EQUIPE_HAUTEUR+YRES(10));
	
//	imageTr->setParent( this );
	infoTeamTr[0]->setParent( this );
	infoTeamTr[1]->setParent( this );
	for ( i=0; i<5; i++)
	for ( int j=0; j<2; j++)
	infoClassTr[i][j]->setParent( this );
	equipeTr->setParent( this );

	infoTeamTr[0]->setBorder( new LineBorder( Color( 0,0,255, 0) ) );
	infoTeamTr[1]->setBorder( new LineBorder( Color( 0,0,255, 0) ) );
	for ( i=0; i<5; i++)
	for ( int j=0; j<2; j++)
	infoClassTr[i][j]->setBorder( new LineBorder( Color( 0,0,255, 0) ) );
	equipeTr->setBorder( new LineBorder( Color( 0,0,255, 0) ) );

	infoTeamTr[0]->setVisible( true );
	infoTeamTr[1]->setVisible( true );
/*
    m_pScrollPanel = new CTFScrollPanel( 0, 0, 10, 10);
	m_pScrollPanel->setParent( infoTeamTr[0] );
	m_pScrollPanel->setScrollBarAutoVisible(true, true);
	m_pScrollPanel->setScrollBarVisible(true, true);
    m_pScrollPanel->setVisible( true );
	m_pScrollPanel->validate();

	m_pScrollPanel2 = new CTFScrollPanel( 0, 0, 10, 10);
	m_pScrollPanel2->setParent( infoTeamTr[1] );
	m_pScrollPanel2->setScrollBarAutoVisible(true, true);
	m_pScrollPanel2->setScrollBarVisible(true, true);
    m_pScrollPanel2->setVisible( true );
	m_pScrollPanel2->validate();
*/
	//Cree les textes
	infoTeam[0] = new TextPanel( "", 0, 0, SG_TEXT_LARGEUR, SG_TEXT_HAUTEUR );
	infoTeam[1] = new TextPanel( "", 0, 0, SG_TEXT_LARGEUR, SG_TEXT_HAUTEUR );
	for ( i=0; i<5; i++)
	for ( int j=0; j<2; j++)
	infoClass[i][j] = new TextPanel( "", 0, 0, SG_TEXT_LARGEUR, SG_TEXT_HAUTEUR + 500);
	equipe = new TextPanel( "", 0, 0 , XRES(640) - 2* SG_SEPARE_X, SG_EQUIPE_HAUTEUR+YRES(10) );
	
	Font *pTextFont = pSchemes->getFont( hTeamWindowText );
	infoTeam[0]->setFont( pTextFont );
	infoTeam[1]->setFont( pTextFont );
	for ( i=0; i<5; i++)
	for ( int j=0; j<2; j++)
	infoClass[i][j]->setFont( pTextFont );
	equipe->setFont( pTextFont );

	infoTeam[0]->setFgColor( 85, 115, 185, 0 );
	infoTeam[1]->setFgColor( 85, 115, 185, 0 );
	for ( i=0; i<5; i++)
	for ( int j=0; j<2; j++)
	infoClass[i][j]->setFgColor( 85, 115, 185, 0 );
	equipe->setFgColor( 85, 115, 185, 0);

	pSchemes->getBgColor( hTeamWindowText, r, g, b, a );
	infoTeam[0]->setBgColor( r, g, b, a );
	infoTeam[1]->setBgColor( r, g, b, a );
	for ( i=0; i<5; i++)
	for ( int j=0; j<2; j++)
	infoClass[i][j]->setBgColor( r, g, b, a );
	equipe->setBgColor( r, g, b, a );
	
	infoTeam[0]->setText( gHUD.m_TextMessage.BufferedLocaliseTextString("File Missing") );
	infoTeam[1]->setText( gHUD.m_TextMessage.BufferedLocaliseTextString("File Missing") );
	for ( i=0; i<5; i++)
	for ( int j=0; j<2; j++)
	infoClass[i][j]->setText( gHUD.m_TextMessage.BufferedLocaliseTextString("Choississez d'abords une classe") );
	equipe->setText( gHUD.m_TextMessage.BufferedLocaliseTextString("Stargate TC , B.I.G. & Endolaylith") );
	
	//infoTeam[0]->setParent(m_pScrollPanel->getClient());
	//infoTeam[1]->setParent(m_pScrollPanel2->getClient());
	infoTeam[0]->setParent( infoTeamTr[0] );
	infoTeam[1]->setParent( infoTeamTr[1] );
	for ( i=0; i<5; i++)
	for ( int j=0; j<2; j++)
	infoClass[i][j]->setParent( infoClassTr[i][j] );
	equipe->setParent( equipeTr );
	
	infoTeam[0]->setVisible( true );
	infoTeam[1]->setVisible( true );
	for ( i=0; i<5; i++)
	for ( int j=0; j<2; j++)
	infoClass[i][j]->setVisible( true );
	equipe->setVisible( true );

	teamButton[0] = new CommandButton( CHudTextMessage::BufferedLocaliseTextString( "#Torri" ), SG_TORRI_X, SG_TEAMBUTTON_Y, SG_TEAMBUTTON_LARGEUR, SG_TEAMBUTTON_HAUTEUR );
	teamButton[1] = new CommandButton( CHudTextMessage::BufferedLocaliseTextString( "#Goauld" ), SG_GOAULD_X, SG_TEAMBUTTON_Y, SG_TEAMBUTTON_LARGEUR, SG_TEAMBUTTON_HAUTEUR );
	
	for (i=0; i<=1; i++)
	{
		teamButton[i]->setParent( this );
		teamButton[i]->addInputSignal( new CHandler_MenuButtonOver(this, 10+i) );
	}

	cancelButton = new CommandButton( CHudTextMessage::BufferedLocaliseTextString( "#Annuler" ), SG_GOAULD_X, (SG_EQUIPE_Y+SG_EQUIPE_HAUTEUR+SG_SEPARE_Y/3)-5, SG_TEAMBUTTON_LARGEUR, (2*SG_TEAMBUTTON_HAUTEUR)/3);
	autoassignButton = new CommandButton( CHudTextMessage::BufferedLocaliseTextString( "#AutoAssign" ), SG_TORRI_X + ((SG_GOAULD_X - SG_TORRI_X)*0.5), (SG_EQUIPE_Y+SG_EQUIPE_HAUTEUR+SG_SEPARE_Y/3)-5, SG_TEAMBUTTON_LARGEUR, (2*SG_TEAMBUTTON_HAUTEUR)/3);
	spectateButton = new CommandButton( CHudTextMessage::BufferedLocaliseTextString( "#Spectateur" ), SG_TORRI_X, (SG_EQUIPE_Y+SG_EQUIPE_HAUTEUR+SG_SEPARE_Y/3)-5, SG_TEAMBUTTON_LARGEUR, (2*SG_TEAMBUTTON_HAUTEUR)/3);

	cancelButton->setParent( this );
	autoassignButton->setParent( this );
	spectateButton->setParent( this );

	spectateButton->addActionSignal( new CMenuHandler_StringCommandWatch( "spectate" , true ) );
	autoassignButton->addActionSignal( new CMenuHandler_StringCommandWatch( "autopick" , true ) );
			
	cancelButton->addActionSignal( new CMenuHandler_TextWindow(HIDE_TEXTWINDOW) );
	autoassignButton->addActionSignal( new CMenuHandler_TextWindow(HIDE_TEXTWINDOW) );
	spectateButton->addActionSignal( new CMenuHandler_TextWindow(HIDE_TEXTWINDOW) );
	
/*				for ( int team = 0; team < 2; team++ )
			{
				if ( team == 1 )
				{
					sprintf( sz, "%sred", sTFClassSelection[i] );
				}
				else
				{
					sprintf( sz, "%sblue", sTFClassSelection[i] );
				}

				m_pClassImages[team][i] = new CImageLabel( sz, 0, 0, CLASSMENU_WINDOW_TEXT_X, CLASSMENU_WINDOW_TEXT_Y );

				CImageLabel *pLabel = m_pClassImages[team][i];
				pLabel->setParent( m_pClassInfoPanel[i] );
				//pLabel->setBorder(new LineBorder());

				if ( team != 1 )
				{
					pLabel->setVisible( false );
				}
				
				// Reposition it based upon it's size
				int xOut, yOut;
				pNameLabel->getTextSize( xOut, yOut );
				pLabel->setPos( (CLASSMENU_WINDOW_TEXT_X - pLabel->getWide()) / 2, yOut /2 );
			}
	*/
	for (i=0; i<=1; i++)
	{
		for (int j=0; j<5; j++)
		{
			switch (i*5+j)
			{
			case 0:
				//classButton[j][i] = new CommandButton( CHudTextMessage::BufferedLocaliseTextString( "Oneill" ), XRES(50), (SG_CLASSBUTTON_HAUTEUR + YRES(10) )*(j + 1), SG_CLASSBUTTON_LARGEUR, SG_CLASSBUTTON_HAUTEUR );
				sprintf(sz, "oneill");
				break;
			case 1:
				//classButton[j][i] = new CommandButton( CHudTextMessage::BufferedLocaliseTextString( "Carter" ), XRES(50), (SG_CLASSBUTTON_HAUTEUR + YRES(10) )*(j + 1), SG_CLASSBUTTON_LARGEUR, SG_CLASSBUTTON_HAUTEUR );
				sprintf(sz, "carter");
				break;
			case 2:
				//classButton[j][i] = new CommandButton( CHudTextMessage::BufferedLocaliseTextString( "Jackson" ), XRES(50), (SG_CLASSBUTTON_HAUTEUR + YRES(10) )*(j + 1), SG_CLASSBUTTON_LARGEUR, SG_CLASSBUTTON_HAUTEUR );
				sprintf(sz, "jackson");
				break;
			case 3:
				//classButton[j][i] = new CommandButton( CHudTextMessage::BufferedLocaliseTextString( "Teal\'c" ), XRES(50), (SG_CLASSBUTTON_HAUTEUR + YRES(10) )*(j + 1), SG_CLASSBUTTON_LARGEUR, SG_CLASSBUTTON_HAUTEUR );
				sprintf(sz, "tealc");
				break;
			case 4:
				//classButton[j][i] = new CommandButton( CHudTextMessage::BufferedLocaliseTextString( "Soldat" ), XRES(50), (SG_CLASSBUTTON_HAUTEUR + YRES(10) )*(j + 1), SG_CLASSBUTTON_LARGEUR, SG_CLASSBUTTON_HAUTEUR );
				sprintf(sz, "soldat");
				break;
			case 5:
				//classButton[j][i] = new CommandButton( CHudTextMessage::BufferedLocaliseTextString( "Dieu" ), XRES(50), (SG_CLASSBUTTON_HAUTEUR + YRES(10) )*(j + 1), SG_CLASSBUTTON_LARGEUR, SG_CLASSBUTTON_HAUTEUR );
				sprintf(sz, "dieu");
				break;
			case 6:
				//classButton[j][i] = new CommandButton( CHudTextMessage::BufferedLocaliseTextString( "Anubis" ), XRES(50), (SG_CLASSBUTTON_HAUTEUR + YRES(10) )*(j + 1), SG_CLASSBUTTON_LARGEUR, SG_CLASSBUTTON_HAUTEUR );
				sprintf(sz, "anubis");
				break;
			case 7:
				//classButton[j][i] = new CommandButton( CHudTextMessage::BufferedLocaliseTextString( "Jaffa" ), XRES(50), (SG_CLASSBUTTON_HAUTEUR + YRES(10) )*(j + 1), SG_CLASSBUTTON_LARGEUR, SG_CLASSBUTTON_HAUTEUR );
				sprintf(sz, "jaffa");
				break;
			case 8:
				//classButton[j][i] = new CommandButton( CHudTextMessage::BufferedLocaliseTextString( "Prima" ), XRES(50), (SG_CLASSBUTTON_HAUTEUR + YRES(10) )*(j + 1), SG_CLASSBUTTON_LARGEUR, SG_CLASSBUTTON_HAUTEUR );
				sprintf(sz, "prima");
				break;
			case 9:
				//classButton[j][i] = new CommandButton( CHudTextMessage::BufferedLocaliseTextString( "Esclave" ), XRES(50), (SG_CLASSBUTTON_HAUTEUR + YRES(10) )*(j + 1), SG_CLASSBUTTON_LARGEUR, SG_CLASSBUTTON_HAUTEUR );
				sprintf(sz, "esclave");
				break;
			}
			centrale[j][i] = new CImageLabel( sz, 0, 0);//, SG_IMAGE_LARGEUR, SG_IMAGE_HAUTEUR );

			CImageLabel *pLabel = centrale[j][i];
			pLabel->setParent( this );
			pLabel->setVisible( false );
			
			pLabel->setPos( SG_IMAGE_X + ( XRES(136)-pLabel->getImageWide() )/2 , SG_IMAGE_Y + ( YRES(304)-pLabel->getImageTall() )/2 );
		}
	}
		

	for (i=0; i<=1; i++)
	{
		for (int j=0; j<5; j++)
		{
			switch (i*5+j)
			{
			case 0:
				//classButton[j][i] = new CommandButton( CHudTextMessage::BufferedLocaliseTextString( "Oneill" ), XRES(50), (SG_CLASSBUTTON_HAUTEUR + YRES(10) )*(j + 1), SG_CLASSBUTTON_LARGEUR, SG_CLASSBUTTON_HAUTEUR );
				sprintf(sz, "#Oneill");
				break;
			case 1:
				//classButton[j][i] = new CommandButton( CHudTextMessage::BufferedLocaliseTextString( "Carter" ), XRES(50), (SG_CLASSBUTTON_HAUTEUR + YRES(10) )*(j + 1), SG_CLASSBUTTON_LARGEUR, SG_CLASSBUTTON_HAUTEUR );
				sprintf(sz, "#Carter");
				break;
			case 2:
				//classButton[j][i] = new CommandButton( CHudTextMessage::BufferedLocaliseTextString( "Jackson" ), XRES(50), (SG_CLASSBUTTON_HAUTEUR + YRES(10) )*(j + 1), SG_CLASSBUTTON_LARGEUR, SG_CLASSBUTTON_HAUTEUR );
				sprintf(sz, "#Jackson");
				break;
			case 3:
				//classButton[j][i] = new CommandButton( CHudTextMessage::BufferedLocaliseTextString( "Teal\'c" ), XRES(50), (SG_CLASSBUTTON_HAUTEUR + YRES(10) )*(j + 1), SG_CLASSBUTTON_LARGEUR, SG_CLASSBUTTON_HAUTEUR );
				sprintf(sz, "#Tealc");
				break;
			case 4:
				//classButton[j][i] = new CommandButton( CHudTextMessage::BufferedLocaliseTextString( "Soldat" ), XRES(50), (SG_CLASSBUTTON_HAUTEUR + YRES(10) )*(j + 1), SG_CLASSBUTTON_LARGEUR, SG_CLASSBUTTON_HAUTEUR );
				sprintf(sz, "#Soldat");
				break;
			case 5:
				//classButton[j][i] = new CommandButton( CHudTextMessage::BufferedLocaliseTextString( "Dieu" ), XRES(50), (SG_CLASSBUTTON_HAUTEUR + YRES(10) )*(j + 1), SG_CLASSBUTTON_LARGEUR, SG_CLASSBUTTON_HAUTEUR );
				sprintf(sz, "#Dieu");
				break;
			case 6:
				//classButton[j][i] = new CommandButton( CHudTextMessage::BufferedLocaliseTextString( "Anubis" ), XRES(50), (SG_CLASSBUTTON_HAUTEUR + YRES(10) )*(j + 1), SG_CLASSBUTTON_LARGEUR, SG_CLASSBUTTON_HAUTEUR );
				sprintf(sz, "#Anubis");
				break;
			case 7:
				//classButton[j][i] = new CommandButton( CHudTextMessage::BufferedLocaliseTextString( "Jaffa" ), XRES(50), (SG_CLASSBUTTON_HAUTEUR + YRES(10) )*(j + 1), SG_CLASSBUTTON_LARGEUR, SG_CLASSBUTTON_HAUTEUR );
				sprintf(sz, "#Jaffa");
				break;
			case 8:
				//classButton[j][i] = new CommandButton( CHudTextMessage::BufferedLocaliseTextString( "Prima" ), XRES(50), (SG_CLASSBUTTON_HAUTEUR + YRES(10) )*(j + 1), SG_CLASSBUTTON_LARGEUR, SG_CLASSBUTTON_HAUTEUR );
				sprintf(sz, "#Prima");
				break;
			case 9:
				//classButton[j][i] = new CommandButton( CHudTextMessage::BufferedLocaliseTextString( "Esclave" ), XRES(50), (SG_CLASSBUTTON_HAUTEUR + YRES(10) )*(j + 1), SG_CLASSBUTTON_LARGEUR, SG_CLASSBUTTON_HAUTEUR );
				sprintf(sz, "#Esclave");
				break;
			}
			classButton[j][i] = new CommandButton( CHudTextMessage::BufferedLocaliseTextString( sz ), XRES(50), (SG_CLASSBUTTON_HAUTEUR + YRES(10) )*(j + 1), SG_CLASSBUTTON_LARGEUR, SG_CLASSBUTTON_HAUTEUR );

			classButton[j][i]->setParent( infoTeamTr[i] );
			//classButton[j][i]->addActionSignal( new CMenuHandler_StringCommandWatch( sz, true ) );
			sprintf(sz, "classe %d %d", j+1, i+1);
			classButton[j][i]->addActionSignal( new CMenuHandler_StringCommandWatch( sz, true ) );
	/*		sprintf(sz, "jointeam %d", i+1);
			classButton[j][i]->addActionSignal( new CMenuHandler_StringCommandWatch( sz, true ) );	
*/
			classButton[j][i]->addActionSignal( new CMenuHandler_TextWindow(HIDE_TEXTWINDOW) );
			classButton[j][i]->addInputSignal( new CHandler_MenuButtonOver(this, 5*i+j) );
			classButton[j][i]->setVisible( true );

			switch (i*5+j)
			{
			case 0:
				classButton[j][i] = new CommandButton( CHudTextMessage::BufferedLocaliseTextString( "Oneill" ), XRES(50), (SG_CLASSBUTTON_HAUTEUR + YRES(10) )*(j + 1), SG_CLASSBUTTON_LARGEUR, SG_CLASSBUTTON_HAUTEUR );
				sprintf(sz, "info/oneill.txt");
				break;
			case 1:
				//classButton[j][i] = new CommandButton( CHudTextMessage::BufferedLocaliseTextString( "Carter" ), XRES(50), (SG_CLASSBUTTON_HAUTEUR + YRES(10) )*(j + 1), SG_CLASSBUTTON_LARGEUR, SG_CLASSBUTTON_HAUTEUR );
				sprintf(sz, "info/carter.txt");
				break;
			case 2:
				//classButton[j][i] = new CommandButton( CHudTextMessage::BufferedLocaliseTextString( "Jackson" ), XRES(50), (SG_CLASSBUTTON_HAUTEUR + YRES(10) )*(j + 1), SG_CLASSBUTTON_LARGEUR, SG_CLASSBUTTON_HAUTEUR );
				sprintf(sz, "info/jackson.txt");
				break;
			case 3:
				//classButton[j][i] = new CommandButton( CHudTextMessage::BufferedLocaliseTextString( "Teal\'c" ), XRES(50), (SG_CLASSBUTTON_HAUTEUR + YRES(10) )*(j + 1), SG_CLASSBUTTON_LARGEUR, SG_CLASSBUTTON_HAUTEUR );
				sprintf(sz, "info/tealc.txt");
				break;
			case 4:
				//classButton[j][i] = new CommandButton( CHudTextMessage::BufferedLocaliseTextString( "Soldat" ), XRES(50), (SG_CLASSBUTTON_HAUTEUR + YRES(10) )*(j + 1), SG_CLASSBUTTON_LARGEUR, SG_CLASSBUTTON_HAUTEUR );
				sprintf(sz, "info/soldat.txt");
				break;
			case 5:
				//classButton[j][i] = new CommandButton( CHudTextMessage::BufferedLocaliseTextString( "Dieu" ), XRES(50), (SG_CLASSBUTTON_HAUTEUR + YRES(10) )*(j + 1), SG_CLASSBUTTON_LARGEUR, SG_CLASSBUTTON_HAUTEUR );
				sprintf(sz, "info/dieu.txt");
				break;
			case 6:
				//classButton[j][i] = new CommandButton( CHudTextMessage::BufferedLocaliseTextString( "Anubis" ), XRES(50), (SG_CLASSBUTTON_HAUTEUR + YRES(10) )*(j + 1), SG_CLASSBUTTON_LARGEUR, SG_CLASSBUTTON_HAUTEUR );
				sprintf(sz, "info/anubis.txt");
				break;
			case 7:
				//classButton[j][i] = new CommandButton( CHudTextMessage::BufferedLocaliseTextString( "Jaffa" ), XRES(50), (SG_CLASSBUTTON_HAUTEUR + YRES(10) )*(j + 1), SG_CLASSBUTTON_LARGEUR, SG_CLASSBUTTON_HAUTEUR );
				sprintf(sz, "info/jaffa.txt");
				break;
			case 8:
				//classButton[j][i] = new CommandButton( CHudTextMessage::BufferedLocaliseTextString( "Prima" ), XRES(50), (SG_CLASSBUTTON_HAUTEUR + YRES(10) )*(j + 1), SG_CLASSBUTTON_LARGEUR, SG_CLASSBUTTON_HAUTEUR );
				sprintf(sz, "info/prima.txt");
				break;
			case 9:
				//classButton[j][i] = new CommandButton( CHudTextMessage::BufferedLocaliseTextString( "Esclave" ), XRES(50), (SG_CLASSBUTTON_HAUTEUR + YRES(10) )*(j + 1), SG_CLASSBUTTON_LARGEUR, SG_CLASSBUTTON_HAUTEUR );
				sprintf(sz, "info/esclave.txt");
				break;
			}
			char *pfile=NULL;
			pfile=(char *)gEngfuncs.COM_LoadFile( sz, 5, NULL );
			if (pfile)
				infoClass[j][i]->setText( pfile );
			else
			{
				sprintf(sz, "fichier absent %s", sz );
				infoClass[j][i]->setText( sz );
			}

			m_pScrollPanel[j][i] = new CTFScrollPanel( 0, 0, SG_TEXT_LARGEUR - XRES(3), SG_TEXT_HAUTEUR - YRES(3));
			m_pScrollPanel[j][i]->setParent( infoClassTr[j][i] );
		    m_pScrollPanel[j][i]->setScrollBarAutoVisible(false, false);
			m_pScrollPanel[j][i]->setScrollBarVisible(false, false);
			m_pScrollPanel[j][i]->setVisible( true );
			m_pScrollPanel[j][i]->validate();
			
			infoClass[j][i]->setParent( m_pScrollPanel[j][i] );
		}
	}

	torri=new CImageLabel( CHudTextMessage::BufferedLocaliseTextString( "#Torri" ) ,0 , 0);
	torri->setParent( this );
	torri->setVisible( true );
	torri->setPos( SG_SEPARE_X, SG_TEAMBUTTON_Y );

	goauld=new CImageLabel( CHudTextMessage::BufferedLocaliseTextString( "#Goauld" ) ,0 ,0 );
	goauld->setParent( this );
	goauld->setVisible( true );
	goauld->setPos( SG_GOAULDIMAGE_X, SG_TEAMBUTTON_Y );

	// Lit les infos dans les fichiers
	sprintf(sz, "info/equipe.txt");
	char *pfile = (char *)gEngfuncs.COM_LoadFile( sz, 5, NULL );
	if (pfile)
		equipe->setText( pfile );

	sprintf(sz, "info/sg1.txt");
	pfile = (char *)gEngfuncs.COM_LoadFile( sz, 5, NULL );
	if (pfile)
		infoTeam[0]->setText( pfile );

	sprintf(sz, "info/goauld.txt");
	pfile = (char *)gEngfuncs.COM_LoadFile( sz, 5, NULL );
	if (pfile)
		infoTeam[1]->setText( pfile );

	Initialize();
}

void CSGTCMenu::Initialize( void )
{
	m_iCurrentInfo = 0;
	equipeSelectionnee = -1;
	
	for ( int i=0; i<5; i++)
	for ( int j=0; j<2; j++)
	{
		infoClassTr[i][j]->setVisible(false);
	/*infoTeam[0]->setVisible( false );
	m_pScrollPanel->validate();
	infoTeam[1]->setVisible( false );
	m_pScrollPanel2->validate();*/
	}
}	

void CSGTCMenu::Update( void )
{
	if(gHUD.m_iIntermission)
		return;

	for (int i=0; i<=1; i++)
		teamButton[i]->setArmed( false );
	for (i=0; i<=1; i++)
		for (int j=0; j<5; j++)
			classButton[j][i]->setArmed( false );

	cancelButton->setArmed( false );
	autoassignButton->setArmed( false );
	spectateButton->setArmed( false );
	
	for (i=0; i<2; i++)
		for (int j=0; j<5; j++)
			m_pScrollPanel[j][i]->validate();
	
	if ( equipeSelectionnee != -1 )
	{
		infoTeamTr[equipeSelectionnee]->setVisible( true );
		infoTeamTr[1-equipeSelectionnee]->setVisible( false );
	}
	else
	{
		infoTeamTr[0]->setVisible( false );
		infoTeamTr[1]->setVisible( false );
	}/*
		infoTeam[0]->setVisible( true );
	m_pScrollPanel->validate();
		infoTeam[1]->setVisible( true );
	m_pScrollPanel2->validate();*/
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
	//m_pTeamButton[ iSlot ]->fireActionSignal();
	
	return true;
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
//	if ( !m_bUpdatedMapName )
//		Update();

	CMenuPanel::paintBackground();
}

//======================================
// Mouse is over a team button, bring up the class info
void CSGTCMenu::SetActiveInfo( int iInput )
{
	int i; int j;
	switch ( iInput )
	{
	case 0:
	case 1:
	case 2:
	case 3:
	case 4:
	case 5:
	case 6:
	case 7:
	case 8:
	case 9:
		for (i=0;i<5;i++)
		for (j=0;j<2;j++)
		{
			infoClassTr[i][j]->setVisible((i==iInput%5) && (j==iInput/5));
			centrale[i][j]->setVisible((i==iInput%5) && (j==iInput/5));
		}
		break;
	case 10:
	case 11:
		equipeSelectionnee = iInput-10;
		infoTeamTr[equipeSelectionnee]->setVisible( true );
		infoTeamTr[1-equipeSelectionnee]->setVisible( false );
		break;
	}
	
	/*if ( (equipeSelectionnee != iInput-10) && ( iInput == 10 || iInput == 11 ) )
	{
		equipeSelectionnee = iInput-10;
		teamButton[equipeSelectionnee]->setArmed( true );
		teamButton[1 - equipeSelectionnee]->setArmed( false );
		

		for (int i=0; i<=1; i++)
		{
			for (int j=0; i<5; j++)
			{
				bool value = (equipeSelectionnee == i);
				classButton[j][i]->setVisible( value );
			}
		}
	}*/
	
}



