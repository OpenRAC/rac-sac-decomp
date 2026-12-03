/* Release the storage owned by the movie buffer. */

struct Ps2BinkBuffer {
    void *storage;
};

extern void aglPs2MovieFree__FPv(void *allocation);

void Ps2BinkBufferClose__8AglMovieP13PS2BINKBUFFER(struct Ps2BinkBuffer *buffer)
{
    aglPs2MovieFree__FPv(buffer->storage);
}
