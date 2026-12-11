#ifndef PROCESS_REQUEST_IN_DATABASE_H
#define PROCESS_REQUEST_IN_DATABASE_H

#include <userver/server/http/http_request.hpp>
#include "helpers/_throwBadRequestError.hpp"
#include "aliases.hpp"

namespace service::helpers {


template <typename Lambda, typename T>
concept _ReturningLambda = requires(Lambda lambda) {
	{ lambda() } -> std::convertible_to<T>;
};


template <typename T, _ReturningLambda<T> Lambda>
inline T _processOperationInDatabase(
	const userver::server::http::HttpRequest& request,
	const std::string& errorPrefix, Lambda databaseComponentOperation)
{ 
	request.GetHttpResponse().SetContentType(
		userver::http::content_type::kTextPlain );

	try {
		return std::invoke(databaseComponentOperation);
	} catch(const postgres::Error& ex) {
		//helpers::_throwBadRequestError("Could not process request", errorPrefix);
		helpers::_throwBadRequestError(std::string("Could not process request") + ex.what(), errorPrefix);
	}

	return T();  // void() is valid
}


}  // service::helpers

#endif  // PROCESS_REQUEST_IN_DATABASE_H
