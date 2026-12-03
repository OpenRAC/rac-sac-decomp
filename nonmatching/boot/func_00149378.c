/* SCUS_976.23 0x00149378, gnu-ee-20261015:-O2 -G0.
 * First differing byte at 0x00149390 (60 bytes linked). Recheck accesses and
 * their order before retrying.
 */

struct State {
    const void *field_00;
    const void *field_04;
    unsigned int field_08;
    unsigned char reserved_0c[4];
    unsigned int field_10;
    unsigned int field_14;
    unsigned int field_18;
    unsigned int field_1c;
    unsigned int field_20;
    unsigned int field_24;
    unsigned char reserved_28[0xC];
    unsigned int field_34;
};

extern unsigned char D_00289040[];
extern unsigned char D_00289EB8[];

void func_00149378(struct State *state)
{
    state->field_00 = D_00289040;
    state->field_04 = D_00289EB8;
    state->field_34 = 0;
    state->field_14 = 0;
    state->field_10 = 0;
    state->field_18 = 0;
    state->field_08 = 0;
    state->field_1c = 0;
    state->field_20 = 0;
    state->field_24 = 0;
}
