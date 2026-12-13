async def test_getting_customer_reservations_is_successful(
    service_client, create_customer, top_customer_balance, reserve_seat):

    # Creating Customer
    await create_customer("Customer")

    # Topping Customer's balance
    await top_customer_balance("Customer", 5000)

    # Reserving seat (row=0, column=0)
    await reserve_seat("Customer", 0, 0, "2026-01-01")

    # Reserving seat (row=0, column=1)
    await reserve_seat("Customer", 0, 1, "2026-01-01")

    # Getting reservations for Customer
    response = await service_client.get("/cinema-service/reservations", params={"name": "Customer"})
    expected_json = {
        "name":"Customer", "reservations": [
            {"date":"2026-01-01","row":0,"column":0},
            {"date":"2026-01-01","row":0,"column":1}
        ]
    }

    assert response.status == 200
    assert response.json() == expected_json


async def test_user_cannot_get_reservations_without_name(
    service_client, create_customer, top_customer_balance, reserve_seat):

    # Getting reservations witout name
    response = await service_client.get("/cinema-service/reservations", params={})
    assert response.status == 400


