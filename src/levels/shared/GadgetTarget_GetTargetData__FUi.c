/* GadgetTarget_GetTargetData__FUi -- 52 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Finds the data of a gadget target by its id, or returns null.
 */

typedef struct GadgetTargetData {
    unsigned int id;            /* 0x00 */
    char pad_04[0x4C];
} GadgetTargetData;

extern GadgetTargetData D_L11_00284708[5];

GadgetTargetData *GadgetTarget_GetTargetData__FUi(unsigned int id)
{
    unsigned int i;

    for (i = 0; i < 5; i++) {
        if (D_L11_00284708[i].id == id) {
            return &D_L11_00284708[i];
        }
    }
    return 0;
}
