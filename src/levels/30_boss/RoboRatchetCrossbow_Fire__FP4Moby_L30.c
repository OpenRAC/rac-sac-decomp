/* RoboRatchetCrossbow_Fire__FP4Moby -- 112 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Puts the crossbow in its firing mode, with the matching animation and sound.
 */

typedef struct SOUND_ASSET_HANDLE {
    unsigned int word_00;           /* 0x00 */
    unsigned int word_04;           /* 0x04 */
} SOUND_ASSET_HANDLE;

typedef struct Moby {
    char pad_00[0x45];
    unsigned char mode;             /* 0x45 */
} Moby;

extern SOUND_ASSET_HANDLE D_L30_0039E5C8;
extern void MOBY_BlendMobyAnim__FP4MobyUifbT3f(Moby *moby, unsigned int anim, float blend, int a,
    int b, float start);
extern int MOBY_PlaySound__FP4MobyRC18SOUND_ASSET_HANDLEffbfUcT4(Moby *moby,
    const SOUND_ASSET_HANDLE *sound, float volume, float pitch, int a, float distance,
    unsigned char b, int c);

void RoboRatchetCrossbow_Fire__FP4Moby(Moby *self)
{
    self->mode = 2;
    MOBY_BlendMobyAnim__FP4MobyUifbT3f(self, 2, 0.125f, 0, 1, 0.0f);
    MOBY_PlaySound__FP4MobyRC18SOUND_ASSET_HANDLEffbfUcT4(self, &D_L30_0039E5C8, 1.0f, 1.0f, 1, 1.0f, 0, 0);
}
