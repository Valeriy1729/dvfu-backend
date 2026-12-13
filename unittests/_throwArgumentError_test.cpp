#include <userver/utest/utest.hpp>
#include "helpers/_throwArgumentError.hpp"

namespace helpers = service::helpers;


UTEST(throwArgumentError_test, Basic) {
	UEXPECT_THROW_MSG(
		helpers::_throwArgumentError("name", "Error ocurred"),
		userver::server::handlers::ClientError,
		"Error ocurred: Parametr 'name' did not specified\n"
	);
}

