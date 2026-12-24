/* Lvl04PistonGrunt_Spawn__FP7MATRIX4Ui -- 40 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Creates a piston grunt with the given id at the given matrix.
 */

struct Moby;
struct MATRIX4;

extern struct Moby *MOBY_CreateMoby__FUiUiPC7MATRIX4Uc(unsigned int type, unsigned int id, const struct MATRIX4 *matrix, int form);

struct Moby *Lvl04PistonGrunt_Spawn__FP7MATRIX4Ui(struct MATRIX4 *matrix, unsigned int id)
{
    return MOBY_CreateMoby__FUiUiPC7MATRIX4Uc(0x56719F2F, id, matrix, 0);
}
