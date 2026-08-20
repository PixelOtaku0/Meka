#include <event.hpp>

namespace mk {

    bool Event::isHandled() const {
        return handled;
    }
    EventType Event::getType() const {
        return type;
    }
    bool Event::isInCategory(EventCategory c) const {
        return ((u8)category & (u8)c);
    }

} // mk