/* Clear the four bytes used for object debug flags. */

struct ApeObj {
    unsigned char prefix[0x108];
    unsigned char debugFlags[4];
};

extern void *memset(void *destination, int value, unsigned int bytes);

void *ClearDebugFlags__6ApeObj(struct ApeObj *object)
{
    return memset(object->debugFlags, 0, sizeof(object->debugFlags));
}
