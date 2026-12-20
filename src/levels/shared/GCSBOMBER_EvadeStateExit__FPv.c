/* GCSBOMBER_EvadeStateExit__FPv -- 196 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Ported from OpenRAC/rac5-sm-decomp src/levels/15_giant_clank_metalis/LEVEL_15_103498.c (commit 3470a58cb).
 */

typedef struct {
    float x, y, z;
} Vec3;

typedef struct { float e[9]; } Basis;

typedef struct {
    Basis basis;
    Vec3 translation;
} Transform;

typedef struct {
    char pad00[0x50];
    Vec3 velocity;
    float step;
    Transform local;
    Transform parent;
    Transform world;
    char padF0[0x210 - 0xF0];
    Vec3 position;
    char pad21C[0x228 - 0x21C];
    float scale;
} Actor;

extern void MatrixMul__FP8MATRIX43PC8MATRIX43T1(float *out, float *parent, float *local);
extern void MatrixMulAssign__F17MatrixOpScaleEnumP8MATRIX43fff(int mode, Basis *out, float x, float y, float z);

static __inline__ void AddScaled(Vec3 *out, const Vec3 *velocity, float scale)
{
    out->x += velocity->x * scale;
    out->y += velocity->y * scale;
    out->z += velocity->z * scale;
}

static __inline__ void CopyVec3(Vec3 *out, const Vec3 *source)
{
    out->x = source->x;
    out->y = source->y;
    out->z = source->z;
}

void GCSBOMBER_EvadeStateExit__FPv(Actor *actor)
{
    Vec3 *position = &actor->position;
    Vec3 *translation = &actor->local.translation;

    AddScaled(position, &actor->velocity, actor->step);
    CopyVec3(translation, position);
    MatrixMul__FP8MATRIX43PC8MATRIX43T1((float *)&actor->world, (float *)&actor->parent, (float *)&actor->local);
    MatrixMulAssign__F17MatrixOpScaleEnumP8MATRIX43fff(0, &actor->world.basis, actor->scale, actor->scale, actor->scale);
    actor->step = -actor->step;
}
