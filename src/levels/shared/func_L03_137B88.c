/* func_L03_137B88 -- 124 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Refreshes the cached grindrail gate object when enabled, reads its switch
 * state, then forwards the two halves of that state.
 *
 * Adapted from rac5-sm-decomp src/levels/01_pokitaru/LEVEL_01_059960.c.
 */

struct FL03_Self {
    char pad_00[0xD5C];
    void *gate_D5C;
};

struct FL03_Res {
    char pad_00[4];
    void *next_04;
};

extern struct FL03_Res *func_L03_137A68(int source);
extern void GrindrailGate_GetSwitchState__FPC4MobyPiT1(void *gate, int *a, int *b);
extern void func_L03_137B80(int a, int b);

void func_L03_137B88(struct FL03_Self *self, int source, int enabled)
{
    struct FL03_Res *result;
    void *gate;
    int a;
    int b;

    if (enabled) {
        result = func_L03_137A68(source);
        if (result != 0) {
            self->gate_D5C = result->next_04;
        }
    } else {
        self->gate_D5C = 0;
    }
    gate = self->gate_D5C;
    if (gate != 0) {
            GrindrailGate_GetSwitchState__FPC4MobyPiT1(gate, &a, &b);
        func_L03_137B80(a, b);
    } else {
        func_L03_137B80(0, 0);
    }
}
