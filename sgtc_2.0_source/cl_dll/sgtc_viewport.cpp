#include "STDIO.H"
#include "STDLIB.H"
#include "MATH.H"

#include "hud.h"
#include "cl_util.h"
#include "parsemsg.h"
#include <string.h>
#include "r_efx.h"
#include "event_api.h"
#include "event_args.h"

#include "vgui_TeamFortressViewport.h"
//#include "sgtc_viewport.h"
#define PI 3.14159265

extern bool hascleansed;
float VoteCast=0;
int VoteSet = -1, SolidVoteSet = -1;

bool Once = false;
int v_SubModel, PortHang;
extern vec3_t v_angles;
extern vec3_t v_origin;
extern int Teamwinset;
float m_gameTitleTime, lastlight;
bool unasview;

extern int CL_IsDead( void );
int v_Stamina;
extern int textprompt;
int x_team;
int x_special;
extern int Change[28];
extern int Total;
extern int WP_Reset;
int superguns;
extern cvar_t *cust_color;
int x_lastteam;
bool blockcontrols;

int IDX[MAX_PLAYERS];
vec3_t IDX_pos[MAX_PLAYERS];
float IDX_last[MAX_PLAYERS];

extern HSPRITE m_Crosshair;
extern wrect_t m_rcCrosshair;

dlight_t *dl;
//corrected new portrait vars
static char szBuf[32][128];

//Event Prompter Text
char *PrompterTextIndex[]= {
"NULL",
"#KEY_COLLECTED",
"#KEY_DROPPED",
"#BOMB_ARMING",
"#BOMB_ARMING_INTERRUPTED",
"#BOMB_ARMED",
"#CTRL_CAP_ENMY",
"#CTRL_CAP_ALLY",
"#STRUCT_ATTACKED",
"#ENMY_CAP_KILLED",
"#ALLY_CAP_KILLED",
"#TOURN_START",
"#TOURN_ABORTED",
"#TOURN_AWARD",
"#CTP_STND_TAU",
"#CTP_STND_GOU",
"#MODE0",
"#MODE1",
"#MODE2",
"#MODE3",
"#MODE4"
};

void CSGTCViewport::ClearPort( void )
{
	for (int i = 0; i < 33; i++)
	{
         Pp_portrait[i] = 0;
		 Pp_Id[i] = 0;
		 Pit[i] = 0;
		 Pit2[i] = 125;
		 Pp_team[i]=0;
	}
}

void CSGTCViewport::PortRuleCheck( void )
{
	for (int i = 0; i < 33; i++)
		if (Pp_team[i] != x_team )
		{
			Pp_portrait[i] = 0;
			Pp_Id[i] = 0;
			Pit[i] = 0;
			Pit2[i] = 125;
    		Pp_team[i]=0;
		}
}

void CSGTCViewport::ClearPortId( int Id )
{
    for (int i = 0; i < 33; i++)
	{
		if (Pp_Id[i] == Id && Pp_portrait[i] != 0)
		{
			Pp_portrait[i] = 0;
			Pp_Id[i] = 0;
			Pit[i] = 0;
		    Pit2[i] = 125;
			return;
		}
	}
}

void CSGTCViewport::PortInput(int portrait, float hp, int team, int classe, int Id, int r, int g, int b, char *name, int special)
{
	if (!portrait || !Id || !name) // Prevent empty entry & resulting crash 
		return;

    for (int i = 0; i < 33; i++)
	{ 
		if (Pp_Id[i] == Id && Pp_portrait[i] != 0) //update and releave
		{
            int LastTeam = Pp_team[i];
	        Pp_portrait[i] = portrait;
	        Pp_hp[i] = hp;
	        Pp_team[i] = team;
	        Pp_class[i] = classe;
	        Pp_Id[i] = Id;
	        Pp_r[i] = r;
	        Pp_g[i] = g;
	        Pp_b[i] = b;
			Pp_name[i] = LookupString( name );
	        Pp_name[i] = strcpy( szBuf[i], Pp_name[i] );
            Pp_special[i] = special;
			if (LastTeam != Pp_team[i]) //If team has changed check rules
				PortRuleCheck(); //Clears existing player entries who have changed to enemy
			return;
		}
	}

	if (x_team != team) //dont create enemy entry
		return;

    for (int ij = 0; ij < 33; ij++) //find empty port and fill it
	{ 
         if (Pp_portrait[ij] == 0)
		 {
	        Pp_portrait[ij] = portrait;
	        Pp_hp[ij] = hp;
	        Pp_team[ij] = team;
	        Pp_class[ij] = classe;
	        Pp_Id[ij] = Id;
	        Pp_r[ij] = r;
	        Pp_g[ij] = g;
	        Pp_b[ij] = b;
			Pp_name[ij] = LookupString( name );
	        Pp_name[ij] = strcpy( szBuf[ij], Pp_name[ij] );
	        //Pp_name[ij] = msg_text;
            Pp_special[ij] = special;

			return;
		 }
	}
}

cvar_t	*showportrait;
cvar_t	*radar_hud;
cvar_t	*selfport;
cvar_t	*low_vision;

char *sRadioSound[] =
{
	"radio/son00.wav",
	"radio/son01.wav",
	"radio/son02.wav",
	"radio/son03.wav",
	"radio/son04.wav",
	"radio/son05.wav",
	"radio/son06.wav",
	"radio/son07.wav",
	"radio/son08.wav",
	"radio/son09.wav",
	"radio/son10.wav",
	"radio/son11.wav",
	"radio/son12.wav",
	"radio/son13.wav",
	"radio/son14.wav",
	"radio/son15.wav",
	"radio/son16.wav",
	"radio/son17.wav",
	"radio/son18.wav",
	"radio/son19.wav",
	"radio/son20.wav",
	"radio/son21.wav",
	"radio/son22.wav",
	"radio/son23.wav",
	"radio/son24.wav",
	"radio/son25.wav",
	"radio/son26.wav",
	"radio/son27.wav",
	"radio/son28.wav",
	"radio/son29.wav",
};

char *sRadioSoundGoauld[] =
{
	"radio/songoa00.wav",
	"radio/songoa01.wav",
	"radio/songoa02.wav",
	"radio/songoa03.wav",
	"radio/songoa04.wav",
	"radio/songoa05.wav",
	"radio/songoa06.wav",
	"radio/songoa07.wav",
	"radio/songoa08.wav",
	"radio/songoa09.wav",
	"radio/songoa10.wav",
	"radio/songoa11.wav",
	"radio/songoa12.wav",
	"radio/songoa13.wav",
	"radio/songoa14.wav",
	"radio/songoa15.wav",
	"radio/songoa16.wav",
	"radio/songoa17.wav",
	"radio/songoa18.wav",
	"radio/songoa19.wav",
	"radio/songoa20.wav",
	"radio/songoa21.wav",
	"radio/songoa22.wav",
	"radio/songoa23.wav",
	"radio/songoa24.wav",
	"radio/songoa25.wav",
	"radio/songoa26.wav",
	"radio/songoa27.wav",
	"radio/songoa28.wav",
	"radio/songoa29.wav",
};

char *sRadioMessagesReceived[] = 
{
	"#RadioMessage00",
	"#RadioMessage01",
	"#RadioMessage02",
	"#RadioMessage03",
	"#RadioMessage04",
	"#RadioMessage05",
	"#RadioMessage06",
	"#RadioMessage07",
	"#RadioMessage08",
	"#RadioMessage09",
	"#RadioMessage10",
	"#RadioMessage11",
	"#RadioMessage12",
	"#RadioMessage13",
	"#RadioMessage14",
	"#RadioMessage15",
	"#RadioMessage16",
	"#RadioMessage17",
	"#RadioMessage18",
	"#RadioMessage19",
	"#RadioMessage20",
	"#RadioMessage21",
	"#RadioMessage22",
	"#RadioMessage23",
	"#RadioMessage24",
	"#RadioMessage25",
	"#RadioMessage26",
	"#RadioMessage27",
	"#RadioMessage28",
	"#RadioMessage29",
};

char *sRadioGoauldMessagesReceived[] = 
{
	"#RadioMessageGoauld00",
	"#RadioMessageGoauld01",
	"#RadioMessageGoauld02",
	"#RadioMessageGoauld03",
	"#RadioMessageGoauld04",
	"#RadioMessageGoauld05",
	"#RadioMessageGoauld06",
	"#RadioMessageGoauld07",
	"#RadioMessageGoauld08",
	"#RadioMessageGoauld09",
	"#RadioMessageGoauld10",
	"#RadioMessageGoauld11",
	"#RadioMessageGoauld12",
	"#RadioMessageGoauld13",
	"#RadioMessageGoauld14",
	"#RadioMessageGoauld15",
	"#RadioMessageGoauld16",
	"#RadioMessageGoauld17",
	"#RadioMessageGoauld18",
	"#RadioMessageGoauld19",
	"#RadioMessageGoauld20",
	"#RadioMessageGoauld21",
	"#RadioMessageGoauld22",
	"#RadioMessageGoauld23",
	"#RadioMessageGoauld24",
	"#RadioMessageGoauld25",
	"#RadioMessageGoauld26",
	"#RadioMessageGoauld27",
	"#RadioMessageGoauld28",
	"#RadioMessageGoauld29",
};

