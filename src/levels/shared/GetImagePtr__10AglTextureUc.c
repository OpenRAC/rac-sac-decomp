/* Forward the image lookup to the texture stored at offset 0x38. */

struct AgxTexture;
struct AglTexture;

extern int GetImage__10AgxTextureUi(struct AgxTexture *texture, unsigned int level);

int GetImagePtr__10AglTextureUc(struct AglTexture *texture, unsigned char level)
{
    struct AgxTexture *image = (struct AgxTexture *)((unsigned char *)texture + 0x38);

    return GetImage__10AgxTextureUi(image, 0);
}
