/* PRIRESLOCK_GetLock__FP23tPRIORITY_RESOURCE_LOCKUib -- 176 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Takes the lock at the given priority unless a higher priority holds it or a
 * lower one holds it exclusively; returns whether the lock was obtained.
 */

typedef struct tPRIORITY_RESOURCE_LOCK {
    unsigned char held;      /* 0x00: one bit per priority */
    unsigned char exclusive; /* 0x01: one bit per priority */
    unsigned char timer[8];  /* 0x02 */
    unsigned char duration;  /* 0x0A */
} tPRIORITY_RESOURCE_LOCK;

int PRIRESLOCK_GetLock__FP23tPRIORITY_RESOURCE_LOCKUib(tPRIORITY_RESOURCE_LOCK *self, unsigned int priority,
                                                       int exclusive)
{
    unsigned int i;
    int available;

    if (priority > 8) {
        return 0;
    }
    available = 1;
    for (i = 0; i < 8; i++) {
        unsigned int bit = 1 << i;

        if (i > priority) {
            if ((bit & self->held) && (bit & self->exclusive)) {
                available = 0;
                break;
            }
        } else if (i < priority) {
            if (bit & self->held) {
                available = 0;
                break;
            }
        }
    }
    if (available) {
        self->held |= 1 << priority;
        if (exclusive) {
            self->exclusive |= 1 << priority;
        }
        self->timer[priority] = self->duration;
        return 1;
    }
    return 0;
}
