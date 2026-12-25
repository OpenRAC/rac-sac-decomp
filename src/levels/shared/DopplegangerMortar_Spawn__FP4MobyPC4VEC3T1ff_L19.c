/* DopplegangerMortar_Spawn__FP4MobyPC4VEC3T1ff -- 328 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Fires a mortar bomb of the doppleganger from the given place in the given
 * direction, on a parabola that lands at the distance of its target, kept
 * between the two limits.
 */

typedef struct VEC3 { float x, y, z; } VEC3;
typedef struct MATRIX4 { VEC3 left; float lw; VEC3 up; float uw; VEC3 at; float aw; VEC3 pos; float pw; } MATRIX4;
struct Moby;
typedef struct ApeGeomDef { char data[4]; } ApeGeomDef;

typedef struct MobyForm {
    int field_00;
    const ApeGeomDef *geom;         /* 0x04 */
    char pad_08[0xC];
    void *field_14;                 /* 0x14 */
    char pad_18[8];
    unsigned int id;                /* 0x20 */
    char pad_24[0x10];
} MobyForm;

typedef struct MobyType {
    int field_00;
    const MobyForm *forms;          /* 0x04 */
    int field_08;
    struct Moby *mobys;             /* 0x0C */
    char pad_10[0x20];
    unsigned int id;                /* 0x30 */
    char pad_34[8];
    unsigned int mobyCount;         /* 0x3C */
} MobyType;

typedef struct Moby {
    MATRIX4 mat;                    /* 0x00 */
    const MobyType *type;           /* 0x40 */
    unsigned char form;             /* 0x44 */
    unsigned char state;            /* 0x45 */
    unsigned char substate;         /* 0x46 */
    unsigned char field_47;
    char pad_48[0xC];
    void *data;                     /* 0x54 */
    void *vars;                     /* 0x58 */
    unsigned int group;             /* 0x5C */
    char pad_60[4];
    union {
        unsigned int flags;         /* 0x64 */
        struct { unsigned char low; } flagBytes;
    } u;
    char pad_68[8];
    float timer;                    /* 0x70 */
    char pad_74[0xC];
} Moby;

static __inline__ void Vec3Copy(VEC3 *out, const VEC3 *v) { out->x = v->x; out->y = v->y; out->z = v->z; }
static __inline__ void Vec3AddScaled(VEC3 *out, const VEC3 *a, const VEC3 *b, float s) { out->x = a->x + b->x * s; out->y = a->y + b->y * s; out->z = a->z + b->z * s; }
typedef struct MU_ParabolaConfig { char data[0x10]; } MU_ParabolaConfig;

typedef struct MortarState {
    Moby *owner;                    /* 0x00 */
    char pad_04[0x2C];
    MU_ParabolaConfig path;         /* 0x30 */
} MortarState;

extern Moby *MOBY_CreateMoby__FUiUiPC7MATRIX4Uc(unsigned int type, unsigned int form, const MATRIX4 *mat, int flags);
extern float ENEMYTARGET_GetTargetDist__FUiPC4VEC3(unsigned int id, const VEC3 *pos);
extern void MU_Parabola_PrepareConfig_v__FP17MU_ParabolaConfigPC4VEC3T1ff(MU_ParabolaConfig *config, const VEC3 *from, const VEC3 *to, float speed, float gravity);

static __inline__ float ClampTo(float v, float lo, float hi)
{
    if (v < lo)
        v = lo;
    if (hi < v)
        v = hi;
    return v;
}

static __inline__ float TargetDistance(const VEC3 *pos) { return ENEMYTARGET_GetTargetDist__FUiPC4VEC3(0, pos); }

Moby *DopplegangerMortar_Spawn__FP4MobyPC4VEC3T1ff(Moby *owner, const VEC3 *from, const VEC3 *direction, float minDistance, float maxDistance)
{
    Moby *moby = MOBY_CreateMoby__FUiUiPC7MATRIX4Uc(0x738D7A51, 0x738D7A51, &owner->mat, 0);

    if (moby) {
        MortarState *state = moby->vars;
        float distance;
        VEC3 target;

        state->owner = owner;
        Vec3Copy(&moby->mat.pos, from);
        distance = ClampTo(TargetDistance(&owner->mat.pos), minDistance, maxDistance);
        Vec3AddScaled(&target, &owner->mat.pos, direction, distance);
        MU_Parabola_PrepareConfig_v__FP17MU_ParabolaConfigPC4VEC3T1ff(&state->path, from, &target, 10.0f, -9.8f);
    }
    return moby;
}
