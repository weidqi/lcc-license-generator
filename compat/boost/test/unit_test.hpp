#pragma once

#include <gtest/gtest.h>

#include <algorithm>
#include <cstddef>
#include <cstdlib>
#include <cstring>
#include <fstream>
#include <iostream>
#include <iterator>
#include <sstream>
#include <stdexcept>
#include <string>
#include <vector>

#ifndef BOOST_TEST_MODULE
#define BOOST_TEST_MODULE BoostCompatModule
#endif

#define BOOST_AUTO_TEST_CASE(name) TEST(BoostCompatSuite, name)
#define BOOST_CHECK(expr) EXPECT_TRUE((expr))

#define BOOST_REQUIRE(expr)                  \
	do {                                      \
		if (!(expr)) {                          \
			throw std::runtime_error(#expr);     \
		}                                       \
	} while (false)

#define BOOST_ASSERT(expr) BOOST_REQUIRE(expr)

#define BOOST_CHECK_EQUAL(lhs, rhs) EXPECT_EQ((lhs), (rhs))

#define BOOST_REQUIRE_EQUAL(lhs, rhs)                        \
	do {                                                       \
		auto _l = (lhs);                                        \
		auto _r = (rhs);                                        \
		if (!(_l == _r)) {                                      \
			std::ostringstream _oss;                              \
			_oss << #lhs << " != " << #rhs << " (" << _l       \
				 << " vs " << _r << ")";                          \
			throw std::runtime_error(_oss.str());                 \
		}                                                        \
	} while (false)

#define BOOST_CHECK_GT(lhs, rhs) EXPECT_GT((lhs), (rhs))

#define BOOST_REQUIRE_GE(lhs, rhs)                           \
	do {                                                       \
		auto _l = (lhs);                                        \
		auto _r = (rhs);                                        \
		if (!(_l >= _r)) {                                      \
			std::ostringstream _oss;                              \
			_oss << #lhs << " < " << #rhs << " (" << _l        \
				 << " vs " << _r << ")";                          \
			throw std::runtime_error(_oss.str());                 \
		}                                                        \
	} while (false)

#define BOOST_CHECK_MESSAGE(expr, msg)      \
	do {                                      \
		if (!(expr)) {                          \
			ADD_FAILURE() << msg;                \
		}                                       \
	} while (false)

#define BOOST_REQUIRE_MESSAGE(expr, msg)      \
	do {                                        \
		if (!(expr)) {                            \
			std::ostringstream _oss;                \
			_oss << msg;                            \
			throw std::runtime_error(_oss.str());  \
		}                                         \
	} while (false)

#define BOOST_WARN_MESSAGE(expr, msg)       \
	do {                                      \
		if (!(expr)) {                          \
			std::cerr << "Warning: " << msg      \
					  << std::endl;                  \
		}                                       \
	} while (false)

#define BOOST_FAIL(msg)                      \
	do {                                       \
		std::ostringstream _oss;                 \
		_oss << msg;                             \
		throw std::runtime_error(_oss.str());    \
	} while (false)

#define BOOST_ERROR(msg) ADD_FAILURE() << msg

#define BOOST_TEST_MESSAGE(msg) std::cout << msg << std::endl
#define BOOST_TEST_CHECKPOINT(msg) std::cout << msg << std::endl
#define BOOST_CHECKPOINT(msg) std::cout << msg << std::endl

#define BOOST_TEST_GLOBAL_FIXTURE(Fixture)                                     \
	class Fixture##_BoostCompatEnv : public ::testing::Environment {            \
	public:                                                                      \
		void SetUp() override { fixture_.setup(); }                               \
		void TearDown() override { fixture_.teardown(); }                         \
	private:                                                                     \
		Fixture fixture_;                                                         \
	};                                                                            \
	static ::testing::Environment* const g_fixture_instance_##Fixture =          \
		::testing::AddGlobalTestEnvironment(new Fixture##_BoostCompatEnv())
