#pragma once

#include <algorithm>
#include <cctype>
#include <string>
#include <vector>

namespace boost {
namespace algorithm {

struct is_any_of_predicate {
	explicit is_any_of_predicate(std::string chars) : chars_(std::move(chars)) {}
	bool operator()(char c) const { return chars_.find(c) != std::string::npos; }

private:
	std::string chars_;
};

inline is_any_of_predicate is_any_of(const std::string& chars) {
	return is_any_of_predicate(chars);
}

inline std::string trim_copy(const std::string& in) {
	auto begin = in.begin();
	auto end = in.end();
	while (begin != end && std::isspace(static_cast<unsigned char>(*begin))) {
		++begin;
	}
	while (begin != end && std::isspace(static_cast<unsigned char>(*(end - 1)))) {
		--end;
	}
	return std::string(begin, end);
}

inline std::string to_upper_copy(const std::string& in) {
	std::string out = in;
	std::transform(out.begin(), out.end(), out.begin(), [](unsigned char c) { return static_cast<char>(std::toupper(c)); });
	return out;
}

inline bool starts_with(const std::string& text, const std::string& prefix) {
	return text.size() >= prefix.size() && text.compare(0, prefix.size(), prefix) == 0;
}

inline bool ends_with(const std::string& text, const std::string& suffix) {
	return text.size() >= suffix.size() &&
			   text.compare(text.size() - suffix.size(), suffix.size(), suffix) == 0;
}

inline void replace_all(std::string& input, const std::string& from, const std::string& to) {
	if (from.empty()) {
		return;
	}
	std::size_t start = 0;
	while ((start = input.find(from, start)) != std::string::npos) {
		input.replace(start, from.size(), to);
		start += to.size();
	}
}

template <typename Sequence, typename Predicate>
void split(Sequence& out, const std::string& in, Predicate pred) {
	out.clear();
	std::string current;
	for (char c : in) {
		if (pred(c)) {
			out.push_back(current);
			current.clear();
		} else {
			current.push_back(c);
		}
	}
	out.push_back(current);
}

}  // namespace algorithm

inline algorithm::is_any_of_predicate is_any_of(const std::string& chars) {
	return algorithm::is_any_of(chars);
}
inline std::string trim_copy(const std::string& in) {
	return algorithm::trim_copy(in);
}
inline std::string to_upper_copy(const std::string& in) {
	return algorithm::to_upper_copy(in);
}
inline bool starts_with(const std::string& text, const std::string& prefix) {
	return algorithm::starts_with(text, prefix);
}
inline bool ends_with(const std::string& text, const std::string& suffix) {
	return algorithm::ends_with(text, suffix);
}

}  // namespace boost
