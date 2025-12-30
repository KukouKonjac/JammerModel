#pragma once

#include <type_traits>

// This header implements some helper types from <type_traits> that are not available in the
// current C++ standard version.
namespace ut
{
	//! C++14
	template<bool B, typename T = void>
	using enable_if_t = typename std::enable_if<B, T>::type;

	//! C++14
	template<class T>
	using make_unsigned_t = typename std::make_unsigned<T>::type;

	//! C++14
	template<class T>
	using remove_extent_t = typename std::remove_extent<T>::type;

	//! C++14
	template<class T>
	using decay_t = typename std::decay<T>::type;

	//! C++14
	template<class T>
	using remove_const_t = typename std::remove_const<T>::type;

	//! C++14
	template<class T>
	using remove_cv_t = typename std::remove_cv<T>::type;

	//! C++14
	template<class T>
	using underlying_type_t = typename std::underlying_type<T>::type;

	//! C++17
	template<class...>
	using void_t = void;
}