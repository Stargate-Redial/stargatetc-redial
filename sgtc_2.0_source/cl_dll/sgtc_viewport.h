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
#define PORTRAIT_UNAS		11

#define MAX_PORTRAIT		10

using namespace vgui;

#pragma once
/*#include<VGUI_MouseCode.h>
#include<VGUI_Panel.h>
#include<VGUI_Frame.h>
#include<VGUI_TextPanel.h>
#include<VGUI_Label.h>
#include<VGUI_Button.h>
#include<VGUI_ActionSignal.h>
#include<VGUI_InputSignal.h>
#include<VGUI_Scheme.h>
#include<VGUI_Image.h>
#include<VGUI_FileInputStream.h>
#include<VGUI_BitmapTGA.h>
#include<VGUI_DesktopIcon.h>
#include<VGUI_App.h>
#include<VGUI_MiniApp.h>
#include<VGUI_LineBorder.h>
#include<VGUI_String.h>
#include<VGUI_ScrollPanel.h>
#include<VGUI_ScrollBar.h>
#include<VGUI_Slider.h>*/

//#include "vgui_TeamFortressViewport.h"

/*class CSGTCRadioMenu : public CMenuPanel
{
public:
	CommandButton		*m_pRadioButton[3][10];
	int					x_radio;
	int					y_radio;
public:
	CSGTCRadioMenu(int iTrans, int iRemoveMe, int x,int y,int wide,int tall);
	virtual bool SlotInput( int iSlot );
	virtual void Open( void );
	virtual void Update( void );

	virtual void Initialize( void );
};*/

#define	PF_NORMAL			0
#define	PF_HIGHLIGHTED		1
#define PF_FLASHED			2
#define PF_PARALIZED		4

class CSGTCViewport: public CHudBase//, public vgui::CDefaultInputSignal, public Panel
{
/*private:
	class HitTestPanel : public Panel
	{
	public:
		virtual void	internalMousePressed(MouseCode code);
	};*/

public:
//	CSGTCViewport::HitTestPanel		m_HitTestPanel;
	int Init( void );
	int VidInit( void );
	int Draw( float flTime );

    void ClearPort( void );
    void PortRuleCheck( void );
    void ClearPortId( int Id );
    void PortInput(	int portrait, float hp, int team, int classe, int Id, int r, int g, int b, char *name, int special);

	void DrawPortCell( int portrait, float hp, int team, int classe, int Id, int r, int g, int b, char *name, int special, int xPos, int yPos, int Number, bool FaceOnly );

	char *LookupString( const char *msg_name, int *msg_dest = NULL );
//	virtual void AddPortrait( char *p_nom, int p_portrait, float p_vie, int p_team, int p_classe, int p_Id, int p_r, int p_g, int p_b, int p_special );
//	virtual void UpdateMyPortrait( int p_portrait, float p_vie, int p_r, int p_g, int p_b, int p_special );
	virtual void SetTimeState( int p_valeur );
	virtual void UpdateMyAmmo( int p_count, int p_clip/*, HSPRITE p_SgtcAmmo*/ );
	virtual void UpdateWeaponSprite( HSPRITE p_SgtcWeapon );

	virtual void mousePressed(MouseCode code,Panel* panel);
	virtual void cursorMoved(int x, int y, Panel *panel);
	virtual void ShowMouse( void );
	virtual void HideMouse( void );

	virtual void ShowRadioVGUI( void );
//	virtual void UpdateRadioVGUIData( int p_portrait, char *p_nom );

	int MsgFunc_AddPortrait(const char *pszName,  int iSize, void *pbuf );
	int MsgFunc_Reset(const char *pszName,  int iSize, void *pbuf );
	int MsgFunc_AboutMe(const char *pszName,  int iSize, void *pbuf );
	int MsgFunc_TogglePor(const char *pszName,  int iSize, void *pbuf );
	int MsgFunc_SetRndTim(const char *pszName,  int iSize, void *pbuf );
	int MsgFunc_NewRnd(const char *pszName,  int iSize, void *pbuf );
	int MsgFunc_ZatTouch(const char *pszName,  int iSize, void *pbuf );
	int MsgFunc_Radio(const char *pszName,  int iSize, void *pbuf );
	int MsgFunc_Armor(const char *pszName,  int iSize, void *pbuf );
	int MsgFunc_Stamina(const char *pszName,  int iSize, void *pbuf );
	int MsgFunc_SubModel(const char *pszName,  int iSize, void *pbuf );
	int MsgFunc_HasKey(const char *pszName,  int iSize, void *pbuf );
	int MsgFunc_HudInfoMode(const char *pszName,  int iSize, void *pbuf );
	int MsgFunc_TicketMode(const char *pszName,  int iSize, void *pbuf );
	int MsgFunc_Gtickets(const char *pszName,  int iSize, void *pbuf );
	int MsgFunc_Ttickets(const char *pszName,  int iSize, void *pbuf );
	int MsgFunc_Nvis(const char *pszName,  int iSize, void *pbuf );
	int MsgFunc_Progress(const char *pszName,  int iSize, void *pbuf );
	int MsgFunc_Blip(const char *pszName,  int iSize, void *pbuf );
public:
//	CSGTCRadioMenu	*m_RadioMenu;

