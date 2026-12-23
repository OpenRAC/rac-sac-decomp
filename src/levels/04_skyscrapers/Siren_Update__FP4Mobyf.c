/* Siren_Update__FP4Mobyf -- 128 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Keeps an active siren flashing red, starting the next flash when the last one
 * has ended; an inactive siren gets its plain colour back.
 */

typedef struct Moby {
    char pad_00[0x45];
    unsigned char mode;             /* 0x45 */
    char pad_46[0x1E];
    int flags;                      /* 0x64 */
    char pad_68[4];
    unsigned int color;             /* 0x6C */
} Moby;

typedef struct MobyFlashParams MobyFlashParams;

extern const MobyFlashParams D_L04_002CE730;

extern int MobyColor_IsFlashing__FP4Moby(Moby *moby);
extern void MobyColor_Flash__FP4MobyUiPC15MobyFlashParamsb(Moby *moby, unsigned int color,
                                                         const MobyFlashParams *params, int flag);

void Siren_Update__FP4Mobyf(Moby *self, float dt)
{
    if (self->mode == 1) {
        if (!MobyColor_IsFlashing__FP4Moby(self)) {
            MobyColor_Flash__FP4MobyUiPC15MobyFlashParamsb(self, 0xFF0000FF, &D_L04_002CE730, 0);
            return;
        }
    } else {
        self->color = 0xFFFFFFFF;
    }
    self->flags &= ~0x40;
}
