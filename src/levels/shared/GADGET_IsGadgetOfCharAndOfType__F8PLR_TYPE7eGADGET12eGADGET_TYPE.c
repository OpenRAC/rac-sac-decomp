/* GADGET_IsGadgetOfCharAndOfType__F8PLR_TYPE7eGADGET12eGADGET_TYPE -- 132 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Tells whether a gadget belongs to the given character and is of the given type.
 */

typedef struct GadgetData {
    int pad_00;
    int type;                               /* 0x04 */
} GadgetData;

extern GadgetData *GADGET_GetData__FUi(unsigned int gadget);
extern int GADGET_IsGadgetOfChar__F8PLR_TYPE7eGADGET(int character, unsigned int gadget);

/* The game's one-byte truth value. */
typedef struct Bool {
    unsigned char value;
} Bool;

int GADGET_IsGadgetOfCharAndOfType__F8PLR_TYPE7eGADGET12eGADGET_TYPE(int character, unsigned int gadget, int type)
{
    const GadgetData *data = GADGET_GetData__FUi(gadget);

    if (data) {
        Bool matches;

        matches.value = 0;
        if (GADGET_IsGadgetOfChar__F8PLR_TYPE7eGADGET(character, gadget)) {
            matches.value = data->type == type;
        }
        return matches.value;
    }
    return 0;
}
