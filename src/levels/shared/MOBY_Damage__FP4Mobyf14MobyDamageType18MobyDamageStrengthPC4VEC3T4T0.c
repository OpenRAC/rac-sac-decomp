/* MOBY_Damage__FP4Mobyf14MobyDamageType18MobyDamageStrengthPC4VEC3T4T0 -- 132 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Widens the optional hit position (w = 1) and direction (w = 0) to four
 * component vectors and forwards the hit to the damage handler of the moby's class.
 */

typedef struct VEC3 {
    float x; /* 0x00 */
    float y; /* 0x04 */
    float z; /* 0x08 */
} VEC3;

typedef struct VEC4 {
    float x; /* 0x00 */
    float y; /* 0x04 */
    float z; /* 0x08 */
    float w; /* 0x0C */
} VEC4;

typedef int MobyDamageType;
typedef int MobyDamageStrength;

typedef struct Moby Moby;

typedef struct MobyClass {
    char pad_00[0x20];
    int (*damage)(Moby *moby, float amount, MobyDamageType type, MobyDamageStrength strength,
                  const VEC4 *pos, const VEC4 *dir, Moby *source); /* 0x20 */
} MobyClass;

struct Moby {
    char pad_00[0x40];
    MobyClass *mobyClass; /* 0x40 */
};

int MOBY_Damage__FP4Mobyf14MobyDamageType18MobyDamageStrengthPC4VEC3T4T0(Moby *self, float amount,
                                                                         MobyDamageType type,
                                                                         MobyDamageStrength strength,
                                                                         const VEC3 *pos, const VEC3 *dir,
                                                                         Moby *source)
{
    MobyClass *mobyClass = self->mobyClass;
    VEC4 pos4;
    VEC4 dir4;
    VEC4 *pPos = 0;
    VEC4 *pDir = 0;

    if (pos) {
        pos4.x = pos->x;
        pos4.y = pos->y;
        pos4.z = pos->z;
        pos4.w = 1.0f;
        pPos = &pos4;
    }
    if (dir) {
        dir4.x = dir->x;
        dir4.y = dir->y;
        dir4.z = dir->z;
        dir4.w = 0.0f;
        pDir = &dir4;
    }
    return mobyClass->damage(self, amount, type, strength, pPos, pDir, source);
}
