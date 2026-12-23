/* Lvl07PipeLid_Damage__FP4Mobyf14MobyDamageType18MobyDamageStrengthPC4VEC4T4T0 -- 128 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Drops the lid shut with a clang when one particular type of object hits it;
 * anything else has no effect.
 */

typedef struct SOUND_ASSET_HANDLE {
    unsigned int word_00;           /* 0x00 */
    unsigned int word_04;           /* 0x04 */
} SOUND_ASSET_HANDLE;

typedef struct VEC4 VEC4;

typedef struct MobyType {
    char pad_00[0x30];
    unsigned int id;                /* 0x30 */
} MobyType;

typedef struct Moby {
    char pad_00[0x40];
    MobyType *type;                 /* 0x40 */
} Moby;

extern SOUND_ASSET_HANDLE D_L19_003BF170;   /* lid sound */

extern void Lvl07PipeLid_DropClosed__FP4Moby(Moby *self);
extern int MOBY_PlaySound__FP4MobyRC18SOUND_ASSET_HANDLEffbfUcT4(
    Moby *moby, const SOUND_ASSET_HANDLE *handle, float volume, float pitch, int loop,
    float distance, unsigned char channel, int flag);

int Lvl07PipeLid_Damage__FP4Mobyf14MobyDamageType18MobyDamageStrengthPC4VEC4T4T0(
    Moby *self, float amount, int type, int strength, const VEC4 *position, const VEC4 *direction,
    Moby *attacker)
{
    if (attacker != 0 && attacker->type != 0 && attacker->type->id == 0x422D8F0B) {
        Lvl07PipeLid_DropClosed__FP4Moby(self);
        MOBY_PlaySound__FP4MobyRC18SOUND_ASSET_HANDLEffbfUcT4(self, &D_L19_003BF170, 1.0f, 1.0f, 1,
                                                              1.0f, 0, 0);
        return 3;
    }
    return 1;
}
