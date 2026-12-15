#define MAX_PORTRAIT		10

class CHudPortrait: public CHudBase
{
public:
// fonctions
	CHudPortrait( int Portrait, int x, int y );
	
	virtual int Init( void );
	virtual int VidInit( void );
	virtual int Draw(float fTime);
	virtual void SetVisible( bool valeur );
	virtual int ChangePortrait( int Portrait );

// variables
	// joueurs
	float vie;
	char *nom;
	int classe;
	int team;
	int port;
	// portrait
	int	m_HudPortrait;
	int Xpos;
	int Ypos;
	bool IsVisible;

	// sprite
	HSPRITE m_PortSpr;
	wrect_t	*m_prcspr;
};	

class CHudSGTCPortrait: public CHudBase
{
public:
// fonction
	int Init( void );
	int VidInit( void );
	int Draw( float flTime );
	char *LookupString( const char *msg_name, int *msg_dest = NULL );
	virtual void AddPortrait( char *Nom, int Portrait, float vie, int team, int classe );
	virtual void UpdateMyPortrait( int Portrait, float vie );
	//virtual void RemovePortrait( int Portrait );

// messages
	int MsgFunc_AddPortrait(const char *pszName,  int iSize, void *pbuf );
	//int MsgFunc_RemPortrait(const char *pszName,  int iSize, void *pbuf );
	int MsgFunc_Reset(const char *pszName,  int iSize, void *pbuf );
	int MsgFunc_AboutMe(const char *pszName,  int iSize, void *pbuf );
	int MsgFunc_TogglePor(const char *pszName,  int iSize, void *pbuf );
	

// variables
	char *monnom;
	int mateam;
	int monnumport;
	float mavie;

	CHudPortrait *Portraits[ MAX_PORTRAIT ];
	char PortNom[MAX_PORTRAIT][128];
	int nbPortrait;
	int nbPortInit;
	bool portIsVisible;

	HSPRITE m_LeftBack;
	wrect_t *m_rcLeftBack;
	
	HSPRITE m_LeftFront;
	wrect_t *m_rcLeftFront;
	
	HSPRITE m_Naquada;
	wrect_t *m_rcNaquada;
	
	HSPRITE m_PortraitLeft;
	wrect_t *m_rcPortraitLeft;
	
	HSPRITE m_PortraitRight;
	wrect_t *m_rcPortraitRight;
	
	HSPRITE m_PortraitMiddle;
	wrect_t *m_rcPortraitMiddle;
	
	HSPRITE m_RightBack;
	wrect_t *m_rcRightBack;
	
	HSPRITE m_RightFront;
	wrect_t *m_rcRightFront;

	int	m_HudPortrait;	// sprite
	HSPRITE m_PortSpr;
	wrect_t	*m_prcspr;

	virtual void SetVisible( int valeur );
	
	int MsgFunc_SetRndTim(const char *pszName,  int iSize, void *pbuf );
	int MsgFunc_NewRnd(const char *pszName,  int iSize, void *pbuf );

	float debut;
	float duree;
	int IsVisible;
};	
