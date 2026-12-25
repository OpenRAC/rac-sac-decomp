/* __unguarded_partition__H3ZPP27BackgroundPersonSimpleActorZP27BackgroundPersonSimpleActorZPFP27BackgroundPersonSimpleActorP27BackgroundPersonSimpleActor_b_X01X01X11X21_X01 -- 168 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Partition step of the sort: moves the actors that the predicate orders before
 * the pivot in front of the others and returns the point where the halves meet.
 *
 * Adapted from rac-sac-decomp
 * src/levels/shared/__unguarded_partition__H2ZPUsZUs_X01X01X11_X01.c.
 *
 * Follows the comparator form of __unguarded_partition in the STL's stl_algo.h,
 * whose notice is:
 *
 * Copyright (c) 1994
 * Hewlett-Packard Company
 *
 * Permission to use, copy, modify, distribute and sell this software
 * and its documentation for any purpose is hereby granted without fee,
 * provided that the above copyright notice appear in all copies and
 * that both that copyright notice and this permission notice appear
 * in supporting documentation.  Hewlett-Packard Company makes no
 * representations about the suitability of this software for any
 * purpose.  It is provided "as is" without express or implied warranty.
 *
 *
 * Copyright (c) 1996
 * Silicon Graphics Computer Systems, Inc.
 *
 * Permission to use, copy, modify, distribute and sell this software
 * and its documentation for any purpose is hereby granted without fee,
 * provided that the above copyright notice appear in all copies and
 * that both that copyright notice and this permission notice appear
 * in supporting documentation.  Silicon Graphics makes no
 * representations about the suitability of this software for any
 * purpose.  It is provided "as is" without express or implied warranty.
 */

typedef struct BackgroundPersonSimpleActor BackgroundPersonSimpleActor;

BackgroundPersonSimpleActor **__unguarded_partition__H3ZPP27BackgroundPersonSimpleActorZP27BackgroundPersonSimpleActorZPFP27BackgroundPersonSimpleActorP27BackgroundPersonSimpleActor_b_X01X01X11X21_X01(
    BackgroundPersonSimpleActor **first, BackgroundPersonSimpleActor **last, BackgroundPersonSimpleActor *pivot,
    int (*comp)(BackgroundPersonSimpleActor *, BackgroundPersonSimpleActor *))
{
    for (;;) {
        BackgroundPersonSimpleActor *saved;

        while (comp(*first, pivot))
            ++first;
        --last;
        while (comp(pivot, *last))
            --last;
        if (!(first < last))
            return first;
        saved = *first;
        *first = *last;
        *last = saved;
        ++first;
    }
}
