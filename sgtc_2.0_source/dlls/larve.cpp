//sgtc

#if !defined( OEM_BUILD ) && !defined( HLDEMO_BUILD )

#include "extdll.h"
#include "util.h"
#include "cbase.h"
#include "monsters.h"
#include "weapons.h"
#include "nodes.h"
#include "player.h"
#include "soundent.h"
#include "gamerules.h"

extern int Endo_distance3d(Vector first, Vector second);
extern void CopyToBodyQue(entvars_t* pev);

enum m_larve_e{
	LARVEMONSTER_SWIM = 0,
	LARVEMONSTER_SWIM2,
	LARVEMONSTER_ATTACK,
	LARVEMONSTER_HOVER,
	LARVEMONSTER_LEFTTURN,
	LARVEMONSTER_RIGHTTURN,
	LARVEMONSTER_DEATH,
	LARVEMONSTER_DEATHEND
};

enum larve_e {
	LARVE_IDLE1 = 0,
	LARVE_FIDGETFIT,
	LARVE_FIDGETNIP,
	LARVE_DOWN,
	LARVE_UP,
	LARVE_THROW
};

#ifndef CLIENT_DLL
/*
class CLarveMonster : public CGrenade
{
public:
	void Spawn( void );
	void Precache( void );
	int  Classify( void );
	void EXPORT SuperBounceTouch( CBaseEntity *pOther );
	void EXPORT HuntThink( void );
	int  BloodColor( void ) { return DONT_BLEED; }
	void Killed( entvars_t *pevAttacker, int iGib );
	
	void GibMonster( void );
	
	CBaseEntity *BestVisibleEnemy ( void );

	virtual int		Save( CSave &save ); 
	virtual int		Restore( CRestore &restore );
	
	static	TYPEDESCRIPTION m_SaveData[];

	static float m_flNextBounceSoundTime;

	// CBaseEntity *m_pTarget;
	float m_flDie;
	//float controltime;
	Vector m_vecTarget/*, vec_control*//*;
	float m_flNextHunt;
	float m_flNextHit;
	Vector m_posPrev;
	EHANDLE m_hOwner;
	int  m_iMyClass;
	bool recall, Blockrecall;
};
*/
float CLarveMonster::m_flNextBounceSoundTime = 0;

LINK_ENTITY_TO_CLASS( monster_larve, CLarveMonster );
TYPEDESCRIPTION	CLarveMonster::m_SaveData[] = 
{
	DEFINE_FIELD( CLarveMonster, m_flDie, FIELD_TIME ),
	DEFINE_FIELD( CLarveMonster, m_vecTarget, FIELD_VECTOR ),
	DEFINE_FIELD( CLarveMonster, m_flNextHunt, FIELD_TIME ),
	DEFINE_FIELD( CLarveMonster, m_flNextHit, FIELD_TIME ),
	DEFINE_FIELD( CLarveMonster, m_posPrev, FIELD_POSITION_VECTOR ),
	DEFINE_FIELD( CLarveMonster, m_hOwner, FIELD_EHANDLE ),
};

IMPLEMENT_SAVERESTORE( CLarveMonster, CGrenade );

#define LARVE_DEATH_DELAY	20.0

int CLarveMonster :: Classify ( void )
{
	return CLASS_INSECT;
}

