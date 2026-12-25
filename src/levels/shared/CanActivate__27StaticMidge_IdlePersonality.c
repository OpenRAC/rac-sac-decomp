/* CanActivate__27StaticMidge_IdlePersonality -- 148 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * The personality idle goes on until its animation ends, and then starts again by chance.
 */

typedef struct Moby {
    char pad_00[0x54];
    void *params;                   /* 0x54 */
} Moby;

typedef struct StateContext {
    char pad_00[4];
    struct StaticMidge_IdlePersonality *current;       /* 0x04 */
    char pad_08[8];
    Moby *moby;                     /* 0x10 */
} StateContext;

typedef struct StaticMidge_IdlePersonality {
    char pad_00[4];
    StateContext *context;          /* 0x04 */
    char pad_08[0x10];
    float chance;                   /* 0x18 */
} StaticMidge_IdlePersonality;

extern int MOBY_CheckMobyAnimDone__FPC4Mobyb(const Moby *moby, int checkLoop);
extern int rand(void);

/* A random number from 0 to 1. */
static __inline__ float RandomFloat(void)
{
    return rand() * 4.656613e-10f;
}

int CanActivate__27StaticMidge_IdlePersonality(StaticMidge_IdlePersonality *self)
{
    Moby *moby = self->context->moby;
    int done;

    done = MOBY_CheckMobyAnimDone__FPC4Mobyb(moby, 1);
    if (self->context->current == self && !done) {
        return 1;
    }
    return done && RandomFloat() < self->chance;
}
