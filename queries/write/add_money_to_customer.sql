UPDATE bank_accounts SET money_amount = money_amount + $2
WHERE customer_id = (SELECT id FROM customers WHERE name = $1)
RETURNING money_amount;
