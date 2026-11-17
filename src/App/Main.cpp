
#include <exception>

#include "Application.hpp"
#include "Log.hpp"

int main() {
    Log::Init();
    Log::SetLevel(Log::Level::Debug);

    try {
        Application app;
        app.Run();
    } catch (const std::exception& e) {
        LOG_FATAL("{}", e.what());
        return 1;
    }

    return 0;
}
