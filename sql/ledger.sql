CREATE TABLE IF NOT EXISTS ledger (
    id INTEGER NOT NULL PRIMARY KEY,
    name TEXT NOT NULL DEFAULT 'default',
    description TEXT NOT NULL DEFAULT 'This is the default ledger.',
    is_default INTEGER NOT NULL DEFAULT 0 CHECK (is_default IN (0,1))
);

CREATE UNIQUE INDEX IF NOT EXISTS ledger_one_default
ON ledger (is_default) WHERE is_default = 1;

INSERT OR IGNORE INTO ledger (name, is_default)
VALUES ('default', 1);