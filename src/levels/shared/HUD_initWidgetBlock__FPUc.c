/* HUD_initWidgetBlock__FPUc -- 732 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Checks a loaded widget block, turns the offsets of its two tables into
 * addresses once, and makes it the current block. Returns the status flags.
 */

typedef unsigned int u32;

struct WidgetBlock {
    u32 unk_00;
    u32 flags;                  /* 0x04; 1 wide header, 2 already relocated */
    u32 size;                   /* 0x08 */
    u32 signature;              /* 0x0C */
    char data[4];               /* 0x10 */
};

struct WidgetStatus {
    unsigned char ready;
    unsigned char versionOk;
    unsigned char signatureOk;
    unsigned char missing;
};

extern void *memset(void *dst, int value, u32 size);
extern u32 SIG_CalcSignature__FPCci(const char *data, int size);
extern unsigned char D_FE_000FB461;
extern unsigned char *D_FE_000FB47C;

static __inline__ void ClearStatus(struct WidgetStatus *self)
{
    memset(self, 0, sizeof(*self));
}

static __inline__ u32 HasWideHeader(const struct WidgetBlock *self)
{
    return self->flags & 1;
}

struct WidgetStatus HUD_initWidgetBlock__FPUc(unsigned char *data)
{
    struct WidgetStatus status;
    struct WidgetStatus result;
    struct WidgetBlock *block = (struct WidgetBlock *)data;
    u32 *p;
    u32 i;
    u32 numWidgets;
    u32 numStrings;
    u32 signature;

    ClearStatus(&status);
    status.missing = 1;
    if (data == 0) {
        result = status;
        return result;
    }
    status.missing = 0;

    p = &block->flags;
    D_FE_000FB461 = HasWideHeader(block);
    if ((block->flags & 0x08060100) == 0) {
        result = status;
        return result;
    }
    status.versionOk = 1;

    signature = block->signature;
    if (signature == SIG_CalcSignature__FPCci(block->data, block->size) && signature == 0x5D79962A)
        status.signatureOk = 1;

    if (*p & 2) {
        status.ready = 1;
        result = status;
        return result;
    }
    *p |= 2;
    status.ready = 1;

    p += 3;
    if (D_FE_000FB461)
        p++;
    numWidgets = *p++;
    for (i = 0; i < numWidgets; i++) {
        *p += (u32)data;
        p++;
    }
    if (D_FE_000FB461)
        p++;
    numStrings = *p++;
    for (i = 0; i < numStrings; i++)
        p[i] += (u32)data;

    D_FE_000FB47C = data;
    result = status;
    return result;
}
