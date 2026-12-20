/* CAMERA_Reset__Fv -- 60 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Clears the camera state block and sets the default field of view.
 */

extern char D_FE_0013F650[];
extern void *memset(void *, int, unsigned int);
extern void CAMERA_SetFov__Ff(float fov);

void CAMERA_Reset__Fv(void)
{
    memset(D_FE_0013F650, 0, 0x60);
    CAMERA_SetFov__Ff(0.549778759f);
}
