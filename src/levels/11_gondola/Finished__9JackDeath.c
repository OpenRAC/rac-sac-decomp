/* Finished__9JackDeath -- 64 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Ends the Jack fight controller and sets the finished bit in the Jack
 * object's flags word; always returns 0.
 */

struct JackDeathOwner;
struct JackDeathJack;
struct JackFight;

struct JackDeath {
    unsigned char pad_00[4];
    struct JackDeathOwner *field_04;            /* 0x04 */
};

struct JackDeathOwner {
    unsigned char pad_00[0x10];
    struct JackDeathJack *field_10;             /* 0x10 */
};

struct JackFight {
    unsigned char pad_00[0x34];
    void *field_34;                             /* 0x34 */
};

struct JackDeathJack {
    unsigned char pad_00[0x54];
    struct JackFight *field_54;                 /* 0x54 */
    unsigned char pad_58[0x0C];
    unsigned int field_64;                      /* 0x64 */
};

extern void JackFightController_End__FP4Moby(void *moby);

int Finished__9JackDeath(struct JackDeath *self)
{
    struct JackDeathJack *jack = self->field_04->field_10;

    JackFightController_End__FP4Moby(jack->field_54->field_34);
    jack->field_64 |= 0x10;
    return 0;
}
