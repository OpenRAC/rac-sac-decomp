/* __as__t10ApeTRefPtr1Z17AglEmitPropertiesP17AglEmitProperties -- 84 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Adapted from OpenRAC/rac-sac-decomp src/levels/shared/__as__t10ApeTRefPtr1Z6ApeTagP6ApeTag.c, the same routine.
 */

/* Replace the current tag and release its retained reference. */

struct RefObject {
    unsigned short count;
};

struct RefPointer {
    struct RefObject *tag;
};

extern void Release__17AglEmitProperties(struct RefObject *tag);

struct RefPointer *__as__t10ApeTRefPtr1Z17AglEmitPropertiesP17AglEmitProperties(
    struct RefPointer *self, struct RefObject *replacement)
{
    struct RefObject *previous = self->tag;

    if (previous != replacement) {
        self->tag = replacement;
        if (replacement)
            ++replacement->count;
        if (previous)
            Release__17AglEmitProperties(previous);
    }
    return self;
}
