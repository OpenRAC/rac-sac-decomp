/* Arena2Trash_Spawn__FP3TiePC4VEC3T1f -- 832 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Creates a piece of trash at a distance along a direction, throws it with a random speed and spin axis,
 * and shows only one of its eight models.
 */

typedef struct VEC3 { float x, y, z; } VEC3;
typedef struct VEC4 { float x, y, z, w; } VEC4;
typedef struct MATRIX4 { VEC4 row[4]; } MATRIX4;
typedef struct Tie Tie;

typedef struct TrashState {
    char body[0x3C];                        /* 0x00 */
    unsigned char field_3C;                 /* 0x3C */
} TrashState;

typedef struct Moby {
    char pad_00[0x30];
    VEC4 pos;                               /* 0x30 */
    char pad_40[0x18];
    TrashState *state;                      /* 0x58 */
    char pad_5C[0x18];
    unsigned short drawFlags;               /* 0x74 */
} Moby;

extern char g_Arena2Trash_physics[];
extern char D_L09_00292BF8[];
extern char D_L09_00292C50[];

extern Moby *MOBY_CreateMoby__FUiUiPC7MATRIX4Uc(unsigned type, unsigned id, const MATRIX4 *m, int n);
extern int rand(void);
extern float cosf(float x);
extern float sqrtf(float x);
extern void BALLPHYSICS_BodyReset__FP16BALLPHYSICS_BodyP22BALLPHYSICS_DispatcherPC18BALLPHYSICS_ConfigPC4VEC3T3ff(void *body, void *dispatcher, const void *config, const VEC3 *velocity, const VEC3 *axis, float sine, float cosine);
extern void MOBY_SetGroupVisibilityMask__FPUsUcb(unsigned short *mask, unsigned char group, int flag);

/* The sine of an angle between -pi and pi whose cosine is known. */
static __inline__ float SinFromCos(float angle, float cosine)
{
    float sine = sqrtf(1.0f - cosine * cosine);

    if (angle < 0.0f)
        sine = -sine;
    return sine;
}

static __inline__ void SetPosition(VEC4 *out, const VEC3 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
    out->w = 1.0f;
}

static __inline__ int RandomInt(int count)
{
    return rand() % count;
}

static __inline__ float RandomRange(float low, float high)
{
    float range = high - low;

    return low + (float)rand() * 4.6566128730773926e-10f * range;
}

/* A random unit vector. */
static __inline__ void RandomDirection(VEC3 *out)
{
    float angle, cosine, sine, radius;

    out->z = (float)rand() * (2.0f * 4.6566128730773926e-10f) - 1.0f;
    angle = (float)rand() * (6.2831853f * 4.6566128730773926e-10f) - 3.14159265f;
    cosine = cosf(angle);
    sine = SinFromCos(angle, cosine);
    radius = sqrtf(1.0f - out->z * out->z);
    out->x = cosine * radius;
    out->y = sine * radius;
}

static __inline__ void Scale(VEC3 *out, const VEC3 *in, float scale)
{
    float x = scale * in->x;
    float y = scale * in->y;
    float z = scale * in->z;

    out->x = x;
    out->y = y;
    out->z = z;
}

static __inline__ void AddScaled(VEC3 *out, const VEC3 *base, const VEC3 *direction, float scale)
{
    out->x = base->x + direction->x * scale;
    out->y = base->y + direction->y * scale;
    out->z = base->z + direction->z * scale;
}

Moby *Arena2Trash_Spawn__FP3TiePC4VEC3T1f(Tie *tie, const VEC3 *origin, const VEC3 *direction, float distance)
{
    Moby *trash = MOBY_CreateMoby__FUiUiPC7MATRIX4Uc(0xF622E1AA, 0xF622E1AA, (const MATRIX4 *)tie, 0);

    if (trash != 0) {
        TrashState *state = trash->state;
        VEC3 axis;
        VEC3 velocity;
        float cosine, sine;
        int group;
        unsigned int i;

        SetPosition(&trash->pos, origin);
        RandomDirection(&axis);
        cosine = cosf(0.1f);
        sine = SinFromCos(0.1f, cosine);
        Scale(&velocity, direction, RandomRange(0.05f, 0.25f));
        AddScaled((VEC3 *)&trash->pos, origin, direction, distance);
        group = RandomInt(8);
        if (group == 0) {
            BALLPHYSICS_BodyReset__FP16BALLPHYSICS_BodyP22BALLPHYSICS_DispatcherPC18BALLPHYSICS_ConfigPC4VEC3T3ff(state, g_Arena2Trash_physics, D_L09_00292BF8, &velocity, &axis, sine, cosine);
            state->field_3C = 1;
        } else {
            BALLPHYSICS_BodyReset__FP16BALLPHYSICS_BodyP22BALLPHYSICS_DispatcherPC18BALLPHYSICS_ConfigPC4VEC3T3ff(state, g_Arena2Trash_physics, D_L09_00292C50, &velocity, &axis, sine, cosine);
            state->field_3C = 0;
        }
        for (i = 0; i < 8; i++) {
            if (group != i)
                MOBY_SetGroupVisibilityMask__FPUsUcb(&trash->drawFlags, i, 0);
        }
    }
    return trash;
}
