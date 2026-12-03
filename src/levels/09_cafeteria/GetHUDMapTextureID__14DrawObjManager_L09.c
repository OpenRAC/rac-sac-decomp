/* Read the map texture ID or its fallback. */

struct TextureRecord {
    unsigned char prefix[0x14];
    int textureId;
};

struct DrawObjManager {
    unsigned char reserved0[0x431B8];
    const struct TextureRecord *fallback;
    unsigned char reserved431BC[0x3A8];
    int mapTextureId;
};

extern struct DrawObjManager *D_L09_27CA84;

int GetHUDMapTextureID__14DrawObjManager(void)
{
    int id = D_L09_27CA84->mapTextureId;

    if (!id)
        id = D_L09_27CA84->fallback->textureId;
    return id;
}
