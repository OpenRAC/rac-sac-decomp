/* CONTROLLER_TranslateAnalogToDpad__Fff -- 100 bytes. FE.REL 0x00E750 (31 placements).
 *
 * Not a match. Profile gnu-ee-20261015:-O2 -G0.
 * First difference: body byte 0x10; 5 of 25 words differ.
 * The z-axis section differs: retail uses a branch-likely with one flag OR
 * in its delay slot and the other flag OR later, whereas the compiled code
 * merges both flags and uses a plain branch. The earlier branch distances
 * also come out one instruction longer. Mismatch class: branch layout and
 * delay-slot scheduling.
 *
 * Converts the horizontal and depth analog stick values into a d-pad flag
 * word, setting different bits depending on sign.
 *
 * Reopen with the z axis written as two separate tests that each set their
 * own flag (including a negative-direction case), because retail sets the
 * two bits at different points rather than as one combined value.
 */
int CONTROLLER_TranslateAnalogToDpad__Fff(float x, float z) {
    int r = 0;
    if (x != 0.0f) {
        r = 2;
        if (!(x > 0.0f)) {
            r = 1;
        }
    }
    if (z != 0.0f) {
        if (z > 0.0f) {
            r |= 4;
            return r | 8;
        }
    }
    return r;
}
