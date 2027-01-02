/* Arena5Controller_ReleasePath__FP5Curve -- 732 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Gives an escape path back to the arena controller. The two conditions of the
 * challenge follow: one fails it once too many prisoners have reached an exit, the
 * other lets the bee mines loose and never fails it.
 */

typedef struct VEC3 {
    float x;                        /* 0x00 */
    float y;                        /* 0x04 */
    float z;                        /* 0x08 */
} VEC3;

typedef struct Curve Curve;
typedef struct PLAYER PLAYER;
typedef struct Trigger Trigger;
typedef struct Moby Moby;

typedef struct MATRIX4 {
    float row[4][4];                /* 0x00 */
} MATRIX4;

typedef struct MobyType {
    char pad_00[0x20];
    int (*damage)(Moby *moby, float amount, int type, int strength, const VEC3 *pos,
                  const VEC3 *dir, Moby *source);   /* 0x20 */
} MobyType;

struct Moby {
    char pad_00[0x20];
    VEC3 up;                        /* 0x20 */
    char pad_2C[4];
    VEC3 pos;                       /* 0x30 */
    char pad_3C[4];
    MobyType *type;                 /* 0x40 */
    char pad_44[0x10];
    void *params;                   /* 0x54 */
    void *state;                    /* 0x58 */
    char pad_5C[8];
    unsigned int flags;             /* 0x64 */
};

typedef struct SpawnedEnemy {
    Moby *moby;                     /* 0x00 */
    char pad_04[0x1C];
} SpawnedEnemy;

typedef struct ControllerParams {
    char pad_00[0x40];
    unsigned int escapeLimit[8];    /* 0x40 */
    char pad_60[0x38];
    Moby *spawner;                  /* 0x98 */
    Moby *waves[3];                 /* 0x9C */
    Curve *paths[12];               /* 0xA8 */
    char pad_D8[0x18];
    Trigger *exits[2];              /* 0xF0 */
    Trigger *warning;               /* 0xF8 */
    Moby *bees[2];                  /* 0xFC */
} ControllerParams;

typedef struct ControllerState {
    int round;                      /* 0x00 */
    char pad_04[8];
    int escaped;                    /* 0x0C */
    int warningDelay;               /* 0x10 */
    unsigned char pathTaken[12];    /* 0x14 */
} ControllerState;

typedef struct PlayerHolder {
    PLAYER *player;
} PlayerHolder;

extern Moby *D_L25_0029977C;
extern unsigned char D_L25_00299780;
extern PlayerHolder g_pActivePlayer;
extern const VEC3 G_UpVector;
extern int TRIGGER_CheckPointInside__FPC7TriggerPC4VEC3(const Trigger *trigger, const VEC3 *point);
extern void A5Controller_FocusCamOnce__FP4VEC3(VEC3 *pos);
extern void HUDHELP_showHelp__FPCciUibT3(const char *text, int id, unsigned int flags, int a3,
                                         int a4);
extern void HUDHELP_ForgetCurrentHelpWasShown__Fv(void);
extern int BeeMine_Spawn__FP6PLAYERPC7MATRIX4PC4VEC3T2fb(PLAYER *player, const MATRIX4 *matrix,
                                                         const VEC3 *pos, const VEC3 *dir,
                                                         float speed, int active);

/* Index of a path in the controller's list, -1 when it is not there. */
static __inline__ int FindPath(ControllerParams *params, Curve *path)
{
    int found = -1;
    int i;

    for (i = 0; i < 12; i++) {
        if (params->paths[i] == path) {
            found = i;
            break;
        }
    }
    return found;
}

void Arena5Controller_ReleasePath__FP5Curve(Curve *path)
{
    if (path != 0) {
        ControllerParams *params = D_L25_0029977C->params;
        ControllerState *state = D_L25_0029977C->state;

        state->pathTaken[FindPath(params, path)] = 0;
    }
}

/* Removes the prisoners who reached an exit; true once too many have escaped. */
int func_L25_0C1C08(Moby *source)
{
    ControllerState *state = D_L25_0029977C->state;
    ControllerParams *params = D_L25_0029977C->params;
    int i;

    for (i = 0; i < 12; i++) {
        SpawnedEnemy *spawned = &((SpawnedEnemy *)params->spawner->state)[i];
        Moby *enemy = spawned->moby;

        if (enemy != 0 && (enemy->flags & 0xF) == 1) {
            if (TRIGGER_CheckPointInside__FPC7TriggerPC4VEC3(params->exits[0], &enemy->pos)
                || TRIGGER_CheckPointInside__FPC7TriggerPC4VEC3(params->exits[1], &enemy->pos)) {
                if (enemy->type->damage != 0)
                    enemy->type->damage(enemy, 1.0e30f, 10, 4, &enemy->pos, &G_UpVector, source);
                state->escaped++;
            }
            if (state->warningDelay == 0
                && TRIGGER_CheckPointInside__FPC7TriggerPC4VEC3(params->warning, &enemy->pos)) {
                A5Controller_FocusCamOnce__FP4VEC3(&enemy->pos);
                HUDHELP_showHelp__FPCciUibT3(0, -0x1C2, 0xFFFFFFFF, 1, 0);
                HUDHELP_ForgetCurrentHelpWasShown__Fv();
                state->warningDelay = 500;
            }
            if (state->warningDelay != 0)
                state->warningDelay--;
        }
    }
    return state->escaped >= params->escapeLimit[state->round];
}

/* Lets the bee mines loose the first time and keeps the waves in their second mode. */
int func_L25_0C1DB0(Moby *source)
{
    ControllerParams *params = D_L25_0029977C->params;
    unsigned int i;

    if (!D_L25_00299780) {
        ControllerParams *bees;

        D_L25_00299780 = 1;
        bees = D_L25_0029977C->params;
        BeeMine_Spawn__FP6PLAYERPC7MATRIX4PC4VEC3T2fb(
            g_pActivePlayer.player, (const MATRIX4 *)bees->bees[0], &bees->bees[0]->pos,
            &bees->bees[0]->up, 0.1f, 1);
        BeeMine_Spawn__FP6PLAYERPC7MATRIX4PC4VEC3T2fb(
            g_pActivePlayer.player, (const MATRIX4 *)bees->bees[1], &bees->bees[1]->pos,
            &bees->bees[1]->up, 0.1f, 1);
    }
    for (i = 0; i < 3; i++)
        *(int *)params->waves[i]->params = 2;
    return 0;
}
