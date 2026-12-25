/* DamIntro_Init__FP4Moby -- 136 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Resolves the three moby links of the dam intro and puts it in its first
 * mode. Returns -1 while g_moby_firstInit is clear and 0 when a link cannot be
 * resolved.
 */

typedef struct Moby Moby;

typedef struct MobyLink {
    Moby *moby;                 /* 0x00 */
} MobyLink;

typedef struct DamIntroParams {
    MobyLink links[3];          /* 0x00 */
} DamIntroParams;

struct Moby {
    char pad_00[0x45];
    unsigned char mode;         /* 0x45 */
    unsigned char phase;        /* 0x46 */
    char pad_47[0x54 - 0x47];
    DamIntroParams *params;     /* 0x54 */
    char pad_58[0x70 - 0x58];
    float timer;                /* 0x70 */
};

extern unsigned char g_moby_firstInit;
extern unsigned int MOBY_InitMobyLink__FP8MobyLinkb(MobyLink *link,
                                                    int allow_missing);

int DamIntro_Init__FP4Moby(Moby *self)
{
    DamIntroParams *params = self->params;
    unsigned int i;

    if (!g_moby_firstInit) {
        return -1;
    }
    for (i = 0; i < 3; i++) {
        if (!MOBY_InitMobyLink__FP8MobyLinkb(&params->links[i], 0)) {
            return 0;
        }
    }
    self->mode = 0;
    self->phase = 0;
    self->timer = 0.0f;
    return 1;
}
