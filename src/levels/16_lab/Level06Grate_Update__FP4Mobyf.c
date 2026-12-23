/* Level06Grate_Update__FP4Mobyf -- 768 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Periodically squeezes small amoeboids out of the grate while the target stands
 * in its trigger, up to the limits on the total and on those alive at once.
 */

typedef struct {
    float x;
    float y;
    float z;
} VEC3;

typedef struct {
    float x;
    float y;
    float z;
    float w;
} VEC4;

typedef struct {
    VEC4 row[3];
    VEC3 pos;                               /* 0x30 */
    float field_3C;
} MATRIX4;

typedef struct Moby Moby;
typedef struct Trigger Trigger;
typedef struct GooSplashConfig { char pad_00[0x18]; } GooSplashConfig;

typedef struct Navigate {
    char pad_00[0x34];
} Navigate;

typedef struct Slot {
    Moby *moby;                             /* 0x00 */
    char pad_04[0x1C];
} Slot;

typedef struct GrateParams {
    Navigate navigate;                      /* 0x00 */
    Trigger *trigger;                       /* 0x34 */
    Moby *moby_38;                          /* 0x38 */
    Moby *moby_3C;                          /* 0x3C */
    Moby *moby_40;                          /* 0x40 */
    float interval;                         /* 0x44 */
    unsigned int burst;                     /* 0x48 */
    float chance;                           /* 0x4C */
    unsigned char field_50;                 /* 0x50 */
    unsigned int maxAlive;                  /* 0x54 */
    unsigned int total;                     /* 0x58 */
    unsigned int spawned;                   /* 0x5C */
} GrateParams;

struct Moby {
    MATRIX4 matrix;                         /* 0x00 */
    char pad_40[5];
    unsigned char mode;                     /* 0x45 */
    char pad_46[0xE];
    GrateParams *params;                    /* 0x54 */
    Slot *state;                            /* 0x58 */
    char pad_5C[0x14];
    float timer;                            /* 0x70 */
};

extern VEC3 D_L16_002B9778;
extern GooSplashConfig D_L16_002B9788;
extern GooSplashConfig D_L16_002B97A0;
extern int rand(void);
extern VEC3 *ENEMYTARGET_GetTargetPos__FUi(unsigned int index);
extern int TRIGGER_CheckPointInside__FPC7TriggerPC4VEC3(const Trigger *trigger, const VEC3 *point);
extern void GooSplash_Spawn__FP7MATRIX4PC15GooSplashConfig(MATRIX4 *matrix, const GooSplashConfig *config);
extern Moby *AmoeboidSmall_Bud__FP4MobyPC4VEC3T1P8NavigateT0N20bT7UiT7(Moby *parent, const VEC3 *from, const VEC3 *to, Navigate *navigate, Moby *a, Moby *b, Moby *c, int flag1, int flag2, unsigned int count, int flag3);
extern void AmoeboidSmall_AddController__FP4Moby(Moby *moby);

static __inline__ float RandomUnit(void)
{
    return rand() * 4.6566128730773926e-10f;
}

static __inline__ float RandomRange(float min, float max)
{
    return RandomUnit() * (max - min) + min;
}

static __inline__ void Set(VEC3 *v, float x, float y, float z)
{
    v->x = x;
    v->y = y;
    v->z = z;
}

static __inline__ void Copy(VEC3 *out, const VEC3 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

static __inline__ void AddTo(VEC3 *v, const VEC3 *d)
{
    v->x += d->x;
    v->y += d->y;
    v->z += d->z;
}

static __inline__ unsigned int CountUsed(Slot *slots)
{
    unsigned int used = 0;
    unsigned int i;

    for (i = 0; i < 12; i++) {
        if (slots[i].moby != 0) {
            used++;
        }
    }
    return used;
}

void Level06Grate_Update__FP4Mobyf(Moby *self, float dt)
{
    GrateParams *params = self->params;
    unsigned int i;

    if (params->spawned >= params->total) {
        return;
    }
    if (!TRIGGER_CheckPointInside__FPC7TriggerPC4VEC3(params->trigger, ENEMYTARGET_GetTargetPos__FUi(0))) {
        return;
    }
    self->timer -= dt;
    if (self->timer <= 0.0f) {
        if (params->moby_38 != 0 && params->moby_38->mode != 0) {
            return;
        }
        for (i = 0; i < params->burst; i++) {
            if (CountUsed(params->moby_3C->state) < params->maxAlive - i) {
                VEC3 from;
                VEC3 to;
                VEC3 offset;
                int big;

                Set(&offset, RandomRange(-0.5f, 0.5f), 0.0f, RandomRange(-0.5f, 0.5f));
                Copy(&from, &self->matrix.pos);
                AddTo(&from, &offset);
                AddTo(&from, &D_L16_002B9778);
                Copy(&to, &from);
                AddTo(&to, &offset);
                if (RandomUnit() <= params->chance) {
                    big = 1;
                    GooSplash_Spawn__FP7MATRIX4PC15GooSplashConfig(&self->matrix, &D_L16_002B97A0);
                } else {
                    big = 0;
                    GooSplash_Spawn__FP7MATRIX4PC15GooSplashConfig(&self->matrix, &D_L16_002B9788);
                }
                AmoeboidSmall_AddController__FP4Moby(AmoeboidSmall_Bud__FP4MobyPC4VEC3T1P8NavigateT0N20bT7UiT7(0, &from, &to, &params->navigate, params->moby_3C, params->moby_40, params->moby_38, params->field_50 != 0, big, 12, 0));
                params->spawned++;
            }
        }
        self->timer = params->interval;
    }
}
