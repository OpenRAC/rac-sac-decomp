/* Write the texture dimensions when the handle resolves. */

struct AglTexture {
    unsigned char prefix[0x34];
    unsigned short width;
    unsigned short height;
};

extern struct AglTexture *GetTextureID__14DrawObjManagerUi(unsigned int handle);

void DRAW_GetTextureSize__FPiT0i(int *width, int *height, int handle)
{
    const struct AglTexture *texture = GetTextureID__14DrawObjManagerUi(handle);

    if (texture) {
        *width = texture->width;
        *height = texture->height;
    }
}
