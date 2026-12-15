/***
*
*	Copyright (c) 1996-2002, Valve LLC. All rights reserved.
*	
*	This product contains software technology licensed from Id 
*	Software, Inc. ("Id Technology").  Id Technology (c) 1996 Id Software, Inc. 
*	All Rights Reserved.
*
*   Use, distribution, and modification of this source code and/or resulting
*   object code is restricted to non-commercial enhancements to products from
*   Valve LLC.  All other use, distribution, or modification is prohibited
*   without written permission from Valve LLC.
*
****/
#include "../hud.h"
#include "../cl_util.h"
#include "event_api.h"

extern "C"
{
// HLDM
void EV_FireGlock1( struct event_args_s *args  );
void EV_FireGlock2( struct event_args_s *args  );
void EV_FireShotUsas( struct event_args_s *args  );
void EV_FireShotGunSingle( struct event_args_s *args  );
void EV_FireShotGunDouble( struct event_args_s *args  );
void EV_FireMP5( struct event_args_s *args  );
void EV_FireMP52( struct event_args_s *args  );
// modif
void EV_FireMain( struct event_args_s *args  );
void EV_MainCont( struct event_args_s *args  );
void EV_MainStop( struct event_args_s *args  );
void EV_FireMain2( struct event_args_s *args  );
void EV_FireReetou( struct event_args_s *args  );
void EV_FireReetou2( struct event_args_s *args  );
void EV_FireLance( struct event_args_s *args  );
void EV_Lance( struct event_args_s *args  );
void EV_FireBigLance( struct event_args_s *args  );
void EV_FireZata( struct event_args_s *args  );
void EV_FireZatb( struct event_args_s *args  );
void EV_Shield( struct event_args_s *args  );
void EV_FireEagle( struct event_args_s *args  );
void EV_Coujaf( struct event_args_s *args );
//void EV_FireSniper( struct event_args_s *args );
void EV_FireP90( struct event_args_s *args  );
void EV_FireP90lazer( struct event_args_s *args  );
void EV_FireM16( struct event_args_s *args  );
void EV_Couteau( struct event_args_s *args );
void EV_Batsup( struct event_args_s *args );
void EV_BatsupCont( struct event_args_s *args );
void EV_LarveFire( struct event_args_s *args );
void EV_FireInvis( struct event_args_s *args  );
void EV_FireZatarc( struct event_args_s *args  );
void EV_FireTac( struct event_args_s *args  );
void EV_Psg1Fire( struct event_args_s *args );// Psg1


//void EV_FirePython( struct event_args_s *args  );
//void EV_FireGauss( struct event_args_s *args  );
//void EV_SpinGauss( struct event_args_s *args  );
//void EV_Crowbar( struct event_args_s *args );
//void EV_FireCrossbow( struct event_args_s *args );
//void EV_FireCrossbow2( struct event_args_s *args );
void EV_FireRpg( struct event_args_s *args );
void EV_EgonFire( struct event_args_s *args );
void EV_EgonStop( struct event_args_s *args );
//void EV_HornetGunFire( struct event_args_s *args );
void EV_TripmineFire( struct event_args_s *args );
void EV_Tacfire( struct event_args_s *args );
//void EV_SnarkFire( struct event_args_s *args );


void EV_TrainPitchAdjust( struct event_args_s *args );
}

