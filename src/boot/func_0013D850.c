/* func_0013D850 -- 552 bytes.
 *
 * A function of the boot executable at 0x0013D850; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Puts a unit at the head of a group. When the head at 0x18 is still the unit
 * at 0x1C, a new head is created from a copy of the description of the old
 * one, gets its default values and is linked between the unit at 0x1C and the
 * one that func_00148740 delivers as its input. Then the given unit is passed
 * with the head to func_00148A08. Returns 37 without a unit, 16 when the group
 * has no head, or the error code of a step that fails. In this program
 * func_0015C190, func_00148740, func_001489F0 and func_00148A08 only return
 * error codes.
 */

typedef struct Unit Unit;
typedef struct Description {
    int words[23];
} Description;
typedef struct Method {
    short delta;
    short index;
    int (*call)();
} Method;
struct Unit {
    char pad_00[0x18];
    Method *methods;
    char pad_1C[0x40];
    Description description;
    char pad_B8[0x4C];
    int flags;
};
typedef struct System {
    char pad_000[0x4FC];
    int rate;
} System;
typedef struct Group {
    char pad_00[0x10];
    System *system;
    int unk_14;
    Unit *head;
    Unit *unk_1C;
} Group;
typedef int (*SetDefaults)(void *self, float rate, float a, float b, int unk);
typedef int (*Connect)(void *self, Unit *unit, int unk);
extern int func_0015C190(System *system, Description *description, Unit **out);
extern int func_00148740(Unit *unit, int index, Unit **input, int unk, int flag);
extern int func_001489F0(Unit *unit, Unit *target, int unk);
extern int func_00148A08(Unit *unit, Unit *input, int unk, void **out);

int func_0013D850(Group *self, Unit *unit, void **out)
{
    int result;
    if (!unit) return 37;
    if (!self->head) return 16;
    if (self->head == self->unk_1C) {
        Description description = self->head->description;
        Unit *input;
        result = func_0015C190(self->system, &description, &self->head);
        if (result) return result;
        ((SetDefaults)self->head->methods[18].call)((char *)self->head + self->head->methods[18].delta,
                (float)self->system->rate, -1.0f, -1.0f, -1);
        self->head->flags |= 2;
        result = func_00148740(self->unk_1C, 0, &input, 0, 1);
        if (result) return result;
        result = func_001489F0(input, self->unk_1C, 0);
        if (result) return result;
        result = ((Connect)input->methods[8].call)((char *)input + input->methods[8].delta, self->head, 0);
        if (result) return result;
        result = ((Connect)self->head->methods[8].call)((char *)self->head + self->head->methods[8].delta,
                self->unk_1C, 0);
        if (result) return result;
    }
    return func_00148A08(self->head, unit, 0, out);
}
