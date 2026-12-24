/* Wrench_SetWrenchPower__FUi -- 40 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Selects the wrench power that belongs to one of the four power gadgets;
 * any other gadget is ignored.
 */

extern void Wrench_SetWrenchPower__F12WRENCHPOWERS(int power);

void Wrench_SetWrenchPower__FUi(unsigned int gadget)
{
    if (gadget >= 0x1C && gadget <= 0x1F)
        Wrench_SetWrenchPower__F12WRENCHPOWERS(gadget - 0x1B);
}
