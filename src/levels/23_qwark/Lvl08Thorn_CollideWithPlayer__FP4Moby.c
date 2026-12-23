/* Lvl08Thorn_CollideWithPlayer__FP4Moby -- 272 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Tests a sphere halfway up the thorn against the target's collision shape and
 * damages the target when they touch.
 */

typedef struct VEC3 {
    float x; /* 0x00 */
    float y; /* 0x04 */
    float z; /* 0x08 */
} VEC3;

typedef struct MobyPrims {
    unsigned char count; /* 0x00 */
    void *prims;         /* 0x04 */
} MobyPrims;

typedef struct MobyForm {
    char pad_00[0x10];
    MobyPrims *prims; /* 0x10 */
    void *mesh;       /* 0x14 */
    char pad_18[0x1C];
} MobyForm; /* 0x34 bytes */

typedef struct MobyType {
    char pad_00[4];
    MobyForm *forms; /* 0x04 */
} MobyType;

typedef struct Moby {
    char pad_00[0x10];
    VEC3 up;            /* 0x10 */
    char pad_1C[0x14];
    VEC3 pos;           /* 0x30 */
    char pad_3C[4];
    MobyType *type;     /* 0x40 */
    unsigned char form; /* 0x44 */
    char pad_45[0x13];
    void *state;        /* 0x58 */
} Moby;

typedef struct ThornState {
    char pad_00[0xC];
    float length; /* 0x0C */
} ThornState;

extern Moby *GAMETARGET_GetTargetMoby__Fv(void);
extern unsigned char MOBYCOLL_TestSphereWithPrims__FPC4VEC3fPC12MobyCollPrimiPC7MATRIX4(const VEC3 *pos, float radius, const void *prims, int count, const Moby *matrix);
extern unsigned char COL_TestSphereWithMesh__FPC4VEC3fPC13CollisionMeshPC7MATRIX4(const VEC3 *pos, float radius, const void *mesh, const Moby *matrix);
extern int ENEMYSTATS_DamageMoby__FP4MobyUiUiP4VEC3T3T0(Moby *moby, unsigned int attacker, unsigned int attack, VEC3 *pos, VEC3 *dir, Moby *source);

static __inline__ void AddScaled(VEC3 *out, const VEC3 *a, const VEC3 *b, float s)
{
    out->x = a->x + b->x * s;
    out->y = a->y + b->y * s;
    out->z = a->z + b->z * s;
}

static __inline__ unsigned char TestSphere(const VEC3 *pos, float radius, const Moby *moby)
{
    MobyForm *form = &moby->type->forms[moby->form];

    if (form->prims != 0) {
        return MOBYCOLL_TestSphereWithPrims__FPC4VEC3fPC12MobyCollPrimiPC7MATRIX4(pos, radius, form->prims->prims, form->prims->count, moby);
    }
    return COL_TestSphereWithMesh__FPC4VEC3fPC13CollisionMeshPC7MATRIX4(pos, radius, form->mesh, moby);
}

void Lvl08Thorn_CollideWithPlayer__FP4Moby(Moby *moby)
{
    ThornState *state = moby->state;
    VEC3 center;
    Moby *target;

    AddScaled(&center, &moby->pos, &moby->up, 0.5f);
    target = GAMETARGET_GetTargetMoby__Fv();
    if (TestSphere(&center, state->length * 0.5f, target)) {
        ENEMYSTATS_DamageMoby__FP4MobyUiUiP4VEC3T3T0(target, 0xEA730D89, 0xEA730D89, &moby->pos, &moby->up, moby);
    }
}
