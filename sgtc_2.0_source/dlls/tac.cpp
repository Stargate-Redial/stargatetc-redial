#include "extdll.h"
#include "util.h"
#include "cbase.h"
#include "monsters.h"
#include "weapons.h"
#include "nodes.h"
#include "player.h"
#include "effects.h"
#include "gamerules.h"
#include "decals.h"
#include "soundent.h"
#include "game.h"

#define	TAC_PRIMARY_VOLUME		450

extern int Endo_distance3d(Vector first, Vector second);
extern int Endo_intconstrain(int min, int max, int number);

enum tacgun_e {
	TAC_IDLE = 0,
	TAC_FIDGET,
	TAC_THROW1,
	TAC_HOLSTER,
	TAC_DRAW
};

#ifndef CLIENT_DLL

LINK_ENTITY_TO_CLASS( monster_tac, CTac );

void CTac :: Spawn( void )
{
	Precache( );
	SET_MODEL(ENT(pev), "models/w_tacb.mdl");
	pev->classname = MAKE_STRING( "monster_tac" );
	pev->angles.x = 180;
    pev->origin.z += 4.0; //fix model align problem
    pev->takedamage = DAMAGE_AIM;

	pev->movetype = MOVETYPE_FLY;
    pev->solid = SOLID_BBOX;

    //UTIL_SetSize( pev, Vector(-1.1,-1.1,0), Vector(1.1,1.1,1.1));
	UTIL_SetOrigin( pev, pev->origin );

	pev->renderamt = 255;
	EMIT_SOUND(ENT(pev), CHAN_VOICE, "weapons/place.wav", 1.0, ATTN_NORM);
	SetThink( &CTac :: Think );
	pev->nextthink = gpGlobals->time + 4.0;
	isup=false;
}

void CTac :: Precache( void )
{
	PRECACHE_MODEL("models/w_tac.mdl");
	PRECACHE_MODEL("models/w_tacb.mdl");
	PRECACHE_MODEL("models/w_tacs.mdl");
	PRECACHE_MODEL("models/w_tacp.mdl");
	PRECACHE_SOUND("weapons/tac.wav");
	PRECACHE_SOUND("weapons/tacs.wav");
	PRECACHE_SOUND("weapons/tacp.wav");
	PRECACHE_SOUND("weapons/tacact.wav");
	PRECACHE_SOUND("weapons/place.wav");
	PRECACHE_SOUND("weapons/invis.wav");
	m_usTac = PRECACHE_EVENT( 1, "events/tac.sc" );
    m_spriteTexture = PRECACHE_MODEL( "sprites/gammawave.spr" );
	m_iSpriteTexture = PRECACHE_MODEL( "sprites/gammawave.spr" );
}

