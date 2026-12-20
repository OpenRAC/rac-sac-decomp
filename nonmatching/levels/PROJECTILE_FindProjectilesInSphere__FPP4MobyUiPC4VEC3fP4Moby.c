/* PROJECTILE_FindProjectilesInSphere__FPP4MobyUiPC4VEC3fP4Moby -- 348 bytes. LEVEL1.REL 0x137D30 (23 placements).
 *
 * Not a match under AGENTS.md. Profile rac5-gnu-ee-trial:-O2 -G0.
 * This form links exactly at every placement,
 * but only through a construct the rules do not accept:
 * redundant alias or copy (second induction pointer mpos) / comment
 * 'written from the listing': Same 'VEC3 *mpos = &p->pos;' advanced by 0x80
 * next to 'p = p + 1'. The header says 'the output store and count are
 * written from the listing'..
 * Without it: 0/23 placements exact; same class as its sibling: only the
 * prologue scheduling of 'mul.s $f20,$f12,$f12' and the $f20 spill is
 * earlier than in retail (diff at body byte 0xC).
 *
 * Walks every tracked MobyType instance array (stride 0x80) and stores each
 * projectile, other than the ignored moby, that lies inside the sphere
 * around `pos` into `out`, up to `max` entries. Returns the number stored.
 *
 * Adapted from rac-sac-decomp
 * nonmatching/levels/PROJECTILE_IsProjectileInSphere__FPC4VEC3fP4Moby.c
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

unsigned int PROJECTILE_FindProjectilesInSphere__FPP4MobyUiPC4VEC3fP4Moby(Moby **out, unsigned int max, const VEC3 *pos, float radius, Moby *ignore)
{
    float radius2;
    unsigned int found;
    unsigned int i;

    found = 0;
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
                    out[found] = p;
                    found++;
                    if (found == max) {
                        return found;
                    }
                }
            }
            p = p + 1;
            mpos = (VEC3 *)((char *)mpos + 0x80);
        } while (p != end);
    }
    return found;
}
