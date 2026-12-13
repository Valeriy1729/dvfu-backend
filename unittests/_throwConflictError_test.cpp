#include <userver/utest/utest.hpp>
#include "helpers/_throwConflictError.hpp"

namespace helpers = service::helpers;


UTEST(throwConflictError_test, Basic) {
	UEXPECT_THROW_MSG(
		helpers::_throwConflictError("Insufficient funds", "Error when reserving seat"),
		userver::server::handlers::ConflictError,
		"Error when reserving seat: Insufficient funds\n"
	);
}
