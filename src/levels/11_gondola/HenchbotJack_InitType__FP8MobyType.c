/* HenchbotJack_InitType__FP8MobyType -- 80 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Type setup for the Henchbot Jack: records a field of the looked-up
 * moby type, runs the shared henchbot type setup, registers the
 * firecracker effect and stores the moby type pointer.
 */

typedef struct MobyTypeRec {
    char pad_00[0x0C];
    unsigned int field_0C; /* 0x0C */
} MobyTypeRec;

extern MobyTypeRec *MOBY_GetType__FUi(unsigned int key);
extern void HenchbotShared_TypeInit__FP8MobyType(void *type);
extern void FIRECRACKER_Register__F27FIRECRACKER_SortedBuiltinID(int id);
extern unsigned int D_L11_00284954;
extern void *D_L11_00284950;

void HenchbotJack_InitType__FP8MobyType(void *type)
{
    MobyTypeRec *rec;

    rec = MOBY_GetType__FUi(0xFBD8CFB5);
    D_L11_00284954 = rec->field_0C;
    HenchbotShared_TypeInit__FP8MobyType(type);
    FIRECRACKER_Register__F27FIRECRACKER_SortedBuiltinID(0x15);
    D_L11_00284950 = type;
}
