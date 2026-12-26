/* SCRNCHALLMENU_SetNodeSlotEven__FR15tPAUSEMENU_NODEUi -- 28 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Puts a menu node in a slot of the challenge menu: its three
 * identifiers (words at 0x04, 0x08 and 0xC8) follow the slot number. Form for an even number of items.
 */

typedef struct tPAUSEMENU_NODE {
    int kind;                       /* 0x00 */
    unsigned int nameId;            /* 0x04 */
    unsigned int iconId;            /* 0x08 */
    char pad_0C[0xBC];
    unsigned int helpId;            /* 0xC8 */
    char pad_CC[0x1C];
} tPAUSEMENU_NODE;

void SCRNCHALLMENU_SetNodeSlotEven__FR15tPAUSEMENU_NODEUi(tPAUSEMENU_NODE *node, unsigned int slot)
{
    node->nameId = slot + 0x24B;
    node->iconId = slot + 0x65;
    node->helpId = slot + 0x253;
}
