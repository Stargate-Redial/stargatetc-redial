#include "STDIO.H"
#include "STDLIB.H"
#include "MATH.H"


#include "hud.h"
#include "cl_util.h"
#include "parsemsg.h"
#include <string.h>
#include "r_efx.h"


#include "vgui_TeamFortressViewport.h"

DECLARE_MESSAGE(m_HudEnv, ClearEnv)
DECLARE_MESSAGE(m_HudEnv, EnvFull)
DECLARE_MESSAGE(m_HudEnv, EnvRain)
DECLARE_MESSAGE(m_HudEnv, EnvFount)
DECLARE_MESSAGE(m_HudEnv, NewLens)
DECLARE_MESSAGE(m_HudEnv, AddRing)
DECLARE_MESSAGE(m_HudEnv, ChgPartSt)

int CHudEnv::Init( void )
{
	HOOK_MESSAGE(ClearEnv);
	HOOK_MESSAGE(EnvFull);
	HOOK_MESSAGE(EnvRain);
	HOOK_MESSAGE(EnvFount);
	HOOK_MESSAGE(NewLens);
	HOOK_MESSAGE(AddRing);
	HOOK_MESSAGE(ChgPartSt);

	m_iFlags |= HUD_ACTIVE;
	gHUD.AddHudElem(this);
	nbEnv=0;
	nbLensFlare=0;
	return 1;
}

int CHudEnv::VidInit( void )
{
	for (int i=0; i<nbEnv; i++)
	{
		gEnv[i]->SupprimerTout();
		gEnv[i]=NULL;
	}
	nbEnv=0;
	
//	gLens[nbLensFlare]=new CLensFlare;
//	nbLensFlare++;

	return 1;
}

void CHudEnv::DrawEnv()
{
//	gEngfuncs.Con_Printf("nbEnv: %d\n", nbEnv);
	for (int i=0; i<nbEnv; i++)
	{
		gEnv[i]->Draw_Particles();
	}
	for (i=0; i<nbLensFlare; i++)
	{
		gLens[i]->Draw_LensFlare();
	}

}

int CHudEnv::MsgFunc_ClearEnv(const char *pszName,  int iSize, void *pbuf )
{
	BEGIN_READ( pbuf, iSize );

	return 1;
}

int CHudEnv::MsgFunc_EnvFull(const char *pszName,  int iSize, void *pbuf )
{
	BEGIN_READ( pbuf, iSize );
	gEnv[nbEnv]=new CParticuleSysteme;
	gEnv[nbEnv]->depart.x=READ_COORD();
	gEnv[nbEnv]->depart.y=READ_COORD();
	gEnv[nbEnv]->depart.z=READ_COORD();
	gEnv[nbEnv]->arrivee.x=READ_COORD();
	gEnv[nbEnv]->arrivee.y=READ_COORD();
	gEnv[nbEnv]->arrivee.z=READ_COORD();
	gEnv[nbEnv]->acceleration.x=READ_COORD();
	gEnv[nbEnv]->acceleration.y=READ_COORD();
	gEnv[nbEnv]->acceleration.z=READ_COORD();
	gEnv[nbEnv]->v0.x=READ_COORD();
	gEnv[nbEnv]->v0.y=READ_COORD();
	gEnv[nbEnv]->v0.z=READ_COORD();
	gEnv[nbEnv]->ecart.x=READ_COORD();
	gEnv[nbEnv]->ecart.y=READ_COORD();
	gEnv[nbEnv]->ecart.z=READ_COORD();
/*	gEnv[nbEnv]->couleur[0]=READ_COORD();
	gEnv[nbEnv]->couleur[1]=READ_COORD();
	gEnv[nbEnv]->couleur[2]=READ_COORD();
	gEnv[nbEnv]->couleur[3]=READ_COORD();*/

	gEnv[nbEnv]->couleur[0]=float(READ_BYTE())/255.0;
	gEnv[nbEnv]->couleur[1]=float(READ_BYTE())/255.0;
	gEnv[nbEnv]->couleur[2]=float(READ_BYTE())/255.0;
	gEnv[nbEnv]->couleur[3]=float(READ_BYTE())/255.0;

	gEnv[nbEnv]->taille[0]=READ_COORD();
	gEnv[nbEnv]->taille[1]=READ_COORD();
	gEnv[nbEnv]->tempsVie=READ_COORD();
	gEnv[nbEnv]->bounce=READ_COORD();
	gEnv[nbEnv]->sprId=READ_BYTE();
	gEnv[nbEnv]->type=READ_BYTE();
	gEnv[nbEnv]->nombre=READ_SHORT();
	gEnv[nbEnv]->v_id=READ_BYTE();
	gEnv[nbEnv]->typeEnv=ENV_BOITE;
	nbEnv++;
	return 1;
}

int CHudEnv::MsgFunc_ChgPartSt(const char *pszName,  int iSize, void *pbuf )
{
	BEGIN_READ( pbuf, iSize );
	int id=READ_BYTE();
	int state=READ_BYTE();
	for (int i=0; i<nbEnv; i++)
	{
		//gEngfuncs.Con_Printf("message received: %d\n", id);
		if (gEnv[i])
		{
		//	gEngfuncs.Con_Printf("existe: %d\n", id);
			if (gEnv[i]->v_id == id )
				gEnv[i]->v_state = state;
			//gengfuncs.Con_Printf("id%d, state: %d \n", gEnv[i]->v_id, gEnv[i]->v_state);
		}
		
	}

	return 1;
}


