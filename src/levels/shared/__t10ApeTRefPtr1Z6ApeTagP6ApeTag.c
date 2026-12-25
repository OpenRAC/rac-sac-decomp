/* __t10ApeTRefPtr1Z6ApeTagP6ApeTag -- 28 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Constructs a counted reference to an object and adds one to the reference
 * count of the object when there is one.
 */

typedef struct ApeTag {
    unsigned short refCount;    /* 0x0 */
} ApeTag;

typedef struct ApeTagRef {
    ApeTag *object;                /* 0x0 */
} ApeTagRef;

ApeTagRef *__t10ApeTRefPtr1Z6ApeTagP6ApeTag(ApeTagRef *self, ApeTag *object)
{
    self->object = object;
    if (object != 0) {
        object->refCount++;
    }
    return self;
}
