/* func_001339B0 -- 84 bytes.
 *
 * A function of the boot executable at 0x001339B0; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Looks for the given object in the circular list of the state D_001B7E50
 * points to. When it is there, passes all arguments to func_001396B0 and
 * returns its result; otherwise returns 37.
 */

typedef struct Link {
    struct Link *next;     /* 0x0 */
} Link;

typedef struct {
    Link *list;            /* 0x0 */
} GlobalState;

extern GlobalState *D_001B7E50;

extern int func_001396B0(Link *object, unsigned int *arg1, int *arg2);

static __inline__ int IsListed(const Link *object)
{
    const Link *head = D_001B7E50->list;
    const Link *link = head->next;

    do {
        if (link == object)
            return 1;
        link = link->next;
    } while (link != head);
    return 0;
}

int func_001339B0(Link *object, unsigned int *arg1, int *arg2)
{
    if (!IsListed(object))
        return 37;
    return func_001396B0(object, arg1, arg2);
}
