/* Begin__18AmoeboidSmall_Path -- 88 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Starts the small amoeboid path: sets up the path follower from the
 * path's curve and blends the owning moby into its first animation.
 */

extern void PathFollow_Setup__FP10PathFollowP7MATRIX4PC5Curve(char *follow, char *matrix, char *curve);
extern void MOBY_BlendMobyAnim__FP4MobyUifbT3f(char *moby, unsigned int anim, float blend, int flag, int one, float zero);

void Begin__18AmoeboidSmall_Path(char *self)
{
    char *moby;

    moby = *(char **)(*(char **)(self + 0x4) + 0x10);
    PathFollow_Setup__FP10PathFollowP7MATRIX4PC5Curve(self + 0xC, moby,
        *(char **)(self + 0x1C));
    MOBY_BlendMobyAnim__FP4MobyUifbT3f(moby, 1, 0.125f, 0, 1, 0.0f);
}
