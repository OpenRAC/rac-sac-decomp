/* SetLogging__7ApeFileb -- 28 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Turns the logging of file accesses on or off.
 */

typedef struct ApeFileGlobals {
    unsigned char logging : 1;              /* 0x00 */
} ApeFileGlobals;

extern ApeFileGlobals _7ApeFile$s_Globals;

void SetLogging__7ApeFileb(int logging)
{
    _7ApeFile$s_Globals.logging = logging;
}
