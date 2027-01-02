/* RATCHET_UpdateIdles__FP7RATCHET -- 496 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Runs Ratchet's idle animation timers: restarts the idle countdown with a
 * random delay and blends the next idle animation when the current one ends.
 * Adapted from rac5-sm-decomp src/levels/01_pokitaru/LEVEL_01_03E928.c.
 */

typedef struct Moby {
    char pad_00[0x48];
    void *mixer; /* 0x48 */
} Moby;

typedef struct RATCHET {
    char pad_000[0x260];
    unsigned long long flags; /* 0x260 */
    char pad_268[0x40];
    float timer;              /* 0x2A8 */
    int phase;                /* 0x2AC */
    float cooldown;           /* 0x2B0 */
    char pad_2B4[0x800];
    short h_AB4;              /* 0xAB4 */
    char pad_AB6[0xDA];
    Moby *moby;               /* 0xB90 */
} RATCHET;

extern int rand(void);

static inline float RandRange(float lo, float hi)
{
    float range = hi - lo;

    return lo + range * ((float)rand() * (1.0f / 2147483648.0f));
}

extern unsigned int *MOBY_GetMobyAnim__FPC4Moby(const Moby *moby);
extern int ANIM_IsBlending__FPC10ANIM_Mixer(const void *mixer);
extern int MOBY_CheckMobyAnimDone__FPC4Mobyb(const Moby *moby, int check_loop);
extern void MOBY_BlendMobyAnim__FP4MobyUifbT3f(Moby *moby, unsigned int anim, float blend, int a, int b, float c);

void RATCHET_UpdateIdles__FP7RATCHET(RATCHET *self)
{
    unsigned int r;
    int v;

    if (self->moby == 0) {
        return;
    }
    r = (unsigned int)MOBY_GetMobyAnim__FPC4Moby(self->moby);
    if (self->flags & 0x1000000000000ULL) {
        if (self->cooldown == 0.0f && self->h_AB4 == 0 && r == 0) {
            self->cooldown = 720.0f * (1.0f / 25.0f);
            self->timer = RandRange(300.0f * (1.0f / 25.0f), 720.0f * (1.0f / 25.0f));
            MOBY_BlendMobyAnim__FP4MobyUifbT3f(self->moby, 4, 0.2f, 0, 1, 0.0f);
            return;
        }
        if (self->timer == 0.0f && r == 0) {
            v = 2;
            if (self->phase == 2) {
                v = 3;
            }
            self->phase = v;
            MOBY_BlendMobyAnim__FP4MobyUifbT3f(self->moby, v, 0.2f, 0, 1, 0.0f);
            self->timer = RandRange(300.0f * (1.0f / 25.0f), 720.0f * (1.0f / 25.0f));
            return;
        }
    }
    if (r < 2) {
        return;
    }
    if (ANIM_IsBlending__FPC10ANIM_Mixer(self->moby->mixer) == 0 && MOBY_CheckMobyAnimDone__FPC4Mobyb(self->moby, 1) != 0) {
        MOBY_BlendMobyAnim__FP4MobyUifbT3f(self->moby, 0, 0.2f, 0, 1, 0.0f);
    }
}
