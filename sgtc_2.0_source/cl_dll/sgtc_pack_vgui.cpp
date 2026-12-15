//Endolaylith's Pack weapons selection

#include "vgui_int.h"
#include "VGUI_Font.h"
#include "VGUI_ScrollPanel.h"
#include "VGUI_TextImage.h"

#include "hud.h"
#include "cl_util.h"
#include "vgui_TeamFortressViewport.h"

#define BUTTON_COUNT              4

extern int teamnumber;
extern int mousedown;
extern int WP_Reset;
bool blanked_out = false;

char *sTauClassesCode[] = 
{
	"oneill",
	"carter",
	"jackson",
	"tealc",
	"soldat",
	"unas",
};

char *sGoaClassesCode[] = 
{
	"dieu",
	"anubis",
	"jaffa",
	"prima",
	"esclave",
	"unas",
};

CSGTCMenuEquipPack::CSGTCMenuEquipPack( int iTrans, int iRemoveMe, int x, int y, int wide, int tall) : CMenuPanel(iTrans, iRemoveMe, x,y,wide,tall)
{	
	// Get the scheme used for the Titles
	CSchemeManager *pSchemes = gViewPort->GetSchemeManager();

	// schemes
	SchemeHandle_t hTitleScheme = pSchemes->getSchemeHandle( "Title Font" );
	SchemeHandle_t hTeamWindowText = pSchemes->getSchemeHandle( "Briefing Text" );
		
	// title
	Font *pTitleFont = pSchemes->getFont( hTitleScheme );
	titre = new Label( "Identifiez-vous", 0, 0, XRES(640), YRES(21) );
	titre->setParent( this );

	titre->setFont( pTitleFont );
	titre->setFgColor( 140, 140, 240, 0 );
	titre->setBgColor( 0, 0, 0, 255);
    
	//endos menus for equip starts here!!!

	Stat[0] = new TextPanel( "", 21, 21, ScreenWidth - (21*2), ScreenHeight - (21*2));
    Stat[0]->setParent( this );
	Stat[0]->setBorder( new LineBorder( Color( 0,0,255, 0) ) );
	Stat[0]->setBgColor( 0, 0, 50, 100);
/*
	for (int tyt=0; tyt < 3; tyt++)
	{
	m_pFullBorder[tyt] = new CTransparentPanel( 255, 21+tyt, 21+tyt, ScreenWidth - (21*2)-(tyt*2), ScreenHeight - 42-(tyt*2));
    m_pFullBorder[tyt]->setParent( this );
	m_pFullBorder[tyt]->setBorder( new LineBorder( Color(148, 214, 206, 0) ) );
	}
*/
	Stat[4] = new TextPanel( "", ((21*2)+260)+21, 21*2, ScreenWidth-((21*2)+260)-(21*3), ScreenHeight - (42*2) - (21*3));
    Stat[4]->setParent( this );
	Stat[4]->setBorder( new LineBorder( Color( 0,0,255, 0) ) );
	Stat[4]->setFgColor( 140, 140, 200, 0 );
	Stat[4]->setBgColor( 0, 0, 0, 255);

	char szj[256];

    for (int i=0; i < BUTTON_COUNT; i++)
	{
		switch (i)
		{
		case 0:  sprintf(szj, "#PACK1");         break;
		case 1:  sprintf(szj, "#PACK2");         break;
		case 2:  sprintf(szj, "#PACK3");         break;
		case 3:  sprintf(szj, "#PACK4");         break;
		}

		packbutton[i] = new CommandButton( CHudTextMessage::BufferedLocaliseTextString( szj ), 21*2, 21*2 + ((29+8)*i), 260, 29);
	    packbutton[i]->setParent( this );
		packbutton[i]->setFgColor( 140, 140, 140, 0 );
        packbutton[i]->setVisible( false );
	}

	cancelButton = new CommandButton( CHudTextMessage::BufferedLocaliseTextString( "#Annuler" ), (ScreenWidth/2) + 152 + 21, ScreenHeight - (21*2)-42, 152, 42);
	okButton = new CommandButton( CHudTextMessage::BufferedLocaliseTextString( "#Apply" ), (ScreenWidth/2) - 152 - 21, ScreenHeight - (21*2) - 42, 152, 42);

	cancelButton->setParent( this );
	okButton->setParent( this );

	cancelButton->addActionSignal( new CMenuHandler_TextWindow(HIDE_TEXTWINDOW));

	Initialize();
}

void CSGTCMenuEquipPack::Initialize( void )
{
	Reset();
}	

