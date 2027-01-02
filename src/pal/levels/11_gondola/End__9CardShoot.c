/* End__9CardShoot -- 256 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Ends the card throwing state: remembers it as the last attack, sets the
 * pause until the next one from the level's table, stops Jack's turning, takes
 * the throwing animation off and ends the glow at both hands.
 */

typedef struct PAR_Group {
    char pad_00[0x28];
} PAR_Group;

typedef struct ANIM_Secondary {
    char pad_00[0x4C];
} ANIM_Secondary;

typedef struct JackParams {
    char pad_00[0x8];
    float turnSpeed;                /* 0x08 */
    float turnAngle;                /* 0x0C */
    char pad_10[0xC];
    float field_1C;                 /* 0x1C */
    float field_20;                 /* 0x20 */
    float field_24;                 /* 0x24 */
} JackParams;

typedef struct JackState {
    char pad_000[0x24];
    void *lastAttack;               /* 0x024 */
    char pad_028[0x1C];
    int field_44;                   /* 0x044 */
    int delay;                      /* 0x048 */
    char pad_04C[0xDC];
    ANIM_Secondary secondary;       /* 0x128 */
} JackState;

typedef struct Moby {
    char pad_00[0x54];
    JackParams *params;             /* 0x54 */
    JackState *state;               /* 0x58 */
} Moby;

/* One entry for a first game and one for the replay mode. */
typedef struct JackDifficulty {
    int field_00;                   /* 0x00 */
    int delay;                      /* 0x04 */
    char pad_08[0x20];
} JackDifficulty;

typedef struct CardShootData {
    char pad_00[0x14];
    PAR_Group groups[2];            /* 0x14 */
} CardShootData;

typedef struct Brain {
    char pad_00[0xC];
    CardShootData *data;            /* 0x0C */
    Moby *moby;                     /* 0x10 */
} Brain;

typedef struct CardShoot {
    void *next;                     /* 0x00 */
    Brain *brain;                   /* 0x04 */
} CardShoot;

extern int D_L11_00284EAC;
extern const JackDifficulty D_L11_002C5C70[];

extern int GLOBALVARS_IsInReplayMode__Fv(void);
extern void ANIM_RemoveSecondary__FP4MobyP14ANIM_Secondary(Moby *moby, ANIM_Secondary *secondary);
extern int PAR_IsGroupDestroyed__FPC9PAR_Group(const PAR_Group *group);
extern void PAR_DestroyGroup__FP9PAR_Group(PAR_Group *group);

void End__9CardShoot(CardShoot *self)
{
    Moby *moby = self->brain->moby;
    CardShootData *data = self->brain->data;
    JackState *state = moby->state;
    JackParams *params = moby->params;
    unsigned int i;

    state->lastAttack = self;
    state->delay = D_L11_002C5C70[GLOBALVARS_IsInReplayMode__Fv()].delay + D_L11_00284EAC * 25;
    state->field_44 = D_L11_002C5C70[GLOBALVARS_IsInReplayMode__Fv()].field_00;
    params->field_1C = 0.0f;
    params->field_24 = 0.0f;
    params->field_20 = 0.0f;
    params->turnSpeed = 0.0f;
    params->turnAngle = 0.0f;
    ANIM_RemoveSecondary__FP4MobyP14ANIM_Secondary(moby, &state->secondary);
    for (i = 0; i < 2; i++) {
        if (!PAR_IsGroupDestroyed__FPC9PAR_Group(&data->groups[i]))
            PAR_DestroyGroup__FP9PAR_Group(&data->groups[i]);
    }
}
