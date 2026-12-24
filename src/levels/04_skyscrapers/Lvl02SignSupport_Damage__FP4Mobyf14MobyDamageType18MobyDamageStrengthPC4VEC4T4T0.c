/* Lvl02SignSupport_Damage__FP4Mobyf14MobyDamageType18MobyDamageStrengthPC4VEC4T4T0 -- 56 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Lets off a firecracker at the support, passes the hit on and reports the damage
 * as taken.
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

typedef struct Moby {
    MATRIX4 matrix;                 /* 0x00 */
} Moby;

extern void FIRECRACKER_Emit__F27FIRECRACKER_SortedBuiltinIDPC4VEC3(unsigned int id, const VEC3 *pos);
extern void Lvl02SignSupport_GetHit__FP4Moby(Moby *self);

int Lvl02SignSupport_Damage__FP4Mobyf14MobyDamageType18MobyDamageStrengthPC4VEC4T4T0(Moby *self, float damage,
    int type, int strength, const VEC4 *pos, const VEC4 *direction, Moby *attacker)
{
    FIRECRACKER_Emit__F27FIRECRACKER_SortedBuiltinIDPC4VEC3(0x19, (const VEC3 *)&self->matrix.pos);
    Lvl02SignSupport_GetHit__FP4Moby(self);
    return 3;
}
