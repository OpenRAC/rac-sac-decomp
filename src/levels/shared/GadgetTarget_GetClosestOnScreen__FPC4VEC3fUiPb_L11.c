/* GadgetTarget_GetClosestOnScreen__FPC4VEC3fUiPb -- 336 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Adapted from rac-sac-decomp src/levels/shared/ThrowTieTether_GetClosestOnScreen__FPC4VEC3f_L01.c
 * (same list walk and on-screen test; this variant also filters on a byte of the
 * entry and reports a flag through the optional output pointer).
 *
 * Walks the gadget target list (entries of 0x80 bytes) and returns the on-screen
 * entry closest to the position, keeping the squared distance as the running
 * minimum. The flag pointer, when given, receives whether the chosen target's
 * gadget is marked.
 */
typedef struct {
    float x;
    float y;
    float z;
} VEC3;

typedef struct {
    char pad_00[0xE];
    unsigned char b_0E;
    unsigned char b_0F;
} Gadget;

/* One gadget target entry, 0x80 bytes. */
typedef struct {
    char pad_00[0x30];
    VEC3 pos;                /* 0x30 */
    char pad_3C[9];
    unsigned char b_45;      /* 0x45 */
    char pad_46[0xE];
    Gadget *gadget;          /* 0x54 */
    char pad_58[0xC];
    unsigned int flags;      /* 0x64 */
    char pad_68[0x18];
} GadgetTarget;

extern GadgetTarget *g_pFirstGadgetTarget;
extern GadgetTarget *g_pLastGadgetTarget;

extern int GU_IsOnScreen__FPC4VEC3(const VEC3 *pos);

GadgetTarget *GadgetTarget_GetClosestOnScreen__FPC4VEC3fUiPb(const VEC3 *pos, float radius, unsigned int u, unsigned char *pb)
{
    GadgetTarget *e;
    GadgetTarget *best = 0;
    float r2 = radius * radius;

    for (e = g_pFirstGadgetTarget; e < g_pLastGadgetTarget; e++) {
        Gadget *g = e->gadget;
        VEC3 *at = &e->pos;

        if (g->b_0E == 0 && e->b_45 == u && (e->flags & 0x411) == 1 &&
            GU_IsOnScreen__FPC4VEC3(at)) {
            float dx = pos->x - at->x;
            float dy = pos->y - at->y;
            float dz = pos->z - at->z;
            float d2 = dx * dx + dy * dy + dz * dz;

            if (d2 <= r2) {
                r2 = d2;
                best = e;
                if (pb != 0) {
                    *pb = g->b_0F != 0;
                }
            }
        }
    }
    return best;
}
