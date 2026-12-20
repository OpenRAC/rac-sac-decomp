/* Nefarious_NotifyRepairComplete__FP4Moby -- 56 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Clears the repair counter in the moby's data block and blends the moby
 * into its repair-complete animation.
 */

struct NefMobyData {
    unsigned char pad_00[0x58];  /* 0x00 */
    int repairCounter;           /* 0x58 */
};

struct NefMoby {
    unsigned char pad_00[0x58];        /* 0x00 */
    struct NefMobyData *data;          /* 0x58 */
};

extern void MOBY_BlendMobyAnim__FP4MobyUifbT3f(struct NefMoby *moby, unsigned int anim,
                                               float blend, int a, int b, float speed);

void Nefarious_NotifyRepairComplete__FP4Moby(struct NefMoby *self)
{
    struct NefMobyData *data = self->data;

    data->repairCounter = 0;
    MOBY_BlendMobyAnim__FP4MobyUifbT3f(self, 0, 0.125f, 0, 1, 0.0f);
}
