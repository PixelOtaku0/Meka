#include <memory.hpp>

namespace mk {

    void RefCounted::incRef() {
        refCnt++;
    }
    void RefCounted::decRef() {
        if (--refCnt == 0) {
            delete this;
        }
    }
    u32 RefCounted::getRefCnt() {
        return refCnt;
    }

} // mk