/* CanActivate__24Doppleganger_GetHitMajor -- 60 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * The state may be entered again only while it is the active one and the
 * animation of its object is still playing.
 */

typedef struct Moby Moby;
typedef struct Doppleganger_GetHitMajor Doppleganger_GetHitMajor;

typedef struct StateMachine {
    int unk_00;
    Doppleganger_GetHitMajor *active;  /* 0x04 */
    char pad_08[8];
    Moby *moby;     /* 0x10 */
} StateMachine;

struct Doppleganger_GetHitMajor {
    int unk_00;
    StateMachine *machine; /* 0x04 */
};

extern int MOBY_CheckMobyAnimDone__FPC4Mobyb(const Moby *moby, int check_loop);

static __inline__ int IsAnimPlaying(const Moby *moby)
{
    return !MOBY_CheckMobyAnimDone__FPC4Mobyb(moby, 1);
}

long long CanActivate__24Doppleganger_GetHitMajor(Doppleganger_GetHitMajor *self)
{
    long long canActivate = 0;

    if (self->machine->active == self) {
        canActivate = IsAnimPlaying(self->machine->moby);
    }
    return canActivate;
}
