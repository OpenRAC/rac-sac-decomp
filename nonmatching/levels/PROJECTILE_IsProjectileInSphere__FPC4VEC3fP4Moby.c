/* PROJECTILE_IsProjectileInSphere__FPC4VEC3fP4Moby -- 304 bytes. LEVEL1.REL 0x138000 (23 placements).
 *
 * Not a match under AGENTS.md. Profile rac5-gnu-ee-trial:-O2 -G0.
 * This form links exactly at every placement,
 * but only through a construct the rules do not accept:
 * redundant alias or copy (second induction pointer mpos) / comment 'from
 * the listing': 'VEC3 *mpos = &p->pos;' is advanced by hand with 'mpos =
 * (VEC3 *)((char *)mpos + 0x80);' next to 'p = p + 1'. It duplicates p->pos
 * only to force a second induction register. The header comment says 'the
 * early return and the table names are from the listing'..
 * Without it: 0/23 placements exact; the body is
 * instruction-for-instruction the same from the loop on, including the
 * p+0x30 giv. Only the prologue scheduling differs: mul.s $f20,$f12,$f12
 * and swc1 $f20 are placed at body byte 0x8-0x10 instead of after the
 * callee-saved spills (diff at body byte 0x8, 10 words differ, same size
 * 304).
 *
 * Walks every tracked MobyType instance array (stride 0x80) and reports
 * whether a projectile, other than the ignored moby, lies inside the sphere
 * around `pos`. Returns 1 on the first hit, 0 when none is inside.
 *
 * Adapted from rac-sac-decomp
 * src/levels/shared/PROJECTILE_FindClosestProjectileInSphere__FPC4VEC3fP4Moby.c
 *
 * Reopen with a source form that links exactly without that construct (see
 * the attempts described above).
 */
typedef struct {
    float x, y, z;
} VEC3;

typedef struct Moby {
    unsigned char pad0[0x30];
    VEC3 pos;
    unsigned char pad1[0x80 - 0x3C];
} Moby;

typedef struct TrackedType {
    unsigned char pad0[0x0C];
    Moby *instances;
    unsigned char pad1[0x3C - 0x10];
    unsigned int count;
} TrackedType;

extern unsigned int D_L01_0026D0C8;
extern TrackedType *D_L01_003B3238[];
extern int func_L01_138130(Moby *moby, Moby *ignore);

int PROJECTILE_IsProjectileInSphere__FPC4VEC3fP4Moby(const VEC3 *pos, float radius, Moby *ignore)
{
    float radius2;
    unsigned int i;

    radius2 = radius * radius;
    for (i = 0; i < D_L01_0026D0C8; i++) {
        TrackedType *type;
        Moby *instances;
        Moby *p;
        Moby *end;
        VEC3 *mpos;

        type = D_L01_003B3238[i];
        instances = type->instances;
        end = instances + type->count;
        p = instances;
        if (p == end)
            continue;
        mpos = &p->pos;
        do {
            float dx, dy, dz, d2;

            if (func_L01_138130(p, ignore)) {
                dx = mpos->x - pos->x;
                dy = mpos->y - pos->y;
                dz = mpos->z - pos->z;
                d2 = dx * dx + dy * dy + dz * dz;
                if (d2 <= radius2) {
                    return 1;
                }
            }
            p = p + 1;
            mpos = (VEC3 *)((char *)mpos + 0x80);
        } while (p != end);
    }
    return 0;
}
