/* IntroMovie_Update__FP4Mobyf -- 152 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Asks for the introduction movie on the first update, then removes the object twenty
 * updates later.
 */

typedef struct Moby {
    char pad_00[0x45];
    unsigned char movie;            /* 0x45 */
    unsigned char phase;            /* 0x46 */
    char pad_47[0x29];
    float timer;                    /* 0x70 */
} Moby;

extern void MOBY_DestroyMoby__FP4MobybN21(Moby *moby, int now, int children, int links);

void IntroMovie_Update__FP4Mobyf(Moby *self, float dt)
{
    if (self->phase == 0) {
        VID_MovieRequest__FUibPFPv_vPviT1(self->movie, 0, 0, 0, 0, 1);
        self->phase++;
        self->timer = 20.0f;
    } else {
        self->timer -= 1.0f;
        if (self->timer <= 0.0f)
            MOBY_DestroyMoby__FP4MobybN21(self, 1, 1, 1);
    }
}
