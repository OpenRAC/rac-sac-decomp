/* func_00133A08 -- 84 bytes.
 *
 * A function of the boot executable at 0x00133A08; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Looks for the given object in the circular list of the state D_001B7E50
 * points to. When it is there, passes all arguments to func_00139700 and
 * returns its result; otherwise returns 37.
 */

typedef struct Link {
    struct Link *next;     /* 0x0 */
} Link;

typedef struct {
    Link *list;            /* 0x0 */
} GlobalState;

extern GlobalState *D_001B7E50;

extern int func_00139700(Link *object, void *arg1, void *arg2, void *arg3,
                         void *arg4, int arg5);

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

int func_00133A08(Link *object, void *arg1, void *arg2, void *arg3, void *arg4,
                  int arg5)
{
    if (!IsListed(object))
        return 37;
    return func_00139700(object, arg1, arg2, arg3, arg4, arg5);
}
