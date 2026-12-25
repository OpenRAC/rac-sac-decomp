/* DamLeak_Burst__Fv -- 84 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Plays the sound of a bursting leak and notes that the dam has burst.
 * The value that the sound call returns is not used.
 */

extern unsigned char D_L27_0020B928;

extern int SOUND_PlayPositionalSound__FUiUiPC4VEC3ffbfff(
    unsigned int bank, unsigned int id, const struct VEC3 *pos, float f0,
    float f1, int flag, float f2, float f3, float f4);

void DamLeak_Burst__Fv(void)
{
    SOUND_PlayPositionalSound__FUiUiPC4VEC3ffbfff(
        0x6DBE0EA3, 0xA5F50D10, 0, 1.0f, 1.0f, 1, 1.0f, 1.0f, 1.0f);
    D_L27_0020B928 = 1;
}
