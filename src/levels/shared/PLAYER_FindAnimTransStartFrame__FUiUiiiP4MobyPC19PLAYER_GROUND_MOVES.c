/* PLAYER_FindAnimTransStartFrame__FUiUiiiP4MobyPC19PLAYER_GROUND_MOVES
 * -- 304 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Maps the current time of an animation to the matching time in its partner.
 * The two table entries must carry the two given ids in either order;
 * otherwise, or with a negative index, it returns 0. Before the source start
 * time the result scales with the elapsed fraction of the partner's start
 * time; after it, the result is the partner's start time plus the elapsed
 * time since the source start.
 *
 * Ported from OpenRAC/rac5-sm-decomp
 * src/levels/01_pokitaru/LEVEL_01_04A018.c.
 */

typedef struct {
    char pad00[8];
    int id;
    float startFrame;
    float endFrame;
    char pad14[8];
} FrameRange;

extern float MOBY_GetMobyAnimTime__FPC4Moby(void *animation);

float PLAYER_FindAnimTransStartFrame__FUiUiiiP4MobyPC19PLAYER_GROUND_MOVES(int first, int second, int left, int right, void *animation, FrameRange *ranges)
{
    int from;
    int to;
    float time;
    float start;
    float length;

    if (left < 0 || right < 0)
        return 0.0f;

    if (second == ranges[left].id) {
        if (first == ranges[right].id) {
            from = right;
            to = left;
        } else {
            return 0.0f;
        }
    } else if (second == ranges[right].id && first == ranges[left].id) {
        from = left;
        to = right;
    } else {
        return 0.0f;
    }

    time = MOBY_GetMobyAnimTime__FPC4Moby(animation);
    start = ranges[from].startFrame / 30.0f;
    if (time < start)
        return ranges[to].startFrame / 30.0f * (time / start);

    length = ranges[from].endFrame / 30.0f - start;
    return ranges[to].startFrame / 30.0f + length * ((time - start) / length);
}
