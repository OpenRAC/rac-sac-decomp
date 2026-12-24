/* func_0016BFE0 -- 72 bytes.
 *
 * A function of the boot executable at 0x0016BFE0; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Constructs the static object D_001B8060 when called with a nonzero flag and
 * the priority 0xFFFF: its link at 0x34 is set up by func_0013DA78. The bytes
 * also hold func_0016C018, which makes a link point to itself and clears its
 * data.
 */

typedef struct Link {
    struct Link *next; /* 0x0 */
    struct Link *prev; /* 0x4 */
    void *data;        /* 0x8 */
} Link;

typedef struct {
    char pad_00[0x34];
    Link link;         /* 0x34 */
} Object;

extern Object D_001B8060;

extern void func_0013DA78(Link *link);

static __inline__ void Construct(Object *self)
{
    func_0013DA78(&self->link);
}

void func_0016BFE0(int initialize, int priority)
{
    if (priority == 0xFFFF && initialize)
        Construct(&D_001B8060);
}

void func_0016C018(Link *link)
{
    link->next = link;
    link->prev = link;
    link->data = 0;
}
