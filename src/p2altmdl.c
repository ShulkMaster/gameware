#include "gameware/p2altmdl.h"
#include "gameware/p2heap.h"

RWp2altmdlUnk03 _rxExecCtxGlobal;

void _rxPacketDestroy(RWp2altmdlUnk02 *arg0)
{
    unsigned int more;
    RWp2coreUnk01 *owner = arg0->unk04;
    unsigned int count;
    RWp2altmdlUnk01 *slot;

    owner->unk10 = 1;
    count = arg0->unk02;
    slot = arg0->unk14;
    for (;;) {
        if (slot->unk14 != (void *)0) {
            if (slot->unk04 != 0) {
                if ((slot->unk00.bits & 2) == 0) {
                    RxHeapFree(_rxHeapGlobal, slot->unk04);
                }
            }
            slot->unk00.word = 0;
            slot->unk04 = 0;
            slot->unk0C = 0;
            slot->unk10 = 0;
            slot->unk14 = 0;
        }
        slot = slot + 1;
        more = --count;
        if (more == 0) {
            break;
        }
    }
    arg0->unk00 = 0;
}
