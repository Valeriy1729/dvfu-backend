#ifndef VALIDATE_DATE_THROW_H
#define VALIDATE_DATE_THROW_H

#include <fmt/format.h>
#include <userver/utils/datetime/date.hpp>
#include "helpers/_throwBadRequestError.hpp"

namespace service::helpers {


inline void _validateDateThrow(const std::string& date,
	const std::string& errorPrefix)
{
	try {
		std::ignore = userver::utils::datetime::DateFromRFC3339String(date);	
	} catch(const userver::utils::datetime::DateParseError&) {
		_throwBadRequestError(
			fmt::format("Could not parse date '{}'", date), errorPrefix);		
	}
}


}  // service::helpers

#endif  // VALIDATE_DATE_THROW_H
