/* HUDGENHEALTHBAR_SetBarColors__FUiUiUi -- 32 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Stores the two bar colors into the words at 0x08 and 0x0C of the record
 * HUDGENHEALTHBAR_g_Data[index] (records of 32 bytes).
 */

typedef struct Entry {
    char pad00[0x08];
    unsigned int color0; /* 0x08 */
    unsigned int color1; /* 0x0C */
    char pad10[0x10];
} Entry;

extern Entry HUDGENHEALTHBAR_g_Data[];

void HUDGENHEALTHBAR_SetBarColors__FUiUiUi(unsigned int index, unsigned int color0, unsigned int color1)
{
    HUDGENHEALTHBAR_g_Data[index].color0 = color0;
    HUDGENHEALTHBAR_g_Data[index].color1 = color1;
}