void CTac :: Think( void  )
{
	pev->nextthink = gpGlobals->time + 0.1;

	if (!pLatch)
	{
	TraceResult trk;
	UTIL_TraceLine ( pev->origin, pev->origin + Vector(0,0,-24) * 300, ignore_monsters, ENT(pev), &trk );
	if (pev->origin.z - trk.vecEndPos.z != 12)
        pev->origin.z = trk.vecEndPos.z + 12;
	CBaseEntity *pObjectj = CBaseEntity::Instance( trk.pHit );
	if (pObjectj)
		pLatch = pObjectj;
	}
	else
	{
		if (!hasoffset)
		{
			offset.x = pev->origin.x - pLatch->pev->origin.x;
			offset.y = pev->origin.y - pLatch->pev->origin.y;
			offset.z = pev->origin.z - pLatch->pev->origin.z;
			hasoffset = true;
		}

		if (pev->movetype == MOVETYPE_FLY)
		{
		Vector ShouldBe;
		ShouldBe.x = pLatch->pev->origin.x + offset.x;
		ShouldBe.y = pLatch->pev->origin.y + offset.y;
		ShouldBe.z = pLatch->pev->origin.z + offset.z;

		pev->velocity = pLatch->pev->velocity;
        pev->origin = ShouldBe;
		}
	}

	if (pev->health < 1)
	{
		UTIL_Remove(this);
		return;
	}

	if (vett > gpGlobals->time)
		return;

    if (!isup)
	{
		int alltac=0,boglock=0,multis=0;
		CBaseEntity *pEntityx=NULL;
		while ((pEntityx = UTIL_FindEntityByClassname( pEntityx, "monster_tac" )) != NULL)
		{
			if (pEntityx != this)
			{
			alltac++;
			if (Endo_distance3d(pEntityx->pev->origin, pev->origin) < Endo_intconstrain(50, 8000, tacdist.value))
				multis++;
			if (Endo_distance3d(pEntityx->pev->origin, pev->origin) < 10)
				boglock++;
			}
		}

		if (multis > 2 || boglock > 1)
			UTIL_Remove(this);

	   switch ((int)pev->health)
	   {
	   case 30:
		   type=0;
		   SET_MODEL(ENT(pev), "models/w_tac.mdl");
		   break;
	   case 31:
		   type=1;
	       SET_MODEL(ENT(pev), "models/w_tacs.mdl");
		   break;
	   case 32:
		   type=2;
		   SET_MODEL(ENT(pev), "models/w_tacp.mdl");
		   break;
	   }
	   pev->movetype = MOVETYPE_FLY;
       pev->solid = SOLID_BBOX;
	   //UTIL_SetSize( pev, Vector(-1.1,-1.1,0), Vector(1.1,1.1,1.1));
	   EMIT_SOUND(ENT(pev), CHAN_VOICE, "weapons/tacact.wav", 1.0, ATTN_NORM);
       isup=true;
	   vett = gpGlobals->time + 1.0;
	   
	   if ( pev->owner )
		pevOwner = VARS( pev->owner );
	   else
		pevOwner = NULL;

 	   pev->owner = NULL; // can't traceline attack owner if this is set
	   return;
	}
	
    vett = gpGlobals->time + 0.3;

	 bool willfire, gotgood;
     
	 TraceResult tr, trm;
     CBaseEntity *pEntityx=NULL;
	 Vector ShootAnglez, ShootAnglezx;
	 Vector PlayerOrigin, Tangent;
	 Vector vecAiming, angler;
	 
	 willfire=false;
	 gotgood=false;
     int rangemod;
	 if (type==2)
		 rangemod=-50;
	 else
		 rangemod=0;

	 while ((pEntityx = (CBasePlayer *)UTIL_FindEntityByClassname( pEntityx, "player" )) != NULL && !gotgood)
	 {
		  willfire = true;
		  pev->owner = pEntityx->edict();
		  PlayerOrigin = pEntityx->pev->origin;
		  PlayerOrigin.z += 16; //players need higher offset

          ShootAnglezx = UTIL_VecToAngles(pev->origin - PlayerOrigin); //get tac to player angle
		  ShootAnglezx.y += 180;
		  UTIL_MakeVectors( ShootAnglezx );  //make angle relivant
		  vecAiming = gpGlobals->v_forward;

		  if (Endo_distance3d(pev->origin, PlayerOrigin) < 501 + rangemod) //max range is 500
		  {
		  if (pev->team == pEntityx->pev->team)  //dont shoot at allies
			  willfire=false;

		  if (type==1 && ((pEntityx->pev->velocity.x + pEntityx->pev->velocity.y) < 20)  )  //if stunner, dont fire at allready stunned players
			  willfire=false;

          if (pEntityx->pev->team == 0) //dont fire at spectators
			  willfire=false;

		  if (pEntityx->pev->friction == 0)  //dont fire at shielded players
			  willfire=false;

		  if (willfire)
		  {
		  UTIL_TraceLine ( pev->origin, pev->origin + vecAiming * (Endo_distance3d(pev->origin, PlayerOrigin)+12)/*8192*/, dont_ignore_monsters, ENT(pev), &tr );
		  UTIL_TraceLine ( pev->origin, pev->origin + vecAiming * 8192, dont_ignore_monsters, ENT(pev), &trm );
          
          if ((Endo_distance3d(pev->origin, PlayerOrigin) > Endo_distance3d(pev->origin, tr.vecEndPos)))
			  willfire=false;
		  }
		  if (Endo_distance3d(pev->origin, PlayerOrigin) > 500 + rangemod) //max range is 500
			  willfire=false;

		  if (willfire)
		  {
			  gotgood=true;
			  Tangent=PlayerOrigin;
              ShootAnglez = ShootAnglezx;
			  if (pEntityx->pev->renderamt < 255)
                  pEntityx->pev->renderamt = 255;
		  }
		  }
          else
		  willfire=false;

	 }

	 if (!(type==1) && !gotgood)
	 {
	 while ((pEntityx = UTIL_FindEntityInSphere( pEntityx, pev->origin, 550 + rangemod)) != NULL && !gotgood)
	 {
		  willfire = true;
		  pev->owner = pEntityx->edict();
		  PlayerOrigin = pEntityx->pev->origin;
		  PlayerOrigin.z += 2;

          ShootAnglezx = UTIL_VecToAngles(pev->origin - PlayerOrigin); //get tac to player angle
		  ShootAnglezx.y += 180;
		  UTIL_MakeVectors( ShootAnglezx );  //make angle relivant
		  vecAiming = gpGlobals->v_forward;

		  if (Endo_distance3d(pev->origin, PlayerOrigin) < 501 + rangemod) //max range is 500
		  {
		  if (pev->team == pEntityx->pev->team)  //dont fire at allies
			  willfire=false;

		  if (!pEntityx->pev->takedamage)  //dont fire at thats that cant be killed
			  willfire=false;

		  if (pEntityx->pev->health < 2)   //dont fire at corpses and otehr harmless things
			  willfire=false;

		  if (pEntityx->pev->friction == 0)  //dont fire at shielded players
			  willfire=false;

		  if (willfire)
		  {
		  UTIL_TraceLine ( pev->origin, pev->origin + vecAiming * (Endo_distance3d(pev->origin, PlayerOrigin)+8)/*8192*/, dont_ignore_monsters, ENT(pev), &tr );
		  UTIL_TraceLine ( pev->origin, pev->origin + vecAiming * 8192, dont_ignore_monsters, ENT(pev), &trm );
          
          if ((Endo_distance3d(pev->origin, PlayerOrigin) > Endo_distance3d(pev->origin, tr.vecEndPos)))
			  willfire=false;
		  }
		  if (Endo_distance3d(pev->origin, PlayerOrigin) > 500 + rangemod) //max range is 500
			  willfire=false;

		  if (willfire)
		  {
			  gotgood=true;
              ShootAnglez = ShootAnglezx;
		  }
		  }
		  else
          willfire=false;
	}
	}

    if (willfire)  //explode
	{
	//PLAYBACK_EVENT_FULL( 0, edict(), m_usTac, 0.0, (float *)&pev->origin, (float *)&ShootAnglez, 0.0, 0.0, 0, 0, 0, 1 );
    switch (type)
	{
	case 0:
	   RadiusDamage( tr.vecEndPos, pev, pevOwner, 20, CLASS_NONE, DMG_ENERGYBEAM );
	break;
	case 1:
	   RadiusDamage( tr.vecEndPos, pev, pevOwner, 1, CLASS_NONE, DMG_PARALYZE );
	   if ((CBasePlayer *)CBaseEntity::Instance(tr.pHit) && ((CBasePlayer *)CBaseEntity::Instance(tr.pHit))->IsPlayer())
	   {
		   ((CBasePlayer *)CBaseEntity::Instance(tr.pHit))->Ralenti = true;
		   ((CBasePlayer *)CBaseEntity::Instance(tr.pHit))->RalentiTime = gpGlobals->time - 3.0; 
	   }

	   MESSAGE_BEGIN( MSG_PAS, SVC_TEMPENTITY, tr.vecEndPos );
	   WRITE_BYTE( TE_BEAMCYLINDER );
	   WRITE_COORD( tr.vecEndPos.x);
	   WRITE_COORD( tr.vecEndPos.y);
	   WRITE_COORD( tr.vecEndPos.z - 15);
       WRITE_COORD( tr.vecEndPos.x);
	   WRITE_COORD( tr.vecEndPos.y);
	   WRITE_COORD( tr.vecEndPos.z + 15 + ( 100 / 2 ) / .2);
	   WRITE_SHORT( m_iSpriteTexture );
	   WRITE_BYTE( 0 ); // startframe
	   WRITE_BYTE( 0 ); // framerate
	   WRITE_BYTE( 1 ); // life
	   WRITE_BYTE( 30 ); // width
	   WRITE_BYTE( 0 ); // noise
       WRITE_BYTE( 255 ); //r
	   WRITE_BYTE( 255 ); //g
	   WRITE_BYTE( 0 ); //b
	   WRITE_BYTE( 200 ); //brightness
	   WRITE_BYTE( 0 ); // speed
	   MESSAGE_END();
    break;
	case 2:
	   RadiusDamage( tr.vecEndPos, pev, pevOwner, 23, CLASS_NONE, DMG_ENERGYBEAM );
    break;
	}
	pev->angles.y = 90 + ShootAnglez.y;

			#ifndef CLIENT_DLL
	            MESSAGE_BEGIN( MSG_BROADCAST, SVC_TEMPENTITY );  //beam effect on fire
		        WRITE_BYTE( TE_BEAMPOINTS );
				pev->origin.z -= 6.0;
		        WRITE_COORD(pev->origin.x);
		        WRITE_COORD(pev->origin.y);
		        WRITE_COORD(pev->origin.z);
				pev->origin.z += 6.0;
		        WRITE_COORD(trm.vecEndPos.x);
		        WRITE_COORD(trm.vecEndPos.y);
		        WRITE_COORD(trm.vecEndPos.z);
				WRITE_SHORT(m_spriteTexture );
		        WRITE_BYTE( 0 ); // framerate
		        WRITE_BYTE( 0 ); // framerate
		        WRITE_BYTE( 2 ); // life
			 
			 if (type==0)
			 {
				 WRITE_BYTE( 6 );  // width
		         WRITE_BYTE( 0 );   // noise
		         WRITE_BYTE( 255 );   // r, g, b
		         WRITE_BYTE( 0 );   // r, g, b
		         WRITE_BYTE( 0 );   // r, g, b
			 }
			 if (type==1)
			 {
				 WRITE_BYTE( 30 );  // width
		         WRITE_BYTE( RANDOM_LONG(3,6) );   // noise
		         WRITE_BYTE( 255 );   // r, g, b
		         WRITE_BYTE( 255 );   // r, g, b
		         WRITE_BYTE( 0 );   // r, g, b
			 }
			 if (type==2)
			 {
				 WRITE_BYTE( 15 );  // width
		         WRITE_BYTE( 9 );   // noise
		         WRITE_BYTE( 0 );   // r, g, b
		         WRITE_BYTE( 255 );   // r, g, b
		         WRITE_BYTE( 0 );   // r, g, b
			 }
		        WRITE_BYTE( 200);	// brightness
		        WRITE_BYTE( 0 );		// speed
	            MESSAGE_END();

		MESSAGE_BEGIN( MSG_PVS, SVC_TEMPENTITY, pev->origin);  //light effect on fire
		WRITE_BYTE(TE_DLIGHT);
		WRITE_COORD(pev->origin.x);	// X
		WRITE_COORD(pev->origin.y);	// Y
		WRITE_COORD(pev->origin.z);	// Z
		WRITE_BYTE( 3 );		// radius * 0.1
	         if (type==0)
			 {
				EMIT_SOUND(ENT(pev), CHAN_VOICE, "weapons/tac.wav", 1.0, ATTN_NORM);
		        WRITE_BYTE( 255 );   // r, g, b
				WRITE_BYTE( 0 );   // r, g, b
				WRITE_BYTE( 0 );   // r, g, b
			 }
	         if (type==1)
			 {
				EMIT_SOUND(ENT(pev), CHAN_VOICE, "weapons/tacs.wav", 1.0, ATTN_NORM);
		        WRITE_BYTE( 255 );   // r, g, b
				WRITE_BYTE( 255 );   // r, g, b
				WRITE_BYTE( 0 );   // r, g, b
			 }
			 if (type==2)
			 {
				EMIT_SOUND(ENT(pev), CHAN_VOICE, "weapons/tacp.wav", 1.0, ATTN_NORM);
		        WRITE_BYTE( 0 );   // r, g, b
				WRITE_BYTE( 255 );   // r, g, b
				WRITE_BYTE( 0 );   // r, g, b
			 }
		WRITE_BYTE( 12 );		// time * 10
		WRITE_BYTE( 0 );		// decay * 0.1
	    MESSAGE_END( );
#endif
	
	if (type!=2)
       vett = gpGlobals->time + 1.0;
	else
       vett = gpGlobals->time + 2.5;

	}
	

	if (type==2)
	{
	   if (!willfire)
		   runoff++;
       else
		   runoff = 0;

	   if (runoff > 4)
	   {
		  if (pev->renderamt > 254)
		  {
    	  EMIT_SOUND(ENT(pev), CHAN_VOICE, "weapons/invis.wav", 1.0, ATTN_NORM);
		  pev->rendermode = kRenderTransAlpha;
		  }
		  if (pev->renderamt > 0)
		  {
		  pev->renderamt -= 20;
		  if (pev->renderamt < 0)
			  pev->renderamt = 0;
		  }
	   }
	   else
	   {
		  pev->rendermode = kRenderNormal;
		  pev->renderamt = 255;
	   }
	}

	SetThink( &CTac ::Think );
}

