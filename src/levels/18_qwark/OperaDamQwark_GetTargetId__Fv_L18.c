/* OperaDamQwark_GetTargetId__Fv -- 48 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Returns the target id of the captive Qwark while he is active, or 0 when he
 * is missing or in another life state.
 */

typedef struct DamQwarkState {
    char pad_00[0x38];
    int targetId;                   /* 0x38 */
} DamQwarkState;

typedef struct Moby {
    char pad_00[0x58];
    DamQwarkState *state;           /* 0x58 */
    char pad_5C[8];
    unsigned int flags;             /* 0x64 */
} Moby;

extern Moby *D_L18_00214210;

int OperaDamQwark_GetTargetId__Fv(void)
{
    if (D_L18_00214210 == 0 || (D_L18_00214210->flags & 7) != 1)
        return 0;
    return D_L18_00214210->state->targetId;
}