int getSpriteByPortrait( int p_portrait)
{
	int t_sprite;
	switch ( p_portrait )
	{
	case PORTRAIT_ONEIL:
		t_sprite=gHUD.GetSpriteIndex( "oneill" );
		break;
		
	case PORTRAIT_CARTER:
		t_sprite=gHUD.GetSpriteIndex( "carter" );
		break;
	
	case PORTRAIT_JACKSON:
		t_sprite=gHUD.GetSpriteIndex( "jackson" );
		break;
	
	case PORTRAIT_TEALC:
		t_sprite=gHUD.GetSpriteIndex( "tealc" );
		break;

	case PORTRAIT_SOLDAT:
		t_sprite=gHUD.GetSpriteIndex( "commander" );
		break;
		
	case PORTRAIT_MAITRE:
		t_sprite=gHUD.GetSpriteIndex( "systemlord" );
		break;
	
	case PORTRAIT_ANUBIS:
		t_sprite=gHUD.GetSpriteIndex( "anubis" );
		break;
	
	case PORTRAIT_JAFFA:
		t_sprite=gHUD.GetSpriteIndex( "goauld3" );
		break;

	case PORTRAIT_PRIMA:
		t_sprite=gHUD.GetSpriteIndex( "snakegoauld" );
		break;

	case PORTRAIT_ESCLAVE:
		t_sprite=gHUD.GetSpriteIndex( "horus" );
		break;

	case PORTRAIT_UNAS:
		t_sprite=gHUD.GetSpriteIndex( "unas" );
		break;

	default:
		t_sprite=gHUD.GetSpriteIndex( "inconnu" );
		break;
	}
	return t_sprite;
}

DECLARE_MESSAGE(m_sgtcViewport, AddPortrait)
DECLARE_MESSAGE(m_sgtcViewport, Reset)
DECLARE_MESSAGE(m_sgtcViewport, AboutMe)
DECLARE_MESSAGE(m_sgtcViewport, TogglePor)
DECLARE_MESSAGE(m_sgtcViewport, SetRndTim)
DECLARE_MESSAGE(m_sgtcViewport, NewRnd)
DECLARE_MESSAGE(m_sgtcViewport, ZatTouch )
DECLARE_MESSAGE(m_sgtcViewport, Radio )
DECLARE_MESSAGE(m_sgtcViewport, Armor )
DECLARE_MESSAGE(m_sgtcViewport, Stamina )
DECLARE_MESSAGE(m_sgtcViewport, SubModel )
DECLARE_MESSAGE(m_sgtcViewport, HasKey )
DECLARE_MESSAGE(m_sgtcViewport, HudInfoMode )
DECLARE_MESSAGE(m_sgtcViewport, TicketMode )
DECLARE_MESSAGE(m_sgtcViewport, Gtickets )
DECLARE_MESSAGE(m_sgtcViewport, Ttickets )
DECLARE_MESSAGE(m_sgtcViewport, Nvis )
DECLARE_MESSAGE(m_sgtcViewport, Progress )
DECLARE_MESSAGE(m_sgtcViewport, Blip )

char *CSGTCViewport::LookupString( const char *msg, int *msg_dest )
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

void CSGTCViewport::mousePressed(MouseCode code,Panel* panel)
{
	if (m_mouseIsOver)
	{
	}
	
	m_mouseIsOver=0;
	
	gViewPort->UpdateCursorState();
}

void CSGTCViewport::cursorMoved(int x, int y, Panel *panel)
{
	return; //no radio
}

void CSGTCViewport::ShowMouse( void )
{
	m_cursorVisible=true;
	//m_HitTestPanel.setVisible( false );
	gViewPort->UpdateCursorState();
}

void CSGTCViewport::HideMouse( void )
{
	m_cursorVisible=false;
	m_mouseIsOver=0;
	m_radioVGUIVisible=false;
	gViewPort->HideTopMenu();
	gViewPort->UpdateCursorState();
}

void CSGTCViewport::ShowRadioVGUI( void )
{	
	gViewPort->m_RadioMenu=new CSGTCRadioMenu( 100, false, 0, 0, ScreenWidth, ScreenHeight );
	gViewPort->m_RadioMenu->setParent( gViewPort );
	gViewPort->m_RadioMenu->setVisible( false );
	gViewPort->m_RadioMenu->SetMenuID( 15 );
	gViewPort->UpdateCursorState();
}

int CSGTCViewport::Init(void)
{
	v_nbPortrait = 0;
	v_paralized = 0;
	v_monArmure = 0;
	v_portIsVisible=true;
	if (SolidVoteSet != 5)
		SolidVoteSet = -1;
	VoteCast = 0;
	VoteSet = -1;

	HOOK_MESSAGE(AddPortrait);
	HOOK_MESSAGE(Reset);
	HOOK_MESSAGE(AboutMe);
	HOOK_MESSAGE(TogglePor);
	HOOK_MESSAGE(SetRndTim);
	HOOK_MESSAGE(NewRnd);
	HOOK_MESSAGE(ZatTouch);
	HOOK_MESSAGE(Radio);
	HOOK_MESSAGE(Armor);
	HOOK_MESSAGE(Stamina);
    HOOK_MESSAGE(SubModel);
    HOOK_MESSAGE(HasKey);
    HOOK_MESSAGE(HudInfoMode);
    HOOK_MESSAGE(TicketMode);
    HOOK_MESSAGE(Gtickets);
    HOOK_MESSAGE(Ttickets);
    HOOK_MESSAGE(Progress);
    HOOK_MESSAGE(Blip);

	m_iFlags |= HUD_ACTIVE;
	gHUD.AddHudElem(this);

    for (int mooa=0;mooa<5;mooa++)
	{
	     PrompterText[mooa]="";
		 PrompterTime[mooa]=0;
		 PrompterFade[mooa]=0;
	}

	affa=0;
	low_vision = gEngfuncs.pfnRegisterVariable ( "view_lowvis", "0", 0 );
	radar_hud = gEngfuncs.pfnRegisterVariable ( "view_radar", "1", 0 );
	showportrait = gEngfuncs.pfnRegisterVariable ( "view_portraits", "1", 0 );
	selfport = gEngfuncs.pfnRegisterVariable ( "view_seeownport", "0", 0 );
/*	m_HitTestPanel.setBgColor(0,0,0,255);
	m_HitTestPanel.setParent(this);
	m_HitTestPanel.setBounds(0, 0, ScreenWidth, ScreenHeight);
	m_HitTestPanel.addInputSignal(this);
	setVisible(true);
	m_HitTestPanel.setVisible(true);*/
	//CSGTCRadioMenu
	ClearPort();
	VidInit();

	return 1;
}

int CSGTCViewport::VidInit( void )
{
	int t_sprite;
	/*t_sprite=gHUD.GetSpriteIndex( "viepleine" );
	m_rcHealthFull = &gHUD.GetSpriteRect( t_sprite );
	m_HealthFull = gHUD.GetSprite( t_sprite );
*/
	t_sprite=gHUD.GetSpriteIndex( "zat_touch" );
	m_rcZatTouched = &gHUD.GetSpriteRect( t_sprite );
	m_ZatTouched = gHUD.GetSprite( t_sprite );

	t_sprite=gHUD.GetSpriteIndex( "hud_left" );
	m_rcHudLeft = &gHUD.GetSpriteRect( t_sprite );
	m_HudLeft = gHUD.GetSprite( t_sprite );

	/*t_sprite=gHUD.GetSpriteIndex( "naquada" );
	m_rcNaquada = &gHUD.GetSpriteRect( t_sprite );
	m_Naquada = gHUD.GetSprite( t_sprite );*/

	t_sprite=gHUD.GetSpriteIndex( "port_left" );
	m_rcPortraitLeft = &gHUD.GetSpriteRect( t_sprite );
	m_PortraitLeft = gHUD.GetSprite( t_sprite );
	
	t_sprite=gHUD.GetSpriteIndex( "ticketdock" );
	m_rcTdock = &gHUD.GetSpriteRect( t_sprite );
	m_Tdock = gHUD.GetSprite( t_sprite );

	t_sprite=gHUD.GetSpriteIndex( "port_right" );
	m_rcPortraitRight = &gHUD.GetSpriteRect( t_sprite );
	m_PortraitRight = gHUD.GetSprite( t_sprite );

	t_sprite=gHUD.GetSpriteIndex( "port_mid" );
	m_rcPortraitMiddle = &gHUD.GetSpriteRect( t_sprite );
	m_PortraitMiddle = gHUD.GetSprite( t_sprite );

	t_sprite=gHUD.GetSpriteIndex( "hud_right" );
	m_rcHudRight = &gHUD.GetSpriteRect( t_sprite );
	m_HudRight = gHUD.GetSprite( t_sprite );
	
	/*t_sprite=gHUD.GetSpriteIndex( "empty" );
	m_rcHudEmpty = &gHUD.GetSpriteRect( t_sprite );
	m_HudEmpty = gHUD.GetSprite( t_sprite );*/
	t_sprite=gHUD.GetSpriteIndex( "star_b" );
	m_rcStar_b = &gHUD.GetSpriteRect( t_sprite );
	m_Star_b = gHUD.GetSprite( t_sprite );
	t_sprite=gHUD.GetSpriteIndex( "star_s" );
	m_rcStar_s = &gHUD.GetSpriteRect( t_sprite );
	m_Star_s = gHUD.GetSprite( t_sprite );
	t_sprite=gHUD.GetSpriteIndex( "star_g" );
	m_rcStar_g = &gHUD.GetSpriteRect( t_sprite );
	m_Star_g = gHUD.GetSprite( t_sprite );
	t_sprite=gHUD.GetSpriteIndex( "star_p" );
	m_rcStar_p = &gHUD.GetSpriteRect( t_sprite );
	m_Star_p = gHUD.GetSprite( t_sprite );
	
	t_sprite=gHUD.GetSpriteIndex( "drugs" );
	m_rcDrugs = &gHUD.GetSpriteRect( t_sprite );
	m_Drugs = gHUD.GetSprite( t_sprite );

	t_sprite=gHUD.GetSpriteIndex( "armor_bar" );
	m_rcHudArmorBar = &gHUD.GetSpriteRect( t_sprite );
	m_HudArmorBar = gHUD.GetSprite( t_sprite );
	
	t_sprite=gHUD.GetSpriteIndex( "life_bar" );
	m_rcHudLifeBar = &gHUD.GetSpriteRect( t_sprite );
	m_HudLifeBar = gHUD.GetSprite( t_sprite );

	t_sprite=gHUD.GetSpriteIndex( "stamn_bar" );
	m_rcHudStamnBar = &gHUD.GetSpriteRect( t_sprite );
	m_HudStamnBar = gHUD.GetSprite( t_sprite );

	t_sprite=gHUD.GetSpriteIndex( "bombkey" );
	m_rcHudKey = &gHUD.GetSpriteRect( t_sprite );
	m_HudKey = gHUD.GetSprite( t_sprite );

	t_sprite=gHUD.GetSpriteIndex( "ammoline" );
	m_rcHudLine = &gHUD.GetSpriteRect( t_sprite );
	m_HudLine = gHUD.GetSprite( t_sprite );

	t_sprite=gHUD.GetSpriteIndex( "hud_top" );
	m_rcHudTop = &gHUD.GetSpriteRect( t_sprite );
	m_HudTop = gHUD.GetSprite( t_sprite );

	t_sprite=gHUD.GetSpriteIndex( "radar" );
	m_rcSgtcRadar = &gHUD.GetSpriteRect( t_sprite );
	m_SgtcRadar = gHUD.GetSprite( t_sprite );

	t_sprite=gHUD.GetSpriteIndex( "pbar" );
	m_rcPbar = &gHUD.GetSpriteRect( t_sprite );
	m_Pbar = gHUD.GetSprite( t_sprite );
	
	t_sprite=gHUD.GetSpriteIndex( "pbare" );
	m_rcPbare = &gHUD.GetSpriteRect( t_sprite );
	m_Pbare = gHUD.GetSprite( t_sprite );

	t_sprite=gHUD.GetSpriteIndex( "buzzbar" );
	m_rcBuzzBar = &gHUD.GetSpriteRect( t_sprite );
	m_BuzzBar = gHUD.GetSprite( t_sprite );

	t_sprite=gHUD.GetSpriteIndex( "needle" );
	m_rcNeedle = &gHUD.GetSpriteRect( t_sprite );
	m_Needle = gHUD.GetSprite( t_sprite );

	t_sprite=gHUD.GetSpriteIndex( "bigneedle" );
	m_rcBigNeedle = &gHUD.GetSpriteRect( t_sprite );
	m_BigNeedle = gHUD.GetSprite( t_sprite );

	t_sprite=gHUD.GetSpriteIndex( "blip" );
	m_rcBlip = &gHUD.GetSpriteRect( t_sprite );
	m_Blip = gHUD.GetSprite( t_sprite );

	t_sprite=gHUD.GetSpriteIndex( "tacdisp" );
	m_rcTdisp = &gHUD.GetSpriteRect( t_sprite );
	m_Tdisp = gHUD.GetSprite( t_sprite );

	t_sprite=gHUD.GetSpriteIndex( "slidein" );
	m_rcSlider = &gHUD.GetSpriteRect( t_sprite );
	m_Slider = gHUD.GetSprite( t_sprite );
	return 1;
}

