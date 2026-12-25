/* GadgetBot_StartWheel__FP4MobyT0PC4VEC3 -- 104 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Puts a gadget bot in use into a wheel at the given offset, unless the
 * player bot is part of a stack.
 */

struct VEC3;

typedef struct GBP_Wheel {
    int unk_00;                     /* 0x00 */
} GBP_Wheel;

typedef struct BotState {
    char pad_00[0x198];
    GBP_Wheel wheel;                /* 0x198 */
} BotState;

typedef struct Moby {
    char pad_00[0x58];
    BotState *state;                /* 0x58 */
    char pad_5C[8];
    unsigned char flags;            /* 0x64, bit 0: in use */
} Moby;

extern int GadgetBot_PlayerIsStacked__Fv(void);
extern int Activate__9GBP_WheelP4MobyPC4VEC3(GBP_Wheel *self, Moby *wheel, const struct VEC3 *offset);

int GadgetBot_StartWheel__FP4MobyT0PC4VEC3(Moby *self, Moby *wheel, const struct VEC3 *offset)
{
    BotState *state = self->state;

    if (!(self->flags & 1) || GadgetBot_PlayerIsStacked__Fv())
        return 0;
    return Activate__9GBP_WheelP4MobyPC4VEC3(&state->wheel, wheel, offset);
}
