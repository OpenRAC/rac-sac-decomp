/* SCRNOPTIONS_Render__Fv -- 60 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Draws the options menu unless the memory card manager is busy with a later
 * step.
 */

typedef struct MemCardManager {
    char pad_00[0x3C0];
    int field_3C0;                  /* 0x3C0 */
} MemCardManager;

typedef struct MemCardManagerRef {
    MemCardManager *instance;
} MemCardManagerRef;

extern MemCardManagerRef _14MemCardManager$s_singletonInstance;
extern char D_L01_002635E8[];

extern void PAUSEMENU_Render__FP10tPAUSEMENU(void *menu);

/* True when the manager is beyond the given step. */
static __inline__ int IsPastStep(const MemCardManager *manager, int step)
{
    return manager->field_3C0 > step;
}

void SCRNOPTIONS_Render__Fv(void)
{
    if (!IsPastStep(_14MemCardManager$s_singletonInstance.instance, 2))
        PAUSEMENU_Render__FP10tPAUSEMENU(D_L01_002635E8);
}