int CSGTCViewport::Draw( float flTime )
{
	int port_count=0;
	int t_xPos=0;
	int t_yPos=0;
	int repos_radar=0;
	bool IsObserver = true;

			//gViewPort->ShowScope(); //TEMP!!

	if (!Once)
	{
		ShowRadioVGUI();
		Once = true;
	}

	if (gViewPort->m_RadioMenu)
	{
		/*if (Teamwinset)
            gViewPort->m_RadioMenu->setVisible( true );*/
		gViewPort->m_RadioMenu->Update();
		
	}
	if (gViewPort->m_pUnasMenu)
		gViewPort->m_pUnasMenu->Update();

	//anubis vision start
	cl_entity_t *player;
	player = gEngfuncs.GetLocalPlayer();

	if (nvismode == 1)
	{
		PlaySound("player/visup.wav", 1);
		dl = gEngfuncs.pEfxAPI->CL_AllocDlight (0);
		VectorCopy (player->origin, dl->origin);
		if (!low_vision->value)
			dl->radius = 5000;
		else
			dl->radius = 2000;
		dl->color.r = 0; dl->color.g = 0; dl->color.b = 255;
		if (unasview)
		{ dl->color.r = 0; dl->color.g = 255; dl->color.b = 0; }
		dl->die = gEngfuncs.GetClientTime() + 10.0;
		nvismode = 2;
	}
	else if (nvismode == 2)
	{
		VectorCopy(player->origin, dl->origin);
		dl->die = gEngfuncs.GetClientTime() + 10.0;
/*		if (lastlight < gEngfuncs.GetClientTime())
		{
			for (int i = 1; i < MAX_PLAYERS; i++)
			{
				cl_entity_t *pl = gEngfuncs.GetEntityByIndex(i);
				if (pl && pl->player)
				{
					int freenum=0;
					bool done=false;
					for (int yuy=0; yuy < MAX_PLAYERS; yuy++)
					{
						if (!freenum && (!IDX[yuy] || IDX[yuy] < gEngfuncs.GetClientTime()))
							freenum = yuy;
						if (IDX[yuy] == i-1)
						{
						/*	if (IDX_pos[yuy] != pl->origin)
							{*/
						/*	int m_iBeam = gEngfuncs.pEventAPI->EV_FindModelIndex( "sprites/lazer.spr" );
							gEngfuncs.pEfxAPI->R_BeamPoints( pl->origin, IDX_pos[yuy], m_iBeam,8,10, 0.0, 0.0, 0,0,0,255,0,0);
							IDX_pos[yuy] = pl->origin;
							//}
							done = true;
						}
					}

					if (!done)
					{
						IDX[freenum] = i+1;
						IDX_pos[freenum] = pl->origin;
						IDX_last[freenum] = gEngfuncs.GetClientTime() + 8.0;
					}
				}
			}
			lastlight = gEngfuncs.GetClientTime() + 1.0;
		}*/
	}
	else if (nvismode == 3 || (gHUD.m_iHideHUDDisplay != 0 && nvismode == 2))
	{
		PlaySound("player/visdown.wav", 1);
		dl->die = gEngfuncs.GetClientTime() + 0.001;
		nvismode = 0;
	}
	//anubis vision end

	if (gHUD.m_iHideHUDDisplay == 0)
	{
	    // Start Right Hud
		t_xPos=ScreenWidth-200+2;
		t_yPos=ScreenHeight-168+7;

		m_rcHudRight->left = 2;
		m_rcHudRight->top = 7;
		SPR_Set(m_HudRight, 125, 125, 125);
		SPR_DrawHoles( 0, t_xPos, t_yPos, m_rcHudRight);
	    // End Right Hud
		t_xPos=0;
	    t_yPos=0;

	PortHang = 0;
	if (showportrait->value) //endos portrait remake
    {
	PortRuleCheck(); //remove all no friendly portraits
	for ( int pp = 0; pp < 33; pp++ )
	{
        if (Pp_Id[pp] && Pp_name[pp] && Pp_portrait[pp] > 0 && Pp_team[pp] > 0 && Pp_team[pp] == x_team)
		{
			if ((Pp_Id[pp] != x_Id || selfport->value) && ScreenWidth-((port_count+1)*(64+16) + 16) > 0)
			{
            port_count++;
			t_xPos=ScreenWidth-(port_count*(64+16) + 16);
		    SPR_Set(m_PortraitMiddle, 125, 125, 125);
		    SPR_DrawHoles( 0, t_xPos, t_yPos, m_rcPortraitMiddle); 
			DrawPortCell(Pp_portrait[pp], Pp_hp[pp], Pp_team[pp], Pp_class[pp], Pp_Id[pp], Pp_r[pp], Pp_r[pp], Pp_b[pp], Pp_name[pp], 0, t_xPos + 9, t_yPos + 18, pp, false);
			PortHang = 1; //tell death message to move down
			}
		}
	}

	if (t_xPos)
	{
		t_xPos-=16;
		t_yPos=0;
		SPR_Set(m_PortraitLeft, 125, 125, 125 );
		SPR_DrawHoles( 0, t_xPos, t_yPos, m_rcPortraitLeft);
		t_xPos=ScreenWidth-16;
		SPR_Set(m_PortraitRight, 125, 125, 125 );
		SPR_DrawHoles( 0, t_xPos, t_yPos, m_rcPortraitRight);
	}
	} // end portrait remade

    if (!showportrait->value || !port_count)
		repos_radar = 112 - 8;
	
	//radar
    if (radar_hud->value)
	{
	if (x_team == 2)
	    SPR_Set(m_SgtcRadar, 0, 120, 0);
	else
	    SPR_Set(m_SgtcRadar, 120, 0, 0);

	m_rcSgtcRadar->top = 200;
	m_rcSgtcRadar->bottom = 200;
	
	SPR_DrawAdditive( 0, ScreenWidth - 8 - 200, 112 - repos_radar, m_rcSgtcRadar);
	int red,green,blue, xset, yset;

	for ( int s = 1; s <= 255; s++ )
		if (code[s] > 0)
		{
			red = green = blue = 0;
			if (x_team == 2)
		        red = timestay[s] * 0.7;
	        else
		        green = red = timestay[s] * 0.7;

            xset = (x_cord[s] - (x_cord[s] * 2));
			yset = /*(*/y_cord[s]/* - (y_cord[s] * 2))*/;

            SPR_Set(m_Blip, red, green, blue);
			SPR_DrawAdditive( code[s] - 1, ScreenWidth - 110 + xset - 8, 210 + yset - 8 - repos_radar, m_rcBlip);

			timestay[s] -= 5;
			if (timestay[s] < 1)
				code[s] = 0;
		}

	red = green = blue = 0;
	if (x_team == 2)
		red = 210;
	else
		green = red = 210;

    SPR_Set(m_Needle, red, green, blue);
	int Pos, Axis = v_angles.y;
    if (Axis < 11 || Axis > 349)
		Pos = 0;
	else if (Axis > 10 && Axis < 33)
		Pos = 1;
	else if (Axis > 32 && Axis < 56)
		Pos = 2;
	else if (Axis > 54 && Axis < 78)
		Pos = 3;
	else if (Axis > 77 && Axis < 101)
		Pos = 4;
	else if (Axis > 100 && Axis < 123)
		Pos = 5;
	else if (Axis > 122 && Axis < 146)
		Pos = 6;
	else if (Axis > 145 && Axis < 168)
		Pos = 7;
	else if (Axis > 167 && Axis < 191)
		Pos = 8;
	else if (Axis > 190 && Axis < 202)
		Pos = 9;
	else if (Axis > 201 && Axis < 236)
		Pos = 10;
	else if (Axis > 235 && Axis < 258)
		Pos = 11;
	else if (Axis > 257 && Axis < 281)
		Pos = 12;
	else if (Axis > 281 && Axis < 303)
		Pos = 13;
	else if (Axis > 302 && Axis < 326)
		Pos = 14;
	else if (Axis > 325 && Axis < 350)
		Pos = 15;

	Pos += 3;
	if (Pos > 15)
		Pos = Pos - 16;

    Pos = 15 - Pos;
	if (Pos < 0)
        Pos = 0;
	SPR_DrawAdditive( Pos, ScreenWidth - 110 - 14, 210 - 14 - repos_radar, m_rcNeedle);
/*
	//compass start
	if ((compass_x != 0 && compass_y != 0) && (compass_x < 4000 && compass_y < 4000))
	{
	    int c_angle=0;
	
	SPR_Set(m_BigNeedle, 255, 255, 255);
	int Posn=0;
	int Axisn=0;

	Vector C_Origin = v_origin;
	Vector C_Target = Vector(compass_x, compass_y, 0);
	Vector Angled;
	Vector C_TargetOffset; 
	C_TargetOffset.y = sqrt((C_Origin.y*C_Origin.y)+(C_Target.y*C_Target.y));
	C_TargetOffset.x = sqrt((C_Origin.x*C_Origin.x)+(C_Target.x*C_Target.x));
	C_Origin.z = 0;

	Axisn = atan2 (C_Target.y, C_TargetOffset.x) * 180 / PI;
	
	float newAngle[3];
	VectorSubtract( C_Origin, C_Target, newAngle );
	VectorAngles( newAngle, newAngle );
	Axisn = newAngle[1];

	gEngfuncs.Con_Printf("%d\n", Axisn);

	if (Axisn < 11 || Axisn > 349)
		Posn = 0;
	else if (Axisn > 10 && Axisn < 33)
		Posn = 1;
	else if (Axisn > 32 && Axisn < 56)
		Posn = 2;
	else if (Axisn > 54 && Axisn < 78)
		Posn = 3;
	else if (Axisn > 77 && Axisn < 101)
		Posn = 4;
	else if (Axisn > 100 && Axisn < 123)
		Posn = 5;
	else if (Axisn > 122 && Axisn < 146)
		Posn = 6;
	else if (Axisn > 145 && Axisn < 168)
		Posn = 7;
	else if (Axisn > 167 && Axisn < 191)
		Posn = 8;
	else if (Axisn > 190 && Axisn < 202)
		Posn = 9;
	else if (Axisn > 201 && Axisn < 236)
		Posn = 10;
	else if (Axisn > 235 && Axisn < 258)
		Posn = 11;
	else if (Axisn > 257 && Axisn < 281)
		Posn = 12;
	else if (Axisn > 281 && Axisn < 303)
		Posn = 13;
	else if (Axisn > 302 && Axisn < 326)
		Posn = 14;
	else if (Axisn > 325 && Axisn < 350)
		Posn = 15;

	Posn += 3;
	if (Posn > 15)
		Posn = Posn - 16;

    Posn = 15 - Posn;
	if (Posn < 0)
        Posn = 0;
	SPR_DrawAdditive( Posn,  50, 210, m_rcBigNeedle);
	}
*/
	}
    //endcompass

    //start of event text 29 charecters in prompt
	int TextWidth = 12, MaxLines = 5, Gap = 3, MaxLength = 300;

	if (textprompt > 0)
	{
		for (int yoy=0; yoy<MaxLines; yoy++)
		{
			if (yoy+1 < MaxLines)
			{
                PrompterText[yoy] = PrompterText[yoy+1];
                PrompterTime[yoy] = PrompterTime[yoy+1];
				PrompterFade[yoy] = PrompterFade[yoy+1];
			}
		}
        PrompterText[4] = PrompterTextIndex[textprompt];
		PrompterTime[4] = gEngfuncs.GetClientTime();
		PrompterFade[4] = 0;
		textprompt = 0; //clear for next prompt
		PlaySound("buttons/log.wav", 1);
	}

	int hort = (ScreenWidth/2)-((((Gap + TextWidth)*MaxLines))*2);
    int LeftTopY = ((ScreenHeight/5)-((TextWidth*(MaxLines+Gap))/2));
	if (LeftTopY < 105)
		LeftTopY = 105;

	int Highist_Alpha = 100;
	for (int linestext=0; linestext < MaxLines; linestext++)
	{
		bool Drop=false;
		if (PrompterFade[linestext] == 0 && PrompterTime[linestext] < gEngfuncs.GetClientTime() - 6.0)
		    Drop = true;
		if (PrompterFade[linestext] > 0 && PrompterTime[linestext] < gEngfuncs.GetClientTime() - 0.08)
			Drop = true;
		if (Drop && PrompterFade[linestext] < 100 && PrompterTime[linestext])
		{
			PrompterFade[linestext]++;
            PrompterTime[linestext] = gEngfuncs.GetClientTime();
		}

		if (PrompterFade[linestext] < Highist_Alpha && PrompterTime[linestext])
				Highist_Alpha = PrompterFade[linestext];

		int rect = PrompterFade[linestext];
		int red = (110/100)*(100-rect), green = (110/100)*(100-rect), blue = (255/100)*(100-rect);
		
		if (PrompterFade[linestext] > 99)
		{
			PrompterFade[linestext] = 0;
            PrompterTime[linestext] = 0;
            PrompterText[linestext] = "";
		}
		if (PrompterTime[linestext])
			gHUD.DrawHudString(4+hort, LeftTopY+(linestext * (Gap + TextWidth)), hort+MaxLength, gHUD.m_TextMessage.BufferedLocaliseTextString(PrompterText[linestext]), red, green, blue);
	}
    int affal = (100-Highist_Alpha);

	FillRGBA(0+hort, LeftTopY-4, MaxLength+8, ((Gap + TextWidth)*MaxLines)+8, 50,50, 255, affal);
	
	FillRGBA(0+hort, LeftTopY-4, 2, ((Gap + TextWidth)*MaxLines)+8, 50,50, 255, affal); //lefty
	FillRGBA(1+hort, LeftTopY-4, MaxLength+6, 2, 50,50, 255, affal); //top
	FillRGBA(MaxLength+6+hort, LeftTopY-4, 2, ((Gap + TextWidth)*MaxLines)+8, 50,50, 255, affal); //righty
	FillRGBA(1+hort, LeftTopY-4+((Gap + TextWidth)*MaxLines)+6, MaxLength+6, 2, 50,50, 255, affal); //bottom
	//end event text code

		//slide out 1
	    if (!v_HudInfoMode && sliderA < 29 && SlideWaitA < 70)
            SlideWaitA++;
        if (!v_HudInfoMode && sliderA < 29 && SlideWaitA == 70)
			sliderA += 1;
		else if (v_HudInfoMode > 0 && sliderA > 0)
			sliderA -= 1;

		t_xPos=96;
		t_yPos=ScreenHeight-(m_rcTdisp->bottom - m_rcTdisp->top) - 55 + sliderA;

		SPR_Set(m_Tdisp, 125, 125, 125);
		SPR_DrawHoles( 0, t_xPos, t_yPos, m_rcTdisp);
        //end slideout 1

        // Start Left Hud
		t_xPos=0;
		t_yPos=ScreenHeight-168+9;

		m_rcHudLeft->right = 199;
		m_rcHudLeft->top = 9;
		SPR_Set(m_HudLeft, 125, 125, 125);
		SPR_DrawHoles( 0, t_xPos, t_yPos, m_rcHudLeft);
		// End Left Hud
	
		if (v_monPortrait && v_monHudPortrait) //start view portrait
		{
		t_xPos=ScreenWidth-78;
		t_yPos=ScreenHeight-142;

	    int a=125, rr=0, gg=0, bb=0;
	
	    int xsetting[10];
	    for (int u=0; u <= 10; u++)
		    xsetting[u]=0;

	    rr=gg=bb=a;
	    int temp = x_special;

	    //decode
		if (temp >= 3072)
		{
        xsetting[6] = 4;
		temp -= 3072;
		}
		if (temp >= 1536)
		{
        xsetting[6] = 3;
		temp -= 1536;
		}
		if (temp >= 768)
		{
        xsetting[6] = 2;
		temp -= 768;
		}
		if (temp >= 384)
		{
        xsetting[6] = 1;
		temp -= 384;
		}
	    if (temp >= 192)
		{
        xsetting[5] = 2;
		temp -= 192;
		}
	    if (temp >= 96)
		{
        xsetting[5] = 1;
		temp -= 96;
		}
        if (temp >= 48)
		{
        xsetting[4] = 1;
		temp -= 48;
		}
        if (temp >= 24)
		{
        xsetting[3] = 2;
		temp -= 24;
		}
        if (temp >= 12)
		{
        xsetting[3] = 1;
		temp -= 12;
		}
        if (temp >= 6)
		{
        xsetting[2] = 1;
		temp -= 6;
		}
        if (temp >= 3)
		{
        xsetting[1] = 1;
		temp -= 3;
		}
        if (temp >= 2)
		{
        xsetting[0] = 1;
		temp -= 2;
		}
	    //end decode

	    if (v_maVie > 0)
		{
	    if (xsetting[3] == 2)
		{ 
		if (vv_Pit > 5)
		{rr = 243; gg = 183; bb = 0;}
		else
		{rr = 255; gg = 213; bb = 83;}
		
		vv_Pit++;

		if (vv_Pit > 10)
			vv_Pit = 0;
		}

	    if (xsetting[3] == 1)
		{
		rr = gg = bb = vv_Pit2;
		if (vv_Pit2 > 50)
			vv_Pit2-=2;
		}
	    else
		{
		if (vv_Pit2 < 125)
		{
			rr = gg = bb = vv_Pit2;
			vv_Pit2+=2;
		}
		}

	    if (xsetting[2])
		{ rr = 120; gg = 120; bb = 50;}
		}

	    if (v_maVie < 1)
		{gg=0; bb=0;}

		v_monPortSpr = gHUD.GetSprite( v_monHudPortrait );
	
		SPR_Set(v_monPortSpr, rr, gg, bb );
		SPR_DrawAdditive( 0, t_xPos, t_yPos, v_monprcspr);

		if (v_maVie)
		{
        if (xsetting[0])
		{
		SPR_Set(m_ZatTouched, 0, 130, 256 );
		SPR_DrawAdditive( 0, t_xPos, t_yPos, m_rcZatTouched);
		}
	    else if (xsetting[1])
		{
        SPR_Set(m_Drugs, 190, 0, 190 );
		SPR_DrawAdditive( 0, t_xPos, t_yPos, m_rcDrugs);
		}
		}
		/*
		if (xsetting[6] == 1)
		{
		SPR_Set(m_Star_b, 255, 255, 255);
		SPR_DrawAdditive( 0, t_xPos, t_yPos+40, m_rcStar_b);
		}
		else if (xsetting[6] == 2)
		{
		SPR_Set(m_Star_s, 255, 255, 255);
		SPR_DrawAdditive( 0, t_xPos, t_yPos+40, m_rcStar_s);
		}
		else if (xsetting[6] == 3)
		{
		SPR_Set(m_Star_g, 255, 255, 255);
		SPR_DrawAdditive( 0, t_xPos, t_yPos+40, m_rcStar_g);
		}
		else if (xsetting[6] == 4)
		{
		SPR_Set(m_Star_p, 255, 255, 255);
		SPR_DrawAdditive( 0, t_xPos, t_yPos+40, m_rcStar_p);
		}*/

		} //end player portrait

		wrect_t t_rcf;
		float t_height;
		
		
		t_xPos=4;
		t_yPos=ScreenHeight-(152-128);
		int healthx=v_maVie;
		if ( healthx < 0 )
			healthx = 0;
		float w=(100.0-healthx)/100.0;
		t_height=m_rcHudLifeBar->top-m_rcHudLifeBar->bottom;
		t_rcf.left=m_rcHudLifeBar->left;
		t_rcf.right=m_rcHudLifeBar->right;
		t_rcf.top=m_rcHudLifeBar->bottom+int( (1-w)*t_height );
		t_rcf.bottom=m_rcHudLifeBar->bottom;

		if ((v_maVie > 0) && (v_maVie < 101))
		{
			SPR_Set(m_HudLifeBar, 180 * w, 180-(180 * w), 0 );
			SPR_DrawAdditive( 0, t_xPos, t_yPos+(t_rcf.top-t_rcf.bottom), &t_rcf);
		}

		//bomb progress
		if (v_progressbar > 0 && v_progressbar < 100)
		{
			if (predict_time < gEngfuncs.GetClientTime())
			{
                predict_progress++;
			    predict_time = gEngfuncs.GetClientTime() + 0.15;
			}
			if (predict_progress < v_progressbar - 7)
                predict_progress = v_progressbar;
		}
		if (predict_progress > 0 && predict_progress < 101)
		{
		t_xPos = ((ScreenWidth/2) - 64)-7;
		t_yPos = (ScreenHeight - (ScreenHeight / 4))-7;

		t_rcf.left=m_rcPbare->left;
		t_rcf.right=m_rcPbare->right;
		t_rcf.top=m_rcPbare->top;
		t_rcf.bottom=m_rcPbare->bottom;

		SPR_Set(m_Pbare, 120, 120, 120 );
		SPR_DrawHoles( 0, t_xPos, t_yPos, &t_rcf);

		//overbar

		t_xPos = (ScreenWidth/2) - 64;
		t_yPos = ScreenHeight - (ScreenHeight / 4);

		healthx = predict_progress;
		if ( healthx < 0 )
			healthx = 0;
		w=(100.0-healthx)/100.0;
		t_rcf.left=m_rcPbar->left;
		t_rcf.right=m_rcPbar->right-int( (int(m_rcPbar->right)*w) );
		t_rcf.top=m_rcPbar->top;
		t_rcf.bottom=m_rcPbar->bottom;

		SPR_Set(m_Pbar, 180 * w, 180-(180 * w), 0 );
		SPR_DrawHoles( 0, t_xPos, t_yPos, &t_rcf);
		}

		// armor
		t_xPos=28;
		t_yPos=ScreenHeight-(152-128);
		healthx=v_monArmure;
		if ( healthx < 0 )
			healthx = 0;
		w=(100.0-healthx)/100.0;
		t_height=m_rcHudArmorBar->top-m_rcHudArmorBar->bottom;
		t_rcf.left=m_rcHudArmorBar->left;
		t_rcf.right=m_rcHudArmorBar->right;
		t_rcf.top=m_rcHudArmorBar->bottom+int( (1-w)*t_height );
		t_rcf.bottom=m_rcHudArmorBar->bottom;

		if ((v_monArmure > 0) && (v_monArmure < 101))
		{
			int gg;
			if ((w * 180) > 90)
				gg = 90-((w * 180)/2);
			else
			    gg = ((w * 180)/2);

			SPR_Set(m_HudArmorBar, 180 * w, gg, 200-(200 * w) );
			SPR_DrawAdditive( 0, t_xPos, t_yPos+(t_rcf.top-t_rcf.bottom), &t_rcf);
		}
		// Fin de l'affichage de l'armure
		
		//stamina bar
		t_xPos=52;
		t_yPos=ScreenHeight-(152-128);
		healthx=v_Stamina;
		if ( healthx < 0 )
			healthx = 0;
		w=(100.0-healthx)/100.0;
		t_height=m_rcHudStamnBar->top-m_rcHudStamnBar->bottom;
		t_rcf.left=m_rcHudStamnBar->left;
		t_rcf.right=m_rcHudStamnBar->right;
		t_rcf.top=m_rcHudStamnBar->bottom+int( (1-w)*t_height );
		t_rcf.bottom=m_rcHudStamnBar->bottom;

		if ((v_Stamina > 0) && (v_Stamina < 101))
		{
			SPR_Set(m_HudStamnBar, 240, 180-(180 * w), 0 );
			SPR_DrawAdditive( 0, t_xPos, t_yPos+(t_rcf.top-t_rcf.bottom), &t_rcf);
		}

		// Affichage des munitions
		t_xPos=70;
		t_yPos=ScreenHeight-32-5;
		if (!b_Nvis)
		{
		if (v_ammoclip>0)
			gHUD.DrawHudNumber(t_xPos, t_yPos, DHN_3DIGITS | DHN_DRAWZERO, v_ammoclip, 168, 211, 255);
		t_xPos=130;
		if (v_ammocount>0)
			gHUD.DrawHudNumber(t_xPos, t_yPos, DHN_3DIGITS | DHN_DRAWZERO, v_ammocount, 168, 211, 255);

		if ( (v_ammoclip > 0) && (v_ammocount > 0) )
		{
			// draw the | bar
			SPR_Set(m_HudLine, 125, 125, 125 );
			SPR_DrawAdditive( 0, 120, ScreenHeight-32-5, m_rcZatTouched);
		}
		}
		else 
		{
			if (!max_ammo)
				max_ammo = v_ammocount;
			float widdy = (v_ammocount*100) / max_ammo;
			
			t_xPos = 79;
			t_yPos = ScreenHeight-35;

			m_rcBuzzBar->right = (int)(105*(((float)widdy)/100));
			m_rcBuzzBar->bottom = 18;

			int assa = (int)(100*(((float)widdy)/100))+100;
			
			if (assa > 100)
			{
			SPR_Set(m_BuzzBar, assa, assa, assa );
			SPR_DrawHoles( 0, t_xPos, t_yPos, m_rcBuzzBar);
			}
			//FillRGBA(79, ScreenHeight-35, (int)(105*(((float)widdy)/100)), 18, (int)(73*(((float)widdy)/100))+55, (int)(73*(((float)widdy)/100))+55, (int)(200*(((float)widdy)/100))+55, 110);
		}

		if (v_SgtcAmmo)
		{
			t_xPos=75;
			t_yPos=ScreenHeight-52;
			wrect_t t_ammo;
			t_ammo.bottom=v_rcSgtcAmmo->bottom+8;
			t_ammo.top=v_rcSgtcAmmo->top;
			t_ammo.left=v_rcSgtcAmmo->left;
			t_ammo.right=v_rcSgtcAmmo->left+107;

			SPR_Set(v_SgtcAmmo, 120, 120, 120 );
			SPR_DrawHoles( 0, t_xPos, t_yPos, &t_ammo);
		}
		// Fin de l'affichage des munitions

		// Affichage de l'arme
		if (v_SgtcWeapon)
		{
			t_xPos=ScreenWidth-182;//+(176-(v_rcSgtcWeapon->right-v_rcSgtcWeapon->left) )/2;
			t_yPos=ScreenHeight-58;//+(48-(v_rcSgtcWeapon->bottom-v_rcSgtcWeapon->top) )/2;

			v_rcSgtcWeapon->top=0;
			v_rcSgtcWeapon->bottom=48;
			v_rcSgtcWeapon->left=0;
			v_rcSgtcWeapon->right=176;
			SPR_Set(v_SgtcWeapon, 120, 120, 120 );
			SPR_DrawAdditive( 0, t_xPos, t_yPos, v_rcSgtcWeapon);
		}
		// Fin de l'affichage de l'arme

		// Affichage du radar
		//SPR_Set(m_HudTop, 120, 120, 120);
		//SPR_DrawHoles( 0, 0/*x*/, 0/*y*/, m_rcHudTop);
		
		//SPR_Set(m_SgtcRadar, 120, 120, 120);
		//SPR_DrawHoles( 0, 24/*x*/, 16/*y*/, m_rcSgtcRadar);
		// Fin de l'affichage du radar
		
		//slide out 2
	    if (v_HasKey < 1 && sliderB < 160 && SlideWaitB < 70)
            SlideWaitB++;

        if (v_HasKey > 0 && sliderB > 0)
			sliderB -= 2;
		else if (v_HasKey < 1 && sliderB < 160 && SlideWaitB == 70)
			sliderB += 2;

		t_xPos = -20 - sliderB;
		t_yPos = ScreenHeight-350;

		SPR_Set(m_Slider, 125, 125, 125);
		SPR_DrawHoles( 0, t_xPos, t_yPos, m_rcSlider);

		int xPos;
        int yPos;

        if (v_HasKey > 0 && !sliderB)  //has key logo
		{
		SlideWaitB = 0;
		wrect_t t_rcfx;
		xPos=47;
		yPos=ScreenHeight-320;

		t_rcfx.left=m_rcHudKey->left;
		t_rcfx.right=m_rcHudKey->right;
		t_rcfx.top=m_rcHudKey->top;
		t_rcfx.bottom=m_rcHudKey->bottom;

		SPR_Set(m_HudKey, 0, 100, 0 );
		SPR_DrawHoles( 0, xPos, yPos, &t_rcfx);
		}

		if (b_ticketmode)  //ticket monitor
		{
		wrect_t t_rcfx;
		xPos=0;
		yPos=ScreenHeight-(m_rcTdock->bottom-m_rcTdock->top) - 104;

		t_rcfx.left=m_rcTdock->left;
		t_rcfx.right=m_rcTdock->right;
		t_rcfx.top=m_rcTdock->top;
		t_rcfx.bottom=m_rcTdock->bottom;

		SPR_Set(m_Tdock, 125, 125, 125 );
		SPR_DrawHoles( 0, xPos, yPos, &t_rcfx);
		}

		if (v_HudInfoMode>0 && !sliderA)  //tac type select logo
		{
        int t_sprite;

        SlideWaitA = 0;

		if (v_HudInfoMode == 1)
			 t_sprite=gHUD.GetSpriteIndex( "tac_red");
		if (v_HudInfoMode == 2)
			 t_sprite=gHUD.GetSpriteIndex( "tac_yellow");
		if (v_HudInfoMode == 3)
			 t_sprite=gHUD.GetSpriteIndex( "tac_green");

	    m_rcHudInfoMode = &gHUD.GetSpriteRect( t_sprite );
	    m_HudInfoMode = gHUD.GetSprite( t_sprite );

		wrect_t t_rcfx;
		xPos=115;
		yPos=ScreenHeight-76;

		t_rcfx.left=m_rcHudInfoMode->left;
		t_rcfx.right=m_rcHudInfoMode->right;
		t_rcfx.top=m_rcHudInfoMode->top;
		t_rcfx.bottom=m_rcHudInfoMode->bottom;

		SPR_Set(m_HudInfoMode, 125, 125, 125 );
		SPR_DrawHoles( 0, xPos, yPos, &t_rcfx);
		}

		IsObserver = false;
	//} // OLD CHECK IF DEAD END

	//Fin de l'affichage du temps

	// Affichage du temps
	if ( v_timeState && !b_ticketmode)
	{
		float t_timeLeft=v_roundTime+v_roundStart-gEngfuncs.GetClientTime();
	
		int t_nbWidth = gHUD.GetSpriteRect(gHUD.m_HUD_number[0]).right - gHUD.GetSpriteRect(gHUD.m_HUD_number[0]).left;
		int t_nbHeight = gHUD.GetSpriteRect(gHUD.m_HUD_number[0]).top - gHUD.GetSpriteRect(gHUD.m_HUD_number[0]).bottom;

		int t_xPos=ScreenWidth/2;
		int t_yPos=0;

		if ( !IsObserver )
		{
			t_xPos = 35;
			t_yPos = ScreenHeight - 142;
		}
		else
		{
            t_yPos = ScreenHeight / 10;
		}
	
		gHUD.DrawHudNumber(t_xPos+18-(t_nbWidth*9)/4, t_yPos, DHN_DRAWZERO /*| DHN_2DIGITS*/, (int)(t_timeLeft / 60), 168, 211, 255 );
		
		SPR_Set(gHUD.GetSprite(gHUD.GetSpriteIndex("2points") ), 168, 211, 255 );
		SPR_DrawAdditive( 0, t_xPos-(t_nbWidth)/8, t_yPos, &gHUD.GetSpriteRect(gHUD.GetSpriteIndex("2points")));
	
		gHUD.DrawHudNumber(t_xPos+(t_nbWidth*3)/8, t_yPos, DHN_DRAWZERO | DHN_2DIGITS | DHN_ALLNBS, (int)(((int)t_timeLeft) % 60), 168, 211, 255 );
	}

	//ticket meter
	if ( b_ticketmode)
	{
		int t_nbWidth = gHUD.GetSpriteRect(gHUD.m_HUD_number[0]).right - gHUD.GetSpriteRect(gHUD.m_HUD_number[0]).left;
		int t_nbHeight = gHUD.GetSpriteRect(gHUD.m_HUD_number[0]).top - gHUD.GetSpriteRect(gHUD.m_HUD_number[0]).bottom;

		int t_xPos=ScreenWidth/2;
		int t_yPos=0;

		if ( !IsObserver )
		{
			t_xPos = 56;
			t_yPos = ScreenHeight - 142;
		}
		else
		{
            t_yPos = ScreenHeight / 9;
		}

		int hundermod = 13;

		if (T_tickets > 99)
            t_xPos -= hundermod; 

		gHUD.DrawHudNumber(t_xPos-(t_nbWidth*9)/4, t_yPos, DHN_DRAWZERO | DHN_2DIGITS, T_tickets, 168, 211, 255 );

		if (T_tickets > 99 )
            t_xPos += hundermod;

		if (G_tickets > 99)
            t_xPos -= hundermod; 

		t_xPos+=47;
		gHUD.DrawHudNumber(t_xPos-(t_nbWidth*9)/4, t_yPos, DHN_DRAWZERO | DHN_2DIGITS, G_tickets, 168, 211, 255 );

		if (G_tickets > 99 )
            t_xPos += hundermod;
	}	

	//Text Color Modulator
	if (ajz < 155 && !Fldir)
		ajz++;
	if (ajz > 0 && Fldir)
		ajz--;
	if (ajz == 0 || ajz == 155)
		Fldir = !Fldir;

	if (x_team) // if ya on a team and not stupid spectator observer
	{
	if (SolidVoteSet < 0 && VoteSet < 0 && SolidVoteSet < 5)
	    gHUD.DrawHudString(20, ScreenHeight - 220, 20 + 600, CHudTextMessage::BufferedLocaliseTextString("#PLZVOTE"), 100+ajz, 100+ajz, 255 );
	else if (CampWarnTime > gEngfuncs.GetClientTime()) //CampWarning
	    gHUD.DrawHudString(20, ScreenHeight - 220, 20 + 600, CHudTextMessage::BufferedLocaliseTextString("#CAMPWARN"), 255, 100+ajz, 100+ajz );
	}

	//Start Votecaster
	if (VoteCast > gEngfuncs.GetClientTime())
	{
	int ZA = 255, ZB = 255, ZC = 255, ZD = 255, ZE = 255;
	switch (VoteSet) { case 0: ZA=0; break; case 1: ZB=0; break; case 2: ZC=0; break; case 3: ZD=0; break; case 4: ZE=0; break; }
	gHUD.DrawHudString(ScreenWidth/3, (ScreenHeight/2) - 50, (ScreenWidth/3) + 300, CHudTextMessage::BufferedLocaliseTextString("#SELPREF"), 100, 100, 255 );
	gHUD.DrawHudString(ScreenWidth/3, (ScreenHeight/2) - 45 + 15, (ScreenWidth/3) + 300, CHudTextMessage::BufferedLocaliseTextString("1. #MODE0"), 255, 255, ZA );
	gHUD.DrawHudString(ScreenWidth/3, (ScreenHeight/2) - 45 + 30, (ScreenWidth/3) + 300, CHudTextMessage::BufferedLocaliseTextString("2. #MODE1"), 255, 255, ZB );
	gHUD.DrawHudString(ScreenWidth/3, (ScreenHeight/2) - 45 + 45, (ScreenWidth/3) + 300, CHudTextMessage::BufferedLocaliseTextString("3. #MODE2"), 255, 255, ZC );
	gHUD.DrawHudString(ScreenWidth/3, (ScreenHeight/2) - 45 + 60, (ScreenWidth/3) + 300, CHudTextMessage::BufferedLocaliseTextString("4. #MODE3"), 255, 255, ZD );
	gHUD.DrawHudString(ScreenWidth/3, (ScreenHeight/2) - 45 + 75, (ScreenWidth/3) + 300, CHudTextMessage::BufferedLocaliseTextString("5. #MODE4"), 255, 255, ZE );
	}
	else if (VoteSet > -1)
	{
		char mz[256]= "VoteMode";
		sprintf(mz, "%s %d", mz, VoteSet);
		gEngfuncs.pfnClientCmd(mz);
		PlaySound("buttons/rt_button.wav", 1);
		SolidVoteSet = VoteSet;
		VoteSet = -1;
	}
	/*	
	SPR_Set(m_Crosshair, 255, 0, 255);
	SPR_DrawAdditive( 0, (ScreenWidth/2) - (m_rcCrosshair->right/2), (ScreenHeight/2) - (m_rcCrosshair->bottom/2), &m_rcCrosshair);
*/
    //End Votecaster
    } // NEW CHECK IF DEAD END

	return 1;
}

