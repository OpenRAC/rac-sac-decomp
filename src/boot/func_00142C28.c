/* func_00142C28 -- 440 bytes.
 *
 * A function of the boot executable at 0x00142C28; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Inserts a unit between the head unit of a channel and the first input of the
 * head. The old input goes behind the last unit reached from the new one
 * through first inputs that carry flag 0x20. The new unit is then started and
 * marked, as is the channel. Returns 0 or an error code: 37 without a unit, 36
 * for a channel without a voice, 18 when the count read from the head is above
 * one and 14 for a unit without flag 0x20. The three functions it calls for
 * units only return 50 in this program, so it returns 50 once the head is found.
 */

typedef struct Unit Unit;
typedef struct UnitMethod {
    short delta;
    short index;
    int (*call)();
} UnitMethod;
struct Unit {
    char pad_00[0x18];
    UnitMethod *methods;
    char pad_1C[0xE8];
    unsigned int flags;
};
typedef struct Real {
    char pad_00[0x4C];
    UnitMethod *methods;
} Real;
typedef struct Channel {
    char pad_00[0x34];
    Real *reals[16];
    unsigned int handle;
    unsigned int flags;
} Channel;
extern int func_00148738(Unit *self, int index, Unit **input, int unk_0C, int unk_10);
extern int func_001489F0(Unit *self, Unit *input, int unk_08);
extern int func_00148A38(Unit *self, int *count, int unk_08);

static __inline__ int GetHead(Channel *self, Unit **head)
{
    Real *real = self->reals[0];
    if (!real) return 36;
    return real->methods[36].call((char *)real + real->methods[36].delta, head);
}

int func_00142C28(Channel *self, Unit *unit)
{
    Unit *head;
    int count;
    Unit *input;
    Unit *next;
    int result;
    if (!unit) return 37;
    result = GetHead(self, &head);
    if (result) return result;
    result = func_00148A38(head, &count, 1);
    if (result) return result;
    if (count > 1) return 18;
    if (!(unit->flags & 0x20)) return 14;
    result = func_00148738(head, 0, &input, 0, 1);
    if (!result) {
        result = func_001489F0(head, input, 0);
        if (result) return result;
    } else {
        input = 0;
    }
    result = head->methods[8].call((char *)head + head->methods[8].delta, unit, 0);
    if (result) return result;
    if (input) {
        Unit *last = unit;
        while (1) {
            if (!func_00148738(last, 0, &next, 0, 1) && (next->flags & 0x20)) {
                last = next;
            } else {
                break;
            }
        }
        result = last->methods[8].call((char *)last + last->methods[8].delta, input, 0);
        if (result) return result;
    }
    unit->methods[10].call((char *)unit + unit->methods[10].delta);
    unit->flags |= 0x22;
    self->flags |= 0x20;
    return 0;
}