void CTac :: Smoker( void )
{
	if (UTIL_PointContents ( pev->origin ) == CONTENTS_WATER)
	{
		UTIL_Bubbles( pev->origin - Vector( 64, 64, 64 ), pev->origin + Vector( 64, 64, 64 ), 100 );
	}
	else
	{
		MESSAGE_BEGIN( MSG_PVS, SVC_TEMPENTITY, pev->origin );
			WRITE_BYTE( TE_SMOKE );
			WRITE_COORD( pev->origin.x );
			WRITE_COORD( pev->origin.y );
			WRITE_COORD( pev->origin.z );
			WRITE_SHORT( g_sModelIndexSmoke );
			WRITE_BYTE( 25  );
			WRITE_BYTE( 12  ); // framerate
		MESSAGE_END();
	}
	UTIL_Remove( this );
}

int CTac :: TakeDamage( entvars_t *pevInflictor, entvars_t *pevAttacker, float flDamage, int bitsDamageType )
{
	if (pevAttacker->team != pev->team)
	{
	
	if (bitsDamageType & DMG_RADIATION)
	    return 0;

	if (!((bitsDamageType & DMG_STARGATE) || (bitsDamageType & DMG_CLUB) || (bitsDamageType & DMG_BLAST) || (bitsDamageType & DMG_ENERGYBEAM) || (bitsDamageType & DMG_BURN)))
	{
		UTIL_Sparks( pev->origin );
		Smoker();
     	flDamage = 0;
	}

	}
	else
		flDamage = 0;

return CBaseMonster::TakeDamage( pevInflictor, pevAttacker, flDamage, bitsDamageType );
}