void CSGTCViewport::SetTimeState( int p_valeur )
{
	v_timeState=p_valeur;
}

void CSGTCViewport::UpdateMyAmmo( int p_count, int p_clip/*, HSPRITE p_SgtcAmmo */)
{
	v_ammocount=p_count;
	v_ammoclip=p_clip;
}

void CSGTCViewport::UpdateWeaponSprite( HSPRITE p_SgtcWeapon )
{
	if (v_SgtcWeapon!=p_SgtcWeapon)
		v_rcSgtcWeapon=&gHUD.GetSpriteRect( p_SgtcWeapon );

	v_SgtcWeapon=p_SgtcWeapon;
}

extern char* ConvertCRtoNL( char *str );
//extern void HUD_PlaySound( char *sound, float volume );
extern void EV_PlayRadioSound( int clientindex, vec3_t origin, char *pSound );

int CSGTCViewport:: MsgFunc_Radio(const char *pszName,  int iSize, void *pbuf )
{
	BEGIN_READ( pbuf, iSize );
	int message=READ_BYTE();
	int clindex=READ_BYTE();
	char sz[128];
	
	GetPlayerInfo( clindex, &g_PlayerInfoList[clindex] );
	const char *pName = g_PlayerInfoList[clindex].name;

	char *temp=CHudTextMessage::BufferedLocaliseTextString( sRadioMessagesReceived[message]);
	
	if ( g_PlayerExtraInfo[clindex].teamnumber == 2)
	{	
		temp=CHudTextMessage::BufferedLocaliseTextString( sRadioGoauldMessagesReceived[message]);
		sprintf( sz, "%c(Radio)%s: %s", 2, pName, temp ); 		
		EV_PlayRadioSound( clindex, Vector(0,0,0), sRadioSoundGoauld[message]);
	}
	else if (g_PlayerExtraInfo[clindex].teamnumber == 1)
	{
		sprintf( sz, "%c(Radio)%s: %s", 2, pName, temp );
		EV_PlayRadioSound( clindex, Vector(0,0,0), sRadioSound[message]);
	}
	gHUD.m_SayText.SayTextPrint( ConvertCRtoNL( sz ), 128/*128*/, clindex );

	return 1;
}

