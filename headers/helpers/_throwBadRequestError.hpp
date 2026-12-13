#ifndef THROW_BAD_REQUEST_ERROR_H
#define THROW_BAD_REQUEST_ERROR_H

#include <fmt/format.h>
#include <userver/server/handlers/exceptions.hpp>

namespace service::helpers {
		

inline void _throwBadRequestError(
	const std::string& message, const std::string& errorPrefix)
{
	throw userver::server::handlers::ClientError(
		userver::server::handlers::ExternalBody(
			fmt::format("{}: {}\n", errorPrefix, message)
		), userver::server::handlers::InternalMessage(
			fmt::format("{}: {}\n", errorPrefix, message)
		)
	);	
}


}  // service::helpers

#endif  // THROW_BAD_REQUEST_ERROR_H