#endif

LINK_ENTITY_TO_CLASS( weapon_tacgun, CTacgun );

void CTacgun::Spawn( )
{
	Precache( );
	m_iId = WEAPON_TACGUN;
	SET_MODEL(ENT(pev), "models/w_tacb.mdl");
	pev->frame = 0;
	pev->body = 3;
	//pev->sequence = TAC_DRAW;
	ResetSequenceInfo( );
	pev->framerate = 0;

	FallInit();// get ready to fall down

	m_iDefaultAmmo = 3;

#ifdef CLIENT_DLL
	if ( !bIsMultiplayer() )
#else
	if ( !g_pGameRules->IsDeathmatch() )
#endif
	{
		UTIL_SetSize(pev, Vector(-16, -16, 0), Vector(16, 16, 28) ); 
	}
}

void CTacgun::Precache( void )
{
	PRECACHE_MODEL ("models/v_tac.mdl");
	PRECACHE_MODEL ("models/p_tac.mdl");
	PRECACHE_MODEL ("models/w_tacb.mdl");
	UTIL_PrecacheOther( "monster_tac" );
}

int CTacgun::GetItemInfo(ItemInfo *p)
{
	p->pszName = STRING(pev->classname);
	p->pszAmmo1 = "Tacgun";
	p->iMaxAmmo1 = 3;
	p->pszAmmo2 = NULL;
	p->iMaxAmmo2 = -1;
	p->iMaxClip = WEAPON_NOCLIP;
	p->iSlot = 4;
	p->iPosition = 2;
	p->iId = m_iId = WEAPON_TACGUN;
	p->iWeight = TACGUN_WEIGHT;
	p->iFlags = ITEM_FLAG_LIMITINWORLD | ITEM_FLAG_EXHAUSTIBLE;

	return 1;
}

