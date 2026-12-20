/* BACKG_TEXTSTREAMER_UnRegisterAllTargets__Fv -- 80 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Clears both stream-text target tables of the draw object manager singleton
 * and reports success.
 */

struct DrawObjManager;

extern struct DrawObjManager *_14DrawObjManager$s_singletonInstance;
extern void ClearStreamTxtTable__14DrawObjManagerUi(struct DrawObjManager *self, unsigned int table);

int BACKG_TEXTSTREAMER_UnRegisterAllTargets__Fv(void)
{
    unsigned int table;

    for (table = 0; table < 2; table++)
        ClearStreamTxtTable__14DrawObjManagerUi(_14DrawObjManager$s_singletonInstance, table);
    return 1;
}
