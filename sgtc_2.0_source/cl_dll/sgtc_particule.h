#ifndef PARTICLE_H
#define PARTICLE_H

#define M_PI						3.14159265358979323846

#define	ENV_BOITE					0
#define ENV_FOUNTAIN				1

#define	DEFAULT_SPRITE				0
#define RAIN_SPRITE					1
#define SNOW_SPRITE					2
#define NB_SPRITE					3

#define RAIN_PARTICLE				1
#define SNOW_PARTICLE				2

struct particule {
	vec3_t	origin;
	vec3_t	velocity;
	vec3_t	acceleration;
	
	float	bounce;

	vec_t	color[4];
	vec_t	taille[2];
	
	float	apparition;
	float	tempsVie;

	int		sprite;
	int		position;

	int		type;
	particule *suivante;
};

class CParticuleSysteme
{
public:
	CParticuleSysteme();
	~CParticuleSysteme();
	
	void	Initialise();
	void	Update();
	int		Draw();

	void	Draw_Particles();

	int		SupprimerTout();
	bool	SupprimerMort();
	void	Ajouter( particule *p );

	void	CreerBoiteParticule( vec3_t depart, vec3_t arrivee, 
				vec3_t v0, vec3_t randomEcart, vec_t taille[2],
				vec_t color[4], float tempsVie, vec3_t acceleration,
				float bounce, int sprite, int type, int nombre );
	
	void	CreerFontaine( vec3_t origin, float minRadius, float maxRadius,
				vec3_t directeur, float minAngle, float maxAngle, int nombre, float minVelocity,
				float maxVelocity, vec3_t acceleration, vec_t color[4], vec_t taille[2], 
				float tempsVie, float bounce, int sprite, int type );
	
public:
	bool	initialise;
	vec3_t	v_origin;
	vec3_t	v_angles;
	vec3_t	v_center;

	vec3_t	depart;
	vec3_t	arrivee;
	vec3_t	v0;
	vec3_t	ecart;
	vec_t	taille[2];
	vec_t	couleur[4];
	float	tempsVie;
	vec3_t	acceleration;
	float	bounce;
	int		sprId;
	int		type;
	int		nombre;
	int		typeEnv;
	float	intervalle;
	float	lastUpdate;
	vec_t	delta_couleur[4];
	int		v_id;
	int		v_state;

	//Vector g_camOrigin; 

public:
	vec3_t	origin;
	vec3_t	directeur;

	float	minRadius;
	float	maxRadius;
	
	float	minAngle;
	float	maxAngle;

	float	minVelocity;
	float	maxVelocity;

private:
	int		nbParticule;

	float	tempsFrame;
	float	derniereFrame;

	float	savedparticule;

	particule *derniereParticule;
	
	int sprite[3];    // the sprite we're going to use
    model_s *mSprite[3];
};
	
//extern CParticuleSysteme *gParticuleSysteme;

//void Draw_Particles();
#endif