/* CB_ARRAY_HasCbRegistered__FP14tCB_ARRAY_DATAUi -- 36 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Returns 1 when the entry of a valid index is empty, else 0. This is
 * the opposite of what the name says, as in the retail code.
 */

typedef struct tCB_ARRAY_DATA {
    void *(*callbacks[16])(void);
} tCB_ARRAY_DATA;

int CB_ARRAY_HasCbRegistered__FP14tCB_ARRAY_DATAUi(tCB_ARRAY_DATA *data, unsigned int index)
{
    if (index < 16)
        return data->callbacks[index] == 0;
    return 0;
}
