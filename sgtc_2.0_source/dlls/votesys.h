//votesystem

class CVoteSys_Mode : public CBaseEntity
{
public:
	void Spawn( void ) { ClearVote(); SetThink(NULL);};
    void CastVoteMode(char *Caster, int Mode);
    void VoteEnd( void );
    void Message(char *text);
    void ClearVote( void );

    int voteset[32];
    char *votername[32];
	float nextvote;
	bool warning;
};