int CSGTCViewport:: MsgFunc_AddPortrait(const char *pszName,  int iSize, void *pbuf )
{
	BEGIN_READ( pbuf, iSize );
	int t_portrait = READ_SHORT();
	float t_vie = READ_LONG();
	int t_team = READ_SHORT();
	int t_classe = READ_SHORT();
	int t_Id = READ_SHORT();
	int t_r = READ_SHORT();
	int t_g = READ_SHORT();
	int t_b = READ_SHORT();
	char *t_nom = READ_STRING();
	int t_special = READ_BYTE();

	if (v_Id == t_Id)
	{
	    x_team = t_team;
		if (x_team != x_lastteam)
			PortRuleCheck();
		x_lastteam = x_team;
		v_maVie = t_vie;
		x_special = t_special;
		v_r=t_r;
		v_g=t_g;
		v_b=t_b;

		if (t_portrait)
		{
		v_monPortrait=t_portrait;
		v_monHudPortrait=getSpriteByPortrait( v_monPortrait );
	    v_monprcspr = &gHUD.GetSpriteRect( v_monHudPortrait );
		}
	}

	PortInput(t_portrait, t_vie, t_team, t_classe, t_Id, t_r, t_g, t_b, t_nom, t_special);

	return 1;
}

int CSGTCViewport:: MsgFunc_AboutMe(const char *pszName,  int iSize, void *pbuf )
{
	BEGIN_READ( pbuf, iSize );
	int Clean = READ_BYTE();
    if (Clean)
	{
		hascleansed = false;
		return 1;
	}

	v_maTeam = READ_SHORT();
//	v_monNom = READ_STRING();
	x_Id = v_Id = READ_SHORT();

	return 1;
}

