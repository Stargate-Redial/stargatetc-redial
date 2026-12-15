// Endolaylith's Nerve Grenades!!
// SGTC Only


#include "extdll.h"
#include "util.h"
#include "cbase.h"
#include "monsters.h"
#include "weapons.h"
#include "nodes.h"
#include "player.h"
#include "gamerules.h"

#ifndef CLIENT_DLL
extern int Endo_distance3d(Vector first, Vector second);
extern float Endo_takefromlarger(int first, int second);
#endif

#define	HANDGRENADE_PRIMARY_VOLUME		450

enum nervegrenade_e {
	NERVEGRENADE_IDLE = 0,
	NERVEGRENADE_FIDGET,
	NERVEGRENADE_PINPULL,
	NERVEGRENADE_THROW1,	// toss
	NERVEGRENADE_THROW2,	// medium
	NERVEGRENADE_THROW3,	// hard
	NERVEGRENADE_HOLSTER,
	NERVEGRENADE_DRAW
};

LINK_ENTITY_TO_CLASS( weapon_nervegrenade, CNerveGrenade );

void CNerveGrenade::Spawn( )
{
Precache( );
m_iId = WEAPON_NERVEGRENADE;
SET_MODEL(ENT(pev), "models/w_nervegrenade.mdl");

pev->dmg = gSkillData.plrDmgHandGrenade;
m_iDefaultAmmo = 1;
FallInit();// get ready to fall down.
}

void CNerveGrenade::Precache( void )
{
PRECACHE_MODEL("models/w_nervegrenade.mdl");
PRECACHE_MODEL("models/v_nervegrenade.mdl");
PRECACHE_MODEL("models/p_nervegrenade.mdl");
PRECACHE_SOUND ("weapons/gasflow.wav");
PRECACHE_SOUND ("common/null.wav");
PRECACHE_SOUND ("player/cough1.wav");
PRECACHE_SOUND ("player/cough2.wav");
PRECACHE_SOUND ("player/cough3.wav");
}

int CNerveGrenade::GetItemInfo(ItemInfo *p)
{
p->pszName = STRING(pev->classname);
p->pszAmmo1 = "Nerve Grenade";
p->iMaxAmmo1 = 1;
p->pszAmmo2 = NULL;
p->iMaxAmmo2 = -1;
p->iMaxClip = WEAPON_NOCLIP;
p->iSlot = 6;
p->iPosition = 3;
p->iId = m_iId = WEAPON_NERVEGRENADE;
p->iWeight = HANDGRENADE_WEIGHT;
p->iFlags = 5;

return 1;
}

BOOL CNerveGrenade::Deploy( )
{
		#ifndef CLIENT_DLL
	m_pPlayer->WeapDispSet(2);
	#endif
//m_flReleaseThrow = -1;
m_flReleaseThrow = 0;
m_flStartThrow = 0;
m_drawanimtime = gpGlobals->time + 0.6;
return DefaultDeploy( "models/v_nervegrenade.mdl", "models/p_nervegrenade.mdl", NERVEGRENADE_DRAW, "crowbar" );
}
 
BOOL CNerveGrenade::CanHolster( void )
{
// can only holster hand grenades when not primed!
return ( !m_flStartThrow );
}

void CNerveGrenade::Holster( )
{
m_pPlayer->m_flNextAttack = gpGlobals->time + 0.5;
if (m_pPlayer->m_rgAmmo[m_iPrimaryAmmoType])
{
SendWeaponAnim( NERVEGRENADE_HOLSTER );
}
else
{
// no more grenades!
m_pPlayer->pev->weapons &= ~(1<<WEAPON_NERVEGRENADE);
SetThink( &CBasePlayerItem::DestroyItem );
pev->nextthink = gpGlobals->time + 0.1;
#ifndef CLIENT_DLL
g_pGameRules->GetNextBestWeapon( m_pPlayer, this );
#endif
}

EMIT_SOUND(ENT(m_pPlayer->pev), CHAN_BODY, "common/null.wav", 1.0, ATTN_NORM);
}


void CNerveGrenade::PrimaryAttack()
{
	if (m_pPlayer->gatetime > gpGlobals->time)
		return;

if (!m_flStartThrow && m_pPlayer->m_rgAmmo[m_iPrimaryAmmoType] > 0)
{
m_flStartThrow = gpGlobals->time;
m_flReleaseThrow = 0;

	#ifndef CLIENT_DLL
    m_pPlayer->SnagInvis();
    #endif

SendWeaponAnim( NERVEGRENADE_PINPULL );
m_flTimeWeaponIdle = gpGlobals->time + 0.5;
}
}
 
