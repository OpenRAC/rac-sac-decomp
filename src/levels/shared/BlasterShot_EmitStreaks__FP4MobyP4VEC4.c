/* BlasterShot_EmitStreaks__FP4MobyP4VEC4 -- 528 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Emits the streaks behind a blaster shot from three points between its previous
 * position and the current one, fewer of them for the higher weapon levels.
 *
 * The retail code tests for level 2 again after it has already found level 3 or
 * higher, so the count of two is never used; the repeated test is kept.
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
    char pad_00[0x20];
    unsigned int level;         /* 0x20 */
    int unk_24;
    unsigned char fewer;        /* 0x28 */
} ShotState;

typedef struct {
    char pad_00[0x20];
    VEC4 forward;               /* 0x20 */
    VEC4 pos;                   /* 0x30 */
    char pad_40[0x18];
    ShotState *state;           /* 0x58 */
} Moby;

typedef struct {
    char pad_00[0x28];
    unsigned int color;         /* 0x28 */
} STREAK_Config;

typedef struct {
    VEC3 center;                /* 0x00 */
    float unk_0C;               /* 0x0C */
    float unk_10;               /* 0x10 */
    VEC3 axis;                  /* 0x14 */
    float minCosine;            /* 0x20 */
    const STREAK_Config *config; /* 0x24 */
} STREAK_ConeEmitter;

typedef struct {
    char pad_00[0x24];
    unsigned int streakColor;   /* 0x24 */
    char pad_28[0x20];
} ShotLevel;

extern int D_L03_00295268;
extern const ShotLevel D_L03_002D6638[];
extern STREAK_Config g_blasterShot_streak_conf;

extern void EmitParticles__FiPC18STREAK_ConeEmitteriff(int system, const STREAK_ConeEmitter *emitter, int count, float a, float b);

static __inline__ void Copy(VEC3 *out, const VEC4 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

static __inline__ void Negate(VEC3 *out, const VEC4 *in)
{
    out->x = -in->x;
    out->y = -in->y;
    out->z = -in->z;
}

void BlasterShot_EmitStreaks__FP4MobyP4VEC4(Moby *self, VEC4 *previous)
{
    STREAK_ConeEmitter emitter;
    ShotState *state;
    int count;

    if (D_L03_00295268 >= 0) {
        Copy(&emitter.center, &self->pos);
        emitter.unk_0C = 0.5f;
        emitter.unk_10 = 0.55f;
        Negate(&emitter.axis, &self->forward);
        emitter.minCosine = 0.98f;
        state = self->state;
        g_blasterShot_streak_conf.color = D_L03_002D6638[state->level].streakColor;
        emitter.config = &g_blasterShot_streak_conf;
        if (state->fewer && state->level >= 3) {
            count = state->level >= 2 ? 1 : 2;
        } else {
            count = 3;
        }
        EmitParticles__FiPC18STREAK_ConeEmitteriff(D_L03_00295268, &emitter, count, 0.0f, 0.0f);
        emitter.center.x = (self->pos.x - previous->x) * 0.3f + previous->x;
        emitter.center.y = (self->pos.y - previous->y) * 0.3f + previous->y;
        emitter.center.z = (self->pos.z - previous->z) * 0.3f + previous->z;
        EmitParticles__FiPC18STREAK_ConeEmitteriff(D_L03_00295268, &emitter, count, 0.0f, 0.0f);
        emitter.center.x = (self->pos.x - previous->x) * 0.6f + previous->x;
        emitter.center.y = (self->pos.y - previous->y) * 0.6f + previous->y;
        emitter.center.z = (self->pos.z - previous->z) * 0.6f + previous->z;
        EmitParticles__FiPC18STREAK_ConeEmitteriff(D_L03_00295268, &emitter, count, 0.0f, 0.0f);
    }
}
