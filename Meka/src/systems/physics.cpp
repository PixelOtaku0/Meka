#include <systems/physics.hpp>

static void TraceImpl(const char* fmt, ...) {

	// Format the message
	va_list list;
	va_start(list, fmt);
	char buffer[1024];
	vsnprintf(buffer, sizeof(buffer), fmt, list);
	va_end(list);

	// Print to the console
	mk::println("{}", buffer);
}

#ifdef JPH_ENABLE_ASSERTS

static bool AssertFailedImpl(const char *expr, const char *msg, const char *file, uint line) {
	// Print to the console
	mk::println("{}:{}: ({}) {}", file, line, expr, (msg != nullptr ? msg : ""));

	// Breakpoint
	return true;
};

#endif // JPH_ENABLE_ASSERTS


namespace mk {

	// Initialize the global renderer instance.
	PhysicsManager* PhysicsManager::m_instance = nullptr;

	PhysicsManager::PhysicsManager() {}

	void PhysicsManager::Init() {
		if (m_instance == nullptr) {
			m_instance = new PhysicsManager();

            // Initialize Jolt
            RegisterDefaultAllocator();
            Trace = TraceImpl;
            JPH_IF_ENABLE_ASSERTS(AssertFailed = AssertFailedImpl;)

            Factory::sInstance = new Factory();
            RegisterTypes();
		}
	}

	void PhysicsManager::Shutdown() {
		if (m_instance != nullptr) {

            // Uninitialize Jolt
            UnregisterTypes();
            delete Factory::sInstance;
            Factory::sInstance = nullptr;

			delete m_instance;
			m_instance = nullptr;
		}
	}

} // mk