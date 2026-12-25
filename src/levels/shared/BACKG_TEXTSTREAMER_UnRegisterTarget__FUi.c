/* BACKG_TEXTSTREAMER_UnRegisterTarget__FUi -- 44 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Removes a table of streamed textures from the draw object manager.
 */

struct DrawObjManager;

/* The singleton holder: one pointer to the live manager. */
typedef struct DrawObjManagerRef {
    struct DrawObjManager *instance;        /* 0x00 */
} DrawObjManagerRef;

extern DrawObjManagerRef _14DrawObjManager$s_singletonInstance;
extern void ClearStreamTxtTable__14DrawObjManagerUi(struct DrawObjManager *self, unsigned int table);

int BACKG_TEXTSTREAMER_UnRegisterTarget__FUi(unsigned int table)
{
    ClearStreamTxtTable__14DrawObjManagerUi(_14DrawObjManager$s_singletonInstance.instance, table);
    return 1;
}