void CNerveGrenade::WeaponIdle( void )
{
if (m_pPlayer->m_rgAmmo[m_iPrimaryAmmoType] < 1 && m_flReleaseThrow < 0)
{
m_pPlayer->pev->weapons &= ~(1<<WEAPON_NERVEGRENADE);
SetThink( &CBasePlayerItem::DestroyItem );
pev->nextthink = gpGlobals->time + 0.1;
#ifndef CLIENT_DLL
g_pGameRules->GetNextBestWeapon( m_pPlayer, this );
#endif
}

if (m_flReleaseThrow == 0)
m_flReleaseThrow = gpGlobals->time;

if (m_flTimeWeaponIdle > gpGlobals->time)
return;

if (m_flStartThrow)
{
Vector angThrow = m_pPlayer->pev->v_angle + m_pPlayer->pev->punchangle;

if (angThrow.x < 0)
angThrow.x = -10 + angThrow.x * ((90 - 10) / 90.0);
else
angThrow.x = -10 + angThrow.x * ((90 + 10) / 90.0);

float flVel = (90 - angThrow.x) * 8;
if (flVel > 1000)
flVel = 1000;

m_pPlayer->m_rgAmmo[m_iPrimaryAmmoType]--;

#ifndef CLIENT_DLL

UTIL_MakeVectors( angThrow );

Vector vecSrc = m_pPlayer->pev->origin + m_pPlayer->pev->view_ofs + gpGlobals->v_forward * 16;

Vector vecThrow = gpGlobals->v_forward * flVel + m_pPlayer->pev->velocity;

// alway explode 3 seconds after the pin was pulled

CGrenade *pGrenade = GetClassPtr( (CGrenade *)NULL );
pGrenade->Spawn();
UTIL_SetOrigin( pGrenade->pev, vecSrc );
pGrenade->pev->movetype = MOVETYPE_TOSS;
pGrenade->pev->velocity = vecThrow;
pGrenade->pev->angles = UTIL_VecToAngles(pGrenade->pev->velocity);
pGrenade->pev->owner = ENT(m_pPlayer->pev);
pGrenade->pev->dmgtime = gpGlobals->time + 30;

pGrenade->SetThink( &CNerveGrenade::NerveThink );
pGrenade->pev->nextthink = gpGlobals->time + 0.1;
SET_MODEL(ENT(pGrenade->pev), "models/w_nervegrenade.mdl");

#endif

if (flVel < 500)
{
SendWeaponAnim( NERVEGRENADE_THROW1 );
}
else if (flVel < 1000)
{
SendWeaponAnim( NERVEGRENADE_THROW2 );
}
else
{
SendWeaponAnim( NERVEGRENADE_THROW3 );
}

// player "shoot" animation
m_pPlayer->SetAnimation( PLAYER_ATTACK1 );

m_flStartThrow = 0;
m_flNextPrimaryAttack = gpGlobals->time + 0.5;
m_flTimeWeaponIdle = gpGlobals->time + 0.5;

if ( !m_pPlayer->m_rgAmmo[m_iPrimaryAmmoType] )
{
// just threw last grenade
// set attack times in the future, and weapon idle in the future so we can see the whole throw
// animation, weapon idle will automatically retire the weapon for us.
m_flTimeWeaponIdle = m_flNextSecondaryAttack = m_flNextPrimaryAttack = gpGlobals->time + 0.5;// ensure that the animation can finish playing
}
return;
}
else if (m_flReleaseThrow > 0)
{
// we've finished the throw, restart.
m_flReleaseThrow = -1;

if (m_pPlayer->m_rgAmmo[m_iPrimaryAmmoType])
{
SendWeaponAnim( NERVEGRENADE_DRAW );
}
else
{
Holster();
RetireWeapon();
return;
}

return;
}

if (m_pPlayer->m_rgAmmo[m_iPrimaryAmmoType] && m_drawanimtime < gpGlobals->time)
{
int iAnim;
float flRand = RANDOM_FLOAT(0, 1);
if (flRand <= 0.75)
{
iAnim = NERVEGRENADE_IDLE;
m_flTimeWeaponIdle = gpGlobals->time + RANDOM_FLOAT ( 10, 15 );// how long till we do this again.
}
else
{
iAnim = NERVEGRENADE_FIDGET;
m_flTimeWeaponIdle = gpGlobals->time + 75.0 / 30.0;
}

SendWeaponAnim( iAnim );
}
}

