/* PostAnimCallback__9CardShootP4Moby -- 896 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Runs after the animation of the state in which Jack of All Trades throws cards. While he winds up,
 * an energy charge grows at each of his two hands. While he throws, and once the animation has
 * reached the time of the current shot, one card leaves each hand along the way he looks, one of
 * the two a little downwards when his move asks for it.
 *
 * Redundant in the retail code: the flat direction of the hand is calculated first, turned around
 * for the first hand and stored, then the direction of Jack replaces it before anything reads it.
 * When that hand direction has no flat length, the values that are turned around were never set.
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

typedef struct ANIM_Instance {
    char pad_00[0x4C];
} ANIM_Instance;

typedef struct EnergyChargeGroup {
    char pad_00[0x28];
} EnergyChargeGroup;

typedef struct EnergyEmitterConfig EnergyEmitterConfig;

typedef struct JackState {
    char pad_000[0x40];
    float scale;                    /* 0x040 */
    char pad_044[0xDC];
    int move;                       /* 0x120 */
    unsigned int anim;              /* 0x124 */
    ANIM_Instance *secondary;       /* 0x128 */
} JackState;

typedef struct Moby {
    MATRIX4 matrix;                 /* 0x00 */
    char pad_40[0x6];
    unsigned char phase;            /* 0x46 */
    char pad_47[0x11];
    JackState *state;               /* 0x58 */
    char pad_5C[0x14];
    float timer;                    /* 0x70 */
} Moby;

typedef struct CardShootData {
    char pad_00[0x14];
    EnergyChargeGroup groups[2];    /* 0x14 */
} CardShootData;

typedef struct Brain {
    char pad_00[0xC];
    CardShootData *data;            /* 0x0C */
    Moby *moby;                     /* 0x10 */
} Brain;

typedef struct CardShoot {
    void *next;                     /* 0x00 */
    Brain *brain;                   /* 0x04 */
} CardShoot;

extern const float D_L11_002C5D30[3];
extern const unsigned int D_L11_002C5D40[2];
extern const VEC3 D_L11_002C5D48[2];
extern const EnergyEmitterConfig D_L11_002C5CF0;
extern float g_FudgeOffFloor;

extern float sqrtf(float x);
extern int ANIM_HitEnd__FPC13ANIM_Instance(const ANIM_Instance *instance);
extern float MOBY_GetMobyAnimTime__FPC4Moby(const Moby *moby);
extern void MOBY_GetBoneWorldMatrix__FPC4MobyP7MATRIX4UibT3(const Moby *moby, MATRIX4 *m, unsigned int bone, int flag, int t);
extern void VEC_MulMat4Vec3__FP4VEC3PC7MATRIX4PC4VEC3(VEC3 *out, const MATRIX4 *m, const VEC3 *v);
extern void EnergyCharge_UpdateEmitter__FP17EnergyChargeGroupPC19EnergyEmitterConfigfPC4VEC3(EnergyChargeGroup *group, const EnergyEmitterConfig *config, float charge, const VEC3 *pos);
extern void JackCard_Launch__FPC4VEC3T0(const VEC3 *pos, const VEC3 *dir);

static __inline__ float Sqrt(float x)
{
    return sqrtf(x);
}

static __inline__ void Scale(VEC3 *out, const VEC4 *v, float scale)
{
    out->x = scale * v->x;
    out->y = scale * v->y;
    out->z = scale * v->z;
}

/* The direction of a vector on the ground, made as long as asked. */
static __inline__ void GroundDirection(VEC3 *out, const VEC4 *v, float length)
{
    float scale = v->x * v->x + v->z * v->z;

    if (scale < 9.53674316e-07f)
        return;
    scale = length / sqrtf(scale);
    out->x = scale * v->x;
    out->z = scale * v->z;
}

static __inline__ void NegateFlat(VEC3 *v)
{
    v->x = -v->x;
    v->z = -v->z;
}

static __inline__ void Normalize(VEC3 *v)
{
    float square = v->x * v->x + v->y * v->y + v->z * v->z;
    float scale;

    if (square < 9.53674316e-07f)
        return;
    scale = 1.0f / Sqrt(square);
    v->x *= scale;
    v->y *= scale;
    v->z *= scale;
}

void PostAnimCallback__9CardShootP4Moby(CardShoot *self, Moby *moby)
{
    JackState *state = moby->state;
    MATRIX4 mtx;

    if (state->anim == 14) {
        CardShootData *data = self->brain->data;
        unsigned int i;

        for (i = 0; i < 2; i++) {
            VEC3 pos;

            MOBY_GetBoneWorldMatrix__FPC4MobyP7MATRIX4UibT3(moby, &mtx, D_L11_002C5D40[i], 1, 1);
            VEC_MulMat4Vec3__FP4VEC3PC7MATRIX4PC4VEC3(&pos, &mtx, &D_L11_002C5D48[i]);
            pos.y += g_FudgeOffFloor;
            EnergyCharge_UpdateEmitter__FP17EnergyChargeGroupPC19EnergyEmitterConfigfPC4VEC3(&data->groups[i], &D_L11_002C5CF0,
                1.0f - moby->timer / 50.0f, &pos);
        }
    } else if (state->anim == 13) {
        if (ANIM_HitEnd__FPC13ANIM_Instance(state->secondary))
            moby->phase = 0;
        if (moby->phase < 3 && MOBY_GetMobyAnimTime__FPC4Moby(moby) >= D_L11_002C5D30[moby->phase]) {
            unsigned int i;

            for (i = 0; i < 2; i++) {
                VEC3 dir;

                MOBY_GetBoneWorldMatrix__FPC4MobyP7MATRIX4UibT3(moby, &mtx, D_L11_002C5D40[i], 1, 1);
                GroundDirection(&dir, &mtx.right, 1.0f);
                dir.y = 0.0f;
                if (i == 0)
                    NegateFlat(&dir);
                Scale(&dir, &moby->matrix.forward, 1.0f / state->scale);
                if ((state->move == 3 && i == 1) || (state->move == 4 && i == 0)) {
                    dir.y += -0.1f;
                    Normalize(&dir);
                }
                mtx.pos.y += g_FudgeOffFloor;
                JackCard_Launch__FPC4VEC3T0((const VEC3 *)&mtx.pos, &dir);
            }
        }
    }
}
