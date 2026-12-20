/* GCSHIP_StateInit__Fv -- 224 bytes. LEVEL24.REL 0x0FA578 (2 placements).
 *
 * Not a match under AGENTS.md. Profile gnu-ee-20261015:-O2 -G0. This form
 * links exactly at every placement, but only through a construct the rules
 * do not accept: redundant alias:: Obj **pp = g->p, with g->p[0] stored
 * directly but pp[1], pp[2], pp[3] stored through the alias, and pp++ in
 * the loop. Without it: retail takes pp = g+0x6C right after the _Alloc
 * call and stores [1..3] through it; mine either computes it only at the
 * loop (g->p[i] form, 31 words differ, +0x20 first diff) or differs in the
 * same place (pp++ form).
 *
 * Allocates the giant ship's four state objects in one block and runs each
 * state's initializer through its vtable.
 *
 * Adapted from rac5-sm-decomp
 * src/levels/15_giant_clank_metalis/MOBYS/GCS_Ship/GCS_Ship/LEVEL_15_134500.c.
 *
 * Reopen with a source form that links exactly without that construct (see
 * the attempts described above).
 */
typedef struct {
    char pad[8];
    short delta;
    short pad2;
    void (*fn)(void *);
} VT;

typedef struct {
    VT *vt;
} Obj;

typedef struct {
    char pad[0x6C];
    Obj *p[4];
    Obj *blk;
} G;

extern G g_gcship;
extern char _vt$16GCSHIP_IdleState[];
extern char _vt$17GCSHIP_ShootState[];
extern char _vt$16GCSHIP_StunState[];
extern char _vt$17GCSHIP_DeathState[];
extern void *_Alloc__6ApeMemUi10ApeMemPooli(unsigned int size, int pool, int align);

void GCSHIP_StateInit__Fv(void)
{
    G *g = &g_gcship;
    Obj *t;
    Obj *u;
    int i;
    Obj **pp;
    pp = g->p;
    t = _Alloc__6ApeMemUi10ApeMemPooli(0x1C, 0, 0x10);
    g->blk = t;
    if (t)
        t->vt = (VT *)_vt$16GCSHIP_IdleState;
    u = g->blk + 1;
    g->p[0] = t;
    if (u)
        u->vt = (VT *)_vt$17GCSHIP_ShootState;
    t = g->blk + 2;
    pp[1] = u;
    if (t)
        t->vt = (VT *)_vt$16GCSHIP_StunState;
    u = g->blk + 3;
    pp[2] = t;
    if (u)
        u->vt = (VT *)_vt$17GCSHIP_DeathState;
    pp[3] = u;
    i = 3;
    do {
        Obj *o = *pp;
        i--;
        pp++;
        o->vt->fn((char *)o + o->vt->delta);
    } while (i >= 0);
}
