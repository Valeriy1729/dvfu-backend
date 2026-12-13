#ifndef PROCESS_REQUEST_IN_DATABASE_H
#define PROCESS_REQUEST_IN_DATABASE_H

#include <userver/server/http/http_request.hpp>
#include <userver/server/handlers/exceptions.hpp>
#include "aliases.hpp"

namespace service::helpers {


template <typename Lambda, typename T>
concept _ReturningLambda = requires(Lambda lambda) {
	{ lambda() } -> std::convertible_to<T>;
};


template <typename T, _ReturningLambda<T> Lambda>
inline T _processOperationInDatabase(
	const std::string& errorPrefix, Lambda databaseComponentOperation)
{ 
	try {
		return std::invoke(databaseComponentOperation);
	} catch(const postgres::Error& ex) {
		throw userver::server::handlers::ClientError(
			userver::server::handlers::ExternalBody(
				fmt::format("{}: Could not process request\n", errorPrefix)
			), userver::server::handlers::InternalMessage(
				fmt::format("{}: Could not process request: PG_ERROR: {}\n",
					errorPrefix, ex.what())
			)
		);	
	}

	return T();  // void() is valid
}


}  // service::helpers

#endif  // PROCESS_REQUEST_IN_DATABASE_H
