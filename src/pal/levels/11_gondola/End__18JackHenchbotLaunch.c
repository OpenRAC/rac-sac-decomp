/* End__18JackHenchbotLaunch -- 136 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Ends the henchbot launch: it is recorded as the last attack and the delay and the
 * duration of the next move are read from the table of the play mode.
 */

typedef struct JackData {
    char pad_00[0x24];
    void *lastAttack;           /* 0x24 */
    char pad_28[0x1C];
    int unk_44;                 /* 0x44 */
    int unk_48;                 /* 0x48 */
    char pad_4C[0x0C];
    unsigned char canLaunch;    /* 0x58 */
} JackData;

typedef struct Moby {
    char pad_00[0x58];
    JackData *state;            /* 0x58 */
} Moby;

typedef struct StateOwner {
    char pad_00[0x10];
    Moby *moby;                 /* 0x10 */
} StateOwner;

typedef struct JackHenchbotLaunch {
    int field_00;
    StateOwner *owner;          /* 0x04 */
} JackHenchbotLaunch;

typedef struct JackTimes {
    char pad_00[0x20];
    int unk_20;                 /* 0x20 */
    int unk_24;                 /* 0x24 */
} JackTimes;

extern int D_L11_00284EAC;
extern JackTimes D_L11_002C5C70[];
extern int GLOBALVARS_IsInReplayMode__Fv(void);

void End__18JackHenchbotLaunch(JackHenchbotLaunch *self)
{
    JackData *state = self->owner->moby->state;

    state->canLaunch = 0;
    state->lastAttack = self;
    state->unk_48 = D_L11_002C5C70[GLOBALVARS_IsInReplayMode__Fv()].unk_24 + D_L11_00284EAC * 25;
    state->unk_44 = D_L11_002C5C70[GLOBALVARS_IsInReplayMode__Fv()].unk_20;
}
