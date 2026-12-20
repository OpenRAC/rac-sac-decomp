/* HIT_fseek__FPii9SEEKPARAM -- 84 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Seeks a hit-handler by one of three stored offsets: looks up the handler
 * table entry, offsets the context pointer by its step and forwards the call
 * to the handler's seek callback.
 */

typedef struct HIT_fseekHandler {
    char pad_00[0x28];
    short step_28;                              /* +0x28 */
    short pad_2A;
    int (*seek_2C)(char *ctx, int a1, int mode); /* +0x2C */
} HIT_fseekHandler;

typedef struct HIT_fseekOffsets {
    int v[3];
} HIT_fseekOffsets;

extern HIT_fseekOffsets D_FE_00124C90;

int HIT_fseek__FPii9SEEKPARAM(char *ctx, int a1, int mode)
{
    HIT_fseekOffsets tbl = D_FE_00124C90;
    HIT_fseekHandler *h = *(HIT_fseekHandler **)(ctx + 0x110);

    return h->seek_2C(ctx + h->step_28, a1, tbl.v[mode]);
}
