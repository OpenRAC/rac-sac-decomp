/* Render__14AglIRenderList -- 168 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Draws every mesh of an enabled list between its two callbacks.
 */

typedef struct AglRenderListEntry {
    unsigned int sortKey;                   /* 0x00 */
    struct AglSubMeshRenderParams *params;  /* 0x04 */
} AglRenderListEntry;

typedef struct RenderListCallback {
    void (*func)(void *arg);
    void *arg;
    int target;
} RenderListCallback;

typedef struct AglIRenderList {
    AglRenderListEntry *first;              /* 0x00 */
    AglRenderListEntry *end;                /* 0x04 */
    unsigned char flags;                    /* 0x08, bit 0: disabled */
    int field_0C;                           /* 0x0C */
    RenderListCallback preRender;           /* 0x10 */
    RenderListCallback postRender;          /* 0x1C */
    unsigned int capacity;                  /* 0x28 */
    unsigned int peakCount;                 /* 0x2C */
    unsigned int byteSize;                  /* 0x30 */
} AglIRenderList;

typedef struct AglGlobals {
    char pad_00[0x3C];
    int renderListCount;                    /* 0x3C */
} AglGlobals;

extern AglGlobals gaglGlobals;
extern void Call__Q214AglIRenderList8Callback(RenderListCallback *callback);
extern void RenderMesh__12AglRenderMgrR22AglSubMeshRenderParams(struct AglSubMeshRenderParams *params);
extern void InvalidateCache__12AglRenderMgr(void);

void Render__14AglIRenderList(AglIRenderList *self)
{
    if (!(self->flags & 1)) {
        AglRenderListEntry *entry;

        Call__Q214AglIRenderList8Callback(&self->preRender);
        entry = self->first;
        if (entry != self->end) {
            gaglGlobals.renderListCount++;
            for (; entry != self->end; entry++)
                RenderMesh__12AglRenderMgrR22AglSubMeshRenderParams(entry->params);
            InvalidateCache__12AglRenderMgr();
        }
        Call__Q214AglIRenderList8Callback(&self->postRender);
    }
}