void CLarveMonster :: Spawn( void )
{
	Precache( );
	// motor
	pev->movetype = MOVETYPE_BOUNCE;
	pev->solid = SOLID_BBOX;
    pev->classname = MAKE_STRING("larve");
	SET_MODEL(ENT(pev), "models/w_larve.mdl");
	UTIL_SetSize(pev, Vector( -4, -4, -6), Vector(4, 4, 6));
	UTIL_SetOrigin( pev, pev->origin );

	SetTouch( &CLarveMonster ::SuperBounceTouch );
	SetThink( &CLarveMonster ::HuntThink );
	pev->nextthink = gpGlobals->time + 0.1;
	m_flNextHunt = gpGlobals->time + 1E6;

	pev->flags |= FL_MONSTER;
	pev->takedamage		= DAMAGE_AIM;
	pev->health			= gSkillData.snarkHealth;
	pev->gravity		= 0.5;
	pev->friction		= 0.5;
    pev->maxspeed       = RANDOM_LONG(200,300);
	pev->dmg = 90;
    pev->team = 1;
	
	m_flDie = gpGlobals->time + LARVE_DEATH_DELAY;

	m_flFieldOfView = 0; // 180 degrees

	if ( pev->owner )
		m_hOwner = Instance( pev->owner );

	m_flNextBounceSoundTime = gpGlobals->time;// reset each time a snark is spawned.

	pev->sequence = LARVEMONSTER_SWIM;
	ResetSequenceInfo( );
}

void CLarveMonster::Precache( void )
{
	PRECACHE_MODEL("models/w_squeak.mdl");
	//PRECACHE_SOUND("squeek/sqk_blast1.wav");
	//PRECACHE_SOUND("common/bodysplat.wav");
	PRECACHE_SOUND("player/gloweyes.wav");
	PRECACHE_SOUND("weapons/larve1.wav");
	PRECACHE_SOUND("weapons/larve2.wav");
	
	PRECACHE_SOUND("squeek/sqk_deploy1.wav");
}


void CLarveMonster :: Killed( entvars_t *pevAttacker, int iGib )
{
	//pev->model = iStringNull;// make invisible
	//SetThink( &CBaseEntity::SUB_Remove );
	SetTouch( NULL );
	pev->nextthink = gpGlobals->time + 0.1;
	pev->sequence = LARVEMONSTER_DEATH;
	// since squeak grenades never leave a body behind, clear out their takedamage now.
	// Squeaks do a bit of radius damage when they pop, and that radius damage will
	// continue to call this function unless we acknowledge the Squeak's death now. (sjb)
	pev->takedamage = DAMAGE_NO;

	// play squeek blast
	EMIT_SOUND_DYN(ENT(pev), CHAN_ITEM, "weapons/larve2.wav", 1, 0.5, 0, PITCH_NORM);	

	CSoundEnt::InsertSound ( bits_SOUND_COMBAT, pev->origin, SMALL_EXPLOSION_VOLUME, 3.0 );

	UTIL_BloodDrips( pev->origin, g_vecZero, BloodColor(), 80 );

	//if (m_hOwner != NULL)
	//	RadiusDamage ( pev, m_hOwner->pev, pev->dmg, CLASS_NONE, DMG_BLAST );
	//else
	//	RadiusDamage ( pev, pev, pev->dmg, CLASS_NONE, DMG_BLAST );

	// reset owner so death message happens
	if (m_hOwner != NULL)
		pev->owner = m_hOwner->edict();

	CBaseMonster :: Killed( pevAttacker, GIB_ALWAYS );
}

void CLarveMonster :: GibMonster( void )
{
	//EMIT_SOUND_DYN(ENT(pev), CHAN_VOICE, "common/bodysplat.wav", 0.75, ATTN_NORM, 0, 200);		
}



