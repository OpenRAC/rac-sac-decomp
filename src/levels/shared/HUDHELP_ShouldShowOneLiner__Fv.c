/* HUDHELP_ShouldShowOneLiner__Fv -- 64 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Tells whether a one line help may appear: no help and no voice is active.
 */

extern int HUDHELP_IsHelpShowing__Fv(void);
extern int LevelMusic_IsVOPlayingOrQueued__Fv(void);

typedef struct { unsigned char value; } BoolResult;

int HUDHELP_ShouldShowOneLiner__Fv(void)
{
    BoolResult show;

    show.value = 0;
    if (!HUDHELP_IsHelpShowing__Fv())
        show.value = !LevelMusic_IsVOPlayingOrQueued__Fv();
    return show.value;
}