int CSGTCViewport:: MsgFunc_Armor(const char *pszName,  int iSize, void *pbuf )
{
	BEGIN_READ( pbuf, iSize );
	int arm=READ_BYTE();
	int super=READ_BYTE();
	int wepdisp=READ_BYTE();
	int maxout=READ_BYTE();

	if (!wepdisp)
	{
	v_monArmure=arm;
	superguns=super;
	}

	if (wepdisp == 1)
		b_Nvis = true;
	else if (wepdisp == 2)
		b_Nvis = false;

	if (wepdisp == 3 && nvismode == 0)
	{
		nvismode = 1;
		unasview = false;
	}
	else if (wepdisp == 4 && nvismode == 2)
	{
		nvismode = 3;
		unasview = false;
	}

	if (wepdisp == 5 && nvismode == 0)
	{
		nvismode = 1;
		unasview = true;
	}

    if (wepdisp == 1)
		max_ammo = maxout;
	if (wepdisp == 10)
		blockcontrols = true;
	if (wepdisp == 4)
		blockcontrols = false;

	return 1;
}

int CSGTCViewport:: MsgFunc_Stamina(const char *pszName,  int iSize, void *pbuf )
{
	BEGIN_READ( pbuf, iSize );
	v_Stamina=READ_BYTE();
	return 1;
}

