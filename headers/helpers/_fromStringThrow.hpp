#ifndef FROM_STRING_THROW_H
#define FROM_STRING_THROW_H

#include <fmt/format.h>
#include <userver/utils/from_string.hpp>
#include "helpers/_throwBadRequestError.hpp"

namespace service::helpers {


template <typename T>
concept Integral = std::is_integral_v<T>;

template <Integral T>
inline T _fromStringThrow(const std::string& valueStr,
	const std::string& errorPrefix)
{
	try {
		return userver::utils::FromString<T>(valueStr);	

	} catch(const userver::utils::FromStringException&) {
		_throwBadRequestError(
			fmt::format("Could not convert value '{}' to integral\n", valueStr),
			errorPrefix
		);		
	}

	return T();
}


}  // service::helpers

#endif  // FROM_STRING_THROW_H 
