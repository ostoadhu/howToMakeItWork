rem#pragma once

#include <expected>
#include <string>

namespace app {

// Pixel position relative to the top-left corner of the X11 window, i.e. the
// same coordinate system as a screenshot taken with `import -window`.
struct Position {
    int x{};
    int y{};

    bool operator==(const Position&) const = default;
};

// Low-level mouse pointer of one browser window (xdotool). Business logic only
// says where the pointer should go; how it gets there stays in this class.
class Mouse {
public:
    explicit Mouse(std::string windowId);

    // Last position the pointer was moved to by moveTo(); (0, 0) before the first move.
    Position getPosition() const;

    // Moves the pointer to (x, y) in the window. The position is updated only on success.
    std::expected<void, std::string> moveTo(int x, int y);

private:
    std::string windowId_;
    Position currentPosition_{};
};

} // namespace app