int CHudEnv::MsgFunc_EnvRain(const char *pszName,  int iSize, void *pbuf )
{
	BEGIN_READ( pbuf, iSize );
	gEnv[nbEnv]=new CParticuleSysteme;
	gEnv[nbEnv]->depart.x=READ_COORD();
	gEnv[nbEnv]->depart.y=READ_COORD();
	gEnv[nbEnv]->depart.z=READ_COORD();
	gEnv[nbEnv]->arrivee.x=READ_COORD();
	gEnv[nbEnv]->arrivee.y=READ_COORD();
	gEnv[nbEnv]->arrivee.z=READ_COORD();
	gEnv[nbEnv]->sprId=READ_BYTE();
	gEnv[nbEnv]->nombre=READ_SHORT();
	gEnv[nbEnv]->typeEnv=ENV_BOITE;

	nbEnv++;
	return 1;
}

int CHudEnv::MsgFunc_EnvFount(const char *pszName,  int iSize, void *pbuf )
{
	BEGIN_READ( pbuf, iSize );
	gEnv[nbEnv]=new CParticuleSysteme;
	gEnv[nbEnv]->origin.x=READ_COORD();
	gEnv[nbEnv]->origin.y=READ_COORD();
	gEnv[nbEnv]->origin.z=READ_COORD();
	gEnv[nbEnv]->minRadius=READ_COORD();
	gEnv[nbEnv]->maxRadius=READ_COORD();
	gEnv[nbEnv]->directeur.x=READ_COORD();
	gEnv[nbEnv]->directeur.y=READ_COORD();
	gEnv[nbEnv]->directeur.z=READ_COORD();
	gEnv[nbEnv]->minAngle=READ_COORD();
	gEnv[nbEnv]->maxAngle=READ_COORD();
	gEnv[nbEnv]->minVelocity=READ_COORD();
	gEnv[nbEnv]->maxVelocity=READ_COORD();	
	gEnv[nbEnv]->acceleration.x=READ_COORD();
	gEnv[nbEnv]->acceleration.y=READ_COORD();
	gEnv[nbEnv]->acceleration.z=READ_COORD();
	gEnv[nbEnv]->couleur[0]=float(READ_BYTE())/255.0;
	gEnv[nbEnv]->couleur[1]=float(READ_BYTE())/255.0;
	gEnv[nbEnv]->couleur[2]=float(READ_BYTE())/255.0;
	gEnv[nbEnv]->couleur[3]=float(READ_BYTE())/255.0;
	gEnv[nbEnv]->taille[0]=READ_BYTE();
	gEnv[nbEnv]->taille[1]=READ_BYTE();
	gEnv[nbEnv]->tempsVie=READ_COORD();
	gEnv[nbEnv]->bounce=READ_COORD();
	gEnv[nbEnv]->sprId=READ_BYTE();
	gEnv[nbEnv]->type=READ_BYTE();
	gEnv[nbEnv]->nombre=READ_SHORT();
	gEnv[nbEnv]->v_id=READ_BYTE();
//	gEngfuncs.Con_Printf( "id recu : %d \n", gEnv[nbEnv]->v_id);
	gEnv[nbEnv]->typeEnv=ENV_FOUNTAIN;
	
	//gEnv[nbEnv]->intervalle=2.5;
	/*gEnv[nbEnv]->couleur[0]=.867;
	gEnv[nbEnv]->couleur[1]=.486;
	gEnv[nbEnv]->couleur[2]=.109;
	gEnv[nbEnv]->couleur[3]=0.5;
	gEnv[nbEnv]->delta_couleur[0]=-.0225*3.0;
	gEnv[nbEnv]->delta_couleur[1]=0.0;
	gEnv[nbEnv]->delta_couleur[2]=.0225*3.0;
	gEnv[nbEnv]->delta_couleur[3]=0.0;
	gEnv[nbEnv]->taille[0]=1.0;
	gEnv[nbEnv]->taille[1]=1.0;*/
	nbEnv++;
	return 1;

}

int CHudEnv::MsgFunc_NewLens(const char *pszName,  int iSize, void *pbuf )
{
	//gEngfuncs.Con_Printf( "New lens message \n" );
	BEGIN_READ( pbuf, iSize );
	gLens[nbLensFlare]=new CLensFlare;
	gLens[nbLensFlare]->v_origin.x=READ_COORD();
	gLens[nbLensFlare]->v_origin.y=READ_COORD();
	gLens[nbLensFlare]->v_origin.z=READ_COORD();
	gLens[nbLensFlare]->couleur[0]=float(READ_BYTE())/255.0;
	gLens[nbLensFlare]->couleur[1]=float(READ_BYTE())/255.0;
	gLens[nbLensFlare]->couleur[2]=float(READ_BYTE())/255.0;
	gLens[nbLensFlare]->couleur[3]=float(READ_BYTE())/255.0;

	nbLensFlare++;
	return 1;
}

int CHudEnv::MsgFunc_AddRing(const char *pszName,  int iSize, void *pbuf )
{
	//gEngfuncs.Con_Printf( "Add ring message \n" );
	vec_t t_taille[2];

	BEGIN_READ( pbuf, iSize );
	t_taille[0]=READ_COORD();
	t_taille[1]=READ_COORD();
	float facteur=READ_COORD();
	float depart=READ_COORD();
	char *p_nom=READ_STRING();
	char *t_msg_text = (char*)p_nom;

	t_msg_text = strcpy(temp , t_msg_text );
	//gEngfuncs.Con_Printf( "sprite recu %s\n", t_msg_text );
	gLens[nbLensFlare-1]->AddRing( t_taille, facteur, depart, t_msg_text );

	return 1;
}
