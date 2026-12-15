
#include <stdlib.h>
#include "extdll.h"
#include "util.h"
#include "cbase.h"
#include "player.h"
#include "saverestore.h"
#include "trains.h"			// trigger_camera has train functionality
#include "gamerules.h"
#include "triggers.h"

extern void SetMovedir(entvars_t* ev);

LINK_ENTITY_TO_CLASS( func_door2, CBaseDoor );

CBaseToggle::KeyValue( KeyValueData *pkvd )
{

}