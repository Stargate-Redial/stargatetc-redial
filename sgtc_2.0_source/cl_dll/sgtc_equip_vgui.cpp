//Endolaylith's Direct weapons selection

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
#define SG_IMAGE_XX						XRES(400)
#define	SG_IMAGE_YX						YRES(100)
#define SG_IMAGE_DX     				XRES(224)
#define SG_IMAGE_DY		        		YRES(152)

extern int superguns;
extern int mousedown;
int lastmouse;

int Setting[28];
int Costy[28];
int Change[28];
int Used, Total, WP_Reset, WeaponSet, GasSet;
bool Hammered;

CSGTCMenuEquip::CSGTCMenuEquip( int iTrans, int iRemoveMe, int x, int y, int wide, int tall) : CMenuPanel(iTrans, iRemoveMe, x,y,wide,tall)
{
	memset( wsel, 0, sizeof(wsel) );	
	char sz[256];
	char szc[256];
	char szi[256];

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

	titre = new Label( "Identifiez-vous", 0, 0, XRES(640), YRES(21) );
	titre->setParent( this );

	titre->setFont( pTitleFont );
	titre->setFgColor( 140, 140, 240, 0 );
	titre->setBgColor( 0, 0, 0, 255);
    
	//endos menus for equip starts here!!!

	Setstat[0] = new TextPanel( "", 21, 21, ScreenWidth - (21*2), ScreenHeight - (21*2));
    Setstat[0]->setParent( this );
	Setstat[0]->setBorder( new LineBorder( Color( 0,0,255, 0) ) );
	Setstat[0]->setBgColor( 0, 0, 50, 100);

	Setstat[1] = new TextPanel( "", 21*2, ScreenHeight - 134, 42 + (152*3), 29);
    Setstat[1]->setParent( this );
	Setstat[1]->setBorder( new LineBorder( Color( 0,0,255, 0) ) );
	Setstat[1]->setFgColor( 140, 140, 200, 0 );
	Setstat[1]->setBgColor( 0, 0, 0, 255);

	Setstat[2] = new TextPanel( "", 21*2 + 152, ScreenHeight - 134, 42 + (152*2), 29);
    Setstat[2]->setParent( this );
	Setstat[2]->setBorder( new LineBorder( Color( 0,0,255, 0) ) );
	Setstat[2]->setFgColor( 140, 140, 200, 0 );
	Setstat[2]->setBgColor( 0, 0, 0, 255);
	
	Setstat[3] = new TextPanel( "", 21*2 + (152*2), ScreenHeight - 134, 42 + 152, 29);
    Setstat[3]->setParent( this );
	Setstat[3]->setBorder( new LineBorder( Color( 0,0,255, 0) ) );
	Setstat[3]->setFgColor( 140, 140, 200, 0 );
	Setstat[3]->setBgColor( 0, 0, 0, 255);

	m_pScrollPanel = new CTFScrollPanel( 655, 28 + SG_IMAGE_DY, ScreenWidth - 42 - 655, ScreenHeight - 52 - (28 + SG_IMAGE_DY));
	m_pScrollPanel->setParent( this );
	m_pScrollPanel->setScrollBarAutoVisible(true, true);
	m_pScrollPanel->setScrollBarVisible(true, true);
    m_pScrollPanel->setVisible( true );
	m_pScrollPanel->validate();

	if (compact)
	{
	m_pScrollPanel->setScrollBarVisible(false, false);
    m_pScrollPanel->setVisible( false );
	}

	//Setstat[4] = new TextPanel( "", 655, 28 + SG_IMAGE_DY, ScreenWidth - 42 - 655, ScreenHeight - 42 - (28 + SG_IMAGE_DY));
	Setstat[4] = new TextPanel( "", 0, 0, ScreenWidth - 42 - 655 - 15 + 150, ScreenHeight - 52 - (28 + SG_IMAGE_DY) - 15 + 800 );
    Setstat[4]->setParent( m_pScrollPanel->getClient() );
	Setstat[4]->setFont( pTextyFont );
	Setstat[4]->setFgColor( 140, 140, 200, 0 );
	Setstat[4]->setBgColor( 0, 0, 0, 255);
    Setstat[4]->setVisible( true );

	for (int c=0; c < 28; c++)
	{
		switch (c)
		{
		case 0:  sprintf(szi, "glstaff");   break;
		case 1:  sprintf(szi, "usas");      break;
		case 2:  sprintf(szi, "batsup");    break;
		case 3:  sprintf(szi, "m92s");      break;
		case 4:  sprintf(szi, "mp5");       break;
		case 5:  sprintf(szi, "psg1");      break;
		case 6:  sprintf(szi, "p90");       break;
		case 7:  sprintf(szi, "spas");      break;
		case 8:  sprintf(szi, "m16");       break;
		case 9:  sprintf(szi, "main");      break;
		case 10: sprintf(szi, "zat");       break;
		case 11: sprintf(szi, "lance");     break;
		case 12: sprintf(szi, "ter");       break;
		case 13: sprintf(szi, "zatarc");    break;
		case 14: sprintf(szi, "tacgun");    break;
		case 15: sprintf(szi, "grenade");   break;
		case 16: sprintf(szi, "mine");      break;
		case 17: sprintf(szi, "invis");     break;
		case 18: sprintf(szi, "invis");     break;
		case 19: sprintf(szi, "gacgoa");    break;
		case 20: sprintf(szi, "c4");        break;
		case 21: sprintf(szi, "larve");     break;
		case 22: sprintf(szi, "medic");     break;
		case 23: sprintf(szi, "smoke");     break;
		case 24: sprintf(szi, "nerve");     break;
		case 25: sprintf(szi, "narco");     break;
		case 26: sprintf(szi, "mustard");   break;
		case 27: sprintf(szi, "medicgoa");  break;
		}
	eqimage[c] = new CImageLabel( szi, 0, 0);
	eqimage[c]->setParent( this );
	eqimage[c]->setVisible( false );	
	eqimage[c]->setPos( (21*2)+260+8+355, (21*2));
	}

    for (int i=0; i < 14; i++)
	{
		switch (i)
		{
		case 0:  sprintf(sz, "#WEAPON_GLSTAFF");sprintf(szc, "%d", Costy[0]); break;
		case 1:  sprintf(sz, "#WEAPON_USAS12"); sprintf(szc, "%d", Costy[1]); break;
		case 2:  sprintf(sz, "#WEAPON_BATSUP"); sprintf(szc, "%d", Costy[2]); break;
		case 3:  sprintf(sz, "#WEAPON_BER");    sprintf(szc, "%d", Costy[3]); break;
		case 4:  sprintf(sz, "#WEAPON_MP5");    sprintf(szc, "%d", Costy[4]); break;
		case 5:  sprintf(sz, "#WEAPON_PSG1");   sprintf(szc, "%d", Costy[5]); break;
		case 6:  sprintf(sz, "#WEAPON_P90");    sprintf(szc, "%d", Costy[6]); break;
		case 7:  sprintf(sz, "#WEAPON_SHOTGUN");sprintf(szc, "%d", Costy[7]); break;
		case 8:  sprintf(sz, "#WEAPON_M16");    sprintf(szc, "%d", Costy[8]); break;
		case 9:  sprintf(sz, "#WEAPON_MAIN");   sprintf(szc, "%d", Costy[9]); break;
		case 10: sprintf(sz, "#WEAPON_ZAT");    sprintf(szc, "%d", Costy[10]); break;
		case 11: sprintf(sz, "#WEAPON_LANCE");  sprintf(szc, "%d", Costy[11]); break;
		case 12: sprintf(sz, "#WEAPON_TER");    sprintf(szc, "%d", Costy[12]); break;
		case 13: sprintf(sz, "#WEAPON_ZATARC"); sprintf(szc, "%d", Costy[13]); break;
		}

		if (Setting[i] < 2)
		{
		wsel[i] = new CommandButton( CHudTextMessage::BufferedLocaliseTextString( sz ), 21*2, 21*2+((29+8- (compact*9))*i), 260, 29 - (compact*9));
	    wsel[i]->setParent( this );
		wsel[i]->setFgColor( 140, 140, 140, 0 );

		wsel_c[i] = new TextPanel( CHudTextMessage::BufferedLocaliseTextString( szc ), 21*2+260+8, 21*2+((29+8- (compact*9))*i), 27, 29 - (compact*9));
	    wsel_c[i]->setParent( this ); 
		wsel_c[i]->setBorder( new LineBorder( Color( 0,0,255, 0) ) );
	    wsel_c[i]->setBgColor( 0, 0, 0, 255);
		wsel_c[i]->setFgColor( 140, 140, 140, 0 );
		}
	}


    for (int m=0; m < 14; m++)
	{
		switch (m)
		{
		case 0:  sprintf(sz, "#WEAPON_TACGUN");         sprintf(szc, "%d", Costy[14]); break;
		case 1:  sprintf(sz, "#WEAPON_HANDGRENADE");    sprintf(szc, "%d", Costy[15]); break;
		case 2:  sprintf(sz, "#WEAPON_MINE");           sprintf(szc, "%d", Costy[16]); break;
		case 3:  sprintf(sz, "#WEAPON_INVIS");          sprintf(szc, "%d", Costy[17]); break;
		case 4:  sprintf(sz, "#WEAPON_SHIELD");         sprintf(szc, "%d", Costy[18]); break;
		case 5:  sprintf(sz, "#WEAPON_GACGOA");         sprintf(szc, "%d", Costy[19]); break;
		case 6:  sprintf(sz, "#WEAPON_C4");             sprintf(szc, "%d", Costy[20]); break;
		case 7:  sprintf(sz, "#WEAPON_LARVE");          sprintf(szc, "%d", Costy[21]); break;
		case 8:  sprintf(sz, "#WEAPON_MEDIC");          sprintf(szc, "%d", Costy[22]); break;
		case 9:  sprintf(sz, "#WEAPON_SMOKEGRENADE");   sprintf(szc, "%d", Costy[23]); break;
		case 10: sprintf(sz, "#WEAPON_NERVEGRENADE");   sprintf(szc, "%d", Costy[24]); break;
		case 11: sprintf(sz, "#WEAPON_NARCOGRENADE");   sprintf(szc, "%d", Costy[25]); break;
		case 12: sprintf(sz, "#WEAPON_MUSTARDGRENADE"); sprintf(szc, "%d", Costy[26]); break;
		case 13: sprintf(sz, "#WEAPON_MEDICGOA");       sprintf(szc, "%d", Costy[27]); break;
		}

		if (Setting[m+14] < 2)
		{
		esel[m] = new CommandButton(CHudTextMessage::BufferedLocaliseTextString( sz ), 21*2+310, 21*2+((29+8- (compact*9))*m), 260, 29- (compact*9));
	    esel[m]->setParent( this );
	    esel[m]->setFgColor( 140, 140, 140, 0 );

		esel_c[m] = new TextPanel( CHudTextMessage::BufferedLocaliseTextString( szc ), 21*2+260+8+310, 21*2+((29+8- (compact*9))*m), 27, 29- (compact*9));
	    esel_c[m]->setParent( this ); 
		esel_c[m]->setBorder( new LineBorder( Color( 0,0,255, 0) ) );
	    esel_c[m]->setBgColor( 0, 0, 0, 255);
		esel_c[m]->setFgColor( 140, 140, 140, 0 );
		}
	}

	sprintf(sz, "#Total %d", Total);
	Setstat[1]->setText( gHUD.m_TextMessage.BufferedLocaliseTextString(sz) );
	sprintf(sz, "#Used %d", Used);
	Setstat[2]->setText( gHUD.m_TextMessage.BufferedLocaliseTextString(sz) );
	sprintf(sz, "#Free %d", Total-Used);
	Setstat[3]->setText( gHUD.m_TextMessage.BufferedLocaliseTextString(sz) );

	cancelButton = new CommandButton( CHudTextMessage::BufferedLocaliseTextString( "#Annuler" ), 21*2 + (152*2) + 21+21, ScreenHeight - (21*2)-42, 152, 42);
	autoselectButton = new CommandButton( CHudTextMessage::BufferedLocaliseTextString( "#Reset" ), 21*2 + 152 + 21, ScreenHeight - (21*2)-42, 152, 42);
	okButton = new CommandButton( CHudTextMessage::BufferedLocaliseTextString( "#Apply" ), 21*2, ScreenHeight - (21*2) - 42, 152, 42);

	cancelButton->setParent( this );
	autoselectButton->setParent( this );
	okButton->setParent( this );

	cancelButton->addActionSignal( new CMenuHandler_TextWindow(HIDE_TEXTWINDOW));

	Hammered = true;
/*
	for (int tyt=0; tyt < 3; tyt++)
	{
	equipeTr[tyt] = new CTransparentPanel( 255, 21+tyt, 21+tyt, ScreenWidth - (21*2)-(tyt*2), ScreenHeight - (21*2)-(tyt*2));
    equipeTr[tyt]->setParent( this );
	equipeTr[tyt]->setBorder( new LineBorder( Color(148, 214, 206, 0) ) );
	}
*/
	Initialize();
	Reset();
}

