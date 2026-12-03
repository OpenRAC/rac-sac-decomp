/* Forward the operation to the existing handler. */

extern void NotifyChildDied__12ChuuninClone(int);

void NotifyParentOfDeath__12ChuuninClone(int argument1)
{
    NotifyChildDied__12ChuuninClone((long)*(int *)(argument1 + 0xc));
}
