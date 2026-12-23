/* WindWall_Spawn__FPC4VEC3 -- 192 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Creates the wind wall moby at the given position with no rotation, if its
 * type is loaded.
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
    VEC4 left; /* 0x00 */
    VEC4 up;   /* 0x10 */
    VEC4 fwd;  /* 0x20 */
    VEC4 pos;  /* 0x30 */
} MATRIX4;

struct Moby;
struct MobyType;

extern struct MobyType *D_L30_0025E334;
extern const MATRIX4 g_identityMatrix;
extern struct Moby *MOBY_CreateMoby__FPC8MobyTypeUiPC7MATRIX4UiPv(
    const struct MobyType *type, unsigned int uid, const MATRIX4 *mtx, unsigned int flags, void *data);

static __inline__ void SetTranslation(MATRIX4 *out, const MATRIX4 *in, const VEC3 *position)
{
    out->fwd.x = in->fwd.x;
    out->fwd.y = in->fwd.y;
    out->fwd.z = in->fwd.z;
    out->fwd.w = in->fwd.w;
    out->left.x = in->left.x;
    out->left.y = in->left.y;
    out->left.z = in->left.z;
    out->left.w = in->left.w;
    out->up.x = in->up.x;
    out->up.y = in->up.y;
    out->up.z = in->up.z;
    out->up.w = in->up.w;
    out->pos.w = in->pos.w;
    out->pos.x = position->x;
    out->pos.y = position->y;
    out->pos.z = position->z;
}

void WindWall_Spawn__FPC4VEC3(const VEC3 *position)
{
    if (D_L30_0025E334 != 0) {
        MATRIX4 mtx;

        SetTranslation(&mtx, &g_identityMatrix, position);
        MOBY_CreateMoby__FPC8MobyTypeUiPC7MATRIX4UiPv(D_L30_0025E334, 0, &mtx, 0xFF, 0);
    }
}
