#pragma once

#include <atomic>
#include <utility>

#include <core.hpp>
#include <utils.hpp>

namespace mk {

    // The base class for all ref counted types
    class RefCounted {
    public:
        RefCounted() = default;

        void incRef();                          // increment the ref count
        void decRef();                          // decrement the ref count, if it hits 0 delete the object
        u32 getRefCnt();                        // return the ref count

    protected:
        virtual ~RefCounted() = default;

    private:
        std::atomic<u32> refCnt = { 0 };		// The number of places that reference this particular `RefCounted` object. This is atomic because ... multi-threading :|
    };
    

    // A tmplated class that handles the ref count of a `RefCounted` object
    template<typename T>
    class _Ref {
    public:

        // default constructor
        _Ref() : m_ptr(nullptr) {}

        // constructor
        _Ref(T* ptr) {
            MK_ASSERT((std::is_base_of_v<RefCounted, T>), "Memory", "Failed to create 'Ref', the object does not inherit from 'RefCounted'");
            m_ptr = (RefCounted*)ptr;
            inc();
        }

        // destructor
        ~_Ref() {
            dec();
        }

        // move constructor
        _Ref(_Ref&& other) noexcept {
            m_ptr = std::exchange(other.m_ptr, nullptr);
        }

        // move assign operator
        _Ref& operator=(const _Ref&& other) {
            if (this != &other) {
                dec();
                m_ptr = std::exchange(other.m_ptr, nullptr);
                inc();
            }
            return *this;
        }
        _Ref& operator=(_Ref&& other) noexcept {
            if (this != &other) {
                dec();
                m_ptr = std::exchange(other.m_ptr, nullptr);
                inc();
            }
            return *this;
        }

        template<typename ...Args>
        static _Ref create(Args&&...args) {
            _Ref<T> ref = _Ref<T>( new T(std::forward<Args>(args)...) );
            return ref;
        }

        u32 getRefCnt() {
            if (m_ptr) {
                return m_ptr->getRefCnt();
            }
            return 0;
        }

        T* operator->() const { return (T*)(m_ptr); }
        T& operator&() const { return *(T*)(m_ptr); }
        bool operator==(const _Ref& other) const { return m_ptr == other.m_ptr; }
        bool operator!=(const _Ref& other) const { return m_ptr != other.m_ptr; }

    private:
        RefCounted* m_ptr = nullptr;

        void inc() {
            if (m_ptr) m_ptr->incRef();
        }
        void dec() {
            if (m_ptr) m_ptr->decRef();
        }
    };

} // mk
