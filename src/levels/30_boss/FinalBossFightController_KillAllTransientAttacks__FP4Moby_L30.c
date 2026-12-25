/* FinalBossFightController_KillAllTransientAttacks__FP4Moby -- 128 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Destroys every projectile and other passing attack of the suits.
 */

struct Moby;
struct MobyType;

extern struct MobyType *MOBY_GetType__FUi(unsigned int id);
extern void MOBY_DestroyAllByType__FP8MobyType(struct MobyType *type);
extern void Nefarious_ClearBullets__Fv(void);

void FinalBossFightController_KillAllTransientAttacks__FP4Moby(struct Moby *self)
{
    MOBY_DestroyAllByType__FP8MobyType(MOBY_GetType__FUi(0xF03ED499));
    MOBY_DestroyAllByType__FP8MobyType(MOBY_GetType__FUi(0x77575DD7));
    Nefarious_ClearBullets__Fv();
    MOBY_DestroyAllByType__FP8MobyType(MOBY_GetType__FUi(0xFFE9696F));
    MOBY_DestroyAllByType__FP8MobyType(MOBY_GetType__FUi(0xE70C9C6C));
    MOBY_DestroyAllByType__FP8MobyType(MOBY_GetType__FUi(0x1F5C930F));
}
