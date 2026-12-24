/* Alert_TypeReset__FP8MobyType -- 48 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Clears the first word of each of the four alert slots.
 */

struct MobyType;
struct Moby;

typedef struct AlertSlot {
    int framesLeft; /* 0x0 */
    int unk_4; /* 0x4 */
    struct Moby *moby; /* 0x8 */
} AlertSlot;

extern AlertSlot D_L01_003B1708[4];

void Alert_TypeReset__FP8MobyType(struct MobyType *type)
{
    int i;

    for (i = 3; i >= 0; i--) {
        D_L01_003B1708[i].framesLeft = 0;
    }
}
