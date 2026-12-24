/* CreateAnimProceduralLightNode__17ApeAnimCompositor -- 32 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Returns no node. Only two checks of the shared profile bar remain: the first
 * stores null over a pointer that is already null, the second leaves a load of
 * the pointer whose value is never used.
 */

/* Profile bar shared by the tree nodes. */
extern void *_15ApeAnimTreeNode$s_profileBar;

static __inline__ void *CreateProfileBar(void)
{
    return 0;
}

static __inline__ void TouchProfileBar(void)
{
    if (_15ApeAnimTreeNode$s_profileBar == 0) {
        _15ApeAnimTreeNode$s_profileBar = CreateProfileBar();
    }
}

void *CreateAnimProceduralLightNode__17ApeAnimCompositor(void *self)
{
    TouchProfileBar();
    TouchProfileBar();
    return 0;
}
