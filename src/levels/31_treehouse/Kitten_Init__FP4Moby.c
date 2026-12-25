/* Kitten_Init__FP4Moby -- 112 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Shrinks the kitten to a third of its size and plays its sound.
 * The handle of the sound is dropped.
 */

typedef struct MATRIX4 {
    float m[4][4];                  /* 0x00 */
} MATRIX4;

struct Moby {
    MATRIX4 matrix;                 /* 0x00 */
};

struct SOUND_ASSET_HANDLE;

extern struct SOUND_ASSET_HANDLE D_L31_00387F30;

extern void MatrixMulAssign__F17MatrixOpScaleEnumP7MATRIX4fff(int op, MATRIX4 *matrix, float x,
                                                              float y, float z);
extern unsigned int MOBY_PlaySound__FP4MobyRC18SOUND_ASSET_HANDLEffbfUcT4(
    struct Moby *moby, const struct SOUND_ASSET_HANDLE *sound, float volume, float pitch, int a,
    float distance, unsigned char b, int c);

int Kitten_Init__FP4Moby(struct Moby *self)
{
    MatrixMulAssign__F17MatrixOpScaleEnumP7MATRIX4fff(0, &self->matrix, 0.33f, 0.33f, 0.33f);
    MOBY_PlaySound__FP4MobyRC18SOUND_ASSET_HANDLEffbfUcT4(self, &D_L31_00387F30, 1.0f, 1.0f, 1,
                                                          1.0f, 0, 0);
    return 1;
}