void CLarveMonster::HuntThink( void )
{
	// ALERT( at_console, "think\n" );
	// ALERT( at_console, "%s\n", ( (CBasePlayer *)Instance( VARS(pev->owner) ))->m_szTeamName );

	if (!IsInWorld())
	{
		SetTouch( NULL );
		UTIL_Remove( this );
		return;
	}
	
	if (SpecialSettings[0])
	{
		pev->maxspeed = 600;
		pev->renderfx = kRenderFxGlowShell;
		pev->rendercolor.x = 0;
		pev->rendercolor.y = 255;
		pev->rendercolor.z = 255;
		pev->renderamt = 1;
	}

	StudioFrameAdvance( );
	pev->nextthink = gpGlobals->time + 0.1;

	// explode when ready
	if (gpGlobals->time >= m_flDie + (SpecialSettings[0] * 10.0))
	{
		g_vecAttackDir = pev->velocity.Normalize( );
		pev->health = -1;
		Killed( pev, 0 );
		return;
	}

	// float
	if (pev->waterlevel != 0)
	{
		if (pev->movetype == MOVETYPE_BOUNCE)
		{
			pev->movetype = MOVETYPE_FLY;
		}
		pev->velocity = pev->velocity * 0.9;
	}
	else if (pev->movetype = MOVETYPE_FLY)
	{
		pev->movetype = MOVETYPE_BOUNCE;
	}

	// return if not time to hunt
	if (m_flNextHunt > gpGlobals->time)
		return;

	m_flNextHunt = gpGlobals->time + 2.0;
	
	CBaseEntity *pOther = NULL;
	Vector vecDir;
	TraceResult tr;

	Vector vecFlat = pev->velocity;
	vecFlat.z = 0;
	vecFlat = vecFlat.Normalize( );

	UTIL_MakeVectors( pev->angles );

	if (m_hEnemy == NULL || !m_hEnemy->IsAlive())
	{
		// find target, bounce a bit towards it.
		Look( 512 );
		m_hEnemy = BestVisibleEnemy( );
	}

	// squeek if it's about time blow up
	if ((m_flDie - gpGlobals->time <= 0.5) && (m_flDie - gpGlobals->time >= 0.3))
	{
		EMIT_SOUND_DYN(ENT(pev), CHAN_VOICE, "weapons/larve1.wav", 1, ATTN_NORM, 0, 100);
		CSoundEnt::InsertSound ( bits_SOUND_COMBAT, pev->origin, 256, 0.25 );
	}

	// higher pitch as squeeker gets closer to detonation time
	float flpitch = 155.0 - 60.0 * ((m_flDie - gpGlobals->time) / LARVE_DEATH_DELAY);
	if (flpitch < 80)
		flpitch = 80;

	if (m_hEnemy != NULL)
	{
		if (FVisible( m_hEnemy ))
		{
			vecDir = m_hEnemy->EyePosition() - pev->origin;
			m_vecTarget = vecDir.Normalize( );
		}

		float flVel = pev->velocity.Length();
		float flAdj = 50.0 / (flVel + 10.0);

		if (flAdj > 1.2)
			flAdj = 1.2;
		
		pev->velocity = pev->velocity * flAdj + m_vecTarget * pev->maxspeed;
	}

	if (pev->flags & FL_ONGROUND)
	{
		pev->avelocity = Vector( 0, 0, 0 );
	}
	else
	{
		if (pev->avelocity == Vector( 0, 0, 0))
		{
			pev->avelocity.x = RANDOM_FLOAT( -100, 100 );
			pev->avelocity.z = RANDOM_FLOAT( -100, 100 );
		}
	}

	if ((pev->origin - m_posPrev).Length() < 1.0)
	{
		pev->velocity.x = RANDOM_FLOAT( -100, 100 );
		pev->velocity.y = RANDOM_FLOAT( -100, 100 );
	}
	m_posPrev = pev->origin;

	pev->angles = UTIL_VecToAngles( pev->velocity );
	pev->angles.z = 0;
	pev->angles.x = 0;

	CBasePlayer *pOtherr = NULL;

	if (Blockrecall)
	{
		recall = false;
		if (SpecialSettings[0])
			UTIL_Remove( this );
	}

	if (recall && !Blockrecall)
	{
	    while ((pOtherr = (CBasePlayer *)UTIL_FindEntityByClassname( pOtherr, "player" )) != NULL)
		{
	        if ( pOtherr->edict() == pev->owner && Endo_distance3d( pOtherr->pev->origin, pev->origin) < 60)
			{  
			    pOtherr->SnakeUp++;
			    UTIL_Remove( this );
			}
		}
	}
}