	bool m_cursorVisible;
	bool m_radioVGUIVisible;
	int m_mouseIsOver;
	char *v_monNom;
	int v_maTeam;
	int v_monPortrait;
	float v_maVie;
	float v_monArmure, CampWarnTime;
	//float v_Stamina;
	int v_HasKey;
	int v_progressbar;
	int	v_monHudPortrait;
	int v_Id;
	int v_r, v_g, v_b;
	int v_special;
	int v_HudInfoMode;
	bool b_ticketmode;
	int G_tickets, T_tickets;

	//corrected new portrait vars

	int Pp_portrait[32];
	float Pp_hp[32];
	int Pp_team[32];
	int Pp_class[32];
	int Pp_Id[32];
	int Pp_r[32];
	int Pp_g[32];
	int Pp_b[32];
	char *Pp_name[32];
    int Pp_special[32];

	int code[255];
	int x_cord[255];
	int y_cord[255];
	int timestay[255];
	int sliderA, SlideWaitA;
	int sliderB, SlideWaitB;
	int x_Id;
	int Pit[33];
	int Pit2[33];
	int ajz;

	int predict_progress;
	float predict_time;
	int lasthud, realteam;
	bool b_Nvis, Fldir;

	int affa;
	int max_ammo;
	int nvismode;

    int vv_Pit, vv_Pit2;
    int compass_x, compass_y;

	char *PrompterText[5];
	float PrompterTime[5];
	int   PrompterFade[5];

	HSPRITE v_monPortSpr;
	wrect_t	*v_monprcspr;
	/*HSPRITE m_HealthFull;
	wrect_t	*m_rcHealthFull;
	HSPRITE m_HealthEmpty;
	wrect_t	*m_rcHealthEmpty;*/

	float v_roundStart;
	float v_roundTime;
	int v_timeState;

	int v_paralized;
	float v_paralizedTime;

	HSPRITE m_ZatTouched;
	wrect_t *m_rcZatTouched;

	int	v_ammocount;
	int v_ammoclip;
	HSPRITE v_SgtcAmmo;
	wrect_t *v_rcSgtcAmmo;
	HSPRITE v_SgtcWeapon;
	wrect_t *v_rcSgtcWeapon;

	HSPRITE m_SgtcRadar;
	wrect_t *m_rcSgtcRadar;

	HSPRITE m_Pbar;
	wrect_t *m_rcPbar;

	HSPRITE m_Pbare;
	wrect_t *m_rcPbare;

	HSPRITE m_BuzzBar;
	wrect_t *m_rcBuzzBar;

	HSPRITE m_Needle;
	wrect_t *m_rcNeedle;

	HSPRITE m_BigNeedle;
	wrect_t *m_rcBigNeedle;

	HSPRITE m_Blip;
	wrect_t *m_rcBlip;

	HSPRITE m_Tdisp;
	wrect_t *m_rcTdisp;

	HSPRITE m_Slider;
	wrect_t *m_rcSlider;

	HSPRITE m_HudTop;
	wrect_t *m_rcHudTop;

	HSPRITE m_HudLine;
	wrect_t *m_rcHudLine;

	int	m_HudPortrait;
	HSPRITE m_PortSpr;
	wrect_t	*m_prcspr;

	HSPRITE m_Drugs;
	wrect_t	*m_rcDrugs;

//	CPortrait *v_portraits[ MAX_PORTRAIT ];
	char v_nameListe[MAX_PORTRAIT][128];
	
	int v_nbPortrait;
	bool v_portIsVisible;

	HSPRITE m_HudLeft;
	wrect_t *m_rcHudLeft;
	
	HSPRITE m_HudRight;
	wrect_t *m_rcHudRight;

	HSPRITE m_Star_b;
	wrect_t *m_rcStar_b;
	HSPRITE m_Star_s;
	wrect_t *m_rcStar_s;
	HSPRITE m_Star_g;
	wrect_t *m_rcStar_g;
	HSPRITE m_Star_p;
	wrect_t *m_rcStar_p;
	/*HSPRITE m_Naquada;
	wrect_t *m_rcNaquada;
	*/
	HSPRITE m_PortraitLeft;
	wrect_t *m_rcPortraitLeft;

	HSPRITE m_Tdock;
	wrect_t *m_rcTdock;

	HSPRITE m_PortraitRight;
	wrect_t *m_rcPortraitRight;
	
	HSPRITE m_PortraitMiddle;
	wrect_t *m_rcPortraitMiddle;
/*
	HSPRITE m_HudEmpty;
	wrect_t *m_rcHudEmpty;
*/
	HSPRITE m_HudArmorBar;
	wrect_t *m_rcHudArmorBar;

	HSPRITE m_HudLifeBar;
	wrect_t *m_rcHudLifeBar;

	HSPRITE m_HudStamnBar;
	wrect_t *m_rcHudStamnBar;

	HSPRITE m_HudKey;
	wrect_t *m_rcHudKey;

	HSPRITE m_HudInfoMode;
	wrect_t *m_rcHudInfoMode;
};
