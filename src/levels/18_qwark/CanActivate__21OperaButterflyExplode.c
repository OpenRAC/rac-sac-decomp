/* CanActivate__21OperaButterflyExplode -- 188 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Tells whether the player is falling onto the butterfly.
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
    VEC4 row[4];                    /* 0x00 */
} MATRIX4;

typedef struct MobyCollPrim MobyCollPrim;
typedef struct CollisionMesh CollisionMesh;

typedef struct MobyCollPrims {
    unsigned char count;            /* 0x00 */
    char pad_01[3];
    const MobyCollPrim *prims;      /* 0x04 */
} MobyCollPrims;

typedef struct MobyForm {
    char pad_00[0x10];
    const MobyCollPrims *prims;     /* 0x10 */
    const CollisionMesh *mesh;      /* 0x14 */
    char pad_18[0x1C];
} MobyForm;

typedef struct MobyType {
    char pad_00[4];
    MobyForm *forms;                /* 0x04 */
} MobyType;

typedef struct Moby {
    MATRIX4 matrix;                 /* 0x00 */
    MobyType *type;                 /* 0x40 */
    unsigned char form;             /* 0x44 */
} Moby;

typedef struct StateMachine {
    char pad_00[0x10];
    Moby *moby;                     /* 0x10 */
} StateMachine;

typedef struct State {
    char pad_00[4];
    StateMachine *machine;          /* 0x04 */
} State;

typedef struct PLAYER {
    char pad_00[0x30];
    VEC3 pos;                       /* 0x30 */
    char pad_3C[0x70];
    VEC3 velocity;                  /* 0xAC */
} PLAYER;

extern PLAYER *g_pActivePlayer;
extern int MOBYCOLL_TestSphereWithPrims__FPC4VEC3fPC12MobyCollPrimiPC7MATRIX4(
    const VEC3 *pos, float radius, const MobyCollPrim *prims, int count, const MATRIX4 *matrix);
extern int COL_TestSphereWithMesh__FPC4VEC3fPC13CollisionMeshPC7MATRIX4(
    const VEC3 *pos, float radius, const CollisionMesh *mesh, const MATRIX4 *matrix);

static __inline__ unsigned char TestSphereWithMoby(const VEC3 *pos, float radius, const Moby *moby)
{
    const MobyForm *form = &moby->type->forms[moby->form];

    if (form->prims != 0)
        return MOBYCOLL_TestSphereWithPrims__FPC4VEC3fPC12MobyCollPrimiPC7MATRIX4(
            pos, radius, form->prims->prims, form->prims->count, &moby->matrix);
    return COL_TestSphereWithMesh__FPC4VEC3fPC13CollisionMeshPC7MATRIX4(pos, radius, form->mesh,
                                                                        &moby->matrix);
}

/* A truth value as the result of a state's test. */
static __inline__ int ToResult(unsigned char value)
{
    return value;
}

int CanActivate__21OperaButterflyExplode(State *self)
{
    return ToResult(g_pActivePlayer->velocity.y < -0.2f
        && TestSphereWithMoby(&g_pActivePlayer->pos, 0.1f, self->machine->moby));
}
