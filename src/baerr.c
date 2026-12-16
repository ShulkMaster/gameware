#include "gameware/baerr.h"
#include "gameware/badevice.h"
#include "gameware/version.h"

static RWbatkregUnk02 errorModule;

void *_rwErrorOpen(void *arg0, int arg1, int arg2)
{
    errorModule.unk00 = arg1;
    errorModule.unk04 += 1;
    ((RWbaerrUnk01 *)&RwEngineInstance[errorModule.unk00])->unk00 = 0;
    ((RWbaerrUnk01 *)&RwEngineInstance[errorModule.unk00])->unk04 = stkCleared;
    return arg0;
}

void *_rwErrorClose(void *arg0, int arg1, int arg2)
{
    errorModule.unk04 -= 1;
    return arg0;
}

RWbaerrUnk01 *RwErrorSet(RWbaerrUnk01 *arg0)
{
    if (((RWbaerrUnk01 *)&RwEngineInstance[errorModule.unk00])->unk00 == 0) {
        if (((RWbaerrUnk01 *)&RwEngineInstance[errorModule.unk00])->unk04 == stkCleared) {
            if (arg0->unk04 & stkHighBit) {
                ((RWbaerrUnk01 *)&RwEngineInstance[errorModule.unk00])->unk00 = 0;
            } else {
                ((RWbaerrUnk01 *)&RwEngineInstance[errorModule.unk00])->unk00 = arg0->unk00;
            }
            ((RWbaerrUnk01 *)&RwEngineInstance[errorModule.unk00])->unk04 = arg0->unk04;
        }
    }
    return arg0;
}

RWbaerrUnk01 *RwErrorGet(RWbaerrUnk01 *arg0)
{
    *arg0 = *(RWbaerrUnk01 *)&RwEngineInstance[errorModule.unk00];
    ((RWbaerrUnk01 *)&RwEngineInstance[errorModule.unk00])->unk00 = 0;
    ((RWbaerrUnk01 *)&RwEngineInstance[errorModule.unk00])->unk04 = stkCleared;
    return arg0;
}

unsigned int _rwerror(unsigned int arg0, ...)
{
#ifdef GW_PLATFORM_GCN
    RWbaerrUnk02 args;

    ((void)arg0, __builtin_va_info(&args));
#endif
#ifdef GW_PLATFORM_PS2
    char *args = (char *)__builtin_next_arg(arg0);

    if (__builtin_args_info(2) < 8) {
        args -= (8 - __builtin_args_info(2)) * 8;
    }
#endif
    return arg0;
}
