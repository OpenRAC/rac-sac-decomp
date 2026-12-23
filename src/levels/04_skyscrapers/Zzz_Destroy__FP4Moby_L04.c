/* Zzz_Destroy__FP4Moby -- 100 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Destroys a sleep letter together with all the letters that follow it.
 */

typedef struct Moby Moby;

typedef struct ZzzState {
    char pad_00[0x14];
    Moby *next;                     /* 0x14 */
} ZzzState;

struct Moby {
    char pad_00[0x58];
    ZzzState *state;                /* 0x58 */
};

extern void MOBY_DestroyMoby__FP4MobybN21(Moby *moby, int flag1, int flag2, int flag3);

void Zzz_Destroy__FP4Moby(Moby *self)
{
    Moby *next;

    for (next = self->state->next; next; next = next->state->next)
        Zzz_Destroy__FP4Moby(next);
    MOBY_DestroyMoby__FP4MobybN21(self, 1, 1, 1);
}
