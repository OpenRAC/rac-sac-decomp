/* EnemyDropship_Update__FP4Mobyf -- 544 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Update of the dropship: it appears when the player enters its trigger, comes
 * down and bombs for a while, then climbs away and is removed.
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

extern Moby *g_cvPMoby;
extern Moby *g_vsPCurrentSection;
extern int VehicleSectionEnder_IsEnding__Fv(void);
extern int TRIGGER_CheckPointInside__FPC7TriggerPC4VEC3(const void *trigger, const void *point);
extern float MobyUtil_GetEnemyAttackDelayCoefficient__Fv(void);
extern float VehicleEnemy_GetPauseTimeModifier__Fv(void);
extern void MOBY_Reset__FP4Moby(Moby *moby);
extern void EnemyDropship_Create__FP4Moby(Moby *self);
extern void EnemyDropship_UpdateNormal__FP4Moby(Moby *self);
extern void EnemyDropship_UpdateBombs__FP4Moby(Moby *self);

static __inline__ void Vec3Copy(VEC3 *out, const VEC3 *v)
{
    out->x = v->x;
    out->y = v->y;
    out->z = v->z;
}

void EnemyDropship_Update__FP4Mobyf(Moby *self, float dt)
{
    EnemyDropshipData *data = self->data;
    EnemyDropshipContent *state = self->state;

    switch (self->mode) {
    case 0:
        if (g_vsPCurrentSection == data->section && !VehicleSectionEnder_IsEnding__Fv()) {
            if (TRIGGER_CheckPointInside__FPC7TriggerPC4VEC3(data->trigger, &g_cvPMoby->pos)) {
                self->mode = 1;
                self->flags &= ~0x20;
                self->timer = (int)(data->bombDelay * 25.0f) + MobyUtil_GetEnemyAttackDelayCoefficient__Fv() * 37.0f * VehicleEnemy_GetPauseTimeModifier__Fv();
                EnemyDropship_Create__FP4Moby(self);
            }
        }
        break;
    case 1:
        state->stateTimer--;
        if (state->stateTimer < 0.0f) {
            self->mode = 2;
            state->stateTimer = 125;
        }
        state->hoverHeight -= 1.0f / 25.0f;
        if (state->hoverHeight < state->minHoverHeight) {
            state->hoverHeight = state->minHoverHeight;
        }
        EnemyDropship_UpdateNormal__FP4Moby(self);
        EnemyDropship_UpdateBombs__FP4Moby(self);
        break;
    case 2:
        state->stateTimer--;
        if (state->stateTimer < 0.0f) {
            MOBY_Reset__FP4Moby(self);
            return;
        }
        state->climbSpeed += 2.0f * (1.0f / 25.0f) * (1.0f / 25.0f);
        state->hoverHeight += state->climbSpeed;
        EnemyDropship_UpdateNormal__FP4Moby(self);
        break;
    }
    Vec3Copy(&state->lastPos, &self->pos);
}
