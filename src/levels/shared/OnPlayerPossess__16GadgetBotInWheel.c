/* OnPlayerPossess__16GadgetBotInWheel -- 52 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Activates the wheel of the gadget bot when a player possesses it.
 */

struct Moby {
    char pad_00[0xC];
    struct Moby *field_0C;      /* 0xC */
};

struct VEC3;

struct GadgetBotInWheel_Aux {
    char pad_00[0x58];
    char *field_58;             /* 0x58 */
};

struct GadgetBotInWheel_Owner {
    char pad_00[0xC];
    struct Moby *field_0C;      /* 0xC */
    struct GadgetBotInWheel_Aux *field_10;  /* 0x10 */
};

struct GadgetBotInWheel {
    char pad_00[0x4];
    struct GadgetBotInWheel_Owner *field_04;    /* 0x4 */
};

extern int Activate__9GBP_WheelP4MobyPC4VEC3(char *wheel, struct Moby *moby, const struct VEC3 *pos);

int OnPlayerPossess__16GadgetBotInWheel(struct GadgetBotInWheel *self)
{
    struct GadgetBotInWheel_Owner *owner = self->field_04;

    Activate__9GBP_WheelP4MobyPC4VEC3(owner->field_10->field_58 + 0x198,
                                      owner->field_0C->field_0C,
                                      (const struct VEC3 *)owner->field_0C);
    return 0;
}
