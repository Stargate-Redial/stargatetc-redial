#include "hud.h"
#include "cl_util.h"
#include "sgtc_particule.h"
#include "triangleapi.h"

Vector g_camAngles; 
Vector g_camOrigin;

CParticuleSysteme::CParticuleSysteme( )
{
	nbParticule = 0;
	initialise = false;
	intervalle = 0.0;
	v_state=0;
	delta_couleur[0]=0;
	delta_couleur[1]=0;
	delta_couleur[2]=0;
	delta_couleur[3]=0;
}

CParticuleSysteme::~CParticuleSysteme( )
{
	if ( int particule=SupprimerTout() )
		gEngfuncs.Con_Printf("particule restante: %d\n", particule);
}

void CParticuleSysteme::Initialise( )
{
	if (initialise)
		SupprimerTout( );

	sprite[DEFAULT_SPRITE] = SPR_Load( "sprites/rain.spr" );
	sprite[RAIN_SPRITE] = SPR_Load( "sprites/rain.spr" );
	sprite[SNOW_SPRITE] = SPR_Load( "sprites/snow.spr" );

	for (int i=0; i<NB_SPRITE; i++)
		mSprite[i] = (struct model_s *)gEngfuncs.GetSpritePointer( sprite[i] );
	
	nbParticule = 0;
	initialise = true;
	derniereParticule=new particule;
	derniereParticule->suivante=NULL;

	v_angles = Vector(0,0,0);
	v_origin = Vector(0,0,0);
	v_center = (depart + arrivee)/2;
	savedparticule=0.0;

}
int CParticuleSysteme::SupprimerTout( )
{
	particule *p=derniereParticule;
	while (p)
	{
		derniereParticule=p->suivante;
		delete p;
		p=derniereParticule;
		nbParticule--;
	}
	return nbParticule;
}

bool CParticuleSysteme::SupprimerMort( )
{
	particule *p=derniereParticule;
	particule *dernierMaillon=new particule;
	particule *temp;
	bool premierMaillonTrouve=false;
	int i=0;
	while (p)
	{
		i++;
		int contents = gEngfuncs.PM_PointContents( p->origin, NULL );
		if ( ( ( ( (p->apparition + p->tempsVie) <= derniereFrame ) && p->tempsVie ) || (contents != CONTENTS_EMPTY) ) && i!=1)
		{
			temp=p->suivante;
			delete p;
			p=temp;
			nbParticule--;
		}
		else
		{
			dernierMaillon->suivante=p;
			dernierMaillon=p;
			temp=p->suivante;
			p=temp;
			premierMaillonTrouve=true;
		}
	}

	dernierMaillon->suivante=NULL;
	return premierMaillonTrouve;
}

void CParticuleSysteme::Ajouter( particule *p )
{
	p->suivante=derniereParticule;
	derniereParticule = p;
	nbParticule++;
	derniereParticule->position=nbParticule;
}

void CParticuleSysteme::CreerBoiteParticule( vec3_t depart, vec3_t arrivee, 
	vec3_t v0, vec3_t randomEcart, vec_t taille[2], vec_t color[4], float tempsVie,
	vec3_t acceleration, float bounce, int sprite, int type, int nombre )
{
//	char sz[1024];
//	sprintf(sz, "boiteparticule: %d\n %f,%f,%f %f,%f,%f sprite %d type %d\n", nombre,
//		depart.x, depart.y, depart.z, arrivee.x, arrivee.y, arrivee.z, sprite, type);
//	gEngfuncs.Con_Printf( sz );
//	gEngfuncs.Con_Printf( "couleur %f, %f, %f, %f",color[0],color[1], color[2], color[3] );
	particule *p;
	for (int i=0; i<nombre; i++)
	{
		p=new particule;
		p->origin.x=gEngfuncs.pfnRandomFloat(depart.x, arrivee.x);
		p->origin.y=gEngfuncs.pfnRandomFloat(depart.y, arrivee.y);
		p->origin.z=gEngfuncs.pfnRandomFloat(depart.z, arrivee.z);

		p->velocity.x=v0.x+gEngfuncs.pfnRandomFloat(-randomEcart.x, randomEcart.x);
		p->velocity.y=v0.y+gEngfuncs.pfnRandomFloat(-randomEcart.y, randomEcart.y);
		p->velocity.z=v0.z+gEngfuncs.pfnRandomFloat(-randomEcart.z, randomEcart.z);

		p->color[0] = color[0];
		p->color[1] = color[1];
		p->color[2] = color[2];
		p->color[3] = color[3];

		p->taille[0]=taille[0];
		p->taille[1]=taille[1];

		p->apparition=derniereFrame;
		p->tempsVie=tempsVie;

		p->acceleration=acceleration;
		p->bounce=bounce;

		p->sprite=sprite;
		p->type=type;
		Ajouter( p );
	}
	derniereFrame=gEngfuncs.GetClientTime();
}

