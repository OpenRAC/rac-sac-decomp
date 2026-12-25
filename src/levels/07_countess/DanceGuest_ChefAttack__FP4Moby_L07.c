/* DanceGuest_ChefAttack__FP4Moby -- 84 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Starts the attack animation of an idle guest of the chef kind.
 */

typedef struct GuestParams {
    int type;                       /* 0x00 */
} GuestParams;

typedef struct Moby {
    char pad_00[0x45];
    unsigned char mode;             /* 0x45 */
    char pad_46[0xE];
    GuestParams *params;            /* 0x54 */
} Moby;

extern void MOBY_BlendMobyAnim__FP4MobyUifbT3f(Moby *moby, unsigned int anim, float blend, int a, int b, float start);

void DanceGuest_ChefAttack__FP4Moby(Moby *self)
{
    if (self->params->type == 1 && self->mode == 0) {
        self->mode = 1;
        MOBY_BlendMobyAnim__FP4MobyUifbT3f(self, 0, 0.125f, 0, 1, 0.0f);
    }
}