void CNerveGrenade::NerveThink( void )
{
int span = 150;
pev->sequence = 3;
pev->nextthink = gpGlobals->time + 0.3;

if (pev->dmgtime < gpGlobals->time || ((pev->flags & FL_INWATER) && cannerve))
{
EMIT_SOUND(ENT(pev), CHAN_BODY, "common/null.wav", 1 , ATTN_NORM);
pev->velocity = Vector( 0, 0, 0 );

UTIL_Remove( this );
return;
}
 
#ifndef CLIENT_DLL

bool holdover = cannerve;
if (pev->flags & FL_ONGROUND)
    cannerve = true;

if (!holdover && cannerve)
{
    EMIT_SOUND(ENT(pev), CHAN_BODY, "weapons/gasflow.wav", 1, ATTN_NORM);
	pev->angles.x = 0;
}

if (cannerve)
{
// Make some nerve gas
	entvars_t *pevOwner;
	if ( pev->owner )
		pevOwner = VARS( pev->owner );
	else
		pevOwner = NULL;

int cobx, coby, cobz;

if (current < span)
     current += 5;

	    //RadiusDamage( pev->origin, pev, pevOwner, 1, current, CLASS_NONE, DMG_PARALYZE );

        CBaseEntity *pEntityxbb = NULL;
		CBasePlayer *pOther = NULL;
		while ((pEntityxbb = UTIL_FindEntityByClassname( pEntityxbb, "player" )) != NULL)
		{
			if (Endo_distance3d(pEntityxbb->pev->origin, pev->origin) < current && (Endo_takefromlarger(pEntityxbb->pev->origin.z, pev->origin.z) < current))
			{
				if (pevOwner->team != pEntityxbb->pev->team && pEntityxbb->pev->team > 0)
				{
                pOther = (CBasePlayer*)pEntityxbb;
				if ( (pOther->coughtime < gpGlobals->time) && pOther->IsAlive() )
				{
					switch (RANDOM_LONG(1,3))
					{
					case 1:
                       EMIT_SOUND(ENT(pOther->pev), CHAN_VOICE, "player/cough1.wav", 1, ATTN_NORM);
					   break;
					case 2:
                       EMIT_SOUND(ENT(pOther->pev), CHAN_VOICE, "player/cough2.wav", 1, ATTN_NORM);
					   break;
					case 3:
                       EMIT_SOUND(ENT(pOther->pev), CHAN_VOICE, "player/cough3.wav", 1, ATTN_NORM);
					   break;
					}
                    pOther->coughtime = gpGlobals->time + RANDOM_LONG(2,6);
				}

				if (pOther->stamina > 0)
				{
				pOther->stamina -= 50;
				if (pOther->stamina < 0)
					pOther->stamina = 0;
                pOther->UpdateStamina();
				}
                pOther->TakeDamage( pev, pevOwner, 1, DMG_PARALYZE );
				UTIL_ScreenFade( pOther, Vector(255,255,255), 0.1, 2.0, (100 + (100 - pOther->stamina)), 0x0000 );
				}
			}
		}

for ( int i = 0 ; i <= ((current / 6)/8)+1 ; i++ )
{

Vector cobber;
cobx = RANDOM_LONG(0 - current, current); coby = RANDOM_LONG(0 - current, current); cobz = RANDOM_LONG(-30, current-30);
cobber.x = pev->origin.x + cobx;
cobber.y = pev->origin.y + coby;
cobber.z = pev->origin.z + cobz;

while (Endo_distance3d(cobber, pev->origin) > current)
{
    cobx = RANDOM_LONG(0 - current, current); coby = RANDOM_LONG(0 - current, current); cobz = RANDOM_LONG(-30, current-30);
    cobber.x = pev->origin.x + cobx;
    cobber.y = pev->origin.y + coby;
    cobber.z = pev->origin.z + cobz;
}

MESSAGE_BEGIN( MSG_PVS, SVC_TEMPENTITY, pev->origin );
WRITE_BYTE( TE_SPRITE );
WRITE_COORD( cobber.x );
WRITE_COORD( cobber.y );
WRITE_COORD( cobber.z );
WRITE_SHORT( g_sModelIndexNerve );
WRITE_BYTE( (pev->dmg - 50) * 0.70 ); // scale * 10
WRITE_BYTE( 12 ); // framerate
MESSAGE_END();
pev->nextthink = gpGlobals->time + 0.1;
}
}
else
{
if (!(pev->flags & FL_INWATER))
{
MESSAGE_BEGIN( MSG_PVS, SVC_TEMPENTITY, pev->origin );
WRITE_BYTE( TE_SPRITE );
WRITE_COORD( pev->origin.x );
WRITE_COORD( pev->origin.y );
WRITE_COORD( pev->origin.z );
WRITE_SHORT( g_sModelIndexNerve );
WRITE_BYTE( (pev->dmg - 50) * 0.30 ); // scale * 10
WRITE_BYTE( 12 ); // framerate
MESSAGE_END();
pev->nextthink = gpGlobals->time + 0.1;
}
}
#endif 

}