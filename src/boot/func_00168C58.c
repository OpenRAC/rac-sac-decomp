/* func_00168C58 -- 16 bytes.
 *
 * A function of the boot executable at 0x00168C58; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Makes a list link point to itself in both directions and clears its data.
 */

typedef struct Link {
    struct Link *next;      /* 0x00 */
    struct Link *prev;      /* 0x04 */
    void *data;             /* 0x08 */
} Link;

void func_00168C58(Link *self)
{
    self->next = self;
    self->prev = self;
    self->data = 0;
}
