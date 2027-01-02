/* OmniKeyTile_ResetTile__FP11OmniKeyTilebN31 -- 32 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Resets the flags of a tile and starts its timer at 50 when asked to, at
 * zero otherwise.
 */

typedef struct OmniKeyTile {
    int kind;                   /* 0x00 */
    float x;                    /* 0x04 */
    float y;                    /* 0x08 */
    unsigned char field_0C;     /* 0x0C */
    unsigned char field_0D;     /* 0x0D */
    int timer;                  /* 0x10 */
    unsigned char field_14;     /* 0x14 */
    unsigned char field_15;     /* 0x15 */
} OmniKeyTile;

void OmniKeyTile_ResetTile__FP11OmniKeyTilebN31(OmniKeyTile *tile, int flag1, int start_timer, int flag3, int flag4)
{
    tile->field_0C = flag1;
    tile->field_0D = flag3;
    tile->timer = start_timer ? 50 : 0;
    tile->field_14 = flag4;
    tile->field_15 = 0;
}
