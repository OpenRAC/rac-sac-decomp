/* __15AglRenderBuffer -- 48 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Constructor: clears the whole render buffer object and returns it.
 */

typedef struct AglRenderBuffer {
    char pad_00[0x30];
} AglRenderBuffer;

extern void *memset(void *dst, int c, unsigned int n);

AglRenderBuffer *__15AglRenderBuffer(AglRenderBuffer *self)
{
    memset(self, 0, sizeof(AglRenderBuffer));

    return self;
}
