# API Reference

## Базовый URL
https://api.smartdelivery.ru/v1

## Авторизация
Authorization: Bearer <your_jwt_token>

## Эндпоинты

### Создание заказа
POST /orders

### Получение статуса
GET /orders/{order_id}

### Отмена заказа
DELETE /orders/{order_id}
