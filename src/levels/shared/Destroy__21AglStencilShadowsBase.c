/* Destroy__21AglStencilShadowsBase -- 72 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Calls the two teardown hooks of the hook table, each with a pointer
 * to the object plus an offset read from the table.
 */

struct StencilShadowHooks {
    char pad_00[0x48];
    short offset48;                 /* 0x48 */
    void (*fn4C)(void *self);       /* 0x4C */
    char pad_50[0x8];
    short offset58;                 /* 0x58 */
    void (*fn5C)(void *self);       /* 0x5C */
};

struct AglStencilShadowsBase {
    char pad_00[0x48];
    struct StencilShadowHooks *hooks;   /* 0x48 */
};

void Destroy__21AglStencilShadowsBase(struct AglStencilShadowsBase *self)
{
    self->hooks->fn4C((char *)self + self->hooks->offset48);
    self->hooks->fn5C((char *)self + self->hooks->offset58);
}
