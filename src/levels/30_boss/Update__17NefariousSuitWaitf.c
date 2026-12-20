/* Update__17NefariousSuitWaitf -- 52 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Drives the suit's movement update while the moby's flag at +0x8B is clear.
 */

struct NefSuitState {
    unsigned char pad_00[0x8B];  /* 0x00 */
    unsigned char flag;          /* 0x8B */
};

struct NefMoby {
    unsigned char pad_00[0x58];  /* 0x00 */
    struct NefSuitState *state;  /* 0x58 */
};

struct NefSuitOwner {
    unsigned char pad_00[0x10];  /* 0x00 */
    struct NefMoby *moby;        /* 0x10 */
};

struct NefSuitWait {
    unsigned char pad_00[0x4];   /* 0x00 */
    struct NefSuitOwner *owner;  /* 0x04 */
};

extern void Nefarious_UpdateMovement__FP4Mobyb(struct NefMoby *moby, int zero);

void Update__17NefariousSuitWaitf(struct NefSuitWait *self, float dt)
{
    struct NefMoby *moby = self->owner->moby;

    if (!moby->state->flag)
        Nefarious_UpdateMovement__FP4Mobyb(moby, 0);
}
