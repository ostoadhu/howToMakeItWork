#pragma once

#include "mouse.hpp"

#include <expected>
#include <string>

namespace app {

// Moves the mouse to (x, y) in its window (see Position) and left-clicks there.
std::expected<void, std::string> clickAt(Mouse& mouse, int x, int y);

// Types `text` into the focused element of the window, like a user on the keyboard.
std::expected<void, std::string> typeText(const std::string& windowId, const std::string& text);

// Presses one key (xdotool key name, e.g. "Return") in the window.
std::expected<void, std::string> pressKey(const std::string& windowId, const std::string& key);

} // namespace app
