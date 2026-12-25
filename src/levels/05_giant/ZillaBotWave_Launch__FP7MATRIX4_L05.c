/* ZillaBotWave_Launch__FP7MATRIX4 -- 48 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Creates the shock wave at a matrix. The moby it returns is not used.
 */

struct Moby;
struct MATRIX4;

extern struct Moby *MOBY_CreateMoby__FUiUiPC7MATRIX4Uc(unsigned int type, unsigned int form, const struct MATRIX4 *mtx, unsigned char flags);

void ZillaBotWave_Launch__FP7MATRIX4(struct MATRIX4 *mtx)
{
    MOBY_CreateMoby__FUiUiPC7MATRIX4Uc(0x7457ACE5, 0x7457ACE5, mtx, 0);
}
