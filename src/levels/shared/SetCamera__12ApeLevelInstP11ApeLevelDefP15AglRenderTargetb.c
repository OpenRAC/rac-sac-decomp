/* SetCamera__12ApeLevelInstP11ApeLevelDefP15AglRenderTargetb -- 116 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Applies the level definition's camera field of view, near and far clip
 * distances, and colour to the render target. The update happens when the
 * force flag is set or the level definition's camera-set flag is nonzero.
 */

typedef struct ApeLevelDef ApeLevelDef;

typedef struct ApeRGBA {
    unsigned char r;
    unsigned char g;
    unsigned char b;
    unsigned char a;
} ApeRGBA;

struct ApeLevelDef {
    char pad_00[0x170];
    unsigned char cameraSet;       /* 0x170 */
    char pad_171[3];
    float cameraX;                 /* 0x174: field of view */
    float cameraY;                 /* 0x178: near clip */
    float cameraZ;                 /* 0x17C: far clip */
    ApeRGBA cameraColour;          /* 0x180 */
};

extern void SetFOV__19AglRenderTargetBasef(void *target, float fov);
extern void SetNearZClip__19AglRenderTargetBasef(void *target, float nearZ);
extern void SetFarZClip__19AglRenderTargetBasef(void *target, float farZ);

void SetCamera__12ApeLevelInstP11ApeLevelDefP15AglRenderTargetb(void *self, ApeLevelDef *def, void *target, int force)
{
    if (force || def->cameraSet) {
        SetFOV__19AglRenderTargetBasef(target, def->cameraX);
        SetNearZClip__19AglRenderTargetBasef(target, def->cameraY);
        SetFarZClip__19AglRenderTargetBasef(target, def->cameraZ);
        *(ApeRGBA *)(*(char **)((char *)target + 0xE0) + 0x10) = def->cameraColour;
    }
}
