/* OperaTicketManager_GetDiminishingReturnsPoints__FiPUi -- 72 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Scales the points by the factor for the number of repeats so far and counts the
 * repeat, up to the last of the five factors. The factor is cut to a whole number
 * before the multiplication, as in the original.
 */

extern const float D_L18_0024D1C0[5];

static __inline__ void LimitTo(unsigned int *value, unsigned int max)
{
    if (*value > max) {
        *value = max;
    }
}

int OperaTicketManager_GetDiminishingReturnsPoints__FiPUi(int points, unsigned int *repeats)
{
    int scaled = points * (int)D_L18_0024D1C0[*repeats];

    *repeats += 1;
    LimitTo(repeats, 4);
    return scaled;
}
