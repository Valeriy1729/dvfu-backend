#ifndef THROW_ARGUMENT_ERROR_H
#define THROW_ARGUMENT_ERROR_H

#include "helpers/_throwBadRequestError.hpp"

namespace service::helpers {
		

inline void _throwArgumentError(
	const std::string& argName, const std::string& errorPrefix)
{
	_throwBadRequestError(
		fmt::format("Parametr '{}' did not specified", argName),
		errorPrefix
	);
}


}  // service::helpers

#endif  // THROW_ARGUMENT_ERROR_H
