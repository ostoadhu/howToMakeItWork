#include "mouse.hpp"

#include "process.hpp"

#include <utility>

namespace app {

Mouse::Mouse(std::string windowId)
    : windowId_(std::move(windowId))
{
}

Position Mouse::getPosition() const
{
    return currentPosition_;
}

std::expected<void, std::string> Mouse::moveTo(int x, int y)
{
    if (windowId_.empty()) {
        return std::unexpected("mouse has no window id");
    }
    if (x < 0 || y < 0) {
        return std::unexpected("position " + std::to_string(x) + ',' + std::to_string(y)
                               + " is outside the window");
    }

    // Bring the window to the front so the pointer lands on it, not on a window above it.
    (void)run({"xdotool", "windowactivate", "--sync", windowId_});

    auto res = run({"xdotool", "mousemove", "--window", windowId_, std::to_string(x),
                    std::to_string(y)});
    if (!res) {
        return std::unexpected(res.error());
    }
    if (res->exitCode != 0) {
        return std::unexpected("xdotool mousemove failed with exit code "
                               + std::to_string(res->exitCode));
    }
    currentPosition_ = {x, y};
    return {};
}

} // namespace app
