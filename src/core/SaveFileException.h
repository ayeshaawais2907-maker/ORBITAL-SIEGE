// SaveFileException.h - thrown when a save/settings file is corrupt or cannot be written.
#pragma once
#include <stdexcept>
#include <string>

class SaveFileException : public std::runtime_error {
public:
    explicit SaveFileException(const std::string& msg) : std::runtime_error(msg) {}
};
