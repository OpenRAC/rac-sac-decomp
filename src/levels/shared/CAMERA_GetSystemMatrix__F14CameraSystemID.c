/* CAMERA_GetSystemMatrix__F14CameraSystemID -- 28 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Returns the matrix pointer of one camera system.
 *
 * Ported from OpenRAC/rac5-sm-decomp
 * src/levels/01_pokitaru/LEVEL_01_000200.c.
 */

typedef struct { char pad00[0x24]; int matrix; char tail[8]; } Ent;
extern Ent D_FE_0013F650[];

int CAMERA_GetSystemMatrix__F14CameraSystemID(int index)
{
    return D_FE_0013F650[index].matrix;
}
