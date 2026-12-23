/* KudzuJumpPad_Grow__FP4Moby -- 76 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Starts the growth of a waiting jump pad and shows it together with its stem.
 */

typedef struct Moby {
    char pad_00[0x45];
    unsigned char mode;             /* 0x45 */
    unsigned char phase;            /* 0x46 */
    char pad_47[0xD];
    struct KudzuJumpPadParams *params; /* 0x54 */
    char pad_58[0xC];
    int flags;                      /* 0x64 */
    char pad_68[8];
    int timer;                      /* 0x70 */
} Moby;

typedef struct KudzuJumpPadParams {
    char pad_00[8];
    Moby *stem;                     /* 0x08 */
} KudzuJumpPadParams;

#define MODE_WAITING 2
#define MODE_GROWING 3
#define FLAG_HIDDEN 0x20

static __inline__ void SetMode(Moby *self, int mode)
{
    self->mode = mode;
    self->phase = 0;
    self->timer = 0;
}

void KudzuJumpPad_Grow__FP4Moby(Moby *self)
{
    if (self->mode == MODE_WAITING) {
        KudzuJumpPadParams *params = self->params;

        self->flags &= ~FLAG_HIDDEN;
        params->stem->flags &= ~FLAG_HIDDEN;
        SetMode(self, MODE_GROWING);
    }
}
