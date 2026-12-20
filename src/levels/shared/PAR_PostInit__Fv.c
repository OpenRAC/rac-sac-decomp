/* PAR_PostInit__Fv -- 260 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Allocates the particle slot array and its backing pages, then resets
 * the particle system and marks it ready.
 *
 * Adapted from rac5-sm-decomp src/levels/01_pokitaru/ENGINE/par/LEVEL_01_096850.c.
 */

typedef struct {
    int pad0[2];
    char *page;
    int pad3;
} Slot;

typedef struct {
    char pad0[4];      /* 0x00 */
    Slot *slots;       /* 0x04 */
    int count;         /* 0x08 */
    char subC[0x14];   /* 0x0C */
    char sub20[0x14];  /* 0x20 */
    char *pages;       /* 0x34 */
    int size;          /* 0x38 */
    char pad3C[0x3048 - 0x3C];
    char ready;        /* 0x3048 */
} G;

extern G D_L01_003223D0;
extern void func_L01_05F400(void);
extern void *_Alloc__6ApeMemUi10ApeMemPooli(unsigned int size, int pool, int alignment);
extern void *memset(void *p, int v, unsigned int n);
extern void func_L01_07CBF0(void *p, int n);
extern void func_L01_07CC50(void *p, int n);
extern void PAR_Reset__Fv(void);

void PAR_PostInit__Fv(void)
{
    Slot *s;
    Slot *end;
    char *pages;
    char *p;
    int n;

    func_L01_05F400();
    if (D_L01_003223D0.count > 0) {
        D_L01_003223D0.size = D_L01_003223D0.count << 12;
        D_L01_003223D0.slots = _Alloc__6ApeMemUi10ApeMemPooli(D_L01_003223D0.count << 4, 0, 0x10);
        memset(D_L01_003223D0.slots, 0, D_L01_003223D0.count << 4);
        n = D_L01_003223D0.count;
        func_L01_07CBF0(D_L01_003223D0.subC, n);
        func_L01_07CC50(D_L01_003223D0.sub20, n << 3);
        pages = _Alloc__6ApeMemUi10ApeMemPooli(D_L01_003223D0.size, 0, 0x10);
        memset(pages, 0, D_L01_003223D0.size);
        D_L01_003223D0.pages = pages;
        p = pages;
        s = D_L01_003223D0.slots;
        end = s + D_L01_003223D0.count;
        for (; s != end; s++) {
            s->page = p;
            p += 0x1000;
        }
        PAR_Reset__Fv();
    }
    D_L01_003223D0.ready = 1;
}
