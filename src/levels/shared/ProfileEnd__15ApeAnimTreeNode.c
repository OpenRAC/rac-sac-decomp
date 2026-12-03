/* Preserve the guard on the profiling state store. */

extern int D_FE_109D9C;

void ProfileEnd__15ApeAnimTreeNode(void *node)
{
    if (D_FE_109D9C == 0)
        D_FE_109D9C = 0;
}
