/* MOBY_IsTypePaused__FPC8MobyType -- 60 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Reports whether the type's pause bit is set in the paused-type mask; the
 * answer is always 0 while enemies can update.
 */

struct MobyType {
    unsigned char pad_00[0x4B];
    unsigned char pause_bit;            /* 0x4B */
};

extern int MOBY_GetEnemyCanUpdate__Fv(void);

int MOBY_IsTypePaused__FPC8MobyType(const struct MobyType *type)
{
    if (MOBY_GetEnemyCanUpdate__Fv() != 0) {
        return 0;
    }
    return (1 << type->pause_bit) & 0x246;
}
