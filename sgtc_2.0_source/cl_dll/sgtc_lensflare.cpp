#include "hud.h"
#include "cl_util.h"
#include "triangleapi.h"

#include "pmtrace.h"
#include "pm_defs.h"

Vector g_lensCamOrigin; 
Vector g_lensCamAngles; 

CLensFlare::CLensFlare()
{
	initialise = false;
	nbRings=0;
}

CLensFlare::~CLensFlare( )
{
	initialise = false;
}

void CLensFlare::Initialise( )
{
	//gEngfuncs.Con_Printf("initialisation\n");

	for (int i=0; i<nbRings; i++)
	{
		mSprite[i] = (struct model_s *)gEngfuncs.GetSpritePointer( v_sprite[i] );
		//gEngfuncs.Con_Printf("%s\n", mSprite[i]?"devrait marcher":"marche pas");
		//gEngfuncs.Con_Printf("sprite %d\n", v_sprite[i]);
	}
	
	initialise = true;
}

void CLensFlare::Draw_LensFlare()
{
    if( !initialise )  
    {  
		Initialise();  
    }
	Update();
}

void CLensFlare::Update()
{
	if (!initialise)
		return;

	Draw();
}

void CLensFlare::AddRing( vec_t taille[2], float facteur, float depart, char *sprite )
{
	v_rings[nbRings].taille[0]=taille[0];
	v_rings[nbRings].taille[1]=taille[1];
	v_rings[nbRings].facteur=facteur;
	v_rings[nbRings].depart=depart;

	char *t_msg_text = (char*)sprite;

	t_msg_text = strcpy(v_nameListe[nbRings] , t_msg_text );
	//gEngfuncs.Con_Printf( "sprite recu %s\n", v_nameListe[nbRings] );

	v_sprite[nbRings] = SPR_Load( v_nameListe[nbRings] );
	
	//gEngfuncs.Con_Printf("sprite :  %s\n", v_nameListe[nbRings] );

	//gEngfuncs.Con_Printf( "sprite (%d) n%d\n", v_sprite[nbRings], nbRings );
	//gEngfuncs.Con_Printf( "taille %f,%f\n", taille[0], taille[1] );
	//gEngfuncs.Con_Printf( "facteur, depart %f,%f\n", facteur, depart );
	//gEngfuncs.Con_Printf( "couleur %f,%f,%f,%f\n", couleur[0], couleur[1], couleur[2], couleur[3] );
//	strcpy(v_rings[nbRings].sprite, sprite);
	nbRings++;
	Initialise();
}

