-- Run in a NEW disposable database (SQLite Fiddle or sqlite3 CLI).
-- This script intentionally creates a table and index; no destructive DROP.
CREATE TABLE events (id INTEGER PRIMARY KEY, ts INTEGER NOT NULL, payload TEXT);
WITH RECURSIVE seq(n) AS (VALUES(1) UNION ALL SELECT n+1 FROM seq WHERE n<10000)
INSERT INTO events SELECT n, n*10, printf('event-%d',n) FROM seq;
-- Before: inspect the plan and results.
EXPLAIN QUERY PLAN SELECT id,ts FROM events WHERE ts BETWEEN 40000 AND 40100 ORDER BY ts;
SELECT id,ts FROM events WHERE ts BETWEEN 40000 AND 40100 ORDER BY ts;
CREATE INDEX idx_events_ts ON events(ts);
-- After: repeat the identical query.
EXPLAIN QUERY PLAN SELECT id,ts FROM events WHERE ts BETWEEN 40000 AND 40100 ORDER BY ts;
SELECT id,ts FROM events WHERE ts BETWEEN 40000 AND 40100 ORDER BY ts;
-- Expected: same 11 rows. Exact plan text may vary.
-- Optional, run separately if the SQLite build supports DBSTAT:
-- SELECT name,pagetype,COUNT(*) AS pages FROM dbstat GROUP BY name,pagetype;
-- Fallback: PRAGMA page_size; PRAGMA page_count; -- whole database only