int CSGTCViewport:: MsgFunc_HudInfoMode(const char *pszName,  int iSize, void *pbuf )
{
	BEGIN_READ( pbuf, iSize );
	v_HudInfoMode=READ_BYTE();
	return 1;
}

int CSGTCViewport:: MsgFunc_TicketMode(const char *pszName,  int iSize, void *pbuf )
{
	BEGIN_READ( pbuf, iSize );
	int temper=READ_BYTE();
	if (temper > 0)
		b_ticketmode = true;
	else
		b_ticketmode = false;

	return 1;
}

int CSGTCViewport:: MsgFunc_Nvis(const char *pszName,  int iSize, void *pbuf )
{
	BEGIN_READ( pbuf, iSize );
/*	int nvisv=READ_BYTE();
	if (nvisv > 0)
		b_Nvis = true;
	else
		b_Nvis = false;

	max_ammo=0;*/
	return 1;
}

int CSGTCViewport:: MsgFunc_Progress(const char *pszName,  int iSize, void *pbuf )
{
	BEGIN_READ( pbuf, iSize );
	v_progressbar=READ_BYTE();
    Total = READ_BYTE();

	for (int i=0; i<28; i++)
		Change[i] = READ_BYTE();

	WP_Reset = READ_BYTE();

	if (v_progressbar == 0 )
		predict_progress = 0;
	if (v_progressbar == 100)
		predict_progress = 100;
	return 1;
}

int CSGTCViewport:: MsgFunc_Gtickets(const char *pszName,  int iSize, void *pbuf )
{
	BEGIN_READ( pbuf, iSize );
	G_tickets=READ_BYTE();
	return 1;
}

int CSGTCViewport:: MsgFunc_Ttickets(const char *pszName,  int iSize, void *pbuf )
{
	BEGIN_READ( pbuf, iSize );
	T_tickets=READ_BYTE();
	return 1;
}

int CSGTCViewport:: MsgFunc_SubModel(const char *pszName,  int iSize, void *pbuf )
{
	BEGIN_READ( pbuf, iSize );
	v_SubModel=READ_BYTE();
	return 1;
}

int CSGTCViewport:: MsgFunc_HasKey(const char *pszName,  int iSize, void *pbuf )
{
	BEGIN_READ( pbuf, iSize );
	int tempo = READ_BYTE();
	if (tempo < 2)
		v_HasKey = tempo;
	else if (tempo == 2)
		CampWarnTime = gEngfuncs.GetClientTime() + 5.0;
	else
		CampWarnTime = 0;

	int ResetVote = READ_BYTE();
	if (ResetVote == 1)
	{
		SolidVoteSet = -1;
		VoteSet = -1;
		VoteCast = 0;
	}
	else if (ResetVote == 2)
	{
		if (SolidVoteSet < 0) // If client data is empty also, ask player to vote
		{
			SolidVoteSet = 5;
			VoteSet = -1;
			VoteCast = 0;
		}
		else // If Client allready has a set vote, give it to server to shut it up
		{
			char mz[256]= "VoteMode";
			sprintf(mz, "%s %d", mz, SolidVoteSet);
			gEngfuncs.pfnClientCmd(mz);
		}
	}
	return 1;
}

int CSGTCViewport:: MsgFunc_Reset(const char *pszName,  int iSize, void *pbuf )
{
	BEGIN_READ( pbuf, iSize );
	int t_Id = READ_SHORT();
	int Personal = READ_BYTE();
/*
	for ( int i = 1; i <= v_nbPortrait; i++ )
		v_portraits[i]->SetVisible( false );
	
	v_nbPortrait = 0;
*/
	if (!Personal)
        ClearPort();
	else
		ClearPortId(t_Id);

	char hz[256]= "customcolor";
    sprintf(hz, "%s %d\n", hz, cust_color->value);
    gEngfuncs.pfnClientCmd(hz);
    
	affa=0;
	VoteCast = 0;
	VoteSet = -1;
    for (int mooa=0;mooa<5;mooa++)
	{
	     PrompterText[mooa]="";
		 PrompterTime[mooa]=0;
		 PrompterFade[mooa]=0;
	}

	sliderA = 29; SlideWaitA = SlideWaitB = 0;
	v_HudInfoMode = 0;
    sliderB = 160;

	gViewPort->m_RadioMenu->setVisible( false );

	return 1;
}

