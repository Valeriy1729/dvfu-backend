#include <userver/utest/utest.hpp>
#include "helpers/_throwBadRequestError.hpp"

namespace helpers = service::helpers;


UTEST(throwBadRequestError_test, Basic) {
	UEXPECT_THROW_MSG(
		helpers::_throwBadRequestError("Could not process request", "Error when deleting"),
		userver::server::handlers::ClientError,
		"Error when deleting: Could not process request\n"
	);
}
