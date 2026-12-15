class CHudRoundTime: public CHudBase
{
public:
	virtual int Init( void );
	virtual int VidInit( void );
	virtual int Draw(float fTime);
	virtual void SetVisible( int valeur );
	
	int MsgFunc_SetRndTim(const char *pszName,  int iSize, void *pbuf );
	int MsgFunc_NewRnd(const char *pszName,  int iSize, void *pbuf );

	float debut;
	float duree;
	int IsVisible;

};