/* ElectricFloorSwitch_Damage__FP4Mobyf14MobyDamageType18MobyDamageStrengthPC4VEC4T4T0 -- 100 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Any damage turns an electric floor switch off, with a sound, while it is still on.
 */

typedef struct VEC3 {
    float x, y, z;
} VEC3;

typedef struct VEC4 {
    float x, y, z, w;
} VEC4;

typedef struct SOUND_ASSET_HANDLE {
    unsigned int bank;
    unsigned int id;
} SOUND_ASSET_HANDLE;

typedef struct Moby {
    char pad_00[0x45];
    unsigned char mode;             /* 0x45 */
} Moby;

extern const SOUND_ASSET_HANDLE D_L29_003C1160;

extern int MOBY_PlaySound__FP4MobyRC18SOUND_ASSET_HANDLEffbfUcT4(Moby *moby, const SOUND_ASSET_HANDLE *sound,
    float volume, float pitch, int loop, float distance, unsigned char priority, int flag);
extern void ElectricFloorSwitch_TurnOff__FP4Moby(Moby *moby);

int ElectricFloorSwitch_Damage__FP4Mobyf14MobyDamageType18MobyDamageStrengthPC4VEC4T4T0(Moby *self, float damage,
    int type, int strength, const VEC4 *pos, const VEC4 *direction, Moby *source)
{
    if (self->mode == 0) {
        MOBY_PlaySound__FP4MobyRC18SOUND_ASSET_HANDLEffbfUcT4(self, &D_L29_003C1160, 1.0f, 1.0f, 1, 1.0f, 0, 0);
        ElectricFloorSwitch_TurnOff__FP4Moby(self);
        return 2;
    }
    return 0;
}
