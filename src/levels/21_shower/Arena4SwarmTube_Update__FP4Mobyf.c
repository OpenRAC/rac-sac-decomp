/* Arena4SwarmTube_Update__FP4Mobyf -- 124 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Counts down the timer of a swarm tube: a closing tube becomes ready when it
 * runs out, a resting one starts to close.
 */

typedef struct Moby {
    char pad_00[0x45];
    unsigned char mode;             /* 0x45 */
    char pad_46[0x2A];
    float timer;                    /* 0x70 */
} Moby;

enum {
    TUBE_READY,
    TUBE_RESTING,
    TUBE_CLOSING
};

void Arena4SwarmTube_Update__FP4Mobyf(Moby *self, float dt)
{
    if (self->mode == TUBE_CLOSING) {
        if (self->timer <= 0.0f)
            self->mode = TUBE_READY;
        else
            self->timer -= 1.0f;
    } else if (self->mode == TUBE_RESTING) {
        if (self->timer <= 0.0f)
            self->mode = TUBE_CLOSING;
        else
            self->timer -= 1.0f;
    }
}