int CLensFlare::Draw( )
{
	vec3_t v_forward, v_right, v_up, point;
	v_plrAngle = g_lensCamAngles;
	v_plrOrigin = g_lensCamOrigin;

	vec3_t v_directeur = v_plrOrigin - v_origin;

	pmtrace_t tr; 
    tr = *(gEngfuncs.PM_TraceLine( v_origin,Vector(0,0,32)+ v_plrOrigin-v_directeur.Normalize()*32, PM_TRACELINE_PHYSENTSONLY, /*PM_STUDIO_BOX | PM_GLASS_IGNORE*//*PM_WORLD_ONLY*/0, -1 )); 

	if (tr.fraction != 1.0 )// && tr.ent != 0)
		return 0;

	//gEngfuncs.Con_Printf("tr.endpos %f, %f, %f\n",tr.endpos.x, tr.endpos.y, tr.endpos.z );
	//gEngfuncs.Con_Printf("tr.fraction %f", tr.fraction );

	AngleVectors(v_plrAngle, v_forward, v_right, v_up );

	float w=DotProduct( v_directeur.Normalize(), v_forward );
	if (w<0)
		w=-w;
	w=0.98*w;
	
	/*float time=gEngfuncs.GetClientTime();
	float stime=time-6.0*int(int(time)/6);
	if (stime>3.0)
		stime=6.0-stime;

	/****************
		// Initialisation de la TriAPI
	
		gEngfuncs.pTriAPI->SpriteTexture( mSprite[0], 0 );
		gEngfuncs.pTriAPI->RenderMode( kRenderTransAdd );
		gEngfuncs.pTriAPI->CullFace( TRI_NONE );
		gEngfuncs.pTriAPI->Begin( TRI_QUADS );

		// Procedure d'affichage
		gEngfuncs.pTriAPI->Color4f( 1.0, 1.0, 1.0, 1.0 );
	    
		gEngfuncs.pTriAPI->Brightness( 1 );
	
		gEngfuncs.pTriAPI->TexCoord2f( 0, 0 );
		point = v_plrOrigin+v_right*16+v_up*16+v_forward*10;
		
		gEngfuncs.pTriAPI->Vertex3fv( point );

		gEngfuncs.pTriAPI->TexCoord2f( 0, 1 );
		point = v_plrOrigin+v_right*16-v_up*16+v_forward*10;
		gEngfuncs.pTriAPI->Vertex3fv( point );

		gEngfuncs.pTriAPI->TexCoord2f( 1, 1 );
		point = v_plrOrigin+v_right*16-v_up*16+v_forward*cos(stime/3.0*3.14/2.0)*16+v_right*(-sin(stime/3.0*3.14/2.0))*16+v_forward*10;
		gEngfuncs.pTriAPI->Vertex3fv( point );

		gEngfuncs.pTriAPI->TexCoord2f( 1, 0 );
		point = v_plrOrigin+v_right*16+v_up*16+v_forward*cos(stime/3.0*3.14/2.0)*16+v_right*(-sin(stime/3.0*3.14/2.0))*16+v_forward*10;
		gEngfuncs.pTriAPI->Vertex3fv( point );
	
		// Procedure d'achevement de l'affichage
		gEngfuncs.pTriAPI->End();
	***************/




	//gEngfuncs.Con_Printf("origin %f, %f, %f\n",v_origin.x, v_origin.y, v_origin.z );
	//gEngfuncs.Con_Printf("plrorigin %f, %f, %f\n",v_plrOrigin.x, v_plrOrigin.y, v_plrOrigin.z );
	for (int i=0; i<nbRings; i++)
	{
//	gEngfuncs.Con_Printf("%s\n", mSprite[i]?"devrait marcher":"marche pas");
	//	gEngfuncs.Con_Printf("dessin %d\n",i);

		// Initialisation de la TriAPI
		float wp=((w*v_rings[i].facteur)+v_rings[i].depart);
	//	gEngfuncs.Con_Printf("i:%d wp:%f\n", i, wp);
	//	gEngfuncs.Con_Printf("wp : %f\n", wp );
	
		gEngfuncs.pTriAPI->SpriteTexture( mSprite[i], 0 );
		gEngfuncs.pTriAPI->RenderMode( kRenderTransAdd );
		gEngfuncs.pTriAPI->CullFace( TRI_NONE );
		gEngfuncs.pTriAPI->Begin( TRI_QUADS );

		// Procedure d'affichage
		gEngfuncs.pTriAPI->Color4f( couleur[0], couleur[1], couleur[2], couleur[3] );
	    
		gEngfuncs.pTriAPI->Brightness( 1 );
	
		gEngfuncs.pTriAPI->TexCoord2f( 0, 0 );
		point = v_origin+v_directeur*(wp)-v_right*((v_rings[i].taille[0])/2.0)-v_up*((v_rings[i].taille[0])/2.0);
		
	//	gEngfuncs.Con_Printf("point %f, %f, %f\n",point.x, point.y, point.z );
			

		gEngfuncs.pTriAPI->Vertex3fv( point );

		gEngfuncs.pTriAPI->TexCoord2f( 0, 1 );
		point = point + v_right * (v_rings[i].taille[0]);
		gEngfuncs.pTriAPI->Vertex3fv( point );

		gEngfuncs.pTriAPI->TexCoord2f( 1, 1 );
		point = point + v_up * (v_rings[i].taille[1]);
		gEngfuncs.pTriAPI->Vertex3fv( point );

		gEngfuncs.pTriAPI->TexCoord2f( 1, 0 );
		point = point - v_right * (v_rings[i].taille[0]);
		gEngfuncs.pTriAPI->Vertex3fv( point );
	
		// Procedure d'achevement de l'affichage
		gEngfuncs.pTriAPI->End();
	}

	// Procedure de restauration
	gEngfuncs.pTriAPI->RenderMode( kRenderNormal );
	
	return 1;
}