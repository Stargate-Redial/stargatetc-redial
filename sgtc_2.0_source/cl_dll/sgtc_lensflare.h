#define NB_LENS_SPRITE					4
#define MAX_RINGS						32

struct cl_rings
{
	vec_t	taille[2];
	float	facteur;
	float	depart;
	char	*sprite;
};

class CLensFlare
{
public:
	CLensFlare();
	~CLensFlare();
	
	void	Initialise();
	void	Update();
	int		Draw();

	void	AddRing( vec_t taille[2], float facteur, float depart, char *sprite );
	void	Draw_LensFlare();
	
	vec3_t	v_plrAngle;
	vec3_t	v_plrOrigin;

	vec3_t	v_origin;

	vec_t	couleur[4];
	int		v_sprite[NB_LENS_SPRITE];    // the sprite we're going to use
    model_s *mSprite[NB_LENS_SPRITE];

	bool	initialise;
	int		nbRings;
	cl_rings	v_rings[MAX_RINGS];	
	char v_nameListe[NB_LENS_SPRITE][128];

};