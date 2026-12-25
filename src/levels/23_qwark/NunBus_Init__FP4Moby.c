/* NunBus_Init__FP4Moby -- 364 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Sets the nun bus up: resolves its link, starts its jet effect at the exhaust,
 * blowing downwards, and clears its velocity and its sound handle.
 */

typedef struct VEC3 {
    float x;                    /* 0x00 */
    float y;                    /* 0x04 */
    float z;                    /* 0x08 */
} VEC3;

typedef struct VEC4 {
    float x;                    /* 0x00 */
    float y;                    /* 0x04 */
    float z;                    /* 0x08 */
    float w;                    /* 0x0C */
} VEC4;

typedef struct Moby {
    VEC4 row[4];                /* 0x00 */
    char pad_40[0x14];
    struct MobyLink *params;    /* 0x54 */
    struct NunBusState *state;  /* 0x58 */
} Moby;

typedef struct JET_Effect {
    char pad_00[0x68];
} JET_Effect;

typedef struct SoundHandle { int id; } SoundHandle;

typedef struct NunBusState {
    JET_Effect jet;             /* 0x00 */
    VEC3 velocity;              /* 0x68 */
    char pad_74[4];
    SoundHandle sound;          /* 0x78 */
} NunBusState;

extern const VEC3 D_L23_00244300;
extern char D_L23_003405F0[];
extern VEC3 g_zeroVec3;
extern SoundHandle G_invalidSoundHandle;
extern unsigned int MOBY_InitMobyLink__FP8MobyLinkb(struct MobyLink *link, int allow_missing);
extern void JET_EffectReset__FP10JET_EffectPC16JET_EffectConfigPC4VEC3T2(JET_Effect *effect,
    const void *config, const VEC3 *pos, const VEC3 *dir);

static __inline__ void CopyVector(VEC3 *out, const VEC3 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

static __inline__ void Negate(VEC3 *out, const VEC3 *in)
{
    out->x = -in->x;
    out->y = -in->y;
    out->z = -in->z;
}

/* out = base + axis * scale */
static __inline__ void AddScaled(VEC3 *out, const VEC3 *base, const VEC3 *axis, float scale)
{
    out->x = base->x + axis->x * scale;
    out->y = base->y + axis->y * scale;
    out->z = base->z + axis->z * scale;
}

/* Takes a point from the space of a moby to the world. */
static __inline__ void LocalToWorld(VEC3 *out, const Moby *moby, const VEC3 *v)
{
    AddScaled(out, (const VEC3 *)&moby->row[3], (const VEC3 *)&moby->row[0], v->x);
    AddScaled(out, out, (const VEC3 *)&moby->row[1], v->y);
    AddScaled(out, out, (const VEC3 *)&moby->row[2], v->z);
}

int NunBus_Init__FP4Moby(Moby *self)
{
    NunBusState *state = self->state;

    if (!MOBY_InitMobyLink__FP8MobyLinkb(self->params, 0)) {
        return 0;
    } else {
        VEC3 dir;
        VEC3 pos;

        Negate(&dir, (const VEC3 *)&self->row[2]);
        LocalToWorld(&pos, self, &D_L23_00244300);
        JET_EffectReset__FP10JET_EffectPC16JET_EffectConfigPC4VEC3T2(&state->jet, D_L23_003405F0, &pos, &dir);
        CopyVector(&state->velocity, &g_zeroVec3);
        state->sound = G_invalidSoundHandle;
        return 1;
    }
}
