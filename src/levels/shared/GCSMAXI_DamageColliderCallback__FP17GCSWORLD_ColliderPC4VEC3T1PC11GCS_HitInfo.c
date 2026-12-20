/* GCSMAXI_DamageColliderCallback__FP17GCSWORLD_ColliderPC4VEC3T1PC11GCS_HitInfo -- 120 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Ported from OpenRAC/rac5-sm-decomp src/levels/15_giant_clank_metalis/LEVEL_15_10D748.c (commit 3470a58cb).
 */

typedef struct {
    float x;
    float y;
    float z;
} Vec3;

typedef struct Owner {
    char pad0[0x238];
    float a;
    char pad23C[4];
    float timer;
} Owner;

extern void GCSMAXI_Knock__FP13GCSMAXI_ActorPC4VEC3f(Owner *o, Vec3 *c, float radius);

void GCSMAXI_DamageColliderCallback__FP17GCSWORLD_ColliderPC4VEC3T1PC11GCS_HitInfo(char *member, Vec3 *a1, Vec3 *pos, float *src)
{
    Owner *o = (Owner *)(member - 0x2D8);
    float t;

    o->a = o->a - src[1];
    t = o->timer - src[1] * 0.5f;
    if (t <= 0.0f) {
        GCSMAXI_Knock__FP13GCSMAXI_ActorPC4VEC3f(o, pos, src[1]);
        o->timer = 0.0f;
    } else {
        o->timer = t;
    }
}
