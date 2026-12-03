#include "../../src/platform/startup_qa_tick_cap.h"
#include <cassert>
#include <initializer_list>

// Reproduce the cap/Pending/Present handshake without a device or game logic.
// Capture selection is deliberately outside the end-of-display policy.
static void run_mode(unsigned capture_mode, bool publish_terminal)
{
    QATickCap end;
    unsigned updates=0,presents=0,captures=0;
    uint64_t prepared=0;
    bool pending=false;
    for (;;) {
        if (pending) {
            ++presents;
            pending=false;
            auto action=end.after_present(updates,true,prepared,presents);
            assert(action!=QATickCap::invalid);
            if (action==QATickCap::complete) break;
        }
        ++updates;
        assert(updates<=5); // No sixth raw input or host update is consumed.
        if (updates<5||publish_terminal) {
            prepared=updates;
            pending=true;
            if (capture_mode&&updates==2) ++captures; // All captures end early.
        }
        auto action=end.after_update(updates,5,pending,true,prepared,presents);
        assert(action!=QATickCap::invalid);
        if (action==QATickCap::complete) break;
    }
    assert(updates==5);
    assert(presents==(publish_terminal?5u:4u));
    assert(captures==(capture_mode?1u:0u));
    assert(!pending&&!end.waiting);
}

int main()
{
    for (unsigned mode : {0u,1u,2u}) { // no capture / continuous early / sparse early
        run_mode(mode,true);
        run_mode(mode,false); // No publication: do not create a terminal frame.
    }
    assert(QATickCap::exit_code(false,0,1)==3); // No capture requested.
    assert(QATickCap::exit_code(true,4,4)==3);
    assert(QATickCap::exit_code(true,3,4)==5); // No missing continuous/sparse capture is certified.
    QATickCap unrestricted;
    assert(unrestricted.after_update(10,0,true,true,1,3)==QATickCap::running);
    assert(unrestricted.after_update(4,5,true,true,1,3)==QATickCap::running);

    for (unsigned invalid=0;invalid<5;++invalid) {
        QATickCap end;
        assert(end.after_update(5,5,true,true,42,7)==QATickCap::drain);
        const uint64_t tick=invalid==0?6:5;
        const bool scene=invalid!=1;
        const uint64_t serial=invalid==2?43:42;
        const uint64_t count=invalid==3?7:invalid==4?9:8;
        assert(end.after_present(tick,scene,serial,count)==QATickCap::invalid);
    }
    QATickCap mc;
    assert(mc.after_update(5,5,true,false,3,2)==QATickCap::drain);
    assert(mc.after_present(5,false,3,3)==QATickCap::complete);
    QATickCap idle;
    assert(idle.after_update(5,5,false,true,4,4)==QATickCap::complete);
    assert(idle.after_present(5,true,4,4)==QATickCap::running);
    QATickCap over;
    assert(over.after_update(6,5,false,true,4,4)==QATickCap::invalid);
}
