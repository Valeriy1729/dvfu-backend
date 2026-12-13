#ifndef THROW_CUSTOMER_ALREADY_EXISTS_H
#define THROW_CUSTOMER_ALREADY_EXISTS_H

#include <fmt/format.h>
#include "helpers/_throwConflictError.hpp"

namespace service::helpers {


inline void _throwCustomerAlreadyExists(const std::string& customerName,
	const std::string& errorPrefix)
{
	_throwConflictError(
		fmt::format("Customer with name '{}' already exists", customerName),
		errorPrefix
	);		
}


}  // service::helpers

#endif  // THROW_CUSTOMER_ALREADY_EXISTS _H