BOOL CTacgun::Deploy( )
{
		#ifndef CLIENT_DLL
	m_pPlayer->WeapDispSet(2);
	#endif
	//pev->body = 0;
	m_pPlayer->hudmodereset = gpGlobals->time + 0.4;
	m_pPlayer->hudmoder = 1;
	mode = 0;
	m_flTimeWeaponIdle = NULL;
	//trip
	return DefaultDeploy( "models/v_tac.mdl", "models/p_tac.mdl", TAC_DRAW, "trip" );
}


void CTacgun::Holster( int skiplocal /* = 0 */ )
{
	m_pPlayer->m_flNextAttack = UTIL_WeaponTimeBase() + 0.5;

	if (!m_pPlayer->m_rgAmmo[m_iPrimaryAmmoType])
	{
		// out of mines
		m_pPlayer->pev->weapons &= ~(1<<WEAPON_TACGUN);
		SetThink( &CBasePlayerItem::DestroyItem );
		pev->nextthink = gpGlobals->time + 0.1;
	}

	SendWeaponAnim( TAC_HOLSTER );
	EMIT_SOUND(ENT(m_pPlayer->pev), CHAN_WEAPON, "common/null.wav", 1.0, ATTN_NORM);
	m_pPlayer->hudmodereset = gpGlobals->time + 0.4;
}