CBaseEntity *CLarveMonster :: BestVisibleEnemy ( void )
{
	CBaseEntity	*pReturn;
	CBaseEntity	*pNextEnt;
	int			iNearest;
	int			iDist;
	int			iBestRelationship;

	iNearest = 8192;// so first visible entity will become the closest.
	pNextEnt = m_pLink;
	pReturn = NULL;
	iBestRelationship = R_NO;

	if (recall && !Blockrecall)
	{
		while ( pNextEnt != NULL )
		{
		    if ( pNextEnt->IsAlive() && (pev->owner == pNextEnt->edict()))
					pReturn = pNextEnt;

		    pNextEnt = pNextEnt->m_pLink;
		}
	}

	if (!pReturn)
	{
	    while ( pNextEnt != NULL )
		{
		    if ( !((CBasePlayer *)pNextEnt)->Unas && pNextEnt->IsAlive() && pNextEnt->IsPlayer() && ((CBasePlayer *)pNextEnt)->classe != 4  && (pev->team != pNextEnt->pev->team))
			{
				iDist = ( pNextEnt->pev->origin - pev->origin ).Length();
				
				if ( iDist <= iNearest )
				{
                    iNearest = iDist;
					pReturn = pNextEnt;
				}
			}
		pNextEnt = pNextEnt->m_pLink;
		}
	}
	return pReturn;
}

extern DLL_GLOBAL ULONG		g_ulModelIndexPlayer;

