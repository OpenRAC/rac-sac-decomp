/* Lvl02TinyCar_Damage__FP4Mobyf14MobyDamageType18MobyDamageStrengthPC4VEC4T4T0 -- 132 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Any damage blows the tiny car up: plays the explosion sound, emits a
 * firecracker effect at its position and destroys it.
 */

typedef struct {
    float x, y, z;
} VEC3;

typedef struct {
    float x, y, z, w;
} VEC4;

typedef struct Moby {
    char pad_00[0x30];
    VEC3 pos; /* 0x30 */
} Moby;

extern int SOUND_PlayPositionalSound__FUiUiPC4VEC3ffbfff(unsigned int bank, unsigned int id, const void *pos, float f0, float f1, int flag, float f2, float f3, float f4);
extern void FIRECRACKER_Emit__F27FIRECRACKER_SortedBuiltinIDPC4VEC3(unsigned int id, void *pos);
extern void MOBY_DestroyMoby__FP4MobybN21(struct Moby *moby, int flag1, int flag2, int flag3);

int Lvl02TinyCar_Damage__FP4Mobyf14MobyDamageType18MobyDamageStrengthPC4VEC4T4T0(
    Moby *self, float amount, int type, int strength, const VEC4 *point, const VEC4 *direction, Moby *source)
{
    SOUND_PlayPositionalSound__FUiUiPC4VEC3ffbfff(0x6DBE0EA3, 0x08982BA4, &self->pos, 1.0f, 1.0f, 1, 1.0f, 1.0f, 1.0f);
    FIRECRACKER_Emit__F27FIRECRACKER_SortedBuiltinIDPC4VEC3(3, &self->pos);
    MOBY_DestroyMoby__FP4MobybN21(self, 1, 1, 1);
    return 3;
}
