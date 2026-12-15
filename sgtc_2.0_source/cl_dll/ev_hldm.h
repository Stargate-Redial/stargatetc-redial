//========= Copyright © 1996-2002, Valve LLC, All rights reserved. ============
//
// Purpose: 
//
// $NoKeywords: $
//=============================================================================

#if !defined ( EV_HLDMH )
#define EV_HLDMH

// bullet types
typedef	enum
{
	BULLET_NONE = 0,
	BULLET_PLAYER_9MM, // glock
	BULLET_PLAYER_MP5, // mp5
	BULLET_PLAYER_357, // python
	BULLET_PLAYER_BUCKSHOT, // shotgun
	BULLET_PLAYER_CROWBAR, // crowbar swipe

	BULLET_MONSTER_9MM,
	BULLET_MONSTER_MP5,
	BULLET_MONSTER_12MM,
	BULLET_PLAYER_MAIN,
	BULLET_PLAYER_MAIN2,
	BULLET_PLAYER_EAGLE,
	BULLET_PLAYER_COUJAF,
//	BULLET_PLAYER_SNIPER,
	BULLET_PLAYER_ZAT,
	BULLET_PLAYER_COUTEAU,
	BULLET_PLAYER_P90,
	BULLET_PLAYER_M16,
	BULLET_PLAYER_INVISIBLE,
	BULLET_PLAYER_ZATARC,
	BULLET_PLAYER_PSG1, // Psg1 
	BULLET_PLAYER_INFO,
} Bullet;

enum glock_e {
	GLOCK_IDLE1 = 0,
	GLOCK_IDLE2,
	GLOCK_IDLE3,
	GLOCK_SHOOT,
	GLOCK_SHOOT_EMPTY,
	GLOCK_RELOAD,
	GLOCK_RELOAD_NOT_EMPTY,
	GLOCK_DRAW,
	GLOCK_HOLSTER,
	GLOCK_ADD_SILENCER
};

enum shotgun_e {
	SHOTGUN_IDLE = 0,
	SHOTGUN_FIRE,
	SHOTGUN_FIREBIG,
	SHOTGUN_RELOAD,
	SHOTGUN_PUMP,
	SHOTGUN_STRELOAD,
	SHOTGUN_DRAW,
	SHOTGUN_HOLSTER,
	SHOTGUN_IDLE2,
	SHOTGUN_DEEPIDLE
};

enum mp5_e
{
	MP5_LONGIDLE = 0,
	MP5_IDLE1,
	MP5_LAUNCH,
	MP5_RELOAD,
	MP5_DEPLOY,
	MP5_FIRE1,
	MP5_FIRE2,
	MP5_FIRE3,
};

enum tacgun_e {
	TAC_IDLE = 0,
	TAC_FIDGET,
	TAC_THROW1,
	TAC_HOLSTER,
	TAC_DRAW
};

// modif
enum main_e {
	MAIN_IDLE = 0,
	MAIN_TIR1,
	MAIN_CONT,
	MAIN_TIR2,
	MAIN_FIDGET,
	MAIN_DRAW,
};

enum biglance_e {
	BIGLANCE_IDLE = 0,
	BIGLANCE_TIR1,
	BIGLANCE_DRAW,
	BIGLANCE_FIDGET,
	BIGLANCE_HOLSTER,
};

enum lance_e {
	LANCE_IDLE = 0,
	LANCE_TIR1,
	LANCE_TIR2,
	LANCE_DRAW,
	LANCE_FIDGET,
	LANCE_HOLSTER,
};

enum zat_e {
	ZAT_IDLE = 0,
	ZAT_TIR1,
	ZAT_DRAW,
	ZAT_HOLSTER,
	ZAT_FIDGET,
};

enum smokegrenade_e {
	SMOKEGRENADE_IDLE = 0,
	SMOKEGRENADE_FIDGET,
	SMOKEGRENADE_PINPULL,
	SMOKEGRENADE_THROW1,	// toss
	SMOKEGRENADE_THROW2,	// medium
	SMOKEGRENADE_THROW3,	// hard
	SMOKEGRENADE_HOLSTER,
	SMOKEGRENADE_DRAW
};

