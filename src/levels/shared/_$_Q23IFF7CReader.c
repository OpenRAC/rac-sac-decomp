/* Free the reader's chunk stack and honor the deleting flag. */

struct CReader {
    void *stack;
};

extern void _Free__6ApeMemPv10ApeMemPool(void *object, int pool);

void _$_Q23IFF7CReader(struct CReader *reader, int flags)
{
    if (reader->stack) {
        _Free__6ApeMemPv10ApeMemPool(reader->stack, 0);
        reader->stack = 0;
    }
    if (flags & 1)
        _Free__6ApeMemPv10ApeMemPool(reader, 0);
}
