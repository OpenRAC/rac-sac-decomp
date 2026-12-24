/* Render__24AglPostProcContainerBase -- 172 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Renders the post-process container unless the global disable bit is set:
 * the container's begin method is called first, then each of the seven pass slots
 * that is enabled gets its own method called, and the end method comes last.
 */

typedef struct AglPassSub AglPassSub;
typedef struct AglPostProcPass AglPostProcPass;
typedef struct AglPostProcHelper AglPostProcHelper;
typedef struct AglPostProcContainerBase AglPostProcContainerBase;

struct AglPassSub {
    char pad_00[0x10];
    short adjust;                       /* 0x10 */
    char pad_12[0x2];
    void (*hook)(void *self);           /* 0x14 */
};

struct AglPostProcPass {
    unsigned char enabled;              /* 0x00 */
    char pad_01[0xF];
    AglPassSub *sub;                    /* 0x10 */
};

struct AglPostProcHelper {
    char pad_00[0x8];
    short beginAdjust;                  /* 0x08 */
    char pad_0A[0x2];
    void (*begin)(void *self);          /* 0x0C */
    short endAdjust;                    /* 0x10 */
    char pad_12[0x2];
    void (*end)(void *self);            /* 0x14 */
};

struct AglPostProcContainerBase {
    AglPostProcPass *passes[7];         /* 0x00 */
    char pad_1C[0x17D4 - 0x1C];
    AglPostProcHelper *helper;          /* 0x17D4 */
};

extern unsigned long long D_FE_00225398;

void Render__24AglPostProcContainerBase(AglPostProcContainerBase *self)
{
    unsigned char i;
    AglPostProcPass *pass;

    if (D_FE_00225398 & 0x800000000ULL) {
        return;
    }
    self->helper->begin((char *)self + self->helper->beginAdjust);
    for (i = 0; i < 7; i++) {
        pass = self->passes[i];
        if (pass->enabled) {
            pass->sub->hook((char *)pass + pass->sub->adjust);
        }
    }
    self->helper->end((char *)self + self->helper->endAdjust);
}
