/* Alert_TypeUpdateBegin__FP8MobyType -- 92 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Counts down the four alert slots and releases those that have run out or
 * whose object no longer has the value 1 in the low four bits of its flags.
 */

struct MobyType;

typedef struct Moby {
    char pad_00[0x64];
    unsigned int flags; /* 0x64 */
} Moby;



typedef struct AlertSlot {
    int framesLeft; /* 0x0 */
    int unk_4; /* 0x4 */
    struct Moby *moby; /* 0x8 */
} AlertSlot;

extern AlertSlot D_L01_003B1708[4];

void Alert_TypeUpdateBegin__FP8MobyType(struct MobyType *type)
{
    int i;

    for (i = 0; i < 4; i++) {
        Moby *moby = D_L01_003B1708[i].moby;

        if (moby != 0) {
            if (--D_L01_003B1708[i].framesLeft <= 0 || (moby->flags & 0xF) != 1) {
                D_L01_003B1708[i].moby = 0;
            }
        }
    }
}
