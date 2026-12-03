/* Forward the operation to the existing handler. */

extern void CFG_ReleaseGroup__FiP8CfgGroup(int, int);

void LEVELCONFIG_Release__FP11LevelConfig(int argument1)
{
    CFG_ReleaseGroup__FiP8CfgGroup(6, argument1 + 0x25c);
}