enum medic_e {
	MEDIC_IDLE = 0,
	MEDIC_DRAW,
	MEDIC_SHOOT,
	MEDIC_SHOOT2
};

enum goaregen_e {
	GOAREGEN_IDLE = 0,
	GOAREGEN_SHOOT,
	GOAREGEN_DRAW
};

enum zar_e {
	ZATARC_IDLE = 0,
	ZATARC_TIR1,
	ZATARC_DRAW,
	ZATARC_FIDGET,
};

enum eagle_e {
	EAGLE_IDLE = 0,
	EAGLE_DRAW,
	EAGLE_SHOOT,
	EAGLE_HOLSTER,
	EAGLE_RELOAD,
	EAGLE_IDLEEMPTY,
	EAGLE_LASTSHOOT,
	EAGLE_FIDGET,
};

enum coujaf_e {
	COUJAF_IDLE = 0,
	COUJAF_TIR1,
	COUJAF_DRAW,
};

enum batsup_e {
	BATSUP_FIDGET = 0,
	BATSUP_HOLSTER,
	BATSUP_DRAW,
	BATSUP_IDLE,
	BATSUP_TIR1,
	BATSUP_CONT
};

enum couteau_e {
	COUTEAU_IDLE = 0,
	COUTEAU_TIR1,
	COUTEAU_DRAW,
	COUTEAU_FIDGET,
	COUTEAU_TIR2
};

enum p90_e
{
	P90_IDLE,
	P90_FIRE,
	P90_RELOAD,
	P90_DRAW,
	P90_HOLSTER,
	P90_FIDGET,
	P90_BEAM_IDLE,
	P90_BEAM_FIRE,
	P90_BEAM_RELOAD,
	P90_BEAM_DRAW,
	P90_BEAM_HOLSTER,
	P90_BEAM_FIDGET,
};

enum m16_e
{
	M16_IDLE,
	M16_DRAW,
	M16_SHOOT,
	M16_RELOAD,
	M16_HOLSTER,
	M16_FIDGET,
};

enum reetou_e {
	REETOU_IDLE = 0,
	REETOU_TIR1,
	REETOU_TIR1A,
	REETOU_TIR2,
	REETOU_DRAW,
	REETOU_FIDGET,
};

enum invis_e {
	INVIS_IDLE = 0,
	INVIS_TIR1,
	INVIS_DRAW,
	INVIS_FIDGET,
};


enum psg1_e // Psg1
{ 
    PSG1_IDLE1 = 0, 
//    PSG1_IDLE2, 
//    PSG1_IDLE3, 
    PSG1_DRAW,
    PSG1_SHOOT, 
//    PSG1_SHOOT_EMPTY, 
    PSG1_RELOAD,  
    PSG1_HOLSTER, 
};

/*enum python_e {
	PYTHON_IDLE1 = 0,
	PYTHON_FIDGET,
	PYTHON_FIRE1,
	PYTHON_RELOAD,
	PYTHON_HOLSTER,
	PYTHON_DRAW,
	PYTHON_IDLE2,
	PYTHON_IDLE3
};

#define	GAUSS_PRIMARY_CHARGE_VOLUME	256// how loud gauss is while charging
#define GAUSS_PRIMARY_FIRE_VOLUME	450// how loud gauss is when discharged

enum gauss_e {
	GAUSS_IDLE = 0,
	GAUSS_IDLE2,
	GAUSS_FIDGET,
	GAUSS_SPINUP,
	GAUSS_SPIN,
	GAUSS_FIRE,
	GAUSS_FIRE2,
	GAUSS_HOLSTER,
	GAUSS_DRAW
};*/

void EV_HLDM_GunshotDecalTrace( pmtrace_t *pTrace, char *decalName );
void EV_HLDM_DecalGunshot( pmtrace_t *pTrace, int iBulletType );
int EV_HLDM_CheckTracer( int idx, float *vecSrc, float *end, float *forward, float *right, int iBulletType, int iTracerFreq, int *tracerCount );
void EV_HLDM_FireBullets( int idx, float *forward, float *right, float *up, int cShots, float *vecSrc, float *vecDirShooting, float flDistance, int iBulletType, int iTracerFreq, int *tracerCount, float flSpreadX, float flSpreadY );

#endif // EV_HLDMH