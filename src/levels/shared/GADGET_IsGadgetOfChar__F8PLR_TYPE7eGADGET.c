/* GADGET_IsGadgetOfChar__F8PLR_TYPE7eGADGET -- 256 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Tells whether a gadget belongs to the given character (0 Ratchet, 1 Clank,
 * 2 Qwark), judged by the ranges of the gadget ids.
 * The answer for an unknown character is a default case of its own, apart from
 * the final one, as in the retail code.
 */

typedef struct Bool {
    unsigned char value;
} Bool;

static __inline__ int IsFrom(int gadget, int first)
{
    return gadget >= first;
}

static __inline__ int IsBefore(int gadget, int end)
{
    return gadget < end;
}

static __inline__ Bool IsRatchetGadget(int gadget)
{
    Bool result;

    result.value = (IsFrom(gadget, 1) && IsBefore(gadget, 0xB)) || (IsFrom(gadget, 0x16) && IsBefore(gadget, 0x18)) ||
           (IsFrom(gadget, 0x1B) && IsBefore(gadget, 0x20));
    return result;
}

static __inline__ Bool IsClankGadget(int gadget)
{
    Bool result;

    result.value = (IsFrom(gadget, 0xB) && IsBefore(gadget, 0x13)) || (IsFrom(gadget, 0x18) && IsBefore(gadget, 0x1B)) ||
           (IsFrom(gadget, 0x20) && IsBefore(gadget, 0x28));
    return result;
}

static __inline__ Bool IsQwarkGadget(int gadget)
{
    Bool result;

    result.value = IsFrom(gadget, 0x13) && IsBefore(gadget, 0x16);
    return result;
}

int GADGET_IsGadgetOfChar__F8PLR_TYPE7eGADGET(int character, int gadget)
{
    switch (character) {
    case 0:
        if (IsRatchetGadget(gadget).value) {
            return 1;
        }
        break;
    case 1:
        if (IsClankGadget(gadget).value) {
            return 1;
        }
        break;
    case 2:
        if (IsQwarkGadget(gadget).value) {
            return 1;
        }
        break;
    default:
        return 0;
    }
    return 0;
}
