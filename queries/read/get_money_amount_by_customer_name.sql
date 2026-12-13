SELECT money_amount FROM customers c
JOIN bank_accounts b ON c.id = b.customer_id
WHERE c.name = $1;
