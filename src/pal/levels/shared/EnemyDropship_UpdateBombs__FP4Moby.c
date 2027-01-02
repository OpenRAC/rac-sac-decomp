/* EnemyDropship_UpdateBombs__FP4Moby -- 532 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Runs the bombing: waits, opens the hatch, drops up to five bombs one after
 * the other, and closes the hatch once the last of them is done.
 */

typedef struct VEC3 { float x, y, z; } VEC3;

/* What the level data gives the dropship. */
typedef struct EnemyDropshipData {
    struct Moby *section;                   /* 0x00 */
    void *trigger;                          /* 0x04 */
    float bombDelay;                        /* 0x08 */
} EnemyDropshipData;

/* A bomb on its way, with the reticle that marks where it lands. */
typedef struct DropshipTarget {
    char pad_00[0x18];
    char reticle[0x2C];                     /* 0x18 */
} DropshipTarget;

typedef struct EnemyDropshipContent {
    char gridLinks[0x30];                   /* 0x000 */
    DropshipTarget targets[5];              /* 0x030 */
    int targetCount;                        /* 0x184 */
    VEC3 lastPos;                           /* 0x188 */
    float climbSpeed;                       /* 0x194 */
    int stateTimer;                         /* 0x198 */
    float hoverHeight;                      /* 0x19C */
    float minHoverHeight;                   /* 0x1A0 */
    char pad_1A4[8];
    int sound;                              /* 0x1AC */
} EnemyDropshipContent;

typedef struct Moby {
    char pad_00[0x30];
    VEC3 pos;                               /* 0x30 */
    char pad_3C[8];
    unsigned char form;                     /* 0x44 */
    unsigned char mode;                     /* 0x45 */
    unsigned char phase;                    /* 0x46 */
    unsigned char field_47;                 /* 0x47 */
    char pad_48[4];
    void *object;                           /* 0x4C */
    char pad_50[4];
    EnemyDropshipData *data;                /* 0x54 */
    EnemyDropshipContent *state;            /* 0x58 */
    char pad_5C[8];
    int flags;                              /* 0x64 */
    char pad_68[8];
    float timer;                            /* 0x70 */
    char pad_74[4];
    unsigned int field_78_0 : 16;           /* 0x78 */
    unsigned int field_78_16 : 4;
    unsigned int field_78_20 : 12;
} Moby;

extern void MOBY_BlendMobyAnim__FP4MobyUifbT3f(Moby *m, unsigned anim, float blend, int a, int b, float start);
extern int MOBY_CheckMobyAnimDone__FPC4Mobyb(const Moby *moby, int check_loop);
extern float MobyUtil_GetEnemyAttackDelayCoefficient__Fv(void);
extern float VehicleEnemy_GetPauseTimeModifier__Fv(void);
extern void EnemyDropship_CreateTarget__FPQ220EnemyDropshipContent6Target(DropshipTarget *target);
extern int EnemyDropship_UpdateTarget__FP4MobyPQ220EnemyDropshipContent6Target(Moby *self, DropshipTarget *target);

void EnemyDropship_UpdateBombs__FP4Moby(Moby *self)
{
    EnemyDropshipContent *state = self->state;

    self->timer -= 1.0f;
    switch (self->phase) {
    case 0:
        if (self->timer <= 0.0f) {
            self->phase = 1;
            MOBY_BlendMobyAnim__FP4MobyUifbT3f(self, 1, 0.125f, 0, 1, 0.0f);
        }
        break;
    case 1:
        if (MOBY_CheckMobyAnimDone__FPC4Mobyb(self, 1)) {
            EnemyDropship_CreateTarget__FPQ220EnemyDropshipContent6Target(&state->targets[0]);
            state->targetCount = 1;
            self->timer = 15.0f;
            self->phase = 2;
        }
        break;
    case 2: {
        int done = 0;
        int i;

        for (i = 0; i < state->targetCount; i++) {
            done = EnemyDropship_UpdateTarget__FP4MobyPQ220EnemyDropshipContent6Target(self, &state->targets[i]);
        }
        if (state->targetCount < 5) {
            self->timer -= 1.0f;
            if (self->timer <= 0.0f) {
                self->timer = 15.0f;
                EnemyDropship_CreateTarget__FPQ220EnemyDropshipContent6Target(&state->targets[state->targetCount]);
                state->targetCount++;
            }
        } else if (done) {
            self->phase = 0;
            MOBY_BlendMobyAnim__FP4MobyUifbT3f(self, 2, 0.125f, 0, 1, 0.0f);
            self->timer = MobyUtil_GetEnemyAttackDelayCoefficient__Fv() * 37.0f * VehicleEnemy_GetPauseTimeModifier__Fv();
        }
        break;
    }
    case 3:
        if (MOBY_CheckMobyAnimDone__FPC4Mobyb(self, 1)) {
            self->phase = 0;
        }
        break;
    }
}