void CParticuleSysteme::CreerFontaine( vec3_t origin, float minRadius, float maxRadius,
	vec3_t directeur, float minAngle, float maxAngle, int nombre, float minVelocity,
	float maxVelocity, vec3_t acceleration, vec_t color[4], vec_t taille[2], float tempsVie,
	float bounce, int sprite, int type )
{
	particule *p;
	vec3_t forward, right, up;
	AngleVectors(directeur, forward, right, up );

	for (int i=0; i<nombre; i++)
	{
		p=new particule;
		float rayon=gEngfuncs.pfnRandomFloat(minRadius, maxRadius);
		float angle=gEngfuncs.pfnRandomFloat(0, 2*M_PI);
		p->origin=origin+(rayon*cos(angle))*right+(rayon*sin(angle))*forward;

		float velocity=gEngfuncs.pfnRandomFloat(minVelocity, maxVelocity);
		vec3_t normal=(p->origin+(-1*origin)).Normalize();
		angle=gEngfuncs.pfnRandomFloat(minAngle, maxAngle);
		p->velocity=(velocity*cos(angle))*normal+(velocity*sin(angle))*directeur;

		p->color[0] = color[0];
		p->color[1] = color[1];
		p->color[2] = color[2];
		p->color[3] = color[3];

		p->taille[0]=taille[0];
		p->taille[1]=taille[1];

		p->apparition=derniereFrame;
		p->tempsVie=tempsVie;

		p->acceleration=acceleration;
		p->bounce=bounce;

		p->sprite=sprite;
		p->type=type;
		Ajouter( p );
	}
	derniereFrame=gEngfuncs.GetClientTime();
}

int CParticuleSysteme::Draw( )
{
	vec3_t v_forward, v_right, v_up, point;
	v_angles = g_camAngles;

	AngleVectors(v_angles, v_forward, v_right, v_up );
	
	gEngfuncs.pTriAPI->SpriteTexture( mSprite[sprId], 0 );
	gEngfuncs.pTriAPI->RenderMode( kRenderTransAdd );
	gEngfuncs.pTriAPI->CullFace( TRI_NONE );
	gEngfuncs.pTriAPI->Begin( TRI_QUADS );


	particule *p = derniereParticule;
	int i=0;
	while( p )
	{
	    p->velocity.x += p->acceleration.x * tempsFrame;
	    p->velocity.y += p->acceleration.y * tempsFrame;
		p->velocity.z += p->acceleration.z * tempsFrame;

		p->origin = p->origin + p->velocity * tempsFrame;
		p->color[0]+=delta_couleur[0] * tempsFrame;
		p->color[1]+=delta_couleur[1] * tempsFrame;
		p->color[2]+=delta_couleur[2] * tempsFrame;
		p->color[3]+=delta_couleur[3] * tempsFrame;
		
		if (p->type==RAIN_PARTICLE)
		{
			vec3_t tangent=p->velocity.Normalize();
			vec3_t right=v_right;
			
			gEngfuncs.pTriAPI->Color4f( p->color[0], p->color[1], p->color[2], p->color[3] );
	      
			gEngfuncs.pTriAPI->Brightness( 1 );
	
			gEngfuncs.pTriAPI->TexCoord2f( 0, 0 );
			vec3_t point = p->origin;
			gEngfuncs.pTriAPI->Vertex3fv( point );

			gEngfuncs.pTriAPI->TexCoord2f( 0, 1 );
			point = p->origin + tangent * p->taille[0];
			gEngfuncs.pTriAPI->Vertex3fv( point );

			gEngfuncs.pTriAPI->TexCoord2f( 1, 1 );
			point = p->origin + tangent * p->taille[0] + (right+(DotProduct(right,tangent)*v_up)).Normalize()  * p->taille[1];
			gEngfuncs.pTriAPI->Vertex3fv( point );

			gEngfuncs.pTriAPI->TexCoord2f( 1, 0 );
			point = p->origin + (right+(DotProduct(right,tangent)*v_up)).Normalize()  * p->taille[1];
			gEngfuncs.pTriAPI->Vertex3fv( point );
		}
		else if (p->type==SNOW_PARTICLE)
		{
			gEngfuncs.pTriAPI->Color4f( p->color[0], p->color[1], p->color[2], p->color[3] );
	      
			gEngfuncs.pTriAPI->Brightness( 1 );
	
			gEngfuncs.pTriAPI->TexCoord2f( 0, 0 );
			vec3_t point = p->origin;
			gEngfuncs.pTriAPI->Vertex3fv( point );

			gEngfuncs.pTriAPI->TexCoord2f( 0, 1 );
			point = p->origin + v_right * p->taille[0];
			gEngfuncs.pTriAPI->Vertex3fv( point );

			gEngfuncs.pTriAPI->TexCoord2f( 1, 1 );
			point = p->origin + v_right * p->taille[0] + v_up * p->taille[1];
			gEngfuncs.pTriAPI->Vertex3fv( point );

			gEngfuncs.pTriAPI->TexCoord2f( 1, 0 );
			point = p->origin + v_up * p->taille[1];
			gEngfuncs.pTriAPI->Vertex3fv( point );

		}
		p=p->suivante;
		i++;
	}
//	gEngfuncs.Con_Printf( "\n %d \n", i);
	gEngfuncs.pTriAPI->End();
	gEngfuncs.pTriAPI->RenderMode( kRenderNormal );
	
	return 1;
}

