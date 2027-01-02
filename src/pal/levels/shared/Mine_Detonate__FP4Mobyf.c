/* Mine_Detonate__FP4Mobyf -- 1124 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Explodes a mine: damages everything in the radius, throws out three bouncers when
 * that mod is installed, and leaves the mine burning or destroys it.
 */

typedef struct {
    float x;
    float y;
    float z;
} VEC3;

typedef struct {
    unsigned int word_00;
    unsigned int word_04;
} SOUND_ASSET_HANDLE;

typedef struct Moby Moby;

typedef struct PLAYER PLAYER;

typedef struct {
    Moby *launcher;             /* 0x000 */
    Moby *target;               /* 0x004 */
    VEC3 velocity;              /* 0x008 */
    char pad_14[0x3C - 0x14];
    float unk_3C;               /* 0x03C */
    unsigned int level;         /* 0x040 */
    float launchFrame;          /* 0x044 */
    unsigned char hasMod22;     /* 0x048 */
    unsigned char hasMod23;     /* 0x049 */
    char pad_4A[0x1D0 - 0x4A];
    unsigned int sound;         /* 0x1D0 */
} MineState;

struct Moby {
    char pad_00[0x30];
    VEC3 pos;                   /* 0x30 */
    char pad_3C[0x45 - 0x3C];
    unsigned char mode;         /* 0x45 */
    char pad_46[0x58 - 0x46];
    MineState *state;           /* 0x58 */
    char pad_5C[8];
    unsigned int flags;         /* 0x64 */
    char pad_68[8];
    float timer;                /* 0x70 */
};

typedef struct {
    int mode;                   /* 0x00 */
    float value;                /* 0x04 */
    int unk_08;                 /* 0x08 */
    int unk_0C;                 /* 0x0C */
} DamageInfo;

extern PLAYER *g_pActivePlayer;
extern unsigned int g_frameCount;
extern DamageInfo g_weaponstats_damageInfo[];
extern const VEC3 G_UpVector;
extern SOUND_ASSET_HANDLE D_L03_003DA688;

extern int rand(void);
extern float cosf(float x);
extern float sinf(float x);
extern float sqrtf(float x);
extern void MOBY_DestroyMobyCompletely__FP4Mobyb(Moby *moby, int flag);
extern unsigned int MOBY_PlaySound__FP4MobyRC18SOUND_ASSET_HANDLEffbfUcT4(Moby *moby, const SOUND_ASSET_HANDLE *sound, float volume, float pitch, int loop, float distance, unsigned char priority, int flag);
extern void FIRECRACKER_Emit__F27FIRECRACKER_SortedBuiltinIDPC4VEC3(unsigned int id, const VEC3 *pos);
extern int WEAPONSTAT_DamageMobysInSphere__FPC4VEC3f17WEAPSTAT_DamageIDP4MobyfP6PLAYERUiiiiT0Pb(const VEC3 *center, float radius, int damageId, Moby *source, float damage, PLAYER *player, unsigned int gadget, int mask, int a7, int a8, const VEC3 *dir, unsigned char *hit);
extern void RotateVec3__FP4VEC3PC4VEC3T1ff(VEC3 *out, const VEC3 *v, const VEC3 *axis, float sine, float cosine);
extern Moby *MineBouncer_Spawn__FP4MobyPC4VEC3f(Moby *self, const VEC3 *dir, float level);
extern void Mine_StartBurning__FP4Moby(Moby *self);

static __inline__ float GetDamage(int id)
{
    DamageInfo *info = &g_weaponstats_damageInfo[id];

    switch (info->mode) {
    case 2:
        return info->value * 0.5f;
    case 0:
    case 1:
    default:
        return info->value;
    }
}

static __inline__ const float *Min(const float *a, const float *b)
{
    return *a < *b ? a : b;
}

static __inline__ float AddShare(float value, float share)
{
    return share * value + value;
}

static __inline__ float RandFloat(void)
{
    return (float)rand() * (1.0f / 2147483648.0f);
}

static __inline__ void Scale(VEC3 *out, const VEC3 *in, float scale)
{
    out->x = scale * in->x;
    out->y = scale * in->y;
    out->z = scale * in->z;
}

static __inline__ void Normalize(VEC3 *out, const VEC3 *in)
{
    float length = sqrtf(in->x * in->x + in->y * in->y + in->z * in->z);

    Scale(out, in, 1.0f / length);
}

static __inline__ float AngleAt(float start, float step, unsigned int index)
{
    return start + index * step;
}

static __inline__ float *At(VEC3 *v, int axis)
{
    return &(&v->x)[axis];
}

/* Picks a random direction around the vertical with a slight rise. */
static __inline__ void RandomDirection(VEC3 *out)
{
    float angle;

    *At(out, 1) = 0.3f;
    angle = RandFloat() * 2.0f * 3.14159274f;
    *At(out, 0) = cosf(angle);
    *At(out, 2) = sinf(angle);
    Normalize(out, out);
}

static __inline__ void Rotate(VEC3 *out, const VEC3 *v, const VEC3 *axis, float angle)
{
    float cosine = cosf(angle);
    float sine = sqrtf(1.0f - cosine * cosine);

    if (angle < 0.0f)
        sine = -sine;
    RotateVec3__FP4VEC3PC4VEC3T1ff(out, v, axis, sine, cosine);
}

void Mine_Detonate__FP4Mobyf(Moby *self, float radius)
{
    PLAYER *player = g_pActivePlayer;
    MineState *state = self->state;
    int damageId;
    float damage;

    if (self->mode == 4) {
        MOBY_DestroyMobyCompletely__FP4Mobyb(self, 1);
        return;
    }
    MOBY_PlaySound__FP4MobyRC18SOUND_ASSET_HANDLEffbfUcT4(self, &D_L03_003DA688, 1.0f, 1.0f, 1, 1.0f, 0, 0);
    FIRECRACKER_Emit__F27FIRECRACKER_SortedBuiltinIDPC4VEC3(0x29, &self->pos);
    damageId = state->level + 0x89;
    damage = GetDamage(damageId);
    if (state->level >= 3) {
        float age = ((float)g_frameCount - state->launchFrame) * (1.0f / 25.0f);
        float limit = 10.0f;

        damage = AddShare(damage, *Min(&age, &limit) * 0.1f * 2.0f);
    }
    WEAPONSTAT_DamageMobysInSphere__FPC4VEC3f17WEAPSTAT_DamageIDP4MobyfP6PLAYERUiiiiT0Pb(&self->pos, radius, damageId, self, damage, player, 9, 0x69, 1, 2, 0, 0);
    if (state->hasMod22) {
        VEC3 dir;
        VEC3 bounce;
        const VEC3 *axis;
        unsigned int i;

        RandomDirection(&dir);
        axis = &G_UpVector;
        for (i = 0; i < 3; i++) {
            Rotate(&bounce, &dir, axis, AngleAt(-3.14159274f, 2.09439516f, i));
            MineBouncer_Spawn__FP4MobyPC4VEC3f(self, &bounce, state->level);
        }
    }
    if (state->hasMod23) {
        self->mode = 4;
        self->timer = 125.0f;
        self->flags |= 0x20;
        Mine_StartBurning__FP4Moby(self);
    } else {
        MOBY_DestroyMobyCompletely__FP4Mobyb(self, 1);
        self->flags |= 0x20;
    }
}
