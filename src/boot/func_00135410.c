/* func_00135410 -- 84 bytes.
 *
 * A function of the boot executable at 0x00135410; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Looks for the given object in the circular list whose head is reached
 * through D_001B7E50. When it is there, passes it and the other arguments on to
 * func_0013AF40 and returns the result, otherwise returns 37.
 */

typedef struct Link {
    struct Link *next;     /* 0x0 */
} Link;

typedef struct {
    Link *list;            /* 0x0 */
} GlobalState;

extern GlobalState *D_001B7E50;

extern int func_0013AF40(Link *object, int arg1, int arg2);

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

int func_00135410(Link *object, int arg1, int arg2)
{
    if (!IsListed(object))
        return 37;
    return func_0013AF40(object, arg1, arg2);
}
