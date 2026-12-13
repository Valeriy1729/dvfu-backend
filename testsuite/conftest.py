import pytest
import psycopg2
from testsuite.databases.pgsql import discover

pytest_plugins = [
    'pytest_userver.plugins.core',
    'pytest_userver.plugins.postgresql'
]


@pytest.fixture(scope='session')
def pgsql_local(service_source_dir, pgsql_local_create):
    databases = discover.find_schemas(
        'cinema_service_db',
        [service_source_dir.joinpath('migrations')],
    )
    return pgsql_local_create([databases['cinema_service_db']])


@pytest.fixture(scope='session')
def pgsql_cleanup_exclude_tables():
    return frozenset({'public.seats'})


@pytest.fixture
async def create_customer(service_client):

    async def _factory(customer_name: str):
         # Creating Customer
         response = await service_client.post(
                 "/cinema-service/customers",
                 params={"name": customer_name})
         return response

    yield _factory  # test...


@pytest.fixture
async def top_customer_balance(service_client):

    async def _factory(customer_name: str, amount: int):
        # Topping balance
        response = await service_client.patch(
                "/cinema-service/balance",
                params={"name": customer_name, "amount": amount})
        return response

    return _factory


@pytest.fixture
async def reserve_seat(service_client):

    async def _factory(customer_name: str, row: int, column: int, date: str):
        # Reserving seat
        response = await service_client.post(
                "/cinema-service/reservations",
                params={"name": customer_name, "row": row, "column": column, "date": date})
        return response

    return _factory

