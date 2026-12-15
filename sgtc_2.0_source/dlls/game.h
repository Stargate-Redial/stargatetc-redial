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

#ifndef GAME_H
#define GAME_H

extern void GameDLLInit( void );


extern cvar_t	displaysoundlist;

// multiplayer server rules
extern cvar_t	wpnC0;
extern cvar_t	wpnC1;
extern cvar_t	wpnC2;
extern cvar_t	wpnC3;
extern cvar_t	wpnC4;
extern cvar_t	wpnC5;
extern cvar_t	wpnC6;
extern cvar_t	wpnC7;
extern cvar_t	wpnC8;
extern cvar_t	wpnC9;
extern cvar_t	wpnC10;
extern cvar_t	wpnC11;
extern cvar_t	wpnC12;
extern cvar_t	wpnC13;
extern cvar_t	wpnC14;
extern cvar_t	wpnC15;
extern cvar_t	wpnC16;
extern cvar_t	wpnC17;
extern cvar_t	wpnC18;
extern cvar_t	wpnC19;
extern cvar_t	wpnC20;
extern cvar_t	wpnC21;
extern cvar_t	wpnC22;
extern cvar_t	wpnC23;
extern cvar_t	wpnC24;
extern cvar_t	wpnC25;
extern cvar_t	wpnC26;
extern cvar_t	wpnC27;

extern cvar_t   max_oniell;
extern cvar_t   max_carter;
extern cvar_t   max_jackson;
extern cvar_t   max_tealc;
extern cvar_t   max_commander;

extern cvar_t   max_syslord;
extern cvar_t   max_anubis;
extern cvar_t   max_jaffa;
extern cvar_t   max_serpent;
extern cvar_t   max_horus;

extern cvar_t   talentson;
extern cvar_t   oldzat;
extern cvar_t   allowmodevote;
extern cvar_t   camptime;
extern cvar_t   camperdist;
extern cvar_t   tourny;
extern cvar_t   truezat;
extern cvar_t   fadetoblack;
extern cvar_t	superguns;
extern cvar_t	killpoints;
extern cvar_t	vicpoints;
extern cvar_t	resetflagtime;
extern cvar_t	spawngrace;
extern cvar_t	particlelat;
extern cvar_t	weaponsel;
extern cvar_t	crazymode;
extern cvar_t	tacdist;
extern cvar_t	roundforce;
extern cvar_t	autobalance;
extern cvar_t	resetround;
extern cvar_t	roundspermap;
extern cvar_t	respawntime;
extern cvar_t	tickets;
extern cvar_t	gamemodex;
extern cvar_t	hpstruct;
extern cvar_t	teamplay;
extern cvar_t	fraglimit;
extern cvar_t	timelimit;
extern cvar_t	roundtime;
extern cvar_t	friendlyfire;
extern cvar_t	falldamage;
extern cvar_t	weaponstay;
extern cvar_t	forcerespawn;
extern cvar_t	flashlight;
extern cvar_t	aimcrosshair;
extern cvar_t	decalfrequency;
extern cvar_t	teamlist;
extern cvar_t	teamoverride;
extern cvar_t	defaultteam;
extern cvar_t	allow_spectators;
extern cvar_t	allowmonsters;

// Engine Cvars
extern cvar_t	*g_psv_gravity;
extern cvar_t	*g_psv_aim;
extern cvar_t	*g_footsteps;

#endif		// GAME_H
