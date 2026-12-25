/* func_00174EE8 -- 28 bytes.
 *
 * A function of the boot executable at 0x00174EE8; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Makes a list link point to itself in both directions, clears its data and
 * sets its priority to the maximum.
 */

typedef struct Link {
    struct Link *next;      /* 0x00 */
    struct Link *prev;      /* 0x04 */
    void *data;             /* 0x08 */
    unsigned int priority;  /* 0x0C */
} Link;

void func_00174EE8(Link *self)
{
    self->data = 0;
    self->next = self;
    self->prev = self;
    self->priority = 0xFFFFFFFF;
}
