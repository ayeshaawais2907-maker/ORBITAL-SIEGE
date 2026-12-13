// ResourceLoadException.h - thrown when a required asset cannot be loaded.
#pragma once
#include <stdexcept>
#include <string>

class ResourceLoadException : public std::runtime_error {
public:
    explicit ResourceLoadException(const std::string& msg) : std::runtime_error(msg) {}
};
