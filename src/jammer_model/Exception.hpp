#pragma once

#include <exception>
#include <string>

//! A base class for exceptions.
class UtException : public std::exception
{
    public:
    UtException(const std::string& aWhat) noexcept
        : std::exception(),
        mWhat(aWhat)
    { }
    ~UtException() override = default;

    const char* what() const noexcept override { return mWhat.c_str(); }

    private:
    std::string  mWhat;
};