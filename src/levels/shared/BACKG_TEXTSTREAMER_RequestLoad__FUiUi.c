/* BACKG_TEXTSTREAMER_RequestLoad__FUiUi -- 48 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Loads a picture of the slot's table into a target slot.
 * Always returns 1.
 */

typedef struct DrawObjManager DrawObjManager;

typedef struct DrawObjManagerRef {
    DrawObjManager *instance;
} DrawObjManagerRef;

extern DrawObjManagerRef _14DrawObjManager$s_singletonInstance;
extern void LoadStreamTxtEntry__14DrawObjManagerUii(DrawObjManager *self, unsigned int slot, int entry);

int BACKG_TEXTSTREAMER_RequestLoad__FUiUi(unsigned int target, unsigned int picture)
{
    LoadStreamTxtEntry__14DrawObjManagerUii(_14DrawObjManager$s_singletonInstance.instance, target, picture);
    return 1;
}
