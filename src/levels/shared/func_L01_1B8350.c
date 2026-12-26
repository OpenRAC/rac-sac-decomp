/* func_L01_1B8350 -- 24 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * When the type of an object is loaded and active, stores the mesh of its form back in the same
 * place, as the function that sets the object up does (func_L01_1B8240). The compiler removes the
 * store and what leads to it; its trace is the two tests that the retail still makes and whose
 * result nothing uses.
 */

typedef struct MobyForm {
    int unk_00;
    int mesh;                               /* 0x04 */
    char pad_08[0x2C];
} MobyForm;

typedef struct MobyType {
    char pad_00[4];
    MobyForm *forms;                        /* 0x04 */
    char pad_08[0xC];
    void *data;                             /* 0x14 */
    char pad_18[0x30];
    unsigned char active;                   /* 0x48 */
} MobyType;

typedef struct Moby {
    char pad_00[0x40];
    MobyType *type;                         /* 0x40 */
    unsigned char form;                     /* 0x44 */
} Moby;

void func_L01_1B8350(Moby *moby)
{
    MobyForm *form;

    if (moby->type->data == 0)
        return;
    if (moby->type->active == 0)
        return;
    form = &moby->type->forms[moby->form];
    moby->type->forms[moby->form].mesh = form->mesh;
}
