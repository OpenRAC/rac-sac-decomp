/* Update__3Agl -- 48 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Advances the frame counter in the global AGL state and runs the
 * per-object update, then reports success.
 */

struct AglGlobals {
    char pad_00[0x38];
    int frameCount;             /* 0x38 */
};

extern struct AglGlobals gaglGlobals;
extern void _Update__3Agl(void *self);

int Update__3Agl(void *self)
{
    struct AglGlobals *g = &gaglGlobals;

    g->frameCount = g->frameCount + 1;
    _Update__3Agl(self);
    return 1;
}
