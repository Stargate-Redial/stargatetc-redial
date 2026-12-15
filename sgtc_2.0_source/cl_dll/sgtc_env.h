#include "sgtc_particule.h"
#include "sgtc_lensflare.h"

#define	MAX_ENV			32
#define	MAX_LENS		32

class CHudEnv: public CHudBase
{
public:
	virtual int Init( void );
	virtual int VidInit( void );
	
	void DrawEnv( void );
	int MsgFunc_ClearEnv(const char *pszName,  int iSize, void *pbuf );
	int MsgFunc_EnvFull(const char *pszName,  int iSize, void *pbuf );
	int MsgFunc_EnvRain(const char *pszName,  int iSize, void *pbuf );
	int MsgFunc_EnvFount(const char *pszName,  int iSize, void *pbuf );
	int MsgFunc_NewLens(const char *pszName,  int iSize, void *pbuf );
	int MsgFunc_AddRing(const char *pszName,  int iSize, void *pbuf );
	int MsgFunc_ChgPartSt(const char *pszName,  int iSize, void *pbuf );

	int nbEnv;
	int nbLensFlare;
	CParticuleSysteme		*gEnv[MAX_ENV];
	CLensFlare				*gLens[MAX_LENS];
	char temp[128];
};
