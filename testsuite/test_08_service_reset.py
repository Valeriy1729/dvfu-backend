async def test_service_reset_is_correct(
    service_client, create_customer, top_customer_balance, reserve_seat):

    # Creating Customer
    await create_customer("Customer")

    # Topping Customer's balance
    await top_customer_balance("Customer", 3000)

    # Reserving seat (row=0, column=0)
    await reserve_seat("Customer", 0, 0, "2026-01-01")

    # Reseting service
    response = await service_client.delete("/cinema-service/reset")
    assert response.status == 200

    # Getting all customers balances
    response = await service_client.get("/cinema-service/balances")
    assert response.json() == {"customers_balances": []}

    # Getting all reservations for Customer
    response = await service_client.get("/cinema-service/reservations",
        params={"name": "Customer", "date": "2026-01-01"})

    assert response.status == 400

