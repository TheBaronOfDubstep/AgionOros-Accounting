CREATE TABLE IF NOT EXISTS accounts (
    id INTEGER NOT NULL PRIMARY KEY,
    fk_ledger_id INTEGER NOT NULL REFERENCES ledger(id) ON DELETE CASCADE,
    name TEXT NOT NULL,
    description TEXT,
    UNIQUE (id, fk_ledger_id)
);

CREATE INDEX IF NOT EXISTS accounts_ledger_name
ON accounts (fk_ledger_id, name);