/* GadgetBotChallenge_Init__FP4Moby -- 640 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Starts the challenge the controller has made active: puts its robot at the saved
 * checkpoint, gives it to the player and joins the enemy wave.
 */

typedef struct VEC3 {
    float x;                        /* 0x00 */
    float y;                        /* 0x04 */
    float z;                        /* 0x08 */
} VEC3;

typedef struct VEC4 {
    float x;                        /* 0x00 */
    float y;                        /* 0x04 */
    float z;                        /* 0x08 */
    float w;                        /* 0x0C */
} VEC4;

typedef struct MATRIX4 {
    VEC4 row[4];                    /* 0x00 */
} MATRIX4;

typedef struct Moby {
    MATRIX4 matrix;                 /* 0x00 */
    char pad_40[0x14];
    void *params;                   /* 0x54 */
    char pad_58[0xC];
    int flags;                      /* 0x64 */
    char pad_68[8];
    float timer;                    /* 0x70 */
    char pad_74[7];
    unsigned char group;            /* 0x7B */
} Moby;

typedef struct MobyLink {
    Moby *moby;                     /* 0x00 */
} MobyLink;

typedef struct ChallengeParams {
    MobyLink wave;                  /* 0x00 */
    MobyLink robot;                 /* 0x04 */
} ChallengeParams;

typedef struct RobotParams {
    Moby *start;                    /* 0x00 */
} RobotParams;

typedef struct ControllerParams {
    char pad_00[8];
    signed char groups[5];          /* 0x08 */
} ControllerParams;

typedef struct Checkpoint {
    MATRIX4 matrix;                 /* 0x00 */
    char pad_40[5];
    unsigned char valid;            /* 0x45 */
} Checkpoint;

typedef struct GlobalVars {
    char pad_00[0xF710];
    Checkpoint checkpoint;          /* 0xF710 */
} GlobalVars;

typedef struct LevelIdVar {
    int id;
} LevelIdVar;

struct PLAYER;

extern GlobalVars *pGV;
extern LevelIdVar G_levelId;
extern unsigned char D_L04_0033B02C;

extern Moby *GadgetBotController_GetInstance__Fv(void);
extern int GadgetBotController_GetActiveChallengeId__Fv(void);
extern int MOBY_InitMobyLink__FP8MobyLinkb(MobyLink *link, int optional);
extern struct PLAYER *DummyPlayer_GetPlayerFromMoby__FP4Moby(Moby *moby);
extern void PLAYER_Activate__FP6PLAYER(struct PLAYER *player);
extern void GadgetBotChallenge_EndChallenge__FP4Moby(Moby *self);
extern void EnemyWave_Add__FP4MobyT0PFP4Moby_v(Moby *wave, Moby *owner, void (*done)(Moby *));
extern unsigned int GLOBAL_GetFlagBit__FUiUc(unsigned int flag, unsigned char bit);

static __inline__ int FindChallenge(int group)
{
    ControllerParams *controller = GadgetBotController_GetInstance__Fv()->params;
    unsigned int i;

    for (i = 0; i < 5; i++) {
        if (group == controller->groups[i])
            return i;
    }
    return -1;
}

static __inline__ void CopyMatrix(MATRIX4 *out, const MATRIX4 *in)
{
    out->row[2].x = in->row[2].x;
    out->row[2].y = in->row[2].y;
    out->row[2].z = in->row[2].z;
    out->row[2].w = in->row[2].w;
    out->row[0].x = in->row[0].x;
    out->row[0].y = in->row[0].y;
    out->row[0].z = in->row[0].z;
    out->row[0].w = in->row[0].w;
    out->row[1].x = in->row[1].x;
    out->row[1].y = in->row[1].y;
    out->row[1].z = in->row[1].z;
    out->row[1].w = in->row[1].w;
    out->row[3].x = in->row[3].x;
    out->row[3].y = in->row[3].y;
    out->row[3].z = in->row[3].z;
    out->row[3].w = in->row[3].w;
}

/* The first challenge of a level is announced until its flag is set, the others always. */
static __inline__ void Announce(int level, unsigned int flag, unsigned char bit)
{
    if (G_levelId.id == level) {
        if (GadgetBotController_GetActiveChallengeId__Fv() == 0) {
            if (!GLOBAL_GetFlagBit__FUiUc(flag, bit))
                D_L04_0033B02C = 1;
        } else {
            D_L04_0033B02C = 0x80;
        }
    }
}

int GadgetBotChallenge_Init__FP4Moby(Moby *self)
{
    ChallengeParams *params = self->params;
    int challenge = FindChallenge(self->group);

    MOBY_InitMobyLink__FP8MobyLinkb(&params->wave, 0);
    if (MOBY_InitMobyLink__FP8MobyLinkb(&params->robot, 0)
        && (GadgetBotController_GetActiveChallengeId__Fv() == challenge
            || (GadgetBotController_GetActiveChallengeId__Fv() == -1 && challenge == 0))) {
        if (pGV->checkpoint.valid) {
            CopyMatrix(&((RobotParams *)params->robot.moby->params)->start->matrix,
                       &pGV->checkpoint.matrix);
        }
        PLAYER_Activate__FP6PLAYER(DummyPlayer_GetPlayerFromMoby__FP4Moby(params->robot.moby));
    }
    EnemyWave_Add__FP4MobyT0PFP4Moby_v(params->wave.moby, self,
                                       GadgetBotChallenge_EndChallenge__FP4Moby);
    self->timer = 0.0f;
    self->flags &= ~0x10;
    Announce(28, 31, 3);
    Announce(20, 29, 1);
    Announce(4, 24, 7);
    return 1;
}
