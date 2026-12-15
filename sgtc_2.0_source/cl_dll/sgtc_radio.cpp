#include "vgui_int.h"
#include "VGUI_Font.h"
#include "VGUI_ScrollPanel.h"
#include "VGUI_TextImage.h"

#include "hud.h"
#include "cl_util.h"
#include "vgui_TeamFortressViewport.h"

#define SG_RADIO_BUTTON_X			XRES(80)
#define SG_RADIO_BUTTON_Y			YRES(20)

#define IMAGE_V			200	
#define IMAGE_H			400	

int Teamwinset;
float TimeStart;
/*extern int superguns;
extern int mousedown;*/

CSGTCRadioMenu::CSGTCRadioMenu( int iTrans, int iRemoveMe, int x, int y, int wide, int tall) : CMenuPanel(iTrans, iRemoveMe, x,y,wide,tall)
{	
	int compact;
	if (ScreenWidth < 1024)
		compact = 1;

	if (ScreenWidth < 800)
		compact = 2;

	// Get the scheme used for the Titles
	CSchemeManager *pSchemes = gViewPort->GetSchemeManager();

	// schemes
	SchemeHandle_t hTitleScheme = pSchemes->getSchemeHandle( "Title Font" );
	SchemeHandle_t hTeamWindowText = pSchemes->getSchemeHandle( "Briefing Text" );
		
	// title
	Font *pTextyFont = pSchemes->getFont( hTeamWindowText );
	Font *pTitleFont = pSchemes->getFont( hTitleScheme );

	Setstat[0] = new TextPanel( "", 0, ((ScreenHeight/3)*2) - (IMAGE_V/2), ScreenWidth, IMAGE_V);
    Setstat[0]->setParent( this );
	Setstat[0]->setBgColor( 0, 0, 0, 0);

	image[0] = new CImageLabel( "logotau", 0, 0);
	image[0]->setParent( this );
	image[0]->setVisible( false );	
	image[0]->setPos( (ScreenWidth/2)-(IMAGE_H/2) , ((ScreenHeight/3)*2) - (IMAGE_V/2));
	
	image[1] = new CImageLabel( "logogoa", 0, 0);
	image[1]->setParent( this );
	image[1]->setVisible( false );	
	image[1]->setPos( (ScreenWidth/2)-(IMAGE_H/2) , ((ScreenHeight/3)*2) - (IMAGE_V/2));
	
	image[2] = new CImageLabel( "logodraw", 0, 0);
	image[2]->setParent( this );
	image[2]->setVisible( false );	
	image[2]->setPos( (ScreenWidth/2)-(IMAGE_H/2) , ((ScreenHeight/3)*2) - (IMAGE_V/2));
}

void CSGTCRadioMenu::Initialize( void )
{

}	

void CSGTCRadioMenu::Update( void )
{
	if (Teamwinset > 0)
	{
		TimeStart = gEngfuncs.GetClientTime();
		gViewPort->m_RadioMenu->setVisible( true );
		if (Teamwinset == 1)
		{
		image[0]->setVisible( true );
		image[1]->setVisible( false );
		image[2]->setVisible( false );
		}
		if (Teamwinset == 2)
		{
		image[0]->setVisible( false );
		image[1]->setVisible( true );
		image[2]->setVisible( false );
		}
		if (Teamwinset == 3)
		{
		image[0]->setVisible( false );
		image[1]->setVisible( false );
		image[2]->setVisible( true );
		}
		Teamwinset = 0;
	}

	if (TimeStart + 10 < gEngfuncs.GetClientTime())
	{
		gViewPort->m_RadioMenu->setVisible( false );
		image[0]->setVisible( false );
		image[1]->setVisible( false );
		image[2]->setVisible( false );
	}
}

//=====================================
// Key inputs
bool CSGTCRadioMenu::SlotInput( int iSlot )
{
	return true;
}

void CSGTCRadioMenu::Open( void )
{
	Update();
	CMenuPanel::Open();
}

void CSGTCRadioMenu::Reset( void )
{
}