int CSGTCViewport:: MsgFunc_TogglePor(const char *pszName,  int iSize, void *pbuf )
{
	BEGIN_READ( pbuf, iSize );
    
	showportrait->value = !showportrait->value;
	return 1;
}

int CSGTCViewport::MsgFunc_Blip(const char *pszName,  int iSize, void *pbuf )
{
    BEGIN_READ( pbuf, iSize );
    int img = READ_BYTE();
    int xm_cord = READ_COORD();
    int ym_cord = READ_COORD();
    int i = 1;
    bool setup_ok = false;

	if ( img == 50 )
	{
		compass_x = xm_cord;
		compass_y = ym_cord;
		return 1;
	}
	if ( img == 61 )
	{
		compass_x = 0;
		compass_y = 0;
		return 1;
	}

   	while( i <= 255 )
	{
        i++;
        if (code[i] == 0 && !setup_ok)
		{
			code[i] = img;
			x_cord[i] = xm_cord;
			y_cord[i] = ym_cord;
            timestay[i] = 255;
			setup_ok = true;
		}
	}

	return 1;
}

int CSGTCViewport::MsgFunc_SetRndTim(const char *pszName,  int iSize, void *pbuf )
{
	BEGIN_READ( pbuf, iSize );
	v_roundTime = READ_SHORT();
	
	v_roundStart = gEngfuncs.GetClientTime();

	SetTimeState( READ_BYTE() );

	return 1;
}

int CSGTCViewport::MsgFunc_NewRnd(const char *pszName,  int iSize, void *pbuf )
{
	BEGIN_READ( pbuf, iSize );

	v_paralized=0;

	ClearPort();

	for (int i=0; i<=255; i++)
		gEngfuncs.pEfxAPI->R_DecalRemoveAll( i );

	return 1;
}

int CSGTCViewport::MsgFunc_ZatTouch(const char *pszName,  int iSize, void *pbuf )
{
	BEGIN_READ( pbuf, iSize);
	v_paralized=1;
	v_paralizedTime=gEngfuncs.GetClientTime();
	return 1;
}

void CSGTCViewport::DrawPortCell(int portrait, float hp, int team, int classe, int Id, int r, int g, int b, char *name, int special, int xPos, int yPos, int Number, bool FaceOnly)
{
    if (!Id || !portrait || !name)
	{
		gHUD.DrawHudString(xPos, yPos - 16 + 28, xPos + 72, "! ERROR !", 255, 0, 0);
		return;
	}

	m_HudPortrait=getSpriteByPortrait( portrait );
	m_prcspr = &gHUD.GetSpriteRect( m_HudPortrait );

	int t_spritel=gHUD.GetSpriteIndex( "zat_touch" );
	m_rcZatTouched = &gHUD.GetSpriteRect( t_spritel );
	m_ZatTouched = gHUD.GetSprite( t_spritel );

	t_spritel=gHUD.GetSpriteIndex( "drugs" );
	m_rcDrugs = &gHUD.GetSpriteRect( t_spritel );
	m_Drugs = gHUD.GetSprite( t_spritel );

	int rr, gg, bb;
	int rmx=0, gmx=0, bmx=0;

    switch (b)
	{
	   case 0:  rmx = 168; gmx = 211; bmx = 255; break; //normal
	   case 1:  rmx = 255; gmx = 0;   bmx = 0;   break; //red
	   case 2:  rmx = 255; gmx = 130; bmx = 0;   break; //
	   case 3:  rmx = 255; gmx = 255; bmx = 0;   break; //
	   case 4:  rmx = 130; gmx = 255; bmx = 0;   break; //
	   case 5:  rmx = 0;   gmx = 255; bmx = 0;   break; //green
	   case 6:  rmx = 0;   gmx = 255; bmx = 130; break; //
	   case 7:  rmx = 0;   gmx = 255; bmx = 255; break; //
	   case 8:  rmx = 0;   gmx = 130; bmx = 255; break; //
	   case 9:  rmx = 0;   gmx = 0;   bmx = 255; break; //
	   case 10: rmx = 130; gmx = 0;   bmx = 255; break; // 
	   case 11: rmx = 255; gmx = 0;   bmx = 255; break; //
	   case 12: rmx = 255; gmx = 0;   bmx = 130; break; //
	   case 13: rmx = 120; gmx = 175; bmx = 80;  break; //
	   case 14: rmx = 160; gmx = 120; bmx = 130; break; //
	   case 15: rmx = 255; gmx = 255; bmx = 255; break; //white
	   case 16: rmx = 255; gmx = 128; bmx = 255; break; //
	   case 17: rmx = 128; gmx = 128; bmx = 64;  break; //
	   case 18: rmx = 128; gmx = 128; bmx = 128; break; //
	}
    
	if (rmx+gmx+bmx == 0)
	{rmx = 168; gmx = 211; bmx = 255;}

	if (FaceOnly)
	{rmx = 0; gmx = 0; bmx = 0;}
	
	gHUD.DrawHudString(xPos, yPos - 16, xPos + 72, name, rmx, gmx, bmx );

	m_PortSpr = gHUD.GetSprite( m_HudPortrait );
	int a=125;
	
	int setting[10];
	for (int u=0; u <= 10; u++)
		setting[u]=0;

	rr=gg=bb=a;
	int temp = r;
    
	//decode
	/*
	if (temp >= 3072)
	{
        setting[6] = 4;
		temp -= 3072;
	}
	if (temp >= 1536)
	{
        setting[6] = 3;
		temp -= 1536;
	}
	if (temp >= 768)
	{
        setting[6] = 2;
		temp -= 768;
	}
	if (temp >= 384)
	{
        setting[6] = 1;
		temp -= 384;
	}*/
	if (temp >= 192)
	{
        setting[5] = 2;
		temp -= 192;
	}
	if (temp >= 96)
	{
        setting[5] = 1;
		temp -= 96;
	}
    if (temp >= 48)
	{
        setting[4] = 1;
		temp -= 48;
	}
    if (temp >= 24)
	{
        setting[3] = 2;
		temp -= 24;
	}
    if (temp >= 12)
	{
        setting[3] = 1;
		temp -= 12;
	}
    if (temp >= 6)
	{
        setting[2] = 1;
		temp -= 6;
	}
    if (temp >= 3)
	{
        setting[1] = 1;
		temp -= 3;
	}
    if (temp >= 2)
	{
        setting[0] = 1;
		temp -= 2;
	}
	//end decode

	if (hp > 0)
	{
	if (setting[3] == 2)
	{ 
		if (Pit[Number] > 5)
		{rr = 243; gg = 183; bb = 0;}
		else
		{rr = 255; gg = 213; bb = 83;}
		
		Pit[Number]++;

		if (Pit[Number] > 10)
			Pit[Number] = 0;
	}

	if (setting[3] == 1)
	{
		rr = gg = bb = Pit2[Number];
		if (Pit2[Number] > 50)
			Pit2[Number]-=2;
	}
	else
	{
		if (Pit2[Number] < 125)
		{
			rr = gg = bb = Pit2[Number];
			Pit2[Number]+=2;
		}
	}

	if (setting[2])
	{ rr = 120; gg = 120; bb = 50;}
	}

	if (hp < 1)
	{gg=0; bb=0;}

	SPR_Set(m_PortSpr, rr, gg, bb );
	m_prcspr->top = 64;
	m_prcspr->bottom = 64;
	SPR_DrawAdditive( 0, xPos, yPos, m_prcspr);

	if (hp > 0)
	{
		if (setting[0] && m_ZatTouched)
		{
			SPR_Set(m_ZatTouched, 0, 130, 256 );
			SPR_DrawAdditive( 0, xPos, yPos, m_rcZatTouched);
		}
		else if (setting[1] && m_Drugs)
		{
			SPR_Set(m_Drugs, 190, 0, 190 );
			SPR_DrawAdditive( 0, xPos, yPos, m_rcDrugs);
		}
	}
	
	int lr, lg, lb;
	float w = hp /100;
	w=(w>1) ? 1 : w;
	w=(w<0) ? 0 : w;
	
	if (setting[4] || hp < 1)
	{lr=120; lg=0; lb=0;}
	else
	{lr=120; lg=120; lb=120;}

	if (!FaceOnly)
	{
	if (setting[5] == 1)
        FillRGBA(xPos, yPos+64+4-4, 64, 2, 255,255, 0, 255);
    else if (setting[5] == 2)
		FillRGBA(xPos, yPos+64+4-4, 64, 2, 0,130, 50, 255);

	FillRGBA(xPos, yPos+64+4-2, 64, 2, lr,lg, lb, 255);
	FillRGBA(xPos, yPos+64+4+4, 64, 2, lr,lg, lb, 255);

	FillRGBA(xPos, yPos+64+4, 64, 4, 30,30, 30, 255);
	if ( int(w*64)>0 )
		FillRGBA(xPos, yPos+64+4, w*64, 4, 220-(220 * w),220 * w , 0, 255);
	}
/*
	if (setting[6] == 1)
	{
		SPR_Set(m_Star_b, 255, 255, 255);
		SPR_DrawAdditive( 0, xPos, yPos+40, m_rcStar_b);
	}
	else if (setting[6] == 2)
	{
		SPR_Set(m_Star_s, 255, 255, 255);
		SPR_DrawAdditive( 0, xPos, yPos+40, m_rcStar_s);
	}
	else if (setting[6] == 3)
	{
		SPR_Set(m_Star_g, 255, 255, 255);
		SPR_DrawAdditive( 0, xPos, yPos+40, m_rcStar_g);
	}
	else if (setting[6] == 4)
	{
		SPR_Set(m_Star_p, 255, 255, 255);
		SPR_DrawAdditive( 0, xPos, yPos+40, m_rcStar_p);
	}*/
}