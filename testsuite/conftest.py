import pytest

# Adding a plugin from userver/testsuite/pytests_plugins/

pytest_plugins = ['pytest_userver.plugins.core']


@pytest.fixture(scope='session')
def pgsql_local(service_source_dir, pgsql_local_create):
    databases = discover.find_schemas(
        'cinema_service_db',
        [service_source_dir.joinpath('schemas/postgresql')],
    )
    return pgsql_local_create(list(databases.values()))

