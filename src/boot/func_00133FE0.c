/* func_00133FE0 -- 84 bytes.
 *
 * A function of the boot executable at 0x00133FE0; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Looks for the object in the circular list that starts at the first field of
 * the structure at D_001B7E50. When it is there, passes the arguments on to
 * func_00139C70 and returns its result, otherwise returns 37.
 */

typedef struct Link {
    struct Link *next;     /* 0x0 */
} Link;

typedef struct {
    Link *list;            /* 0x0 */
} GlobalState;

extern GlobalState *D_001B7E50;

extern int func_00139C70(Link *object, int arg1, unsigned int arg2,
                         void *arg3);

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

int func_00133FE0(Link *object, int arg1, unsigned int arg2, void *arg3)
{
    if (!IsListed(object))
        return 37;
    return func_00139C70(object, arg1, arg2, arg3);
}
