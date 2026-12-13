INSERT INTO bank_accounts (customer_id, money_amount) VALUES ($1, 0) RETURNING id;
