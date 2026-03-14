#pragma once

#include <sstream>

namespace boost {
namespace test_tools {

class output_test_stream : public std::stringstream {
public:
	output_test_stream() = default;
	~output_test_stream() = default;
};

}  // namespace test_tools
}  // namespace boost
