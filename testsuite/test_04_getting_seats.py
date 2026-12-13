async def test_getting_avaliable_seats_is_successful(service_client):
    # Getting avaliable seats
    response = await service_client.get("/cinema-service/seats", params={"date": "2026-01-01"})
    expected_json = {
      "date":"2026-01-01",
      "avaliable_seats":
      [{"row":0,"column":0,"cost":1000},
       {"row":0,"column":1,"cost":1000},{"row":0,"column":2,"cost":1000},
       {"row":1,"column":0,"cost":1000},{"row":1,"column":1,"cost":1500},
       {"row":1,"column":2,"cost":1000},{"row":2,"column":0,"cost":1000},
       {"row":2,"column":1,"cost":1000},{"row":2,"column":2,"cost":1000}]
    }
    assert response.status == 200
    assert response.json() == expected_json


async def test_only_avaliable_seats_are_taken(
        service_client, create_customer, top_customer_balance, reserve_seat):

    # Creating Customer
    await create_customer("Customer")

    # Topping Customer's balance
    await top_customer_balance("Customer", 5000)

    # Reserving seat (row=0, column=0)
    await reserve_seat("Customer", 0, 0, "2026-01-01")

    # Getting avaliable seats
    # [[0,0],1000] was just reserved
    response = await service_client.get("/cinema-service/seats", params={"date": "2026-01-01"})
    expected_json = {
      "date":"2026-01-01",
      "avaliable_seats":
      [{"row":0,"column":1,"cost":1000},{"row":0,"column":2,"cost":1000},
       {"row":1,"column":0,"cost":1000},{"row":1,"column":1,"cost":1500},
       {"row":1,"column":2,"cost":1000},{"row":2,"column":0,"cost":1000},
       {"row":2,"column":1,"cost":1000},{"row":2,"column":2,"cost":1000}]
    }
    assert response.status == 200
    assert response.json() == expected_json


async def test_getting_seats_with_huge_date(service_client, create_customer):
    # Creating Customer
    await create_customer("Customer")

    # Getting avaliable seats with huge date
    response = await service_client.get("/cinema-service/seats", params={"date": "a" * 10_000})
    assert response.status == 414
