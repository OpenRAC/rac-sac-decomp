/* func_001839A0 -- 176 bytes.
 *
 * A function of the boot executable at 0x001839A0; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Gives access to the internal state of the disc library by number: stores the
 * semaphore of one of the two command groups or the address of a reply buffer
 * or service client through the pointer, or 0 for an unknown number. Always
 * returns 1.
 */

extern volatile int D_001CDA68;
extern volatile int D_001CDA6C;
extern int D_001CDAC0[];
extern int D_001CDB40[];
extern int D_001CEC10[];
extern int D_001CEC40[];
extern int D_001CF080[];
extern int D_001CF5C0[];

int func_001839A0(int number, int *value)
{
    *value = number == 0x8001 ? D_001CDA68
           : number == 0x8003 ? (int)D_001CDAC0
           : number == 0x8002 ? (int)D_001CDB40
           : number == 0x8004 ? (int)D_001CEC10
           : number == 0x8011 ? D_001CDA6C
           : number == 0x8013 ? (int)D_001CEC40
           : number == 0x8012 ? (int)D_001CF080
           : number == 0x8014 ? (int)D_001CF5C0
           : 0;
    return 1;
}
