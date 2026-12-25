/* GadgetBotRappel_SetCamera__FP4Moby -- 148 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Aims the camera a little above the rappelling bot, facing the way it faces.
 * The unraised position is written to the target first, then overwritten.
 */

typedef struct VEC3 { float x, y, z; } VEC3;

typedef struct Moby {
    VEC3 right;     float unk_0C;
    VEC3 up;        float unk_1C;   /* 0x10 */
    VEC3 forward;   float unk_2C;   /* 0x20 */
    VEC3 pos;       float unk_3C;   /* 0x30 */
} Moby;

struct ApeGeomInstance;

extern void CAMDRIVER_SetTargetPos__FPC4VEC3bfP15ApeGeomInstance(const VEC3 *pos, int snap, float time, struct ApeGeomInstance *geom);
extern void CAMDRIVER_SetTargetFacing__FPC4VEC3(const VEC3 *facing);

static __inline__ void Copy(VEC3 *out, const VEC3 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

static __inline__ void AddScaled(VEC3 *out, const VEC3 *dir, float scale)
{
    out->x += dir->x * scale;
    out->y += dir->y * scale;
    out->z += dir->z * scale;
}

void GadgetBotRappel_SetCamera__FP4Moby(Moby *moby)
{
    VEC3 target;

    Copy(&target, &moby->pos);
    AddScaled(&target, &moby->up, 0.25f);
    CAMDRIVER_SetTargetPos__FPC4VEC3bfP15ApeGeomInstance(&target, 0, 0.0f, 0);
    CAMDRIVER_SetTargetFacing__FPC4VEC3(&moby->forward);
}