void CParticuleSysteme::Update( )
{
	if (!initialise)
		return;

	tempsFrame=gEngfuncs.GetClientTime() - derniereFrame;
	if (nbParticule>0)
	{
		if (SupprimerMort())
			if (nbParticule>0)
				Draw();
	}
	
	derniereFrame=gEngfuncs.GetClientTime();

	//gEngfuncs.Con_Printf( "temps :%f\n",(gEngfuncs.GetClientTime()-lastUpdate));
	if (gEngfuncs.GetClientTime()-lastUpdate<intervalle)
		return;
	tempsFrame=gEngfuncs.GetClientTime()-lastUpdate;
	lastUpdate=gEngfuncs.GetClientTime();
	
	v_origin = g_camOrigin;
	float distance=0.0;
	
	//gEngfuncs.Con_Printf("id%d, state: %d \n", v_id, v_state);
	if (v_state)
		return;
	float nbParticule=0.0;
	switch (typeEnv )
	{
	case ENV_BOITE:
		distance=(v_center-v_origin).Length()/512;//(depart-arrivee).Length();
		distance = distance < 0.0 ? distance=-distance : distance;
		distance = distance < 1.0 ? distance=1.0 : distance;

		distance=1.0/distance;
		nbParticule=nombre*tempsFrame*distance+savedparticule;
		CreerBoiteParticule( depart, arrivee, v0, ecart, taille, couleur,
		tempsVie, acceleration, bounce, sprId, type, nbParticule/*nombre*tempsFrame*distance*/ );

		savedparticule=nbParticule-int(nbParticule);
		break;

	case ENV_FOUNTAIN:
		distance = (v_origin-origin).Length()/512;
		//gEngfuncs.Con_Printf( "distance %f\n", distance);
		distance = distance < 0.0 ? distance=-distance : distance;
		distance = distance < 1.0 ? distance=1.0 : distance;

		distance=1.0/distance;
		nbParticule=nombre*tempsFrame*distance+savedparticule;
		CreerFontaine( origin, minRadius, maxRadius, directeur, minAngle,
		maxAngle, nbParticule/*nombre*tempsFrame*distance*/, minVelocity, maxVelocity, acceleration, couleur,
		taille, tempsVie, bounce, sprId, type );

		savedparticule=nbParticule-int(nbParticule);
		break;
	}
}

void CParticuleSysteme::Draw_Particles()  
{  

    if( !initialise )  
    {  
		Initialise();  
		
		lastUpdate=derniereFrame=gEngfuncs.GetClientTime();
    }
	Update();  
}