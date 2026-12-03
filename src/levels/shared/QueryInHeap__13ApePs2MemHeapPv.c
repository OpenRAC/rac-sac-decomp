/* Check the inclusive address range for this heap. */

struct ApePs2MemHeap {
    unsigned int baseAddress;
    unsigned int size;
};

int QueryInHeap__13ApePs2MemHeapPv(const struct ApePs2MemHeap *heap, const void *pointer)
{
    unsigned int address = (unsigned int)pointer;
    int inside = 0;

    if (heap->baseAddress <= address)
        inside = address <= heap->baseAddress + heap->size;
    return inside;
}
