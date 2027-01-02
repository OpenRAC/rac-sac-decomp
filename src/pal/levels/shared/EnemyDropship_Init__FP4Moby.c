/* EnemyDropship_Init__FP4Moby -- 436 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Sets the dropship up: hover heights of the level, the reticles of its five
 * bombs and its first position over the floor.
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

extern int G_levelId;
extern int G_invalidSoundHandle;
extern char g_reticleDefaultParams[];
extern int VehicleChallengeController_GetCurrentChallenge__Fv(void);
extern void SetVisible__6ApeObjbT1(void *self, int visible, int recurse);
extern void Reticle_Init__FP7Reticle11ReticleTypeUiUiPC13ReticleParams(void *r, int type, unsigned a, unsigned b, const void *params);
extern int EnemyDropship_HoverOverFloorColSpace__FP4VEC3f(VEC3 *pos, float height);
extern void MatrixMulAssign__F17MatrixOpScaleEnumP7MATRIX4fff(int op, void *m, float x, float y, float z);

static __inline__ void Show(Moby *self, int visible)
{
    if (self->object != 0) {
        SetVisible__6ApeObjbT1(self->object, visible, 0);
    }
}

int EnemyDropship_Init__FP4Moby(Moby *self)
{
    EnemyDropshipData *data = self->data;
    EnemyDropshipContent *state = self->state;
    unsigned int i;

    self->field_78_16 = 2;
    if (data->section == 0 || data->trigger == 0) {
        return 0;
    }
    if (VehicleChallengeController_GetCurrentChallenge__Fv() == 2) {
        Show(self, 0);
        return -1;
    }
    Show(self, 1);
    if (G_levelId == 8) {
        state->minHoverHeight = 3.5f;
        state->hoverHeight = 4.5f;
        self->field_47 = 1;
    } else {
        state->minHoverHeight = 1.0f;
        state->hoverHeight = 2.0f;
        self->field_47 = 0;
    }
    for (i = 0; i < 5; i++) {
        Reticle_Init__FP7Reticle11ReticleTypeUiUiPC13ReticleParams(state->targets[i].reticle, 1, 0x19, 0x1A, g_reticleDefaultParams);
    }
    self->flags |= 0x20;
    self->pos.y += state->hoverHeight;
    EnemyDropship_HoverOverFloorColSpace__FP4VEC3f(&self->pos, state->hoverHeight);
    state->stateTimer = 375;
    state->climbSpeed = 0.0f;
    self->phase = 0;
    MatrixMulAssign__F17MatrixOpScaleEnumP7MATRIX4fff(0, self, 0.62f, 0.62f, 0.62f);
    state->sound = G_invalidSoundHandle;
    return 1;
}
