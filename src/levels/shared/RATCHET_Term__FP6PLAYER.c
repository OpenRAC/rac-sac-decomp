/* RATCHET_Term__FP6PLAYER -- 88 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Destroys the two mobys that the player owns, if they exist, and clears
 * the pointers to them.
 */

struct Moby;

typedef struct PLAYER {
    char pad_000[0xB90];
    struct Moby *moby_B90;          /* 0xB90 */
    struct Moby *moby_B94;          /* 0xB94 */
} PLAYER;

extern void MOBY_DestroyMoby__FP4MobybN21(struct Moby *moby, int flag1, int flag2, int flag3);

void RATCHET_Term__FP6PLAYER(PLAYER *self)
{
    if (self->moby_B90 != 0) {
        MOBY_DestroyMoby__FP4MobybN21(self->moby_B90, 1, 1, 1);
        self->moby_B90 = 0;
    }
    if (self->moby_B94 != 0) {
        MOBY_DestroyMoby__FP4MobybN21(self->moby_B94, 1, 1, 1);
        self->moby_B94 = 0;
    }
}
