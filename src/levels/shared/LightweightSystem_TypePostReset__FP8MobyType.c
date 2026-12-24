/* LightweightSystem_TypePostReset__FP8MobyType -- 52 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Creates the moby that runs the lightweight system again and resets its animations.
 */

#define LIGHTWEIGHT_SYSTEM_TYPE 0x8AA8E3A3

struct Moby;
struct MobyType;
struct MATRIX4;

extern struct Moby *MOBY_CreateMoby__FUiUiPC7MATRIX4Uc(unsigned int type, unsigned int id, const struct MATRIX4 *matrix, int form);
extern void LWANIM_Reset__Fv(void);

void LightweightSystem_TypePostReset__FP8MobyType(struct MobyType *type)
{
    MOBY_CreateMoby__FUiUiPC7MATRIX4Uc(LIGHTWEIGHT_SYSTEM_TYPE, 0, 0, 0);
    LWANIM_Reset__Fv();
}
