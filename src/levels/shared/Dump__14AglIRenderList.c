/* Dump__14AglIRenderList -- 140 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Logs the render list's entry count, then walks each entry and logs the
 * name reported by the entry's object through its virtual name method.
 */

typedef struct AglIRenderList AglIRenderList;
typedef struct AglRenderListEntry AglRenderListEntry;
typedef struct AglRenderSub AglRenderSub;
typedef struct AglRenderObj AglRenderObj;
typedef struct VtblEntry VtblEntry;

struct VtblEntry {
    short delta;                 /* 0x0 */
    short index;                 /* 0x2 */
    char *(*func)(void *);       /* 0x4 */
};

struct AglRenderSub {
    char pad_00[0xC];
    VtblEntry *vtbl;             /* 0x0C */
};

struct AglRenderObj {
    char pad_00[0x40];
    AglRenderSub *sub;           /* 0x40 */
};

struct AglRenderListEntry {
    void *sortKey;              /* 0x0 */
    AglRenderObj *obj;          /* 0x4 */
};

struct AglIRenderList {
    AglRenderListEntry *first;   /* 0x0 */
    AglRenderListEntry *end;     /* 0x4 */
    char pad_08[0x4];
    int count;                   /* 0xC */
};

extern char D_FE_00129830[];
extern char D_FE_00128FB8[];
extern void Printf__6ApeLogPCce(const char *fmt, ...);

void Dump__14AglIRenderList(AglIRenderList *self)
{
    AglRenderListEntry *entry;

    Printf__6ApeLogPCce(D_FE_00129830, self->count);
    entry = self->first;
    while (entry != self->end) {
        AglRenderSub *sub = entry->obj->sub;
        VtblEntry *vt = &sub->vtbl[3];
        char *name;

        entry++;
        name = vt->func((char *)sub + vt->delta);
        Printf__6ApeLogPCce(D_FE_00128FB8, name);
    }
}