void CSGTCMenuEquipPack::Update( void )
{
	if(gHUD.m_iIntermission)
		return;

	if (!showtext)
        Stat[4]->setText("");

    if (lastteam != theteam || lastclasse != pclasse)
		Reset();

	lastteam = theteam;
    lastclasse = pclasse;

	bool mousestate = false;
	bool allowchange = false;
	if (mousedown == 1 && lastmouse == 0)
		mousestate = true;

	if (dead)
		mousestate = false;

	lastmouse = mousedown;

	if (WP_Reset>0)
	{
        Reset();
		WP_Reset=0;
	}

	for ( int tt=0; tt < BUTTON_COUNT; tt++)
	{
		if (packbutton[tt] && packbutton[tt]->isArmed() && mousestate)
		    allowchange = true;

		if (tt < packcount)
		    packbutton[tt]->setVisible( true );
		else
		{
			packbutton[tt]->Fletched = false;
            packbutton[tt]->setVisible( false );
		}
	}

	for ( int t=0; t < BUTTON_COUNT; t++)
	{
		if (allowchange)
			packbutton[t]->Fletched = false;

		if (t < packcount)
		    packbutton[t]->setVisible( true );
		else
            packbutton[t]->setVisible( false );

		if (packbutton[t] && packbutton[t]->isArmed())
		{
			showtext = t+1;
			if (mousestate)
			{
				if (IsActive())
				    PlaySound("buttons/rt_button.wav", 1);
				packbutton[t]->Fletched = true;
				Pack = t+1;
			}
			okButton->Fletched = false;
		}
	}

	if (showtext)
	{
		char tf[256], lm[256];

		GetPlayerData();

		switch (showtext-1)
		{
		case 0:  sprintf(tf, "info/pack1_%s.txt", vx);  break;
		case 1:  sprintf(tf, "info/pack2_%s.txt", vx);  break;
		case 2:  sprintf(tf, "info/pack3_%s.txt", vx);  break;
		case 3:  sprintf(tf, "info/pack4_%s.txt", vx);  break;
		}
		char *pfile=NULL;
		pfile=(char *)gEngfuncs.COM_LoadFile( tf, 5, NULL );
    	if (pfile)
			Stat[4]->setText( pfile );
		else
		{
				sprintf(lm, "missing text file %s", tf );
				Stat[4]->setText( lm );
		}
		Stat[4]->setVisible( true );
	}


	if (okButton->isArmed() && mousestate)
	{
		if (IsActive())
		    PlaySound("buttons/rt_button.wav", 1);

		for (int hl=0; hl < 28; hl++)
             Setting[hl]=0;

        GetPlayerData();
		SetUpWeapons();

		char mz[256]= "gond4h9wp";
        for (int hln=0; hln < 28; hln++)
             sprintf(mz, "%s %d", mz, Setting[hln]);

	    gEngfuncs.pfnClientCmd(mz);
		okButton->Fletched = true;
	}
}

//=====================================
// Key inputs
bool CSGTCMenuEquipPack::SlotInput( int iSlot )
{
	return true;
}

//======================================
// Update the Team menu before opening it
void CSGTCMenuEquipPack::Open( void )
{
	GetPlayerData();
	Update();
	CMenuPanel::Open();
}

void CSGTCMenuEquipPack::paintBackground()
{
	GetPlayerData();
	Update();
	CMenuPanel::paintBackground();
}

//======================================
// Mouse is over a team button, bring up the class info
void CSGTCMenuEquipPack::SetActiveInfo( int iInput )
{
	GetPlayerData();
	Update();
/*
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
	case 10:
	case 11:
		break;
	}
*/
}

void CSGTCMenuEquipPack::Reset( void )
{
	CMenuPanel::Reset();
	m_iCurrentInfo = 0;
	showtext = 0;
	okButton->Fletched = false;
    for (int hl=0; hl < 28; hl++)
         Setting[hl]=0;

    GetPlayerData();
	packcount = 2;

	if (theteam == 1 && pclasse == 4)
			packcount = 4;
	if (theteam == 2 && pclasse == 2)
			packcount = 4;

	if (theteam == 0)
		packcount = 0;

	for ( int j=0; j < BUTTON_COUNT; j++)
	{
		Pack = 0;
		if (j < packcount)
		    packbutton[j]->setVisible( true );
		else
            packbutton[j]->setVisible( false );

		packbutton[j]->Fletched = false;
	}
}

void CSGTCMenuEquipPack::GetPlayerData()
{
	hud_player_info_t *pl_info = NULL;
	for (int ii = 1; ii < MAX_PLAYERS; ii++ )
	{
		pl_info = &g_PlayerInfoList[ ii ];
		if ( pl_info->thisplayer ) // if it is their name, draw it a different color
		{
		   theteam = g_PlayerExtraInfo[ii].teamnumber;
		   pclasse = g_PlayerExtraInfo[ii].playerclass-1;
		   dead = g_PlayerExtraInfo[ii].dead;
		   if (theteam == 2)
			   sprintf( vx, "%s", CHudTextMessage::BufferedLocaliseTextString( sGoaClassesCode[ pclasse ] )  );
		   else if (theteam == 1)
			   sprintf( vx, "%s", CHudTextMessage::BufferedLocaliseTextString( sTauClassesCode[ pclasse ] )  );
		}
	}
}

