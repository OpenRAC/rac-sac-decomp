/* _GLOBAL_$I$c__dev_projects_Kraze_TnT_Engine_APE_AGL__All_AGL.cppi2aaaa -- 132 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Runs the static constructors of the graphics library file. The function after
 * it counts the mip levels of a texture of the given width, height and depth.
 */

extern void func_FE_080DE0(int initialize, int priority);

void _GLOBAL_$I$c__dev_projects_Kraze_TnT_Engine_APE_AGL__All_AGL_cppi2aaaa(void) __asm__("_GLOBAL_$I$c__dev_projects_Kraze_TnT_Engine_APE_AGL__All_AGL.cppi2aaaa");

void _GLOBAL_$I$c__dev_projects_Kraze_TnT_Engine_APE_AGL__All_AGL_cppi2aaaa(void)
{
    func_FE_080DE0(1, 0xFFFF);
}

int func_FE_0813A8(unsigned int width, unsigned int height, unsigned int depth)
{
    int levels = 1;

    while (width > 1 || height > 1 || depth > 1) {
        width = (width >> 1) ? (width >> 1) : 1;
        height = (height >> 1) ? (height >> 1) : 1;
        depth = (depth >> 1) ? (depth >> 1) : 1;
        levels++;
    }
    return levels;
}
