/* CactusPirate_Damage__FP4Mobyf14MobyDamageType18MobyDamageStrengthPC4VEC4T4T0 -- 228 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Damages the pirate. When its states do not handle a deadly hit it bursts into
 * goo and is destroyed; otherwise the frame of a reaction is noted.
 */

typedef struct SOUND_ASSET_HANDLE {
    unsigned char bytes[8];
} SOUND_ASSET_HANDLE;

typedef struct VEC3 {
    float x;
    float y;
    float z;
} VEC3;

typedef struct VEC4 {
    float x;
    float y;
    float z;
    float w;
} VEC4;

typedef struct MATRIX4 {
    VEC4 row[4];
} MATRIX4;

typedef struct EnemyStateMachine {
    char pad_00[0xE8];
} EnemyStateMachine;

typedef struct PirateData {
    float health;                       /* 0x000 */
    char pad_04[0x20];
    EnemyStateMachine machine;          /* 0x024 */
    char pad_10C[0xC];
    unsigned int hitFrame;              /* 0x118 */
} PirateData;

typedef struct Moby {
    char pad_00[0x30];
    VEC3 pos;                           /* 0x30 */
    char pad_3C[9];
    unsigned char mode;                 /* 0x45 */
    char pad_46[0x12];
    PirateData *data;                   /* 0x58 */
} Moby;

extern unsigned int g_frameCount;
extern SOUND_ASSET_HANDLE D_L27_00340F70;

extern int HandleDamage__17EnemyStateMachinef14MobyDamageType18MobyDamageStrengthPC4VEC4T4P4Moby(
    EnemyStateMachine *machine, float damage, int type, int strength, const VEC4 *direction,
    const VEC4 *impact, Moby *source);
extern int SOUND_PlayPositionalSound__FRC18SOUND_ASSET_HANDLEPC4VEC3ffbfff(
    const SOUND_ASSET_HANDLE *sound, const VEC3 *pos, float volume, float pitch,
    int restart, float minDistance, float maxDistance, float falloff);
extern int GooShrapnel_SpawnAndExplode__FPC7MATRIX4UiUi(const MATRIX4 *matrix, unsigned int id,
                                                       unsigned int variant);
extern void MOBY_DestroyMoby__FP4MobybN21(Moby *moby, int flag1, int flag2, int flag3);

int CactusPirate_Damage__FP4Mobyf14MobyDamageType18MobyDamageStrengthPC4VEC4T4T0(
    Moby *self, float damage, int type, int strength, const VEC4 *direction, const VEC4 *impact,
    Moby *source)
{
    PirateData *data = self->data;
    int result;

    result = HandleDamage__17EnemyStateMachinef14MobyDamageType18MobyDamageStrengthPC4VEC4T4P4Moby(
        &data->machine, damage, type, strength, direction, impact, source);
    if (result == -1 && data->health - damage <= 0.0f) {
        SOUND_PlayPositionalSound__FRC18SOUND_ASSET_HANDLEPC4VEC3ffbfff(
            &D_L27_00340F70, &self->pos, 1.0f, 1.0f, 1, 1.0f, 1.0f, 1.0f);
        GooShrapnel_SpawnAndExplode__FPC7MATRIX4UiUi((const MATRIX4 *)self, 0xEF76F84F,
                                                     self->mode == 3);
        MOBY_DestroyMoby__FP4MobybN21(self, 1, 1, 1);
        return 3;
    }
    if (result == 2) {
        data->hitFrame = g_frameCount;
    }
    return result;
}