void CLarveMonster::SuperBounceTouch( CBaseEntity *pOther )
{
	float	flpitch;

	TraceResult tr = UTIL_GetGlobalTrace( );

	// don't hit the guy that launched this grenade
	if ( ( pev->owner && pOther->edict() == pev->owner ) || ( g_pGameRules->PlayerRelationship( (CBasePlayer *)/*CBaseEntity::*/Instance( VARS(pev->owner) ), pOther )==GR_TEAMMATE ) )
		return;

	// at least until we've bounced once
	//pev->owner = NULL;

	pev->angles.x = 0;
	pev->angles.z = 0;

	// avoid bouncing too much
	if (m_flNextHit > gpGlobals->time)
		return;

	// higher pitch as squeeker gets closer to detonation time
	flpitch = 155.0 - 60.0 * ((m_flDie - gpGlobals->time) / LARVE_DEATH_DELAY);

	if ( pOther->pev->takedamage && m_flNextAttack < gpGlobals->time )
	{
		// attack!

		// make sure it's me who has touched them
		if (tr.pHit == pOther->edict())
		{
			// and it's not another squeakgrenade
			if (tr.pHit->v.modelindex != pev->modelindex)
			{
				#ifndef CLIENT_DLL
				if (pev->owner && SpecialSettings[0])
				{
					CBasePlayer *pOwnage = (CBasePlayer *)CBaseEntity::Instance(pev->owner);
					CBasePlayer *pOtherx = (CBasePlayer *)pOther;
					if (pOwnage && pOwnage->IsAlive() && !pOwnage->IsObserver() && pOtherx->pev->health < 30)
					{
						pOwnage->SetAnimation( PLAYER_FAKEDIE ); 
						pOwnage->SpecialSettings[1] = 1;
						//pOwnage->pev->solid = SOLID_NOT;
						pOwnage->GibMonster();	// This clears pev->model

						pOwnage->pev->origin = pOtherx->pev->origin;
						//pOwnage->pev->angles = pOtherx->pev->angles;
						pOwnage->pev->v_angle = pOtherx->pev->v_angle;

						pOwnage->TakeHealth( 100, DMG_DROWNRECOVER );

						if (FBitSet(pOtherx->pev->flags, FL_DUCKING))
							pOwnage->pev->origin.z += 20;
					
						pOwnage->pev->armorvalue = pOtherx->pev->armorvalue;
						pOwnage->maxarmor = pOtherx->maxarmor;

						switch (pOtherx->classe)
						{
						case 1:
							g_engfuncs.pfnSetClientKeyValue( pOwnage->entindex(), g_engfuncs.pfnGetInfoKeyBuffer( pOwnage->edict() ), "model", "oneill"); 
							break;
						case 2:
							g_engfuncs.pfnSetClientKeyValue( pOwnage->entindex(), g_engfuncs.pfnGetInfoKeyBuffer( pOwnage->edict() ), "model", "carter"); 
							break;
						case 3:
							g_engfuncs.pfnSetClientKeyValue( pOwnage->entindex(), g_engfuncs.pfnGetInfoKeyBuffer( pOwnage->edict() ), "model", "jackson"); 
							break;
						case 4:
							g_engfuncs.pfnSetClientKeyValue( pOwnage->entindex(), g_engfuncs.pfnGetInfoKeyBuffer( pOwnage->edict() ), "model", "tealc"); 
							break;
						case 5:
							g_engfuncs.pfnSetClientKeyValue( pOwnage->entindex(), g_engfuncs.pfnGetInfoKeyBuffer( pOwnage->edict() ), "model", "commander"); 
							break;
						}
						pOwnage->RemoveAllItems( FALSE );
						pOwnage->GiveNamedItem(STRING(pOtherx->m_pActiveItem->pev->classname));
						if (!(pOwnage->pev->weapons & (1<<WEAPON_KNIFE)))
							pOwnage->GiveNamedItem("weapon_couteau");
						if (!(pOwnage->pev->weapons & (1<<WEAPON_ZAT)))
							pOwnage->GiveNamedItem("weapon_zat");
						pOwnage->talentcount = 0;
						pOwnage->talenttime = gpGlobals->time + 10;
						pOtherx->pev->effects = EF_NODRAW;
						pOtherx->Killed(pOwnage->pev, GIB_NEVER);
						EMIT_SOUND_DYN(ENT(pOwnage->pev), CHAN_VOICE, "player/gloweyes.wav", 1, ATTN_NORM, 0, (int)RANDOM_FLOAT( 0 , 1 ));
					}
				}

				#endif

				// ALERT( at_console, "hit enemy\n");
				ClearMultiDamage( );
				pOther->TraceAttack(pev, /*gSkillData.snarkDmgBite larve dmg*/ 60, gpGlobals->v_forward, &tr, DMG_POISON ); 
				if (m_hOwner != NULL)
					ApplyMultiDamage( pev, m_hOwner->pev );
				else
					ApplyMultiDamage( pev, pev );
	
				g_vecAttackDir = pev->velocity.Normalize( );
				pev->health = -1;
				Killed( pev, 0 );

				pev->dmg += gSkillData.snarkDmgPop; // add more explosion damage
				// m_flDie += 2.0; // add more life

				// make bite sound
		        float flRndSound = RANDOM_FLOAT ( 0 , 1 );

		        if ( flRndSound <= 0.50 )
			        EMIT_SOUND_DYN(ENT(pev), CHAN_VOICE, "weapons/larve1.wav", 1, ATTN_NORM, 0, (int)flpitch);		
		        else 
			        EMIT_SOUND_DYN(ENT(pev), CHAN_VOICE, "weapons/larve2.wav", 1, ATTN_NORM, 0, (int)flpitch);
				//EMIT_SOUND_DYN(ENT(pev), CHAN_WEAPON, "squeek/sqk_deploy1.wav", 1.0, ATTN_NORM, 0, (int)flpitch);
				m_flNextAttack = gpGlobals->time + 0.5;
			}
		}
	}

	m_flNextHit = gpGlobals->time + 0.1;
	m_flNextHunt = gpGlobals->time;

	if ( g_pGameRules->IsMultiplayer() )
	{
		// in multiplayer, we limit how often snarks can make their bounce sounds to prevent overflows.
		if ( gpGlobals->time < m_flNextBounceSoundTime )
		{
			// too soon!
			return;
		}
	}

	if (!(pev->flags & FL_ONGROUND))
	{
		// play bounce sound
		float flRndSound = RANDOM_FLOAT ( 0 , 1 );

		if ( flRndSound <= 0.50 )
			EMIT_SOUND_DYN(ENT(pev), CHAN_VOICE, "weapons/larve1.wav", 1, ATTN_NORM, 0, (int)flpitch);		
		else 
			EMIT_SOUND_DYN(ENT(pev), CHAN_VOICE, "weapons/larve2.wav", 1, ATTN_NORM, 0, (int)flpitch);
		CSoundEnt::InsertSound ( bits_SOUND_COMBAT, pev->origin, 256, 0.25 );
	}
	else
	{
		// skittering sound
		CSoundEnt::InsertSound ( bits_SOUND_COMBAT, pev->origin, 100, 0.1 );
	}

	m_flNextBounceSoundTime = gpGlobals->time + 0.5;// half second.
}