void CSGTCMenuEquip::Initialize( void )
{
	m_iCurrentInfo = 0;
	equipeSelectionnee = -1;

	for ( int j=0; j<28; j++)
		eqimage[j]->setVisible(false);
}	

void CSGTCMenuEquip::Update( void )
{
	if(gHUD.m_iIntermission)
		return;

	for ( int j=0; j<28; j++)
		eqimage[j]->setVisible(false);
	
	int compact;
	if (ScreenWidth < 1024)
		compact = 1;

	if (ScreenWidth < 800)
		compact = 2;

	char tf[256];
	char sz[256];
	char lm[256];
	bool mousestate = false;
	if (mousedown == 1 && lastmouse == 0)
		mousestate = true;

	lastmouse = mousedown;

	if (autoselectButton->isArmed() && mousestate)
	{
		if (IsActive())
		    PlaySound("buttons/rt_button.wav", 1);
        Reset();
	}

	if (WP_Reset>0)
	{
        Reset();
		WP_Reset=0;
	}
 
	for ( int t=0; t<14; t++)
	{
		if (wsel[t] && wsel[t]->isArmed())
		{
			if (showtext)
			   eqimage[showtext-1]->setVisible( false );
			showtext = t+1;

			if (mousestate)
			{
            if (Setting[t] == 0 && (Total - Used) >= Costy[t])
			{
				if (WeaponSet < 3 && !(!superguns && (t == 0 || t == 1)))
				{
				wsel[t]->Fletched = true;
				Setting[t] = 1;
                Used += Costy[t];
				WeaponSet++;
				if (IsActive())
				    PlaySound("buttons/rt_button.wav", 1);
				}
			}
			else if (Setting[t] == 1)
			{
				wsel[t]->Fletched = false;
				Setting[t] = 0;
			    Used -= Costy[t];
				WeaponSet--;
			}
			okButton->Fletched = false;
			}
		}
	}

	for ( int x=0; x<14; x++)
	{
		if (esel[x] && esel[x]->isArmed())
		{
			if (showtext)
			   eqimage[showtext-1]->setVisible( false );
			showtext = x + 14+1;

			if (mousestate)
			{	
			if (Setting[x+14] == 0 && (Total - Used) >= Costy[x+14])
			{
				if (((x+14 > 22 && x+14 < 27 || x+14 == 20) && GasSet < 2) || !(x+14 > 22 && x+14 < 27 || x+14 == 20))
				{
				if (IsActive())
				    PlaySound("buttons/rt_button.wav", 1);
				esel[x]->Fletched = true;
				Setting[x+14] = 1;
                Used += Costy[x+14];
				if (x+14 > 22 && x+14 < 27 || x+14 == 20)
					GasSet++;
				}
			}
			else if (Setting[x+14] == 1)
			{
				esel[x]->Fletched = false;
				Setting[x+14] = 0;
				Used -= Costy[x+14];
				if (x+14 > 22 && x+14 < 27 || x+14 == 20)
				  GasSet--;
			}
			okButton->Fletched = false;
			}
		}
	}

	//locked coloring
	for ( int ui=0; ui<14; ui++)
	{
		wsel[ui]->Locked = false;
		wsel[ui]->Masked = false;
		if (WeaponSet > 2)
		{
		if (wsel[ui]->Fletched)
            wsel[ui]->Locked = true;
		else
			wsel[ui]->Masked = true;
		}
		if (Total-Used < Costy[ui])
			wsel[ui]->Masked = true;

		if (!superguns && (ui == 0 || ui == 1))
            wsel[ui]->Masked = true;
	}
	//locked coloring part 2
	for ( int uii=0; uii<14; uii++)
	{
		esel[uii]->Locked = false;
		esel[uii]->Masked = false;
		if ((uii+14 > 22 && uii+14 < 27 || uii+14 == 20) && GasSet > 1)
		{
		if (esel[uii]->Fletched)
            esel[uii]->Locked = true;
		else
			esel[uii]->Masked = true;
		}
		if (Total-Used < Costy[uii+14])
			esel[uii]->Masked = true;
	}


	if (showtext && ScreenWidth > 800)
	{
		switch (showtext-1)
		{
		case 0:  sprintf(tf, "info/glstaff.txt");  break;
		case 1:  sprintf(tf, "info/usas.txt");     break;
		case 2:  sprintf(tf, "info/batsup.txt");   break;
		case 3:  sprintf(tf, "info/ber.txt");      break;
		case 4:  sprintf(tf, "info/mp5.txt");      break;
		case 5:  sprintf(tf, "info/psg1.txt");     break;
		case 6:  sprintf(tf, "info/p90.txt");      break;
		case 7:  sprintf(tf, "info/spas.txt");     break;
		case 8:  sprintf(tf, "info/m16.txt");      break;
		case 9:  sprintf(tf, "info/main.txt");     break;
		case 10: sprintf(tf, "info/zat.txt");      break;
		case 11: sprintf(tf, "info/lancer.txt");   break;
		case 12: sprintf(tf, "info/ter.txt");      break;
		case 13: sprintf(tf, "info/zatarc.txt");   break;
		case 14: sprintf(tf, "info/tacs.txt");     break;
		case 15: sprintf(tf, "info/hgrenade.txt"); break;
		case 16: sprintf(tf, "info/mines.txt");    break;
		case 17: sprintf(tf, "info/invis.txt");    break;
		case 18: sprintf(tf, "info/shield.txt");   break;
		case 19: sprintf(tf, "info/gacgoa.txt");   break;
		case 20: sprintf(tf, "info/c4.txt");       break;
		case 21: sprintf(tf, "info/larve.txt");    break;
		case 22: sprintf(tf, "info/medic.txt");    break;
		case 23: sprintf(tf, "info/smoke_g.txt");  break;
		case 24: sprintf(tf, "info/nerve_g.txt");  break;
		case 25: sprintf(tf, "info/narco_g.txt");  break;
		case 26: sprintf(tf, "info/mustard_g.txt");break;
		case 27: sprintf(tf, "info/medicgoa.txt"); break;
		}
		char *pfile=NULL;
		pfile=(char *)gEngfuncs.COM_LoadFile( tf, 5, NULL );
		if (pfile)
			Setstat[4]->setText( pfile );
		else
		{
				sprintf(lm, "missing text file %s", tf );
				Setstat[4]->setText( lm );
		}
		eqimage[showtext-1]->setVisible( true );
	    m_pScrollPanel->validate();
	}

	sprintf(sz, "#Total %d", Total);
	Setstat[1]->setText( gHUD.m_TextMessage.BufferedLocaliseTextString(sz) );
	sprintf(sz, "#Used %d", Used);
	Setstat[2]->setText( gHUD.m_TextMessage.BufferedLocaliseTextString(sz) );
	sprintf(sz, "#Free %d", Total-Used);
	Setstat[3]->setText( gHUD.m_TextMessage.BufferedLocaliseTextString(sz) );
	
	if ((Total - Used) < 3)
		Setstat[3]->setFgColor( 180, 0, 0, 0 );
	else if (WeaponSet > 2)
		Setstat[3]->setFgColor( 180, 180, 0, 0 );
	else
		Setstat[3]->setFgColor( 140, 140, 200, 0 );

	char mz[256]= "gond4h9wp";
    for (int hl=0; hl < 28; hl++)
         sprintf(mz, "%s %d", mz, Setting[hl]);

	if (okButton->isArmed() && mousestate)
	{
		if (IsActive())
		    PlaySound("buttons/rt_button.wav", 1);
	    gEngfuncs.pfnClientCmd(mz);
		okButton->Fletched = true;
	}

	if (cancelButton->isArmed() && mousestate && IsActive())
		PlaySound("buttons/rt_button.wav", 1);

	if (Hammered && IsActive())
	{
	char szc[256];

	for (int ii=0; ii < 14; ii++)
	{
		switch (ii)
		{
		case 0:  sprintf(szc, "%d", Costy[0]); break;
		case 1:  sprintf(szc, "%d", Costy[1]); break;
		case 2:  sprintf(szc, "%d", Costy[2]); break;
		case 3:  sprintf(szc, "%d", Costy[3]); break;
		case 4:  sprintf(szc, "%d", Costy[4]); break;
		case 5:  sprintf(szc, "%d", Costy[5]); break;
		case 6:  sprintf(szc, "%d", Costy[6]); break;
		case 7:  sprintf(szc, "%d", Costy[7]); break;
		case 8:  sprintf(szc, "%d", Costy[8]); break;
		case 9:  sprintf(szc, "%d", Costy[9]); break;
		case 10: sprintf(szc, "%d", Costy[10]); break;
		case 11: sprintf(szc, "%d", Costy[11]); break;
		case 12: sprintf(szc, "%d", Costy[12]); break;
		case 13: sprintf(szc, "%d", Costy[13]); break;
		}
		
		if (Setting[ii] < 2)
		    wsel_c[ii]->setText(CHudTextMessage::BufferedLocaliseTextString( szc ));
 	}

	for (int iii=0; iii < 14; iii++)
	{
		switch (iii)
		{
		case 0:  sprintf(szc, "%d", Costy[14]); break;
		case 1:  sprintf(szc, "%d", Costy[15]); break;
		case 2:  sprintf(szc, "%d", Costy[16]); break;
		case 3:  sprintf(szc, "%d", Costy[17]); break;
		case 4:  sprintf(szc, "%d", Costy[18]); break;
		case 5:  sprintf(szc, "%d", Costy[19]); break;
		case 6:  sprintf(szc, "%d", Costy[20]); break;
		case 7:  sprintf(szc, "%d", Costy[21]); break;
		case 8:  sprintf(szc, "%d", Costy[22]); break;
		case 9:  sprintf(szc, "%d", Costy[23]); break;
		case 10: sprintf(szc, "%d", Costy[24]); break;
		case 11: sprintf(szc, "%d", Costy[25]); break;
		case 12: sprintf(szc, "%d", Costy[26]); break;
		case 13: sprintf(szc, "%d", Costy[27]); break;
		}

		if (Setting[iii + 14] < 2)
		    esel_c[iii]->setText(CHudTextMessage::BufferedLocaliseTextString( szc ));
	}
	}
}

