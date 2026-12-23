/* KlunkGadetbot_PostAnim__FP4Moby -- 388 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Runs after the animation of a Klunk gadgetbot: puts the flames of its jet at the tail bone
 * and updates its effects.
 */

typedef struct { float x, y, z; } VEC3;
typedef struct { float x, y, z, w; } __attribute__((aligned(16))) VEC4;
typedef struct { VEC4 row[4]; } MATRIX4;

typedef struct FlameEmitter {
    VEC3 velocity;                          /* 0x00 */
    char pad_0C[8];
    const MATRIX4 *matrix;                  /* 0x14 */
} FlameEmitter;

typedef struct FireCard {
    char pad_00[0x18];
    FlameEmitter emitter;                   /* 0x18 */
    char pad_30[0x20];
} FireCard;

typedef struct EffectCallbackManager {
    int unk_00;                             /* 0x00 */
} EffectCallbackManager;

typedef struct GadgetbotState {
    char pad_000[0x58];
    FireCard flames[8];                     /* 0x058 */
    EffectCallbackManager effects;          /* 0x2D8 */
} GadgetbotState;

typedef struct Moby {
    MATRIX4 matrix;                         /* 0x00 */
    char pad_40[0x18];
    GadgetbotState *state;                  /* 0x58 */
} Moby;

extern float D_L30_00298C50;
extern VEC3 D_L30_00298C58;

extern void MOBY_GetBoneWorldPos__FPC4MobyP4VEC3UibT3(const Moby *moby, VEC3 *pos, unsigned int bone, int a, int b);
extern void FireCard_Update__FP8FireCardb(FireCard *card, int first);
extern void PostAnimCallback__21EffectCallbackManagerP4Moby(EffectCallbackManager *manager, Moby *moby);

static __inline__ void Copy(VEC4 *out, const VEC4 *a)
{
    out->x = a->x;
    out->y = a->y;
    out->z = a->z;
}

static __inline__ void AddScaled(VEC4 *out, const VEC3 *a, const VEC4 *b, float scale)
{
    out->x = a->x + b->x * scale;
    out->y = a->y + b->y * scale;
    out->z = a->z + b->z * scale;
}

static __inline__ void Scale(VEC3 *out, const VEC3 *a, float scale)
{
    out->x = a->x * scale;
    out->y = a->y * scale;
    out->z = a->z * scale;
}

static __inline__ void SetEmitter(FlameEmitter *emitter, const MATRIX4 *matrix, const VEC3 *velocity)
{
    emitter->matrix = matrix;
    emitter->velocity.x = velocity->x;
    emitter->velocity.y = velocity->y;
    emitter->velocity.z = velocity->z;
}

void KlunkGadetbot_PostAnim__FP4Moby(Moby *self)
{
    GadgetbotState *state = self->state;
    VEC3 pos;
    MATRIX4 matrix;
    VEC3 velocity;
    unsigned int i;

    MOBY_GetBoneWorldPos__FPC4MobyP4VEC3UibT3(self, &pos, 1, 1, 0);
    AddScaled(&matrix.row[3], &pos, &self->matrix.row[2], D_L30_00298C50);
    Copy(&matrix.row[0], &self->matrix.row[0]);
    Copy(&matrix.row[1], &self->matrix.row[1]);
    Copy(&matrix.row[2], &self->matrix.row[2]);
    Scale(&velocity, &D_L30_00298C58, -0.2f);
    for (i = 0; i < 8; i++) {
        FireCard *card = &state->flames[i];

        SetEmitter(&card->emitter, &matrix, &velocity);
        FireCard_Update__FP8FireCardb(card, i == 0);
    }
    PostAnimCallback__21EffectCallbackManagerP4Moby(&state->effects, self);
}
