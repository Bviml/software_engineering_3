# Лабораторная работа 3. PostgreSQL

**Вариант:** 14  
**Предметная область:** фитнес-трекер, аналог MyFitnessPal  
**Хранилище:** PostgreSQL

## Техническое задание

Развить REST API из лабораторной работы 2: сохранить контракты endpoint'ов и заменить in-memory storage на PostgreSQL.

## Описание системы

Backend реализован на C++/Yandex Userver. PostgreSQL является хранилищем пользователей, упражнений, тренировок и связей между тренировками и упражнениями.

## Сущности

- `users` - пользователи.
- `exercises` - каталог упражнений.
- `workouts` - тренировки пользователей.
- `workout_exercises` - упражнения внутри тренировки.
- `auth_sessions` - таблица для учебного описания сессий.

## Изменения относительно lab2

- Контракты Backend из lab2 сохранены.
- In-memory storage заменен на PostgreSQL.
- PostgreSQL подключен через `docker-compose.yml`.
- Реализован PostgreSQL repository.
- Создана SQL-схема с PK, FK, UNIQUE, NOT NULL и CHECK-ограничениями.
- Добавлены начальные данные.
- Подготовлены SQL-запросы для операций варианта.
- Описана оптимизация запросов и индексы.

## Архитектура проекта

```text
api -> PostgreSQL
```

`api` содержит handler/service/repository слои. Repository обращается к PostgreSQL через userver PostgreSQL component.

## Запуск

Для запуска в терминале выполнить:

```bash
cd Labs/lab3
docker compose up --build
```

Будут запущены:

- `api`;
- `postgres`.

Backend будет доступен на:

```text
http://localhost:8080
```

## Тестирование

Во втором терминале выполнить:

```bash
cd Labs/lab3
curl -i http://localhost:8080/ping
bash tests/tests.sh
```

Проверка PostgreSQL:

```bash
docker compose exec postgres psql -U fitness -d fitness -c "select count(*) from users;"
docker compose exec postgres psql -U fitness -d fitness -c "select count(*) from exercises;"
docker compose exec postgres psql -U fitness -d fitness -c "select count(*) from workouts;"
docker compose exec postgres psql -U fitness -d fitness -c "select count(*) from workout_exercises;"
```

## Endpoint'ы API

| Метод | URL                                                                             | Назначение                         |
| ----- | ------------------------------------------------------------------------------- | ---------------------------------- |
| POST  | `/api/v1/auth/register`                                                         | Регистрация пользователя           |
| POST  | `/api/v1/auth/login`                                                            | Вход и получение токена            |
| POST  | `/api/v1/users`                                                                 | Создание пользователя              |
| GET   | `/api/v1/users/by-login/{login}`                                                | Поиск пользователя по логину       |
| GET   | `/api/v1/users/search?first_name=...&last_name=...`                             | Поиск по маске имени и фамилии     |
| POST  | `/api/v1/exercises`                                                             | Создание упражнения                |
| GET   | `/api/v1/exercises`                                                             | Список упражнений                  |
| POST  | `/api/v1/workouts`                                                              | Создание тренировки                |
| POST  | `/api/v1/workouts/{workout_id}/exercises`                                       | Добавление упражнения в тренировку |
| GET   | `/api/v1/users/{user_id}/workouts`                                              | История тренировок                 |
| GET   | `/api/v1/users/{user_id}/workout-stats?date_from=YYYY-MM-DD&date_to=YYYY-MM-DD` | Статистика за период               |
