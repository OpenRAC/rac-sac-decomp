/* GADGET_GetCharOfGadget__F7eGADGET -- 224 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Returns the character a gadget belongs to: 0 for Ratchet, 1 for Clank,
 * 2 for Qwark and 4 when no character owns it.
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

int GADGET_GetCharOfGadget__F7eGADGET(int gadget)
{
    if (IsRatchetGadget(gadget).value) {
        return 0;
    }
    if (IsClankGadget(gadget).value) {
        return 1;
    }
    if (IsQwarkGadget(gadget).value) {
        return 2;
    }
    return 4;
}
