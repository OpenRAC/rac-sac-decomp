/* Allocate and clear the requested fixed-size records. */

struct RecordBuffer {
    unsigned char prefix[0xC];
    void *records;
    unsigned int count;
};

extern void *_Alloc__6ApeMemUi10ApeMemPooli(unsigned int bytes, int pool, int alignment);
extern void *memset(void *destination, int value, unsigned int bytes);

void *func_L01_07CBF0(struct RecordBuffer *buffer, unsigned int count)
{
    buffer->count = count;
    buffer->records = _Alloc__6ApeMemUi10ApeMemPooli(count * 0x8C, 0, 16);

    return memset(buffer->records, 0, count * 0x8C);
}
