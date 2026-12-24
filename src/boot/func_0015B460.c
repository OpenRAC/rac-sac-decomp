/* func_0015B460 -- 96 bytes.
 *
 * A function of the boot executable at 0x0015B460; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Checks that a system is in the circular list of the module state and then
 * stores its address. Returns 0, 36 for a null or unknown system, or 37
 * without a place for the result.
 */

typedef struct System {
    struct System *next;
    struct System *prev;
} System;
typedef struct ModuleState {
    System *systems;
} ModuleState;

extern ModuleState *D_001B7E50;

static __inline__ int IsKnown(System *system)
{
    System *head = D_001B7E50->systems;
    System *current = head->next;

    do {
        if (current == system) return 1;
        current = current->next;
    } while (current != head);
    return 0;
}

int func_0015B460(System *system, System **result)
{
    if (!system) return 36;
    if (!result) return 37;
    if (!IsKnown(system)) return 36;
    *result = system;
    return 0;
}
