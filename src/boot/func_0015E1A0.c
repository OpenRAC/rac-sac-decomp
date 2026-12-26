/* func_0015E1A0 -- 52 bytes.
 *
 * Always returns 0. Before that it walks to the end of a list of the object. The
 * retail code also makes this walk, which has no other effect.
 */

typedef struct Element {
    char pad_00[8];
    struct Element *next;       /* 0x08 */
} Element;

typedef struct Object {
    char pad_000[0x1C0];
    Element *elements;          /* 0x1C0 */
} Object;

int func_0015E1A0(Object *self)
{
    Element *element;

    for (element = self->elements; element; element = element->next) {
    }
    return 0;
}
