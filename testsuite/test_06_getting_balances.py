async def test_getting_customer_reservations_is_successful(
    service_client, create_customer, top_customer_balance):

    # Creating Customer1
    await create_customer("Customer1")

    # Topping Customer1's balance
    await top_customer_balance("Customer1", 5000)

    # Creating Customer2
    await create_customer("Customer2")

    # Topping Customer2's balance
    await top_customer_balance("Customer2", 3000)

    # Getting customers balances
    response = await service_client.get("/cinema-service/balances")
    expected_json = {
        "customers_balances":[
            {"customer_name":"Customer1","balance":5000},
            {"customer_name":"Customer2","balance":3000}
        ]
    }
    assert response.status == 200
    assert response.json() == expected_json

