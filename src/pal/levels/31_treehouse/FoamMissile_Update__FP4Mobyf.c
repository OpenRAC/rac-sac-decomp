/* FoamMissile_Update__FP4Mobyf -- 484 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Flies a launched foam missile along its up axis; it bursts on the world, on the
 * player, whom it damages, or after five seconds.
 */

typedef struct VEC3 {
    float x, y, z;
} VEC3;

typedef struct VEC4 {
    float x, y, z, w;
} VEC4;

typedef struct MATRIX4 {
    VEC4 right;   /* 0x00 */
    VEC4 forward; /* 0x10 */
    VEC4 up;      /* 0x20 */
    VEC4 pos;     /* 0x30 */
} MATRIX4;

struct MobyType;

typedef struct Moby {
    MATRIX4 matrix;        /* 0x00 */
    struct MobyType *type; /* 0x40 */
    unsigned char form;    /* 0x44 */
    unsigned char mode;    /* 0x45 */
    char pad_46[0x2A];
    float timer; /* 0x70 */
} Moby;

typedef struct MobyCollPrims {
    unsigned char count; /* 0x00 */
    void *prims;         /* 0x04 */
} MobyCollPrims;

typedef struct MobyForm {
    char pad_00[0x10];
    MobyCollPrims *prims; /* 0x10 */
    void *mesh;           /* 0x14 */
    char pad_18[0x1C];
} MobyForm;

typedef struct MobyType {
    int unk_00;
    MobyForm *forms; /* 0x04 */
} MobyType;

typedef struct CollSurfaceInfo {
    VEC3 normal;          /* 0x00 */
    unsigned short flags; /* 0x0C */
    Moby *moby;           /* 0x10 */
    int type;             /* 0x14 */
} CollSurfaceInfo;

typedef struct Player {
    char pad_00[0x260];
    Moby *moby; /* 0x260 */
} Player;

extern Player *g_pActivePlayer;

extern int MOBYCOLL_IntersectSphereWithWorld__FP4VEC3N30PfP15CollSurfaceInfoPC4VEC3fiiiUib(
    VEC3 *a, VEC3 *b, VEC3 *push, VEC3 *c, float *depth, CollSurfaceInfo *info, const VEC3 *centre, float radius,
    int flags, int arg9, int arg10, unsigned int arg11, int arg12);
extern void MOBY_DestroyMoby__FP4MobybN21(Moby *moby, int arg1, int arg2, int arg3);
extern unsigned char MOBYCOLL_TestSphereWithPrims__FPC4VEC3fPC12MobyCollPrimiPC7MATRIX4(
    const VEC3 *pos, float radius, const void *prims, int count, const MATRIX4 *matrix);
extern unsigned char COL_TestSphereWithMesh__FPC4VEC3fPC13CollisionMeshPC7MATRIX4(
    const VEC3 *pos, float radius, const void *mesh, const MATRIX4 *matrix);
extern int PLAYER_Damage__Ff14MobyDamageType18MobyDamageStrengthPC4VEC4T3P4Mobyb(
    float amount, int type, int strength, const VEC4 *pos, const VEC4 *dir, Moby *source, int arg6);

static __inline__ void AddScaled(VEC4 *out, const VEC4 *a, const VEC4 *b, float scale)
{
    out->x = a->x + b->x * scale;
    out->y = a->y + b->y * scale;
    out->z = a->z + b->z * scale;
}

static __inline__ unsigned char TouchesMoby(const VEC3 *pos, const Moby *moby)
{
    MobyForm *form = &moby->type->forms[moby->form];
    MobyCollPrims *prims = form->prims;

    if (prims != 0) {
        return MOBYCOLL_TestSphereWithPrims__FPC4VEC3fPC12MobyCollPrimiPC7MATRIX4(pos, 0.1f, prims->prims,
                                                                                  prims->count, &moby->matrix);
    }
    return COL_TestSphereWithMesh__FPC4VEC3fPC13CollisionMeshPC7MATRIX4(pos, 0.1f, form->mesh, &moby->matrix);
}

static __inline__ unsigned char TouchesWorld(const VEC3 *pos)
{
    VEC3 pointA;
    VEC3 pointB;
    VEC3 pointC;
    VEC3 pointD;
    CollSurfaceInfo info;
    float depth;

    return MOBYCOLL_IntersectSphereWithWorld__FP4VEC3N30PfP15CollSurfaceInfoPC4VEC3fiiiUib(
        &pointB, &pointA, &pointC, &pointD, &depth, &info, pos, 0.1f, 0x28, 0, 0, 0, 1);
}

void FoamMissile_Update__FP4Mobyf(Moby *moby, float dt)
{
    if (moby->mode == 1) {
        AddScaled(&moby->matrix.pos, &moby->matrix.pos, &moby->matrix.up, 5.0f * (1.0f / 25.0f));
        if (TouchesWorld((VEC3 *)&moby->matrix.pos)) {
            MOBY_DestroyMoby__FP4MobybN21(moby, 1, 1, 1);
        }
        if (TouchesMoby((VEC3 *)&moby->matrix.pos, g_pActivePlayer->moby)) {
            PLAYER_Damage__Ff14MobyDamageType18MobyDamageStrengthPC4VEC4T3P4Mobyb(0.01f, 1, 1, &moby->matrix.pos,
                                                                                &moby->matrix.up, moby, 0);
            MOBY_DestroyMoby__FP4MobybN21(moby, 1, 1, 1);
        }
        moby->timer += 1.0f / 25.0f;
        if (moby->timer >= 5.0f) {
            MOBY_DestroyMoby__FP4MobybN21(moby, 1, 1, 1);
        }
    }
}
