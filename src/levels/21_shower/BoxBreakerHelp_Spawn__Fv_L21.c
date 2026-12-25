/* BoxBreakerHelp_Spawn__Fv -- 44 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Creates the box breaker help moby without a matrix. The new moby is not used.
 */

typedef struct Moby Moby;
typedef struct MATRIX4 MATRIX4;

extern Moby *MOBY_CreateMoby__FUiUiPC7MATRIX4Uc(unsigned int type, unsigned int id, const MATRIX4 *m, unsigned char n);

void BoxBreakerHelp_Spawn__Fv(void)
{
    MOBY_CreateMoby__FUiUiPC7MATRIX4Uc(0xD70D1864, 0, 0, 0);
}