void CTacgun::PrimaryAttack( void )
{
	if (m_pPlayer->gatetime > gpGlobals->time)
		return;

	if (m_pPlayer->pev->button & IN_JUMP)
		return;

	if (m_pPlayer->m_rgAmmo[m_iPrimaryAmmoType] <= 0)
		return;

	if (m_flNextPrimaryAttack > UTIL_WeaponTimeBase())
		return;

	UTIL_MakeVectors( m_pPlayer->pev->v_angle + m_pPlayer->pev->punchangle );
	Vector vecSrc	 = m_pPlayer->GetGunPosition( );
	Vector vecAiming = gpGlobals->v_forward;

	TraceResult tr;

	UTIL_TraceLine( vecSrc, vecSrc + vecAiming * 60, dont_ignore_monsters, ENT( m_pPlayer->pev ), &tr );

	int flags;
#ifdef CLIENT_WEAPONS
	flags = FEV_NOTHOST;
#else
	flags = 0;
#endif

	//PLAYBACK_EVENT_FULL( flags, m_pPlayer->edict(), m_usTripFire, 0.0, (float *)&g_vecZero, (float *)&g_vecZero, 0.0, 0.0, 0, 0, 0, 0 );

	if (tr.flFraction < 1.0)
	{
		CBaseEntity *pEntity = CBaseEntity::Instance( tr.pHit );
		if ( pEntity && !(pEntity->pev->flags & FL_CONVEYOR))
		{
			Vector angles = UTIL_VecToAngles( tr.vecPlaneNormal );
            #ifndef CLIENT_DLL
			CBaseEntity *pEnt = CBaseEntity::Create( "monster_tac", tr.vecEndPos + tr.vecPlaneNormal * 8, angles, m_pPlayer->edict() );
          
			int multis=0, boglock=0, alltac=0;
			CBaseEntity *pEntityx=NULL;
			while ((pEntityx = UTIL_FindEntityByClassname( pEntityx, "monster_tac" )) != NULL)
			{
				alltac++;
                if (Endo_distance3d(pEntityx->pev->origin, pEnt->pev->origin) < Endo_intconstrain(50, 8000, tacdist.value))
				   multis++;
				if (Endo_distance3d(pEntityx->pev->origin, pEnt->pev->origin) < 10)
				   boglock++;
			}
			TraceResult trk;
	        UTIL_TraceLine ( pEnt->pev->origin, pEnt->pev->origin + Vector(0,0,-24) * 300, ignore_monsters, ENT(pEnt->pev), &trk );
	        int floordistance = pEnt->pev->origin.z - trk.vecEndPos.z;
			//CBaseEntity *pObjectj = CBaseEntity::Instance( trk.pHit );

			if ((pEnt->pev->origin.z + 2 > m_pPlayer->pev->origin.z) || (multis > 2) || boglock > 1 || alltac > 10 || floordistance != 12 || pEntity->IsAlive() )
			{
				UTIL_Remove( pEnt );
			    if (multis > 2)
				{
					char sz[1024];
					ClientPrint( m_pPlayer->pev, HUD_PRINTCONSOLE, "%s\n", "#overflow_tacs", sz );
				}
			}
			else
			{
            pEnt->pev->health = 30 + mode;
			pEnt->pev->angles.y = m_pPlayer->pev->angles.y + 90;
			pev->nextthink = gpGlobals->time + 2.7;
			if (!strncmp(m_pPlayer->m_szTeamName,"Goa\'uld",7))
               pEnt->pev->team = 1;
			if (!strncmp(m_pPlayer->m_szTeamName,"Torri",5))
               pEnt->pev->team = 2;

			m_pPlayer->m_rgAmmo[m_iPrimaryAmmoType]--;

			// player "shoot" animation
			m_pPlayer->SetAnimation( PLAYER_ATTACK1 );
            SendWeaponAnim( TAC_THROW1 );
			}
            #endif
			if ( m_pPlayer->m_rgAmmo[m_iPrimaryAmmoType] <= 0 )
			{
				RetireWeapon();
				return;
			}
		}

	}
	m_pPlayer->hudmodereset = gpGlobals->time + 0.4;
	m_flNextPrimaryAttack = UTIL_WeaponTimeBase() + 0.5;
	pev->nextthink = gpGlobals->time + 0.1;
	m_flTimeWeaponIdle = UTIL_WeaponTimeBase() + UTIL_SharedRandomFloat( m_pPlayer->random_seed, 10, 15 );
	SetThink( &CTacgun::WeaponIdle );
	m_idlenext = NULL;
}

