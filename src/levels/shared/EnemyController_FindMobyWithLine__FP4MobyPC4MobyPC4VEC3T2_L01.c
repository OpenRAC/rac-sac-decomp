/* EnemyController_FindMobyWithLine__FP4MobyPC4MobyPC4VEC3T2 -- 436 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Tests the twelve mobys of an enemy controller against the line between two
 * points and returns the first one hit, leaving out the given moby.
 *
 * Ported from OpenRAC/rac5-sm-decomp src/levels/03_kalidon/LEVEL_03_16A388.c.
 */

typedef struct VEC3 {
    float x;                        /* 0x00 */
    float y;                        /* 0x04 */
    float z;                        /* 0x08 */
} VEC3;

typedef struct MATRIX4 {
    float m[4][4];                  /* 0x00 */
} MATRIX4;

typedef struct MobyCollPrim MobyCollPrim;

typedef struct MobyCollision {
    unsigned char count;            /* 0x00 */
    const MobyCollPrim *prims;      /* 0x04 */
} MobyCollision;

typedef struct MobyForm {
    char pad_00[0x10];
    const MobyCollision *collision; /* 0x10 */
    char pad_14[0x20];
} MobyForm;

typedef struct MobyType {
    char pad_00[4];
    MobyForm *forms;                /* 0x04 */
} MobyType;

typedef struct Moby {
    MATRIX4 matrix;                 /* 0x00 */
    MobyType *type;                 /* 0x40 */
    unsigned char form;             /* 0x44 */
    char pad_45[0x13];
    void *state;                    /* 0x58 */
} Moby;

typedef struct EnemySlot {
    Moby *moby;                     /* 0x00 */
    char pad_04[0x1C];
} EnemySlot;

typedef struct EnemyControllerState {
    EnemySlot slots[12];            /* 0x00 */
} EnemyControllerState;

extern const VEC3 G_UpVector;
extern float sqrtf(float x);
extern int MOBYCOLL_TestRayWithPrims__FPC4VEC3T0fPC12MobyCollPrimiPC7MATRIX4(const VEC3 *origin, const VEC3 *dir,
    float length, const MobyCollPrim *prims, int count, const MATRIX4 *matrix);

Moby *EnemyController_FindMobyWithLine__FP4MobyPC4MobyPC4VEC3T2(Moby *self, const Moby *skip, const VEC3 *start,
    const VEC3 *end)
{
    VEC3 delta;
    VEC3 dir;
    float length, square, inverse, root;
    int i;
    Moby *moby;
    const MobyCollision *collision;
    const VEC3 *up = &G_UpVector;

    delta.x = end->x - start->x;
    delta.y = end->y - start->y;
    delta.z = end->z - start->z;
    square = delta.x * delta.x + delta.y * delta.y + delta.z * delta.z;
    if (square < 9.5367431640625e-07f) {
        dir.x = up->x;
        dir.y = up->y;
        dir.z = up->z;
        length = 0.0f;
    } else {
        root = sqrtf(square);
        inverse = 1.0f / root;
        length = root;
        dir.x = inverse * delta.x;
        dir.y = inverse * delta.y;
        dir.z = inverse * delta.z;
    }
    for (i = 0; i < 12; i++) {
        EnemySlot *slot = &((EnemyControllerState *)self->state)->slots[i];

        moby = slot->moby;
        if (moby == 0 || moby == skip) {
            continue;
        }
        collision = moby->type->forms[moby->form].collision;
        if ((unsigned char)MOBYCOLL_TestRayWithPrims__FPC4VEC3T0fPC12MobyCollPrimiPC7MATRIX4(start, &dir, length,
                collision->prims, collision->count, &moby->matrix)) {
            return moby;
        }
    }
    return 0;
}
