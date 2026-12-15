#define SF_ALL_STARTON		0x0002

class CBaseTrigger : public CBaseToggle
{
public:
	void EXPORT TeleportTouch ( CBaseEntity *pOther );
	void EXPORT ShelterTouch ( CBaseEntity *pOther );
	void EXPORT GTravelTouch ( CBaseEntity *pOther );
	void KeyValue( KeyValueData *pkvd );
	void EXPORT MultiTouch( CBaseEntity *pOther );
	void EXPORT HurtTouch ( CBaseEntity *pOther );
	void EXPORT CDAudioTouch ( CBaseEntity *pOther );
	void ActivateMultiTrigger( CBaseEntity *pActivator );
	void EXPORT MultiWaitOver( void );
	void EXPORT CounterUse( CBaseEntity *pActivator, CBaseEntity *pCaller, USE_TYPE useType, float value );
	void EXPORT ToggleUse ( CBaseEntity *pActivator, CBaseEntity *pCaller, USE_TYPE useType, float value );
	void InitTrigger( void );

	virtual int	ObjectCaps( void ) { return CBaseToggle :: ObjectCaps() & ~FCAP_ACROSS_TRANSITION; }

	int m_team;
};

class CTriggerMultiple : public CBaseTrigger
{
public:
	void Spawn( void );
	void Reset( void );
};

class CTriggerCapture : public CBaseTrigger
{
public:
	void Spawn( void );
	void Precache(void);

	void CaptureTouch( CBaseEntity *pOther );
    void Think( void );

	int team_controling, state, tau, goa, laststate, thecode;
	float cooldown;
	bool foundone;
};

class CSpecialTeleport : public CBaseTrigger
{
public:
	void Spawn( void );
	void TeleportTouch( CBaseEntity *pOther );
    void Think( void );
	void KeyValue( KeyValueData *pkvd );

	void Use( CBaseEntity *pActivator, CBaseEntity *pCaller, USE_TYPE useType, float value )
	{ 
		if (useType == USE_TOGGLE)
    		Disabled = !Disabled; 
		else if (useType == USE_ON)
            Disabled = false;
		else if (useType == USE_OFF)
			Disabled = true;
	};
    void Reset( void ) { Disabled = !(pev->spawnflags & SF_ALL_STARTON); };

	bool Disabled;
	const char *lasttarget;
	int Reverse, players;
	CBaseEntity *pStart;
	CBaseEntity *pTargetm;
};