/* ThermOpticGlasses_CanCapture__FP4MobyT0iiii -- 156 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Tells whether a target's rectangle on the screen makes a good picture: 0 yes,
 * 1 partly off the screen, 2 too far, 3 too close, 4 not in the middle.
 */

struct Moby;

int ThermOpticGlasses_CanCapture__FP4MobyT0iiii(struct Moby *moby, struct Moby *target, int left, int top, int right, int bottom)
{
    int width = right - left;
    int height = bottom - top;
    int centerX = width / 2 + left;
    int centerY = height / 2 + top;

    if ((centerX < 190 || centerX > 290) || (centerY < 86 || centerY > 186)) {
        return 4;
    }
    if (width < 15) {
        return 2;
    } else if (width > 60) {
        return 3;
    } else if (left < 0 || top < 0 || right > 480 || bottom > 272) {
        return 1;
    } else {
        return 0;
    }
}