//=====================================
// Key inputs
bool CSGTCMenuEquip::SlotInput( int iSlot )
{
	return true;
}

//======================================
// Update the Team menu before opening it
void CSGTCMenuEquip::Open( void )
{
	Update();
	CMenuPanel::Open();
}

void CSGTCMenuEquip::paintBackground()
{
	Update();
	CMenuPanel::paintBackground();
}

//======================================
// Mouse is over a team button, bring up the class info
void CSGTCMenuEquip::SetActiveInfo( int iInput )
{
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

void CSGTCMenuEquip::Reset( void )
{
	CMenuPanel::Reset();
	m_iCurrentInfo = 0;
	showtext = 0;
	Used = 0;
	WeaponSet = 0;
	GasSet = 0;
	okButton->Fletched = false;

	for ( int j=0; j<28; j++)
	{
		eqimage[j]->setVisible(false);

		if (Setting[j] == 1)
			Setting[j] = 0;

		if (j<14)
		{
		esel[j]->Fletched = false;	
		wsel[j]->Fletched = false;
		esel[j]->setVisible( true );	
		wsel[j]->setVisible( true );
		//esel_c[j]->setVisible( true );
		//wsel_c[j]->setVisible( true );
		//esel_c[j]->setPaintBorderEnabled( true );
	    esel_c[j]->setFgColor( 140, 140, 140, 0 );
		//wsel_c[j]->setPaintBorderEnabled( true );
	    wsel_c[j]->setFgColor( 140, 140, 140, 0 );
		}
		
		if (Change[j] == 0 && Setting[j] < 2)
		    Setting[j] = 2;
		if (Change[j] == 1 && Setting[j] == 2)
		    Setting[j] = 0;

		if (Change[j] == 2)
		{
			if (j < 14)
			{
				wsel[j]->Fletched = true;
				Setting[j] = 1;
                Used += Costy[j];
			} 
			else
			{
				esel[j]->Fletched = true;
				Setting[j] = 1;
                Used += Costy[j+14];
			}
            Change[j] = 1;
		}

		if (j<14)
		{	
			if (Setting[j] == 2 || Costy[j] == 0)
			{
		        wsel[j]->setVisible( false );
				//wsel_c[j]->setVisible( false );
				//wsel_c[j]->setPaintBorderEnabled( false );
	            wsel_c[j]->setFgColor( 0, 0, 0, 255 );
			}
		}
		else
		{
			if (Setting[j] == 2 || Costy[j] == 0)
			{
		        esel[j-14]->setVisible( false );
				//esel_c[j-14]->setVisible( false );
				//esel_c[j-14]->setPaintBorderEnabled( false );
	            esel_c[j-14]->setFgColor( 0, 0, 0, 255 );
			}
		}
	}
}
