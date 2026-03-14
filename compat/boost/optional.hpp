#pragma once

#include <optional>
#include <utility>

namespace boost {

template <typename T>
class optional {
public:
	optional() = default;
	optional(std::nullopt_t) noexcept : value_(std::nullopt) {}
	optional(const T& value) : value_(value) {}
	optional(T&& value) : value_(std::move(value)) {}

	optional& operator=(std::nullopt_t) noexcept {
		value_.reset();
		return *this;
	}
	optional& operator=(const T& value) {
		value_ = value;
		return *this;
	}
	optional& operator=(T&& value) {
		value_ = std::move(value);
		return *this;
	}

	bool has_value() const noexcept { return value_.has_value(); }
	bool is_initialized() const noexcept { return value_.has_value(); }
	explicit operator bool() const noexcept { return value_.has_value(); }

	T& value() { return value_.value(); }
	const T& value() const { return value_.value(); }

	T& get() { return value_.value(); }
	const T& get() const { return value_.value(); }

	T& operator*() { return value_.value(); }
	const T& operator*() const { return value_.value(); }
	T* operator->() { return &value_.value(); }
	const T* operator->() const { return &value_.value(); }

	void reset() noexcept { value_.reset(); }

private:
	std::optional<T> value_;
};

template <typename T>
optional<T> make_optional(T value) {
	return optional<T>(std::move(value));
}

}  // namespace boost
