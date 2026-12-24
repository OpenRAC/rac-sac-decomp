/* func_0015B408 -- 88 bytes.
 *
 * A function of the boot executable at 0x0015B408; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Looks in the circular list of systems of the module state for the one
 * whose word at 0x8A0 equals the given number and stores its address, or 0
 * when there is none, if a place is given. Returns 0 when it was found, else
 * 37.
 */

typedef struct System {
    struct System *next;
    struct System *prev;
    char pad_008[0x898];
    int index;
} System;
typedef struct ModuleState {
    System *systems;
} ModuleState;

extern ModuleState *D_001B7E50;

int func_0015B408(int index, System **found)
{
    System *system;

    if (found) *found = 0;
    for (system = D_001B7E50->systems->next; system != D_001B7E50->systems; system = system->next) {
        if (system->index == index) {
            if (found) *found = system;
            return 0;
        }
    }
    return 37;
}
