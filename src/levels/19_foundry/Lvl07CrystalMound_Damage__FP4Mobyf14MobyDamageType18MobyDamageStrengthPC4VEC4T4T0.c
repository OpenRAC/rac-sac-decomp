/* Lvl07CrystalMound_Damage__FP4Mobyf14MobyDamageType18MobyDamageStrengthPC4VEC4T4T0 -- 116 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Explodes the mound when one particular type of moby hits it from above, and
 * absorbs every other hit.
 */

typedef struct VEC4 {
    float x;                        /* 0x00 */
    float y;                        /* 0x04 */
    float z;                        /* 0x08 */
    float w;                        /* 0x0C */
} VEC4;

typedef struct MobyType {
    char pad_00[0x30];
    unsigned int id;                /* 0x30 */
} MobyType;

typedef struct Moby {
    char pad_00[0x30];
    VEC4 pos;                       /* 0x30 */
    MobyType *type;                 /* 0x40 */
} Moby;

extern void Lvl07CrystalMound_Asplode__FP4Moby(Moby *self);

int Lvl07CrystalMound_Damage__FP4Mobyf14MobyDamageType18MobyDamageStrengthPC4VEC4T4T0(
    Moby *self, float amount, int type, int strength, const VEC4 *pos, const VEC4 *dir, Moby *source)
{
    if (source != 0 && source->type != 0 && source->type->id == 0x29E37190 && pos != 0 &&
        pos->y > self->pos.y + 0.5f) {
        Lvl07CrystalMound_Asplode__FP4Moby(self);
        return 3;
    }
    return 1;
}
