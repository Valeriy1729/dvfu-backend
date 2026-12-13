# Cinema Booking Service

Сервис бронирования мест в кинотеатре на C++ (userver framework) с PostgreSQL. Позволяет создавать клиентов, управлять балансом, бронировать места и просматривать доступные места/резервации.

## Стек

- **C++23**, [userver](https://userver.tech/) (framework: HTTP, PostgreSQL, тесты)
- **PostgreSQL 16**, миграции через `pgmigrate`
- **Docker Compose** для локального запуска
- **pytest** + `pytest-userver` для интеграционных тестов, **gtest** — для юнит-тестов

## Архитектура

```
src/
├── main.cpp                  # точка входа, регистрация компонентов
├── databaseComponent.*       # транзакции, оркестрация репозиториев
├── httpHandlers/             # HTTP-хендлеры (по одному на эндпоинт)
├── repositories/             # доступ к БД (SQL через сгенерированный sql::*)
├── models/                   # DTO и доменные модели
└── helpers/                  # бросание ошибок, валидация, конвертация

queries/
├── read/                     # SELECT-запросы
└── write/                    # INSERT/UPDATE/DELETE/TRUNCATE

migrations/                   # DDL и сид-данные (V0001..V0003)
unittests/                    # юнит-тесты хелперов (gtest)
tests/                        # интеграционные тесты (pytest)
```

Слои: **handler → DatabaseComponent → Repository → SQL**. Транзакции открываются в `DatabaseComponent`, репозитории получают `postgres::Transaction&`.

## Запуск

### Docker Compose

Сервис собран в опубликованный образ `ghcr.io/valeriy1729/cinema-booking-service-pg:latest`, который используется и для миграций, и для самого приложения.

```bash
docker compose up -d
```

Сервис поднимется на `http://localhost:8080`. Compose запускает:

1. `postgres` — БД с healthcheck,
2. `migrate` — применяет миграции (`pgmigrate`),
3. `service` — само приложение.

### Локально (без Docker)

Нужны PostgreSQL 16 и собранный userver.

```bash
# БД
createdb cinema_service_db

# миграции
pgmigrate -c migrations.yml -d migrations -t latest migrate

# сборка
cmake -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build

# запуск
./build/cinema_booking_service \
    --config build/static_config.yaml \
    --config_vars build/config_vars.yaml
```

## API

Все эндпоинты принимают параметры в **query string**. Ошибки возвращаются в формате `ErrorPrefix: message\n`.

| Метод | Путь | Параметры | Описание |
|-------|------|-----------|----------|
| `POST` | `/cinema-service/customers` | `name` | Создать клиента (201) |
| `GET` | `/cinema-service/customers` | `name` | Получить клиента |
| `PATCH` | `/cinema-service/customers` | `name`, `new_name` | Переименовать клиента |
| `DELETE` | `/cinema-service/customers` | `name` | Удалить клиента |
| `GET` | `/cinema-service/balance` | `name` | Получить баланс |
| `PATCH` | `/cinema-service/balance` | `name`, `amount` | Пополнить баланс (`amount > 0`) |
| `GET` | `/cinema-service/balances` | — | Балансы всех клиентов |
| `GET` | `/cinema-service/seats` | `date` | Доступные места на дату |
| `POST` | `/cinema-service/reservations` | `name`, `row`, `column`, `date` | Забронировать место |
| `GET` | `/cinema-service/reservations` | `name` | Резервации клиента |
| `DELETE` | `/cinema-service/reset` | — | Сбросить всех клиентов, балансы, резервации (места не трогаются) |

### Примеры

```bash
# создать клиента
curl -X POST 'http://localhost:8080/cinema-service/customers?name=alice'

# пополнить баланс
curl -X PATCH 'http://localhost:8080/cinema-service/balance?name=alice&amount=5000'

# забронировать место (ряд 1, место 1) на дату
curl -X POST 'http://localhost:8080/cinema-service/reservations?name=alice&row=1&column=1&date=2026-01-01'

# доступные места
curl 'http://localhost:8080/cinema-service/seats?date=2026-01-01'
```

### Коды ответов

- `200` — успех
- `201` — клиент создан
- `400` — невалидные аргументы / нет такого клиента / недостаточно средств / место занято
- `409` — конфликт (клиент уже существует, место уже забронировано)
- `414` — слишком длинный URL (ограничение `max_url_size: 2048`)

## Бизнес-правила

- **Место уникально** на дату: `UNIQUE(seat_row, seat_column, reservation_date)`. Двойное бронирование защищено на уровне БД (`ON CONFLICT DO NOTHING` + проверка `rowsAffected`).
- **Баланс не уходит в минус**: списание выполняется атомарно с `AND money_amount >= cost`.
- **Скидка** — плоская сумма (`discount: 500` в `static_config.yaml`), применяется только клиентам с `has_discount = true`. Цена не может стать отрицательной (`std::max(0, cost - discount)`).
- **Каталог мест** (`seats`) — статические сид-данные, не сбрасываются при `reset`.
- **Координаты мест** валидируются по `[0, MAX(seat_row)] × [0, MAX(seat_column)]`.

## Тесты

### Юнит-тесты (gtest)

```bash
./build/cinema_booking_service-unittest
```

Покрывают хелперы: `_fromStringThrow`, `_validateDateThrow`, `_throw*Error`.

### Интеграционные тесты (pytest)

```bash
cd tests
pytest -v
```

Требуют запущенного PostgreSQL. Покрывают:

- CRUD клиентов, граничные случаи (пустые аргументы, 414, дубликаты);
- операции с балансом (валидация `amount`, переполнение);
- бронирование (диапазон координат, занятость, недостаток средств);
- **конкурентность**: 50 клиентов на одно место (ровно 1 успех), 100 параллельных пополнений (баланс = 100);
- `reset` сервиса.

## Конфигурация

- `static_config.yaml` — компоненты userver (сервер, БД, хендлеры).
- `config_vars.yaml` — переменные окружения продакшена.
- `config_vars.testing.yaml` — переменные для тестов.
- `migrations.yml` — строка подключения для `pgmigrate`.

Ключевые параметры:

| Параметр | Значение | Описание |
|----------|----------|----------|
| `server-port` | `8080` | порт HTTP |
| `worker-threads` | `4` | воркеры main-task-processor |
| `pg-connection` | `postgresql://...` | DSN PostgreSQL |
| `discount` | `500` | скидка (констатнтая величина) |

## Известные ограничения

- **Нет аутентификации**: любой клиент может управлять любым другим. Проект учебный — для продакшена нужен слой auth.
- **`hasDiscount` присваивается случайно** при создании клиента (вероятность 0.5) — бизнес-правило недетерминировано.
- **Все `postgres::Error` транслируются в 400** — инфраструктурные ошибки (deadlock, connection failure) не отличаются от клиентских.

**Выполнил: Мигачев В., Б9124-02.03.01мо**