#endif

LINK_ENTITY_TO_CLASS( weapon_larve, CLarve );


void CLarve::Spawn( )
{
	Precache( );
	m_iId = WEAPON_LARVE;
	SET_MODEL(ENT(pev), "models/w_larve.mdl");

	FallInit();//get ready to fall down.

	m_iDefaultAmmo = LARVE_DEFAULT_GIVE;
		
	pev->sequence = 1;
	pev->animtime = gpGlobals->time;
	pev->framerate = 1.0;
}


void CLarve::Precache( void )
{
	PRECACHE_MODEL("models/w_larve.mdl");
	PRECACHE_MODEL("models/v_larve.mdl");
	PRECACHE_MODEL("models/p_larve.mdl");
	PRECACHE_SOUND("weapons/larve1.wav");
	PRECACHE_SOUND("weapons/larve2.wav");
	UTIL_PrecacheOther("monster_larve");

	m_usLarveFire = PRECACHE_EVENT ( 1, "events/larve.sc" );
}


int CLarve::GetItemInfo(ItemInfo *p)
{
	p->pszName = STRING(pev->classname);
	p->pszAmmo1 = "Larve";
	p->iMaxAmmo1 = LARVE_MAX_CARRY;
	p->pszAmmo2 = NULL;
	p->iMaxAmmo2 = -1;
	p->iMaxClip = WEAPON_NOCLIP;
	p->iSlot = 5;
	p->iPosition = 1;
	p->iId = m_iId = WEAPON_LARVE;
	p->iWeight = LARVE_WEIGHT;
	p->iFlags = 5;

	return 1;
}



BOOL CLarve::Deploy( )
{
	#ifndef CLIENT_DLL
	m_pPlayer->WeapDispSet(2);
	#endif
	// play hunt sound
	float flRndSound = RANDOM_FLOAT ( 0 , 1 );

	if ( flRndSound <= 0.5 )
		EMIT_SOUND_DYN(ENT(pev), CHAN_VOICE, "weapons/larve1.wav", 1, ATTN_NORM, 0, 100);
	else 
		EMIT_SOUND_DYN(ENT(pev), CHAN_VOICE, "weapons/larve2.wav", 1, ATTN_NORM, 0, 100);

	m_pPlayer->m_iWeaponVolume = QUIET_GUN_VOLUME;
    //squeak
	return DefaultDeploy( "models/v_larve.mdl", "models/p_larve.mdl", LARVE_UP, "squeak" );
}


void CLarve::Holster( int skiplocal /* = 0 */ )
{
	m_pPlayer->m_flNextAttack = UTIL_WeaponTimeBase() + 0.5;
	
	if ( !m_pPlayer->m_rgAmmo[ m_iPrimaryAmmoType ] )
	{
		m_pPlayer->pev->weapons &= ~(1<<WEAPON_LARVE);
		SetThink( &CBasePlayerItem::DestroyItem );
		pev->nextthink = gpGlobals->time + 0.1;
		return;
	}
	
	EMIT_SOUND(ENT(m_pPlayer->pev), CHAN_WEAPON, "common/null.wav", 1.0, ATTN_NORM);
}


