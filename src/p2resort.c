#include "gameware/p2resort.h"

enum {
    stkPendingMax = 32,
    stkShortRun = 5,
    stkWord = 4
};

static int _msbitpos(unsigned int arg0)
{
    int shifts;

    if (arg0 != 0) {
        shifts = 0;
        while ((arg0 = arg0 >> 1) != 0) {
            shifts = shifts + 1;
        }
        return shifts;
    }
    return -1;
}

static void _repartition(unsigned char *arg0, unsigned char *arg1, unsigned int arg2, unsigned int arg3,
                         unsigned int arg4)
{
    RWp2resortUnk00 todo[stkPendingMax];
    RWp2resortUnk00 *next;
    unsigned char *from;
    unsigned char *to;
    unsigned char *restFrom;
    unsigned char *restTo;
    unsigned char *wa;
    unsigned char *wb;
    unsigned int remain;
    unsigned int wordA;
    unsigned int wordB;

    next = todo;
    (void)(next->unk00 = arg0, next->unk04 = arg1, next->unk08 = arg4, next++);
    do {
        (void)(next = next - 1, arg0 = next->unk00, arg1 = next->unk04, arg4 = next->unk08);
        do {
            from = arg0;
            to = arg1;
            do {
                while ((arg4 & *(unsigned int *)(arg0 + arg3)) == 0) {
                    arg0 = arg0 + arg2;
                    if (arg0 > arg1) {
                        goto scanned;
                    }
                }
                while ((arg4 & *(unsigned int *)(arg1 + arg3)) != 0) {
                    arg1 = arg1 - arg2;
                    if (arg0 > arg1) {
                        goto scanned;
                    }
                }
                wa = arg0;
                wb = arg1;
                remain = arg2;
                for (; remain >= stkWord; (void)(wa = wa + stkWord, wb = wb + stkWord, remain = remain - stkWord)) {
                    wordA = *(unsigned int *)wa;
                    wordB = *(unsigned int *)wb;
                    *(unsigned int *)wb = wordA;
                    *(unsigned int *)wa = wordB;
                }
                arg0 = arg0 + arg2;
                arg1 = arg1 - arg2;
            } while (arg0 <= arg1);
        scanned:
            arg4 = arg4 >> 1;
            if (arg4 == 0) {
                break;
            }
            restFrom = arg1 + arg2;
            restTo = to;
            if (restTo >= restFrom + stkShortRun * arg2) {
                (void)(next->unk00 = restFrom, next->unk04 = restTo, next->unk08 = arg4, next++);
            }
            arg1 = arg0 - arg2;
            arg0 = from;
        } while (arg1 >= arg0 + stkShortRun * arg2);
    } while (next != todo);
}

static void _insertionsort(unsigned char *arg0, unsigned int arg1, unsigned int arg2, unsigned int arg3)
{
    unsigned int held;
    unsigned char *probe;
    unsigned char *wa;
    unsigned char *wb;
    unsigned int remain;
    unsigned int wordA;
    unsigned int wordB;

    while ((arg0 = arg0 + arg2, arg1 = arg1 - 1) != 0) {
        held = *(unsigned int *)(arg0 + arg3);
        probe = arg0;
        while ((probe = probe - arg2, *(unsigned int *)(probe + arg3) > held) != 0) {
            wa = probe;
            wb = probe + arg2;
            remain = arg2;
            for (; remain >= stkWord; (void)(wa = wa + stkWord, wb = wb + stkWord, remain = remain - stkWord)) {
                wordA = *(unsigned int *)wa;
                wordB = *(unsigned int *)wb;
                *(unsigned int *)wb = wordA;
                *(unsigned int *)wa = wordB;
            }
        }
    }
}

void _rx_rxRadixExchangeSort(void *arg0, unsigned int arg1, unsigned int arg2, unsigned int arg3, unsigned int arg4,
                             unsigned int arg5)
{
    unsigned int slot;
    unsigned int least;
    unsigned int leastAt;
    unsigned int cur;
    unsigned char *wa;
    unsigned char *wb;
    unsigned int remain;
    unsigned int wordA;
    unsigned int wordB;

    if (arg0 == 0) {
        return;
    }
    if (arg3 + stkWord > arg2) {
        return;
    }
    if (arg4 >= arg5) {
        return;
    }
    if (arg1 > stkShortRun) {
        _repartition(arg0, (unsigned char *)arg0 + (arg1 - 1) * arg2, arg2, arg3, 1 << _msbitpos(arg5));
    }
    if (arg1 <= 1) {
        return;
    }
    slot = stkShortRun - 1;
    if (slot > arg1 - 1) {
        slot = arg1 - 1;
    }
    least = *(unsigned int *)((unsigned char *)arg0 + slot * arg2 + arg3);
    leastAt = slot;
    slot = slot - 1;
    do {
        cur = *(unsigned int *)((unsigned char *)arg0 + slot * arg2 + arg3);
        if (cur < least) {
            least = cur;
            leastAt = slot;
        }
    } while (slot-- != 0);
    if (leastAt != 0) {
        wa = arg0;
        wb = (unsigned char *)arg0 + leastAt * arg2;
        remain = arg2;
        for (; remain >= stkWord; (void)(wa = wa + stkWord, wb = wb + stkWord, remain = remain - stkWord)) {
            wordA = *(unsigned int *)wa;
            wordB = *(unsigned int *)wb;
            *(unsigned int *)wb = wordA;
            *(unsigned int *)wa = wordB;
        }
    }
    _insertionsort(arg0, arg1, arg2, arg3);
}
