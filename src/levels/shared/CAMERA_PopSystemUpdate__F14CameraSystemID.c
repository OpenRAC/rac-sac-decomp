/* CAMERA_PopSystemUpdate__F14CameraSystemID -- 40 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Lowers the update counter of one camera system by one.
 *
 * Ported from OpenRAC/rac5-sm-decomp
 * src/levels/16_multiplayer_01/LEVEL_16_1153C0.c.
 */

struct Entry
{
    char pad[0x20];
    int value;
    char tail[0xC];
};
extern struct Entry D_FE_0013F650[];

void CAMERA_PopSystemUpdate__F14CameraSystemID(int index)
{
    D_FE_0013F650[index].value--;
}
