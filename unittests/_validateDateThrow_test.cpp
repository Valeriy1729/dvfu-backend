#include <userver/utest/utest.hpp>
#include "helpers/_validateDateThrow.hpp"

namespace helpers = service::helpers;


UTEST(validateDateThrow_test, Basic) {

	UEXPECT_NO_THROW( helpers::_validateDateThrow("2026-12-30", "Error ocurred") );
	UEXPECT_NO_THROW( helpers::_validateDateThrow("2000-01-1", "Error ocurred") );
	UEXPECT_NO_THROW( helpers::_validateDateThrow("2026-1-1", "Error ocurred") );

	UEXPECT_THROW_MSG(
		helpers::_validateDateThrow("not date string", "Error ocurred"),
		userver::server::handlers::ClientError,
		"Error ocurred: Could not parse date 'not date string'\n"
	);

	UEXPECT_THROW_MSG(
		helpers::_validateDateThrow("2026.01.01", "Error ocurred"),
		userver::server::handlers::ClientError,
		"Error ocurred: Could not parse date '2026.01.01'\n"
	);

	UEXPECT_THROW_MSG(
		helpers::_validateDateThrow("01/01/2026", "Error ocurred"),
		userver::server::handlers::ClientError,
		"Error ocurred: Could not parse date '01/01/2026'\n"
	);

	UEXPECT_THROW_MSG(
		helpers::_validateDateThrow("2026-12-32", "Error ocurred"),
		userver::server::handlers::ClientError,
		"Error ocurred: Could not parse date '2026-12-32'\n"
	);
}
