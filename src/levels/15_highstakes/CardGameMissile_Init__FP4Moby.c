/* CardGameMissile_Init__FP4Moby -- 92 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Clears the speed of the missile and starts its flight sound.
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

extern unsigned int SOUND_PlayPositionalSound__FRC18SOUND_ASSET_HANDLEPC4VEC3ffbfff(const SOUND_ASSET_HANDLE *handle, const VEC3 *pos, float volume, float pitch, int flag, float a, float b, float c);
extern SOUND_ASSET_HANDLE D_L15_003972D0;

int CardGameMissile_Init__FP4Moby(Moby *self)
{
    CardGameMissile *missile = self->state;

    missile->speed = 0.0f;
    missile->sound = SOUND_PlayPositionalSound__FRC18SOUND_ASSET_HANDLEPC4VEC3ffbfff(&D_L15_003972D0, &self->pos, 1.0f, 1.0f, 1, 1.0f, 1.0f, 1.0f);
    return 1;
}
