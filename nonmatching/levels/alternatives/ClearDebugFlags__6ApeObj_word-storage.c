/* FE.REL 0x0EBD90, gnu-ee-20261015:-O2 -G0.
 * First differing byte at 0x0EBD90. The aligned word storage lets
 * the compiler inline the clear into 12 bytes. The retail routine
 * calls memset and occupies 36 bytes.
 */

/* Clear the four bytes used for object debug flags. */

struct ApeObj {
    unsigned char prefix[0x108];
    unsigned int debugFlags;
};

extern void *memset(void *destination, int value, unsigned int bytes);

void *ClearDebugFlags__6ApeObj(struct ApeObj *object)
{
    return memset(&object->debugFlags, 0, sizeof(object->debugFlags));
}
