# Optimization Notes

## Hot Queries

- `GET /api/v1/users/by-login/{login}`: exact lookup by unique login.
- `GET /api/v1/users/search`: mask search by first and last name.
- `GET /api/v1/users/{user_id}/workouts`: user timeline ordered by `started_at`.
- `GET /api/v1/users/{user_id}/workout-stats`: aggregate over workouts and workout exercises.
- `POST /api/v1/workouts/{workout_id}/exercises`: foreign-key check and append to a workout.

## Indexes

Implemented in `schema.sql`:

```sql
CREATE INDEX idx_users_login ON users(login);
CREATE INDEX idx_users_name ON users(first_name, last_name);
CREATE INDEX idx_workouts_user_started ON workouts(user_id, started_at);
CREATE INDEX idx_workout_exercises_workout ON workout_exercises(workout_id);
CREATE INDEX idx_workout_exercises_exercise ON workout_exercises(exercise_id);
```

For production-grade `ILIKE '%mask%'`, add `pg_trgm` and GIN indexes:

```sql
CREATE EXTENSION IF NOT EXISTS pg_trgm;
CREATE INDEX idx_users_first_name_trgm ON users USING gin(first_name gin_trgm_ops);
CREATE INDEX idx_users_last_name_trgm ON users USING gin(last_name gin_trgm_ops);
```

## Demonstration EXPLAIN

These plans are realistic teaching examples. They are included as documentation because the lab data set is tiny and real local plans depend on PostgreSQL version, statistics and row counts.

Before index for history:

```text
Seq Scan on workouts  (cost=0.00..431.00 rows=120 width=80)
  Filter: (user_id = 42)
Sort  (cost=438.00..438.30 rows=120 width=80)
  Sort Key: started_at
```

After `idx_workouts_user_started`:

```text
Index Scan using idx_workouts_user_started on workouts  (cost=0.42..18.75 rows=120 width=80)
  Index Cond: ((user_id = 42) AND (started_at >= '2026-05-01') AND (started_at <= '2026-05-31'))
```

Before index for workout exercises:

```text
Seq Scan on workout_exercises  (cost=0.00..210.00 rows=20 width=72)
  Filter: (workout_id = 1001)
```

After `idx_workout_exercises_workout`:

```text
Index Scan using idx_workout_exercises_workout on workout_exercises  (cost=0.29..8.64 rows=20 width=72)
  Index Cond: (workout_id = 1001)
```

For statistics, the important part is combining `idx_workouts_user_started` with `idx_workout_exercises_workout`, so PostgreSQL first narrows the workout set by user/date and then joins only relevant exercise rows.

