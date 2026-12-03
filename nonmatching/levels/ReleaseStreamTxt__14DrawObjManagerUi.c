/* FE.REL 0x01E790, gnu-ee-20261015:-O2 -G0.
 * First differing byte at 0x01E79C.
 * Recover how the original computes the pointer slot before scheduling its
 * null check.
 */

/* Release a streamed texture unless it is the shared default. */

struct TextureVtable {
    unsigned char prefix[0x10];
    short releaseAdjustment;
    void (*release)(void *self);
};

struct AglTexture {
    unsigned char prefix[0xC];
    const struct TextureVtable *vtable;
};

struct StreamTexture {
    struct AglTexture *texture;
    unsigned char adjacent[4];
};

struct DrawObjManager {
    unsigned char prefix[0x2C404];
    struct StreamTexture streams[0];
};

extern struct AglTexture *GetDefault__13AglTextureMgrQ213AglTextureMgr18DefaultTextureType(int type);

void ReleaseStreamTxt__14DrawObjManagerUi(struct DrawObjManager *self, unsigned int index)
{
    struct AglTexture **slot = &self->streams[index].texture;

    if (*slot) {
        struct AglTexture *fallback = GetDefault__13AglTextureMgrQ213AglTextureMgr18DefaultTextureType(0);
        struct AglTexture *texture = *slot;

        if (texture != fallback) {
            const struct TextureVtable *vtable = texture->vtable;
            vtable->release((unsigned char *)texture + vtable->releaseAdjustment);
        }
        *slot = 0;
    }
}
