/* ThrowTieTether_Damage__FP4Mobyf14MobyDamageType18MobyDamageStrengthPC4VEC4T4T0 -- 132 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Breaks the tether with a sound when a throwing tie hits it; anything else leaves it whole.
 */

typedef struct VEC4 VEC4;
struct SOUND_ASSET_HANDLE;

typedef struct MobyType {
    char pad_00[0x30];
    unsigned int id;                /* 0x30 */
} MobyType;

typedef struct Moby {
    char pad_00[0x40];
    MobyType *type;                 /* 0x40 */
    char pad_44;
    unsigned char mode;             /* 0x45 */
} Moby;

extern const struct SOUND_ASSET_HANDLE D_L01_003B0E40;

extern int MOBY_PlaySound__FP4MobyRC18SOUND_ASSET_HANDLEffbfUcT4(
    Moby *moby, const struct SOUND_ASSET_HANDLE *sound, float volume, float pitch, int b, float distance,
    unsigned char c, int d);
extern void ThrowTieTether_Break__FP4Moby(Moby *self);

int ThrowTieTether_Damage__FP4Mobyf14MobyDamageType18MobyDamageStrengthPC4VEC4T4T0(
    Moby *self, float damage, int type, int strength, const VEC4 *position, const VEC4 *direction,
    Moby *attacker)
{
    if (self->mode != 2 && attacker != 0 && attacker->type->id == 0x422D8F0B) {
        MOBY_PlaySound__FP4MobyRC18SOUND_ASSET_HANDLEffbfUcT4(self, &D_L01_003B0E40, 1.0f, 1.0f, 1, 1.0f,
                                                              0, 0);
        ThrowTieTether_Break__FP4Moby(self);
        return 3;
    }
    return 1;
}
