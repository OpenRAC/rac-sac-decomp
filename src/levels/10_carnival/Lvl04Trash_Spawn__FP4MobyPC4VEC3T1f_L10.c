/* Lvl04Trash_Spawn__FP4MobyPC4VEC3T1f -- 784 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Creates a piece of trash a given distance along a direction, throws it that way with
 * a random spin and shows only one of its four models, picked at random. The position is
 * first set to the given point and then overwritten with the moved one, as in the retail.
 */

typedef struct VEC3 {
    float x;
    float y;
    float z;
} VEC3;

typedef struct VEC4 {
    float x;
    float y;
    float z;
    float w;
} VEC4;

typedef struct MATRIX4 {
    VEC4 right; /* 0x00 */
    VEC4 up; /* 0x10 */
    VEC4 forward; /* 0x20 */
    VEC4 pos; /* 0x30 */
} MATRIX4;

struct BALLPHYSICS_Dispatcher;
struct BALLPHYSICS_Config;

typedef struct BALLPHYSICS_Body {
    char pad_00[0x38];
} BALLPHYSICS_Body;

typedef struct TrashState {
    BALLPHYSICS_Body body; /* 0x00 */
    float alpha; /* 0x38 */
    unsigned char thrown; /* 0x3C */
} TrashState;

typedef struct Moby {
    MATRIX4 matrix; /* 0x00 */
    char pad_40[0x18];
    TrashState *state; /* 0x58 */
    char pad_5C[0x18];
    unsigned short drawFlags; /* 0x74 */
} Moby;

extern struct BALLPHYSICS_Dispatcher g_lvl04Trash_physics;
extern struct BALLPHYSICS_Config D_L10_0026E5F0;
extern struct BALLPHYSICS_Config D_L10_0026E648;

extern int rand(void);
extern float cosf(float x);
extern float sqrtf(float x);
extern Moby *MOBY_CreateMoby__FUiUiPC7MATRIX4Uc(unsigned int type, unsigned int id, const MATRIX4 *matrix, int form);
extern void BALLPHYSICS_BodyReset__FP16BALLPHYSICS_BodyP22BALLPHYSICS_DispatcherPC18BALLPHYSICS_ConfigPC4VEC3T3ff(BALLPHYSICS_Body *body, struct BALLPHYSICS_Dispatcher *dispatcher, const struct BALLPHYSICS_Config *config, const VEC3 *velocity, const VEC3 *spinAxis, float spinSin, float spinCos);
extern void MOBY_SetGroupVisibilityMask__FPUsUcb(unsigned short *mask, unsigned char group, int visible);

static __inline__ int RandInt(int count)
{
    return rand() % count;
}

static __inline__ void RandomDirection(VEC3 *out)
{
    float angle;
    float s;
    float c;
    float ring;

    out->z = rand() * (1.0f / 1073741824.0f) - 1.0f;
    angle = rand() * (3.14159274f / 1073741824.0f) - 3.14159274f;
    c = cosf(angle);
    s = sqrtf(1.0f - c * c);
    if (angle < 0.0f) {
        s = -s;
    }
    ring = sqrtf(1.0f - out->z * out->z);
    out->x = c * ring;
    out->y = s * ring;
}

static __inline__ void Copy(VEC4 *out, const VEC3 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

static __inline__ void Scale(VEC3 *out, const VEC3 *in, float scale)
{
    out->x = in->x * scale;
    out->y = in->y * scale;
    out->z = in->z * scale;
}

static __inline__ void AddScaled(VEC4 *out, const VEC3 *base, const VEC3 *direction, float scale)
{
    out->x = base->x + direction->x * scale;
    out->y = base->y + direction->y * scale;
    out->z = base->z + direction->z * scale;
}

Moby *Lvl04Trash_Spawn__FP4MobyPC4VEC3T1f(Moby *can, const VEC3 *pos, const VEC3 *direction, float distance)
{
    Moby *moby = MOBY_CreateMoby__FUiUiPC7MATRIX4Uc(0x1BA00E0F, 0x1BA00E0F, &can->matrix, 0);

    if (moby != 0) {
        TrashState *state = moby->state;
        VEC3 spinAxis;
        VEC3 velocity;
        float spinSin;
        float spinCos;
        int model;
        unsigned int i;

        Copy(&moby->matrix.pos, pos);
        RandomDirection(&spinAxis);
        spinCos = cosf(0.1f);
        spinSin = sqrtf(1.0f - spinCos * spinCos);
        Scale(&velocity, direction, 0.1f);
        AddScaled(&moby->matrix.pos, pos, direction, distance);
        model = RandInt(4);
        if (model == 0 || model == 2) {
            BALLPHYSICS_BodyReset__FP16BALLPHYSICS_BodyP22BALLPHYSICS_DispatcherPC18BALLPHYSICS_ConfigPC4VEC3T3ff(&state->body, &g_lvl04Trash_physics, &D_L10_0026E5F0, &velocity, &spinAxis, spinSin, spinCos);
            state->thrown = 1;
        } else {
            BALLPHYSICS_BodyReset__FP16BALLPHYSICS_BodyP22BALLPHYSICS_DispatcherPC18BALLPHYSICS_ConfigPC4VEC3T3ff(&state->body, &g_lvl04Trash_physics, &D_L10_0026E648, &velocity, &spinAxis, spinSin, spinCos);
            state->thrown = 0;
        }
        for (i = 0; i < 4; i++) {
            if (model != i) {
                MOBY_SetGroupVisibilityMask__FPUsUcb(&moby->drawFlags, i, 0);
            }
        }
    }
    return moby;
}
