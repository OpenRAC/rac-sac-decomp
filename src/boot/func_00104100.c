/* func_00104100 -- 96 bytes.
 *
 * A function of the boot executable at 0x00104100; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Constructs or destroys the two static transition objects of a source file,
 * at the default priority 0xFFFF only. They are destroyed in reverse order.
 */

typedef struct Transition Transition;

extern Transition D_0023E380;
extern Transition D_0023E3E8;
extern Transition *func_00103578(Transition *self);
extern void func_00103598(Transition *self, int flag);
extern Transition *func_00104580(Transition *self);
extern void func_001045C0(Transition *self, int flag);

void func_00104100(int initialize, unsigned int priority)
{
    if (priority == 0xFFFF) {
        if (initialize) {
            func_00103578(&D_0023E380);
            func_00104580(&D_0023E3E8);
        } else {
            func_001045C0(&D_0023E3E8, 2);
            func_00103598(&D_0023E380, 2);
        }
    }
}