/*
======================
Game_HookEvents

Associate script file name with callback functions.  Callback's must be extern "C" so
 the engine doesn't get confused about name mangling stuff.  Note that the format is
 always the same.  Of course, a clever mod team could actually embed parameters, behavior
 into the actual .sc files and create a .sc file parser and hook their functionality through
 that.. i.e., a scripting system.

That was what we were going to do, but we ran out of time...oh well.
======================
*/
void Game_HookEvents( void )
{
	gEngfuncs.pfnHookEvent( "events/glock1.sc",					EV_FireGlock1 );
	gEngfuncs.pfnHookEvent( "events/glock2.sc",					EV_FireGlock2 );
	gEngfuncs.pfnHookEvent( "events/usas.sc",				    EV_FireShotUsas );
	gEngfuncs.pfnHookEvent( "events/spas.sc",				    EV_FireShotGunSingle );
	gEngfuncs.pfnHookEvent( "events/spas2.sc",				    EV_FireShotGunDouble );
	gEngfuncs.pfnHookEvent( "events/mp5.sc",					EV_FireMP5 );
	gEngfuncs.pfnHookEvent( "events/mp52.sc",					EV_FireMP52 );
	// modif
	gEngfuncs.pfnHookEvent( "events/main.sc",					EV_FireMain );
	gEngfuncs.pfnHookEvent( "events/main2.sc",					EV_FireMain2 );
	gEngfuncs.pfnHookEvent( "events/mainc.sc",					EV_MainCont );
	gEngfuncs.pfnHookEvent( "events/mains.sc",					EV_MainStop );
	gEngfuncs.pfnHookEvent( "events/reetou.sc",					EV_FireReetou );
	gEngfuncs.pfnHookEvent( "events/reetou2.sc",				EV_FireReetou2 );
	gEngfuncs.pfnHookEvent( "events/lance.sc",					EV_FireLance );	
	gEngfuncs.pfnHookEvent( "events/biglance.sc",				EV_FireBigLance );	
	gEngfuncs.pfnHookEvent( "events/lance2.sc",					EV_Lance );	
	gEngfuncs.pfnHookEvent( "events/zata.sc",					EV_FireZata );	
	gEngfuncs.pfnHookEvent( "events/zatb.sc",					EV_FireZatb );	
	gEngfuncs.pfnHookEvent( "events/shield.sc",					EV_Shield );
	gEngfuncs.pfnHookEvent( "events/eagle.sc",					EV_FireEagle );	
	gEngfuncs.pfnHookEvent( "events/coujaf.sc",					EV_Coujaf );
	gEngfuncs.pfnHookEvent( "events/batsup.sc",					EV_Batsup );
	gEngfuncs.pfnHookEvent( "events/batsup2.sc",				EV_BatsupCont );
//	gEngfuncs.pfnHookEvent( "events/sniper.sc",					EV_FireSniper );
	gEngfuncs.pfnHookEvent( "events/p90.sc",					EV_FireP90 );
	gEngfuncs.pfnHookEvent( "events/p90l.sc",					EV_FireP90lazer );
	gEngfuncs.pfnHookEvent( "events/m16.sc",					EV_FireM16 );
	gEngfuncs.pfnHookEvent( "events/couteau.sc",				EV_Couteau );
	gEngfuncs.pfnHookEvent( "events/larve.sc",					EV_LarveFire );
	gEngfuncs.pfnHookEvent( "events/invis.sc",					EV_FireInvis );
	gEngfuncs.pfnHookEvent( "events/zatarc.sc",					EV_FireZatarc );
	gEngfuncs.pfnHookEvent( "events/tac.sc",					EV_FireTac );
    gEngfuncs.pfnHookEvent( "events/psg1.sc",					EV_Psg1Fire ); // Psg1
	//
//	gEngfuncs.pfnHookEvent( "events/python.sc",					EV_FirePython );
//	gEngfuncs.pfnHookEvent( "events/gauss.sc",					EV_FireGauss );
//	gEngfuncs.pfnHookEvent( "events/gaussspin.sc",				EV_SpinGauss );
	gEngfuncs.pfnHookEvent( "events/train.sc",					EV_TrainPitchAdjust );
//	gEngfuncs.pfnHookEvent( "events/crowbar.sc",				EV_Crowbar );
//	gEngfuncs.pfnHookEvent( "events/crossbow1.sc",				EV_FireCrossbow );
//	gEngfuncs.pfnHookEvent( "events/crossbow2.sc",				EV_FireCrossbow2 );
	gEngfuncs.pfnHookEvent( "events/rpg.sc",					EV_FireRpg );
	gEngfuncs.pfnHookEvent( "events/beam_fire.sc",				EV_EgonFire );
	gEngfuncs.pfnHookEvent( "events/beam_stop.sc",				EV_EgonStop );
//	gEngfuncs.pfnHookEvent( "events/firehornet.sc",				EV_HornetGunFire );
	gEngfuncs.pfnHookEvent( "events/tripfire.sc",				EV_TripmineFire );
	gEngfuncs.pfnHookEvent( "events/tacfire.sc",				EV_Tacfire );
//	gEngfuncs.pfnHookEvent( "events/snarkfire.sc",				EV_SnarkFire );

}
