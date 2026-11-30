#include "input.hpp"

#include "process.hpp"

namespace app {

std::expected<void, std::string> clickAt(Mouse& mouse, int x, int y)
{
    if (auto r = mouse.moveTo(x, y); !r) {
        return std::unexpected(r.error());
    }

    auto res = run({"xdotool", "click", "1"});
    if (!res) {
        return std::unexpected(res.error());
    }
    if (res->exitCode != 0) {
        return std::unexpected("xdotool click failed with exit code "
                               + std::to_string(res->exitCode));
    }
    return {};
}

std::expected<void, std::string> typeText(const std::string& windowId, const std::string& text)
{
    (void)run({"xdotool", "windowactivate", "--sync", windowId});

    // "--" so that text starting with '-' is not taken as an option.
    auto res = run({"xdotool", "type", "--clearmodifiers", "--delay", "60", "--", text});
    if (!res) {
        return std::unexpected(res.error());
    }
    if (res->exitCode != 0) {
        return std::unexpected("xdotool type failed with exit code "
                               + std::to_string(res->exitCode));
    }
    return {};
}

std::expected<void, std::string> pressKey(const std::string& windowId, const std::string& key)
{
    (void)run({"xdotool", "windowactivate", "--sync", windowId});

    auto res = run({"xdotool", "key", "--clearmodifiers", key});
    if (!res) {
        return std::unexpected(res.error());
    }
    if (res->exitCode != 0) {
        return std::unexpected("xdotool key " + key + " failed with exit code "
                               + std::to_string(res->exitCode));
    }
    return {};
}

} // namespace app
