SELECT c.name, b.money_amount FROM customers c JOIN bank_accounts b ON b.customer_id = c.id;
