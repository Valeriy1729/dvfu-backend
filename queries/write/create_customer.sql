INSERT INTO customers (name, has_discount) VALUES ($1, $2) RETURNING id;
