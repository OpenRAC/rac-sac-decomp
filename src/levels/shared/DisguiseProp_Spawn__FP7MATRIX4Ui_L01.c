/* DisguiseProp_Spawn__FP7MATRIX4Ui -- 40 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Creates the disguise prop with the given id at a matrix.
 */

typedef struct Moby Moby;
typedef struct MATRIX4 MATRIX4;

extern Moby *MOBY_CreateMoby__FUiUiPC7MATRIX4Uc(unsigned int type, unsigned int id, const MATRIX4 *matrix, unsigned char form);

Moby *DisguiseProp_Spawn__FP7MATRIX4Ui(MATRIX4 *matrix, unsigned int id)
{
    return MOBY_CreateMoby__FUiUiPC7MATRIX4Uc(0x6386A925, id, matrix, 0);
}