void CTacgun::SecondaryAttack( void )
{
	if (m_pPlayer->gatetime > gpGlobals->time)
		return;

	if (m_pPlayer->m_rgAmmo[m_iPrimaryAmmoType] <= 0)
		return;

	if (m_flNextPrimaryAttack > UTIL_WeaponTimeBase())
		return;

    mode++;
	if (mode > 2)
	  mode = 0;
    
	SendWeaponAnim( TAC_THROW1 );
    pev->nextthink = gpGlobals->time + 0.55;

    #ifndef CLIENT_DLL

	switch (mode)
	{
	case 0:
	m_pPlayer->hudmoder = 1;
	break;
	case 1:
	m_pPlayer->hudmoder = 2;
	break;
	case 2:
	m_pPlayer->hudmoder = 3;
	break;
	}
	#endif
	m_pPlayer->hudmodereset = gpGlobals->time + 0.55;
	m_flNextPrimaryAttack = UTIL_WeaponTimeBase() + 0.55;
	m_flTimeWeaponIdle = UTIL_WeaponTimeBase() + UTIL_SharedRandomFloat( m_pPlayer->random_seed, 7, 15 );
	SetThink( &CTacgun::WeaponIdle );
	m_idlenext = NULL;
}

void CTacgun::WeaponIdle( void )
{
	m_pPlayer->hudmodereset = gpGlobals->time + 0.4;

	if ( m_flNextPrimaryAttack > UTIL_WeaponTimeBase() )
		return;

	if ( m_pPlayer->m_rgAmmo[m_iPrimaryAmmoType] > 0 )
	{
/*		if (!m_idlenext || m_idlenext < UTIL_WeaponTimeBase())
		{*/
			SendWeaponAnim( TAC_IDLE );
/*			if (!neveragain && m_flTimeWeaponIdle < UTIL_WeaponTimeBase() && RANDOM_LONG(1,3) == 1)
			{
		        SendWeaponAnim( TAC_FIDGET );
		        m_idlenext = UTIL_WeaponTimeBase() + 0.6;
				neveragain = true;
			}*/
		//}
	}
	else
	{
		Holster();
		RetireWeapon();
		return;
	}
}
