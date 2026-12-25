/* CanActivate__16StaticMidge_Hack -- 164 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * The hacking idle runs only for midges set up to hack: it goes on until its animation
 * ends, and then starts again by chance.
 */

typedef struct MidgeParams {
    char pad_00[0x40];
    unsigned char canHack;          /* 0x40 */
} MidgeParams;

typedef struct Moby {
    char pad_00[0x54];
    MidgeParams *params;                   /* 0x54 */
} Moby;

typedef struct StateContext {
    char pad_00[4];
    struct StaticMidge_Hack *current;       /* 0x04 */
    char pad_08[8];
    Moby *moby;                     /* 0x10 */
} StateContext;

typedef struct StaticMidge_Hack {
    char pad_00[4];
    StateContext *context;          /* 0x04 */
    char pad_08[0x10];
    float chance;                   /* 0x18 */
} StaticMidge_Hack;

extern int MOBY_CheckMobyAnimDone__FPC4Mobyb(const Moby *moby, int checkLoop);
extern int rand(void);

/* A random number from 0 to 1. */
static __inline__ float RandomFloat(void)
{
    return rand() * 4.656613e-10f;
}

int CanActivate__16StaticMidge_Hack(StaticMidge_Hack *self)
{
    Moby *moby = self->context->moby;
    int done;

    if (!moby->params->canHack) {
        return 0;
    }
    done = MOBY_CheckMobyAnimDone__FPC4Mobyb(moby, 1);
    if (self->context->current == self && !done) {
        return 1;
    }
    return done && RandomFloat() < self->chance;
}
