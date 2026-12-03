/* Reserve vertices at the current command-buffer write pointer. */

struct AglPrimCmndBuf {
    unsigned char prefix[0x28];
    unsigned char *next;
    unsigned short count;
};

unsigned char *AllocVertices__14AglPrimCmndBufUs(struct AglPrimCmndBuf *buffer,
                                                unsigned short count)
{
    unsigned char *first = buffer->next;

    buffer->count += count;
    buffer->next = first + (unsigned int)count * 0x18;
    return first;
}
