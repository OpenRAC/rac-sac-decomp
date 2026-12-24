/* func_00135188 -- 120 bytes.
 *
 * A function of the boot executable at 0x00135188; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Looks for the given object in the circular list of the state D_001B7E50
 * points to; when it is not there, returns 37. Otherwise reads a value with
 * func_0013AD00 and returns its result. When that is 0 and out is not null,
 * *out is set to 1 if the value is not zero, else to 0.
 */

typedef struct Link {
    struct Link *next;     /* 0x0 */
} Link;

typedef struct {
    Link *list;            /* 0x0 */
} GlobalState;

extern GlobalState *D_001B7E50;

extern int func_0013AD00(Link *object, int arg1, int *out);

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

int func_00135188(Link *object, int arg1, int *out)
{
    int value;
    int result;

    if (!IsListed(object))
        return 37;
    result = func_0013AD00(object, arg1, &value);
    if (!result && out)
        *out = value != 0;
    return result;
}
