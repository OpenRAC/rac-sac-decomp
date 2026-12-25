/* OperaPowerup_Spawn__FPC4VEC3 -- 200 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Creates an energy powerup at the given position, moved inside the loose
 * bounds of the stage. The created moby is not used further.
 */

typedef struct VEC3 {
    float x, y, z;
} VEC3;

typedef struct VEC4 {
    float x, y, z, w;
} VEC4;

typedef struct MATRIX4 {
    VEC4 right;                     /* 0x00 */
    VEC4 up;                        /* 0x10 */
    VEC4 forward;                   /* 0x20 */
    VEC4 pos;                       /* 0x30 */
} MATRIX4;

typedef struct MobyType MobyType;
typedef struct Moby Moby;

extern const MATRIX4 g_identityMatrix;
extern MobyType *D_L18_0021446C;

extern void OperaController_BoundPointLoose__FP4VEC3(VEC3 *point);
extern Moby *MOBY_CreateMoby__FPC8MobyTypeUiPC7MATRIX4UiPv(const MobyType *type, unsigned int uid, const MATRIX4 *mtx, unsigned int flags, void *data);

/* Matrix with the axes of another one and its own position. */
static __inline__ void SetPlaced(MATRIX4 *out, const MATRIX4 *axes, const VEC3 *pos)
{
    out->forward.x = axes->forward.x;
    out->forward.y = axes->forward.y;
    out->forward.z = axes->forward.z;
    out->forward.w = axes->forward.w;
    out->right.x = axes->right.x;
    out->right.y = axes->right.y;
    out->right.z = axes->right.z;
    out->right.w = axes->right.w;
    out->up.x = axes->up.x;
    out->up.y = axes->up.y;
    out->up.z = axes->up.z;
    out->up.w = axes->up.w;
    out->pos.w = axes->pos.w;
    out->pos.x = pos->x;
    out->pos.y = pos->y;
    out->pos.z = pos->z;
}

void OperaPowerup_Spawn__FPC4VEC3(const VEC3 *pos)
{
    MATRIX4 matrix;

    SetPlaced(&matrix, &g_identityMatrix, pos);
    OperaController_BoundPointLoose__FP4VEC3((VEC3 *)&matrix.pos);
    MOBY_CreateMoby__FPC8MobyTypeUiPC7MATRIX4UiPv(D_L18_0021446C, 0xB821BC4C, &matrix, 0xFF, 0);
}
