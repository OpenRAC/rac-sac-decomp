/* BACKG_TEXTSTREAMER_RegisterTarget__FUiUiPUc -- 48 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Selects the table of streamed pictures that a target slot loads from.
 * The buffer is not used; always returns 1.
 */

typedef enum StreamTxtSet {
    STREAMTXT_SET_0
} StreamTxtSet;

typedef struct DrawObjManager DrawObjManager;

typedef struct DrawObjManagerRef {
    DrawObjManager *instance;
} DrawObjManagerRef;

extern DrawObjManagerRef _14DrawObjManager$s_singletonInstance;
extern void SetStreamTxtTable__14DrawObjManagerUi12StreamTxtSet(DrawObjManager *self, unsigned int slot, StreamTxtSet set);

int BACKG_TEXTSTREAMER_RegisterTarget__FUiUiPUc(unsigned int target, unsigned int set, unsigned char *buffer)
{
    SetStreamTxtTable__14DrawObjManagerUi12StreamTxtSet(_14DrawObjManager$s_singletonInstance.instance, target, (StreamTxtSet)set);
    return 1;
}
