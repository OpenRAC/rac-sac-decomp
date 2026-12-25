/* func_FE_0080F8 -- 36 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Renders an empty frame: begins it with a clear and ends it.
 */

extern void UPDATE_BeginFrame__Fb(unsigned char clear);
extern void SYSTEM_EndFrame__Fv(void);

void func_FE_0080F8(void)
{
    UPDATE_BeginFrame__Fb(1);
    SYSTEM_EndFrame__Fv();
}
