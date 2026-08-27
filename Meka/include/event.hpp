#pragma once

#include "core.hpp"

namespace mk {

    class EventDispatcher;

	// The specific type of event
    enum class EventType : u8 {
        None = 0,
        WindowClose, WindowResize, AppTerminate,
        KeyPressed, KeyReleased, KeyTyped,
        MouseButtonPressed, MouseButtonReleased,
        MouseMoved, MouseScrolled
	};

    // The general type of event
    enum EventCategory : u8 {
        EventCategoryNone            = 0,
        EventCategoryApplication     = 1 << 1,
        EventCategoryInput           = 1 << 2,
        EventCategoryKeyBoard        = 1 << 3,
        EventCategoryMouse           = 1 << 4,
        EventCategoryMouseButton     = 1 << 5,
    };

#define EVENT_CLASS_TYPE(type) static EventType getType() { return EventType::type; }
#define EVENT_CLASS_CATEGORY(category) static u8 getCategory() { return category; }

    // Events
    struct WindowCloseEvent {
        EVENT_CLASS_TYPE(WindowClose);
        EVENT_CLASS_CATEGORY(EventCategoryApplication);
    };
    struct WindowResizeEvent {
        u32 width;
        u32 height;
        EVENT_CLASS_TYPE(WindowResize);
        EVENT_CLASS_CATEGORY(EventCategoryApplication);
    };
    struct AppTerminateEvent {
        EVENT_CLASS_TYPE(AppTerminate);
        EVENT_CLASS_CATEGORY(EventCategoryApplication);
    };
    struct KeyPressedEvent {
        i32 key;
        bool repeat;
        EVENT_CLASS_TYPE(KeyPressed);
        EVENT_CLASS_CATEGORY(EventCategoryInput | EventCategoryKeyBoard);
    };
    struct KeyReleasedEvent {
        i32 key;
        EVENT_CLASS_TYPE(KeyReleased);
        EVENT_CLASS_CATEGORY(EventCategoryInput | EventCategoryKeyBoard);
    };
    struct KeyTypedEvent {
        i32 key;
        EVENT_CLASS_TYPE(KeyTyped);
        EVENT_CLASS_CATEGORY(EventCategoryInput | EventCategoryKeyBoard);
    };
    struct MouseButtonPressedEvent {
        i32 button;
        EVENT_CLASS_TYPE(MouseButtonPressed);
        EVENT_CLASS_CATEGORY(EventCategoryInput | EventCategoryMouseButton | EventCategoryMouse);
    };
    struct MouseButtonReleasedEvent {
        i32 button;
        EVENT_CLASS_TYPE(MouseButtonReleased);
        EVENT_CLASS_CATEGORY(EventCategoryInput | EventCategoryMouseButton | EventCategoryMouse);
    };
    struct MouseMovedEvent {
        i32 x;
        i32 y;
        EVENT_CLASS_TYPE(MouseMoved);
        EVENT_CLASS_CATEGORY(EventCategoryInput | EventCategoryMouse);
    };
    struct MouseScrolledEvent {
        i32 x;
        i32 y;
        EVENT_CLASS_TYPE(MouseScrolled);
        EVENT_CLASS_CATEGORY(EventCategoryInput | EventCategoryMouse);
    };

    class Event {
        friend class Window;
        friend class EventDispatcher;

    public:
        Event() = default;

        template<typename T, typename... Args>
        static Event create(Args&&... args) {
            Event e = {};
            e.handled = false;
            e.type = T::getType();
            e.category = (EventCategory)T::getCategory();
            e.data.emplace<T>(std::forward<Args>(args)...);
            return e;
        };

        inline bool isHandled() const { return handled; }
        inline EventType getType() const { return type; }
        inline bool isInCategory(EventCategory c) const { return ((u8)category & (u8)c); }

    private:

        // event information
        bool handled = true;
        EventType type = EventType::None;
        EventCategory category = EventCategoryNone;
        std::variant<
            std::monostate, WindowCloseEvent, WindowResizeEvent,
            AppTerminateEvent, KeyPressedEvent, KeyReleasedEvent,
            KeyTypedEvent, MouseButtonPressedEvent, MouseButtonReleasedEvent,
            MouseMovedEvent, MouseScrolledEvent
        > data;
    };


    class EventDispatcher {
    public:
        EventDispatcher(Event& e) : event(e) {}

        template<typename T, typename F>
        void dispatch(F&& fn) {
            
            // check whether or not the event has already been dispatched
            if (event.handled) return;

            // dispatch
            if (auto* e = std::get_if<T>(&event.data)) {
                if (fn(*e)) {
                    event.handled = true;
                }
            }
        }

    private:
        Event& event;
    };

} // mk