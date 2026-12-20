/* Initialize__11ApeInputMgr -- 40 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Initializes the input manager and turns recording off.
 */

extern void _Initialize__11ApeInputMgr(void);
extern void SetRecordMode__11ApeInputMgrQ211ApeInputMgr11ERecordMode(int mode);

int Initialize__11ApeInputMgr(void)
{
    _Initialize__11ApeInputMgr();
    SetRecordMode__11ApeInputMgrQ211ApeInputMgr11ERecordMode(0);
    return 1;
}
