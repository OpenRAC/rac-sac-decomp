/* CB_ARRAY_CallAllCBs__FP14tCB_ARRAY_DATA -- 116 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Calls every populated slot of the callback array (sixteen entries) and
 * returns nonzero when any of the calls returned nonzero.
 */

typedef struct tCB_ARRAY_DATA tCB_ARRAY_DATA;

extern int CB_ARRAY_CallCB__FP14tCB_ARRAY_DATAUi(tCB_ARRAY_DATA *data, unsigned int index);

int CB_ARRAY_CallAllCBs__FP14tCB_ARRAY_DATA(tCB_ARRAY_DATA *data)
{
    int *slot = (int *)data;
    int result = 0;
    unsigned int i;

    for (i = 0; i < 16; i++) {
        if (slot[i] != 0) {
            result |= CB_ARRAY_CallCB__FP14tCB_ARRAY_DATAUi(data, i) != 0;
        }
    }
    return result;
}