void CSGTCMenuEquipPack::SetUpWeapons()
{
	if (theteam == 1)
	{
	    switch (pclasse)
		{
	    case 0:

            switch (Pack) //oneill
			{
			case 1:
				Setting[6] = 1;
				Setting[10] = 1;
				Setting[15] = 1;
				Setting[20] = 1;
				Setting[22] = 1;
				break;
			case 2:
				Setting[3] = 1;
				Setting[11] = 1;
				Setting[7] = 1;
				Setting[15] = 1;
				Setting[23] = 1;
				break;
			}

			break;
		case 1:

            switch (Pack) //carter
			{
			case 1: 
				Setting[8] = 1;
				Setting[12] = 1;
				Setting[22] = 1;
				Setting[24] = 1;
				break;
			case 2: 
				Setting[10] = 1;
				Setting[4] = 1;
				Setting[20] = 1;
				Setting[23] = 1;
				break;
			}
			
			break;
		case 2:
			
            switch (Pack) //jackson
			{
			case 1: 
				Setting[3] = 1;
				Setting[5] = 1;
				Setting[20] = 1;
				Setting[15] = 1;
				Setting[25] = 1;
				break;
			case 2: 
				Setting[10] = 1;
				Setting[6] = 1;
				Setting[16] = 1;
				Setting[26] = 1;
				Setting[24] = 1;
				break;
			}

			break;
		case 3:
			
            switch (Pack) //tealc
			{
			case 1: 
				Setting[8] = 1;
				Setting[11] = 1;
				Setting[16] = 1;
				Setting[23] = 1;
				Setting[24] = 1;
				break;
			case 2: 
				Setting[10] = 1;
				Setting[12] = 1;
				Setting[7] = 1;
				Setting[15] = 1;
				Setting[25] = 1;
				break;
			}

			break;
		case 4:
			
            switch (Pack) //soldat
			{
			case 1: 
				Setting[8] = 1;
				Setting[15] = 1;
				Setting[16] = 1;
				Setting[23] = 1;
				Setting[25] = 1;
				break;
			case 2: 
				Setting[3] = 1;
				Setting[4] = 1;
				Setting[20] = 1;
				Setting[22] = 1;
				Setting[26] = 1;
				break;
			case 3: 
				Setting[3] = 1;
				Setting[6] = 1;
				Setting[15] = 1;
				Setting[16] = 1;
				break;
			case 4: 
				Setting[10] = 1;
				Setting[5] = 1;
				Setting[26] = 1;
				Setting[24] = 1;
				break;
			}

			break;
		}
	}
	else if (theteam == 2)
	{
	    switch (pclasse)
		{
	    case 0:

            switch (Pack) //syslord
			{
			case 1: 
				Setting[9] = 1;
				Setting[10] = 1;
				Setting[18] = 1;
				Setting[12] = 1;
				break;
			case 2: 
				Setting[10] = 1;
				Setting[17] = 1;
				Setting[27] = 1;
				Setting[14] = 1;
				break;
			}

			break;
		case 1:

            switch (Pack) //anubis
			{
			case 1: 
				Setting[10] = 1;
				Setting[11] = 1;
				Setting[14] = 1;
				Setting[21] = 1;
				Setting[27] = 1;
				break;
			case 2:
				Setting[10] = 1;
				Setting[2] = 1;
				Setting[13] = 1;
				Setting[12] = 1;
				Setting[19] = 1;
				break;
			}
			
			break;
		case 2:
			
            switch (Pack) //jaffa
			{
			case 1:
				Setting[2] = 1;
				Setting[10] = 1;
				Setting[19] = 1;
				break;
			case 2: 
				Setting[27] = 1;
				Setting[11] = 1;
				Setting[21] = 1;
				break;
			case 3:
				Setting[12] = 1;
				Setting[13] = 1;
				Setting[14] = 1;
				break;
			case 4: 
				Setting[10] = 1;
				Setting[14] = 1;
				Setting[21] = 1;
				break;
			}

			break;
		case 3:
			
            switch (Pack) //serpent guard
			{
			case 1:
				Setting[11] = 1;
				Setting[19] = 1;
				Setting[21] = 1;
				Setting[27] = 1;
				break;
			case 2:
				Setting[10] = 1;
				Setting[2] = 1;
				Setting[12] = 1;
				Setting[14] = 1;
				break;
			}

			break;
		case 4:
			
            switch (Pack) //horus
			{
			case 1: 
				Setting[2] = 1;
				Setting[17] = 1;
				Setting[13] = 1;
				Setting[14] = 1;
				break;
			case 2: 
				Setting[2] = 1;
				Setting[17] = 1;
				Setting[11] = 1;
				Setting[21] = 1;
				break;
			}

			break;
		}
	}
}