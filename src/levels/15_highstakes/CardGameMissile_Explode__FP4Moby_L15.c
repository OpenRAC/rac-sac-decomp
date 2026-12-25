/* CardGameMissile_Explode__FP4Moby -- 144 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Emits the explosion of the missile, replaces its flight sound with the
 * explosion sound and destroys the missile.
 */

typedef struct VEC3 {
    float x;
    float y;
    float z;
} VEC3;

typedef struct SOUND_ASSET_HANDLE {
    unsigned int word_00;
    unsigned int word_04;
} SOUND_ASSET_HANDLE;

typedef struct CardGameMissile {
    float speed;               /* 0x00 */
    unsigned int sound;        /* 0x04 */
} CardGameMissile;

typedef struct Moby {
    char pad_00[0x30];
    VEC3 pos;                  /* 0x30 */
    char pad_3C[0x1C];
    CardGameMissile *state;  /* 0x58 */
} Moby;

extern void FIRECRACKER_Emit__F27FIRECRACKER_SortedBuiltinIDPC4VEC3(unsigned int id, const VEC3 *pos);
extern void SOUND_StopPositionalSound__FUib(unsigned int handle, int flag);
extern unsigned int SOUND_PlayPositionalSound__FRC18SOUND_ASSET_HANDLEPC4VEC3ffbfff(const SOUND_ASSET_HANDLE *handle, const VEC3 *pos, float volume, float pitch, int flag, float a, float b, float c);
extern void MOBY_DestroyMoby__FP4MobybN21(Moby *moby, int flag1, int flag2, int flag3);
extern SOUND_ASSET_HANDLE D_L15_003972D8;

void CardGameMissile_Explode__FP4Moby(Moby *self)
{
    CardGameMissile *missile = self->state;

    FIRECRACKER_Emit__F27FIRECRACKER_SortedBuiltinIDPC4VEC3(0x15, &self->pos);
    SOUND_StopPositionalSound__FUib(missile->sound, 1);
    SOUND_PlayPositionalSound__FRC18SOUND_ASSET_HANDLEPC4VEC3ffbfff(&D_L15_003972D8, &self->pos, 1.0f, 1.0f, 1, 1.0f, 1.0f, 1.0f);
    MOBY_DestroyMoby__FP4MobybN21(self, 0, 1, 1);
}
