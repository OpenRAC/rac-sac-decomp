/* CB_ARRAY_CallCB__FP14tCB_ARRAY_DATAUi -- 72 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Calls one callback of the array with its argument. Returns 1 when the entry is
 * valid and set, 0 otherwise.
 */

typedef struct tCB_ARRAY_DATA {
    void (*callbacks[16])(void *arg);   /* 0x00 */
    void *args[16];                     /* 0x40 */
} tCB_ARRAY_DATA;

int CB_ARRAY_CallCB__FP14tCB_ARRAY_DATAUi(tCB_ARRAY_DATA *data, unsigned int index)
{
    if (index < 16 && data->callbacks[index] != 0) {
        data->callbacks[index](data->args[index]);
        return 1;
    }
    return 0;
}
