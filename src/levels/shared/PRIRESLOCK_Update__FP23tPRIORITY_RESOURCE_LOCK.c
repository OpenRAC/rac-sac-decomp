/* PRIRESLOCK_Update__FP23tPRIORITY_RESOURCE_LOCK -- 96 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Counts down the timer of each priority and releases its lock when the timer
 * runs out.
 */

typedef struct tPRIORITY_RESOURCE_LOCK {
    unsigned char held;      /* 0x00: one bit per priority */
    unsigned char exclusive; /* 0x01: one bit per priority */
    unsigned char timer[8];  /* 0x02 */
    unsigned char duration;  /* 0x0A */
} tPRIORITY_RESOURCE_LOCK;

void PRIRESLOCK_Update__FP23tPRIORITY_RESOURCE_LOCK(tPRIORITY_RESOURCE_LOCK *self)
{
    unsigned int i;

    for (i = 0; i < 4; i++) {
        if (self->timer[i] != 0) {
            self->timer[i]--;
            if (self->timer[i] == 0) {
                self->held &= ~(1 << i);
                self->exclusive &= ~(1 << i);
            }
        }
    }
}
