/* ANIM_SecondaryHitEnd__FP4Moby -- 76 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Tells whether the secondary hit animation of an object has ended. Returns 0 for an object without one.
 */

/* One virtual method: the adjustment of `this`, then the function. */
typedef struct VMethod {
    short delta;
    short index;
    void *func;
} VMethod;

typedef struct AnimParent {
    char pad_00[0x24];
    const VMethod *vtable;          /* 0x24 */
} AnimParent;

typedef struct AnimNode {
    char pad_00[4];
    AnimParent parent;              /* 0x04 */
} AnimNode;

typedef struct MobyAnim {
    char pad_00[0xC0];
    AnimNode *hit;                  /* 0xC0 */
} MobyAnim;

typedef struct Moby {
    char pad_00[0x48];
    MobyAnim *anim;                 /* 0x48 */
} Moby;

static __inline__ int IsDone(AnimParent *self, const VMethod *vtable)
{
    return ((int (*)(void *))vtable[13].func)((char *)self + vtable[13].delta);
}

int ANIM_SecondaryHitEnd__FP4Moby(Moby *moby)
{
    AnimNode *node;

    if (moby == 0) {
        return 0;
    }
    if (moby->anim == 0) {
        return 0;
    }
    node = moby->anim->hit;
    return node == 0 ? 0 : IsDone(&node->parent, node->parent.vtable);
}
