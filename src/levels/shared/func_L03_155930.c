/* func_L03_155930 -- 80 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Makes the given position valid for the navigator, then sets it as the
 * navigator's target position.
 */

extern void Navigate_MakeValidPos__FPC8NavigateP4VEC4PbUi(void *nav, void *pos, unsigned char *flag, unsigned int mode);
extern void Navigate_SetTargetPos__FP8NavigatePC4VEC3b(void *nav, void *pos, int immediate);

void func_L03_155930(void *unused, void *nav, void *pos)
{
    Navigate_MakeValidPos__FPC8NavigateP4VEC4PbUi(nav, pos, 0, 0);
    Navigate_SetTargetPos__FP8NavigatePC4VEC3b(nav, pos, 1);
}
