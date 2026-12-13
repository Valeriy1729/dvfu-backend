#ifndef THROW_NO_SUCH_CUSTOMER_H
#define THROW_NO_SUCH_CUSTOMER_H

#include <fmt/format.h>
#include "helpers/_throwBadRequestError.hpp"

namespace service::helpers {


inline void _throwNoSuchCustomer(const std::string& customerName,
	const std::string& errorPrefix)
{
	_throwBadRequestError(
		fmt::format("No such customer with name '{}'", customerName),
		errorPrefix
	);		
}


}  // service::helpers

#endif  // THROW_NO_SUCH_CUSTOMER_H 
