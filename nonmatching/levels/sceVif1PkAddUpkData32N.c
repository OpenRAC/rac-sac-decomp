/* sceVif1PkAddUpkData32N -- 64 bytes. FE.REL 0x0CAE08 (31 placements).
 *
 * Not a match. Profile sdk991111:-O2 -G0.
 * First difference: body byte 0x6; 5 of 16 words differ.
 * The loop counter and the minus-one terminating constant are held in
 * swapped registers compared with retail, so a few instructions in the
 * setup and the loop test use the opposite register pair. Everything else
 * matches. Mismatch class: register allocation.
 *
 * Copies a run of words from a source buffer into a VIF packet at its
 * current cursor and advances the cursor; does nothing when the count is
 * zero.
 *
 * Reopen with the loop written as a decrementing count compared against a
 * minus-one sentinel in another form, such as a for loop or pre-decrement,
 * to change which of the two values gets allocated first.
 */
typedef struct sceVif1Packet {
    unsigned int *pCurrent;
} sceVif1Packet;

void sceVif1PkAddUpkData32N(sceVif1Packet *pPacket, unsigned int *pData, unsigned int count)
{
    unsigned int *p;
    unsigned int i;

    if (count != 0) {
        p = pPacket->pCurrent;
        i = count - 1;
        do {
            *p++ = *pData++;
        } while (i-- != 0);
        pPacket->pCurrent = p;
    }
}
