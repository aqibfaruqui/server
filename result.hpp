#pragma once
#include <variant>
#include <system_error>

template <typename T>
class Result {
    std::variant<T, std::error_code> data;

public:
    /* Constructors */
    Result(T val) : data(std::move(val)) {}
    Result(std::error_code ec) : data(ec) {}
    Result(int err_val, const std::error_category& cat) 
        : data(std::error_code(err_val, cat)) {}

    /* Observers */
    [[nodiscard]] bool has_value() const { return std::holds_alternative<T>(data); }
    [[nodiscard]] const T& value() const { return std::get<T>(data); }
    [[nodiscard]] T& value() { return std::get<T>(data); }
    [[nodiscard]] std::error_code error() const { return std::get<std::error_code>(data); }

    explicit operator bool() const { return has_value(); }
};