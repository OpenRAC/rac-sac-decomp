/* EnemyController_FindMobysWithLine__FPP4MobyP4MobyPC4MobyPC4VEC3T3 -- 480 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Collects the enemies of a controller, except one, that a line between two points
 * hits, and returns their number.
 */

typedef struct VEC3 { float x, y, z; } VEC3;
typedef struct MATRIX4 { float m[4][4]; } MATRIX4;
typedef struct MobyCollPrim MobyCollPrim;

typedef struct MobyColl {
    unsigned char count;                    /* 0x00 */
    const MobyCollPrim *prims;              /* 0x04 */
} MobyColl;

typedef struct MobyForm {
    char pad_00[0x10];
    const MobyColl *coll;                   /* 0x10 */
    char pad_14[0x20];
} MobyForm;

typedef struct MobyType {
    int unk_00;
    const MobyForm *forms;                  /* 0x04 */
} MobyType;

typedef struct Moby {
    MATRIX4 matrix;                         /* 0x00 */
    const MobyType *type;                   /* 0x40 */
    unsigned char form;                     /* 0x44 */
    char pad_45[0x13];
    struct EnemyControllerContent *state;   /* 0x58 */
} Moby;

typedef struct EnemySlot {
    Moby *moby;                             /* 0x00 */
    char pad_04[0x1C];
} EnemySlot;

typedef struct EnemyControllerContent {
    EnemySlot slots[12];                    /* 0x000 */
} EnemyControllerContent;

extern const VEC3 G_UpVector;
extern float sqrtf(float x);
extern int MOBYCOLL_TestRayWithPrims__FPC4VEC3T0fPC12MobyCollPrimiPC7MATRIX4(const VEC3 *start, const VEC3 *dir, float length, const MobyCollPrim *prims, int count, const MATRIX4 *matrix);

static __inline__ void Vec3Sub(VEC3 *out, const VEC3 *a, const VEC3 *b)
{
    out->x = a->x - b->x;
    out->y = a->y - b->y;
    out->z = a->z - b->z;
}

static __inline__ float NormalizeOr(VEC3 *out, const VEC3 *v, const VEC3 *fallback)
{
    float scale = v->x * v->x + v->y * v->y + v->z * v->z;
    float length, inverse;

    if (scale < 9.5367431640625e-7f) {
        out->x = fallback->x;
        out->y = fallback->y;
        out->z = fallback->z;
        return 0.0f;
    }
    length = sqrtf(scale);
    inverse = 1.0f / length;
    out->x = inverse * v->x;
    out->y = inverse * v->y;
    out->z = inverse * v->z;
    return length;
}

int EnemyController_FindMobysWithLine__FPP4MobyP4MobyPC4MobyPC4VEC3T3(Moby **found, Moby *controller, const Moby *skip, const VEC3 *start, const VEC3 *end)
{
    int count = 0;
    VEC3 delta, dir;
    float length;
    int i;

    Vec3Sub(&delta, end, start);
    length = NormalizeOr(&dir, &delta, &G_UpVector);
    for (i = 0; i < 12; i++) {
        Moby *moby = controller->state->slots[i].moby;

        if (moby != 0 && moby != skip) {
            const MobyColl *coll = moby->type->forms[moby->form].coll;
            unsigned char hit = MOBYCOLL_TestRayWithPrims__FPC4VEC3T0fPC12MobyCollPrimiPC7MATRIX4(start, &dir, length, coll->prims, coll->count, &moby->matrix);

            if (hit) {
                found[count++] = moby;
            }
        }
    }
    return count;
}