void CLarve::PrimaryAttack()
{
	if (m_pPlayer->gatetime > gpGlobals->time)
		return;

	if ( m_pPlayer->m_rgAmmo[ m_iPrimaryAmmoType ] )
	{
		UTIL_MakeVectors( m_pPlayer->pev->v_angle );
		TraceResult tr;
		Vector trace_origin;

		// HACK HACK:  Ugly hacks to handle change in origin based on new physics code for players
		// Move origin up if crouched and start trace a bit outside of body ( 20 units instead of 16 )
		trace_origin = m_pPlayer->pev->origin;
		if ( m_pPlayer->pev->flags & FL_DUCKING )
		{
			trace_origin = trace_origin - ( VEC_HULL_MIN - VEC_DUCK_HULL_MIN );
		}

		// find place to toss monster
		UTIL_TraceLine( trace_origin + gpGlobals->v_forward * 20, trace_origin + gpGlobals->v_forward * 64, dont_ignore_monsters, NULL, &tr );

	int flags;
#ifdef CLIENT_WEAPONS
	flags = FEV_NOTHOST;
#else
	flags = 0;
#endif
	    #ifndef CLIENT_DLL
        m_pPlayer->SnagInvis();
        #endif

	    PLAYBACK_EVENT_FULL( flags, m_pPlayer->edict(), m_usLarveFire, 0.0, (float *)&g_vecZero, (float *)&g_vecZero, 0.0, 0.0, 0, 0, 0, 0 );

		if ( tr.fAllSolid == 0 && tr.fStartSolid == 0 && tr.flFraction > 0.25 )
		{
			// player "shoot" animation
			m_pPlayer->SetAnimation( PLAYER_ATTACK1 );

#ifndef CLIENT_DLL
			CBaseEntity *pSqueak = CBaseEntity::Create( "monster_larve", tr.vecEndPos, m_pPlayer->pev->v_angle, m_pPlayer->edict() );
			if (!strncmp(m_pPlayer->m_szTeamName,"Goa\'uld",7))
               pSqueak->pev->team = 1;
			if (!strncmp(m_pPlayer->m_szTeamName,"Torri",5))
               pSqueak->pev->team = 2;
			pSqueak->pev->velocity = gpGlobals->v_forward * 200 + m_pPlayer->pev->velocity;
#endif

			// play hunt sound
			float flRndSound = RANDOM_FLOAT ( 0 , 1 );

			if ( flRndSound <= 0.5 )
				EMIT_SOUND_DYN(ENT(pev), CHAN_VOICE, "weapons/larve1.wav", 1, ATTN_NORM, 0, 105);
			else 
				EMIT_SOUND_DYN(ENT(pev), CHAN_VOICE, "weapons/larve2.wav", 1, ATTN_NORM, 0, 105);

			m_pPlayer->m_iWeaponVolume = QUIET_GUN_VOLUME;

			m_pPlayer->m_rgAmmo[m_iPrimaryAmmoType]--;

			m_fJustThrown = 1;

			m_flNextPrimaryAttack = UTIL_WeaponTimeBase() + 0.3;
			m_flTimeWeaponIdle = UTIL_WeaponTimeBase() + 1.0;
		}
	}

	if (m_pPlayer->SnakeUp > 0)
	{
        m_pPlayer->m_rgAmmo[PrimaryAmmoIndex()] += m_pPlayer->SnakeUp;
		m_pPlayer->SnakeUp = 0;
		if (m_pPlayer->pev->viewmodel == NULL)
		{
			m_pPlayer->pev->viewmodel = MAKE_STRING("models/v_larve.mdl");
			SendWeaponAnim( LARVE_UP );
		}
	}
}


