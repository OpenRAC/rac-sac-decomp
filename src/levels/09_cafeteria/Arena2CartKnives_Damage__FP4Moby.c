/* Arena2CartKnives_Damage__FP4Moby -- 448 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Hurts every moby the flying knives touch, in the direction of their flight. Returns
 * whether anything was hit.
 * The result of each moby's damage function is not used.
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
    VEC4 right;                     /* 0x00 */
    VEC4 up;                        /* 0x10 */
    VEC4 forward;                   /* 0x20 */
    VEC4 pos;                       /* 0x30 */
} MATRIX4;

struct Moby;

typedef int (*DamageFunc)(struct Moby *moby, float amount, int type, int strength, const VEC4 *pos,
                          const VEC4 *direction, struct Moby *source);

typedef struct MobyType {
    char pad_00[0x20];
    DamageFunc damage;              /* 0x20 */
} MobyType;

typedef struct Moby {
    MATRIX4 matrix;                 /* 0x00 */
    MobyType *type;                 /* 0x40 */
    unsigned char form;             /* 0x44 */
    unsigned char mode;             /* 0x45 */
    unsigned char phase;            /* 0x46 */
    char pad_47[0xD];
    void *params;                   /* 0x54 */
    void *state;                    /* 0x58 */
    char pad_5C[8];
    unsigned int flags;             /* 0x64 */
    char pad_68[8];
    float timer;                    /* 0x70 */
    unsigned short drawFlags;       /* 0x74 */
} Moby;

typedef struct KnivesState {
    float scale;                    /* 0x00 */
    char pad_04[0x3C];
    VEC3 velocity;                  /* 0x40 */
} KnivesState;

extern int G_levelId;
extern int MOBYCOLL_FindMobysWithSphere__FPP4MobyiPC4VEC3fiii25MobyFormCollisionCategory(
    Moby **out, int max, const VEC3 *pos, float range, int formFlags, int typeFlags, int ignoreFlags,
    int category);
extern int GLOBALVARS_IsInReplayMode__Fv(void);
extern float ENEMYSTATS_GetAttackDamage__FUiUiUib(unsigned int enemy, unsigned int attack,
                                                  unsigned int level, int replay);
extern float sqrtf(float x);

static __inline__ void Normalize(VEC4 *v)
{
    float len2 = v->x * v->x + v->y * v->y + v->z * v->z;
    float inv;

    if (len2 < 9.5367431640625e-07f)
        return;
    inv = 1.0f / sqrtf(len2);
    v->x = v->x * inv;
    v->y = v->y * inv;
    v->z = v->z * inv;
}

static __inline__ void CopyVector(VEC4 *out, const VEC3 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

int Arena2CartKnives_Damage__FP4Moby(Moby *self)
{
    KnivesState *state = self->state;
    Moby *hits[32];
    int damaged = 0;
    int count = MOBYCOLL_FindMobysWithSphere__FPP4MobyiPC4VEC3fiii25MobyFormCollisionCategory(
        hits, 32, (const VEC3 *)&self->matrix.pos, state->scale * 0.15f, 0x29, 1, 2, 1);

    if (count != 0) {
        VEC4 direction;
        int i;

        direction.w = 1.0f;
        CopyVector(&direction, &state->velocity);
        Normalize(&direction);
        for (i = 0; i < count; i++) {
            Moby *hit = hits[i];
            MobyType *type = hit->type;

            if (type->damage != 0) {
                damaged = 1;
                type->damage(hit,
                             ENEMYSTATS_GetAttackDamage__FUiUiUib(0x1CE3049C, 0x1CE3049C, G_levelId,
                                                                  GLOBALVARS_IsInReplayMode__Fv()),
                             0, 1, &self->matrix.pos, &direction, self);
            }
        }
    }
    return damaged;
}