void CLarve::SecondaryAttack( void )
{
#ifndef CLIENT_DLL
	    CBaseEntity *pSnakey = NULL;
		CLarveMonster *pSnaker = NULL;

        while ((pSnakey = UTIL_FindEntityByClassname( pSnakey, "larve" )) != NULL)
		{
			pSnaker = (CLarveMonster *)pSnakey;
			if (pSnakey->pev->owner == m_pPlayer->edict())
			{
				pSnaker->recall = true;
				pSnaker->m_flNextHunt = gpGlobals->time - 1.0;
			}
		}
#endif
	
	if (m_pPlayer->SnakeUp > 0)
	{
        m_pPlayer->m_rgAmmo[PrimaryAmmoIndex()] += m_pPlayer->SnakeUp;
		m_pPlayer->SnakeUp = 0;
		if (m_pPlayer->pev->viewmodel == NULL)
		{
			m_pPlayer->pev->viewmodel = MAKE_STRING("models/v_larve.mdl");
			SendWeaponAnim( LARVE_UP );
		}
	}

	m_flNextSecondaryAttack = UTIL_WeaponTimeBase() + 0.5;
	m_flTimeWeaponIdle = UTIL_WeaponTimeBase() + 1.0;
}


void CLarve::WeaponIdle( void )
{
	if (m_pPlayer->SnakeUp > 0)
	{
        m_pPlayer->m_rgAmmo[PrimaryAmmoIndex()] += m_pPlayer->SnakeUp;
		m_pPlayer->SnakeUp = 0;
		if (m_pPlayer->pev->viewmodel == NULL)
		{
			m_pPlayer->pev->viewmodel = MAKE_STRING("models/v_larve.mdl");
			SendWeaponAnim( LARVE_UP );
		}
	}

	if ( m_flTimeWeaponIdle > UTIL_WeaponTimeBase() )
		return;

/*	int snakesout=0;
	#ifndef CLIENT_DLL
	CBaseEntity *pSnakey = NULL;
	while ((pSnakey = UTIL_FindEntityByClassname( pSnakey, "larve" )) != NULL)
		snakesout++;
    #endif*/
/*
	if ( !m_pPlayer->m_rgAmmo[PrimaryAmmoIndex()] /*&& snakesout < 1*//*)
	{
		Holster();
		RetireWeapon();
		return;
	}
*/
	if (m_fJustThrown)
	{
		m_fJustThrown = 0;

		if (m_pPlayer->m_rgAmmo[PrimaryAmmoIndex()])
		    SendWeaponAnim( LARVE_UP );
		else
            m_pPlayer->pev->viewmodel = NULL;

		m_flTimeWeaponIdle = UTIL_WeaponTimeBase() + UTIL_SharedRandomFloat( m_pPlayer->random_seed, 10, 15 );
		return;
	}

	if (m_pPlayer->m_rgAmmo[PrimaryAmmoIndex()])
	{
	int iAnim;
	float flRand = UTIL_SharedRandomFloat( m_pPlayer->random_seed, 0, 1 );
	if (flRand <= 0.75)
	{
		iAnim = LARVE_IDLE1;
		m_flTimeWeaponIdle = UTIL_WeaponTimeBase() + 30.0 / 16 * (2);
	}
	else if (flRand <= 0.875)
	{
		iAnim = LARVE_FIDGETFIT;
		m_flTimeWeaponIdle = UTIL_WeaponTimeBase() + 70.0 / 16.0;
	}
	else
	{
		iAnim = LARVE_FIDGETNIP;
		m_flTimeWeaponIdle = UTIL_WeaponTimeBase() + 80.0 / 16.0;
	}
	SendWeaponAnim( iAnim );
	}
	else
    m_pPlayer->pev->viewmodel = NULL;
}

#endif